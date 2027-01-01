#include "tlssocket.h"

#include "crypto.h"
#include "packet.h"
#include "store.h"

#include <QTcpSocket>
#include <QTimer>

#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/ssl.h>
#include <openssl/x509_vfy.h>

#include <cstring>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

namespace
{
constexpr int Chunk = 64 * 1024;
constexpr int HandshakeMs = 15 * 1000;

// A caller over IPv4 comes in written as IPv6, as the port listens on both.
QHostAddress plain(const QHostAddress &address)
{
    bool ok = false;
    const quint32 four = address.toIPv4Address(&ok);
    return ok ? QHostAddress(four) : address;
}

QByteArray rawKey(X509 *certificate)
{
    EVP_PKEY *key = certificate ? X509_get0_pubkey(certificate) : nullptr;
    return key && EVP_PKEY_get_id(key) == EVP_PKEY_ED25519 ? Crypto::publicRaw(key) : QByteArray();
}
}

TlsSocket::TlsSocket(Store *store, const QString &deviceName, QObject *parent)
    : QIODevice(parent)
    , m_store(store)
    , m_deviceName(deviceName)
    , m_tcp(new QTcpSocket(this))
    , m_shakeLimit(new QTimer(this))
    // One whole packet line has to fit.
    , m_limit(MaxPacketLine + Chunk)
{
    open(QIODevice::ReadWrite | QIODevice::Unbuffered);
    m_tcp->setReadBufferSize(4 * Chunk);
    connect(m_tcp, &QTcpSocket::readyRead, this, &TlsSocket::pump);
    connect(m_tcp, &QTcpSocket::bytesWritten, this, &TlsSocket::bytesWritten);
    connect(m_tcp, &QTcpSocket::disconnected, this, &TlsSocket::onTcpClosed);
    connect(m_tcp, &QTcpSocket::errorOccurred, this, [this] {
        // A dial that failed was never connected, so nothing else says so.
        if (m_tcp->state() == QAbstractSocket::UnconnectedState) {
            onTcpClosed();
        }
    });
    m_shakeLimit->setSingleShot(true);
    m_shakeLimit->setInterval(HandshakeMs);
    connect(m_shakeLimit, &QTimer::timeout, this, &TlsSocket::end);
}

TlsSocket::~TlsSocket()
{
    m_tcp->disconnect(this);
    SSL_free(m_ssl);
    SSL_CTX_free(m_context);
}

bool TlsSocket::setSocketDescriptor(qintptr descriptor)
{
    if (!m_tcp->setSocketDescriptor(descriptor)) {
        return false;
    }
    m_peerAddress = plain(m_tcp->peerAddress());
    m_localAddress = plain(m_tcp->localAddress());
    return true;
}

int TlsSocket::verify(X509_STORE_CTX *context, void *self)
{
    // The certificates are self-signed on purpose: trust is the pinned
    // identity key, not a chain. A server has nobody to expect, and whoever
    // owns this socket looks at peerKey().
    const QByteArray &expected = static_cast<TlsSocket *>(self)->m_expected;
    if (expected.isEmpty() || rawKey(X509_STORE_CTX_get0_cert(context)) == expected) {
        X509_STORE_CTX_set_error(context, X509_V_OK);
        return 1;
    }
    X509_STORE_CTX_set_error(context, X509_V_ERR_CERT_UNTRUSTED);
    return 0;
}

void TlsSocket::setUp(bool server)
{
    m_shakeLimit->start();
    m_context = SSL_CTX_new(server ? TLS_server_method() : TLS_client_method());
    const QByteArray der = Crypto::certificate(m_store->identity(), m_deviceName).toDer();
    if (!m_context || SSL_CTX_set_min_proto_version(m_context, TLS1_3_VERSION) != 1
        || SSL_CTX_use_certificate_ASN1(m_context, int(der.size()), reinterpret_cast<const unsigned char *>(der.constData())) != 1
        || SSL_CTX_use_PrivateKey(m_context, m_store->identity()) != 1) {
        QMetaObject::invokeMethod(this, &TlsSocket::end, Qt::QueuedConnection);
        return;
    }
    SSL_CTX_set_verify(m_context, SSL_VERIFY_PEER, nullptr);
    SSL_CTX_set_cert_verify_callback(m_context, &TlsSocket::verify, this);
    // Every connection proves both keys afresh.
    SSL_CTX_set_session_cache_mode(m_context, SSL_SESS_CACHE_OFF);
    SSL_CTX_set_num_tickets(m_context, 0);

    m_ssl = SSL_new(m_context);
    m_fromPeer = BIO_new(BIO_s_mem());
    m_toPeer = BIO_new(BIO_s_mem());
    BIO_set_mem_eof_return(m_fromPeer, -1);
    SSL_set_bio(m_ssl, m_fromPeer, m_toPeer);
    if (server) {
        SSL_set_accept_state(m_ssl);
    } else {
        SSL_set_tlsext_host_name(m_ssl, "wildos-link");
        SSL_set_connect_state(m_ssl);
    }
}

void TlsSocket::startServer()
{
    setUp(true);
    pump();
}

void TlsSocket::connectToPeer(const QString &host, quint16 port, const QByteArray &identityKey)
{
    m_expected = identityKey;
    if (m_expected.size() != 32) {
        QMetaObject::invokeMethod(this, &TlsSocket::end, Qt::QueuedConnection);
        return;
    }
    connect(m_tcp, &QTcpSocket::connected, this, [this] {
        m_peerAddress = plain(m_tcp->peerAddress());
        m_localAddress = plain(m_tcp->localAddress());
        setUp(false);
        pump();
    });
    m_tcp->connectToHost(host, port);
}

// One step of the handshake. True once it is done.
bool TlsSocket::shake()
{
    ERR_clear_error();
    const int result = SSL_do_handshake(m_ssl);
    if (result != 1) {
        if (SSL_get_error(m_ssl, result) != SSL_ERROR_WANT_READ) {
            // The alert that says why still goes out.
            sendOut();
            m_tcp->flush();
            end();
        }
        return false;
    }
    X509 *certificate = SSL_get1_peer_certificate(m_ssl);
    m_peerKey = rawKey(certificate);
    X509_free(certificate);
    m_shakeLimit->stop();
    m_encrypted = true;
    return true;
}

void TlsSocket::pump()
{
    if (!m_ssl || m_dead) {
        if (m_tcpClosed) {
            end();
        }
        return;
    }
    // Whoever reads in answer to a signal from here comes back later.
    if (m_pumping) {
        readAgain();
        return;
    }
    m_pumping = true;
    bool arrived = false;
    bool full = false;
    bool finishedNow = false;
    while (!m_dead) {
        if (m_peerFinished) {
            // Nothing after its goodbye counts, but its close has to be seen.
            m_tcp->readAll();
            break;
        }
        if (m_in.size() >= m_limit) {
            full = true;
            break;
        }
        bool fed = false;
        if (BIO_pending(m_fromPeer) < Chunk) {
            const QByteArray raw = m_tcp->read(Chunk);
            fed = !raw.isEmpty();
            if (fed) {
                BIO_write(m_fromPeer, raw.constData(), int(raw.size()));
            }
        }
        if (!m_encrypted) {
            if (shake()) {
                sendOut();
                Q_EMIT encrypted();
                continue;
            }
            sendOut();
            if (!fed) {
                break;
            }
            continue;
        }
        char data[16 * 1024];
        ERR_clear_error();
        const int size = SSL_read(m_ssl, data, sizeof(data));
        if (size > 0) {
            m_in.append(data, size);
            arrived = true;
            continue;
        }
        const int error = SSL_get_error(m_ssl, size);
        if (error == SSL_ERROR_ZERO_RETURN) {
            m_peerFinished = true;
            finishedNow = true;
        } else if (error != SSL_ERROR_WANT_READ) {
            m_tcp->abort();
            m_tcpClosed = true;
            break;
        } else if (!fed) {
            break;
        }
    }
    if (!m_dead) {
        sendOut();
    }
    m_pumping = false;
    if (arrived && !m_dead) {
        Q_EMIT readyRead();
    }
    if (finishedNow && !m_dead) {
        Q_EMIT readChannelFinished();
    }
    if (m_tcpClosed && !full) {
        end();
    }
}

void TlsSocket::readAgain()
{
    if (m_pumpQueued || m_dead) {
        return;
    }
    m_pumpQueued = true;
    QMetaObject::invokeMethod(this, [this] {
        m_pumpQueued = false;
        pump();
    }, Qt::QueuedConnection);
}

void TlsSocket::sendOut()
{
    if (m_dead) {
        return;
    }
    char data[16 * 1024];
    int size = 0;
    while (m_toPeer && (size = BIO_read(m_toPeer, data, sizeof(data))) > 0) {
        m_tcp->write(data, size);
    }
}

void TlsSocket::onTcpClosed()
{
    m_tcpClosed = true;
    pump();
}

void TlsSocket::end()
{
    if (m_dead) {
        return;
    }
    abort();
    Q_EMIT disconnected();
}

void TlsSocket::abort()
{
    m_dead = true;
    m_shakeLimit->stop();
    m_tcp->disconnect(this);
    m_tcp->abort();
}

void TlsSocket::setWatched()
{
    const int fd = int(m_tcp->socketDescriptor());
    m_tcp->setSocketOption(QAbstractSocket::LowDelayOption, 1);
    m_tcp->setSocketOption(QAbstractSocket::KeepAliveOption, 1);
    const int idle = 30;
    const int interval = 10;
    const int count = 4;
    const unsigned int unanswered = 90 * 1000;
    ::setsockopt(fd, IPPROTO_TCP, TCP_KEEPIDLE, &idle, sizeof(idle));
    ::setsockopt(fd, IPPROTO_TCP, TCP_KEEPINTVL, &interval, sizeof(interval));
    ::setsockopt(fd, IPPROTO_TCP, TCP_KEEPCNT, &count, sizeof(count));
    ::setsockopt(fd, IPPROTO_TCP, TCP_USER_TIMEOUT, &unanswered, sizeof(unanswered));
}

void TlsSocket::finishWriting()
{
    if (!isEncrypted() || m_writeDone) {
        return;
    }
    m_writeDone = true;
    ERR_clear_error();
    SSL_shutdown(m_ssl);
    sendOut();
}

void TlsSocket::disconnectFromHost()
{
    if (m_dead) {
        return;
    }
    finishWriting();
    m_tcp->disconnectFromHost();
}

void TlsSocket::flush()
{
    if (!m_dead) {
        m_tcp->flush();
    }
}

qint64 TlsSocket::bytesToWrite() const
{
    return m_dead ? 0 : m_tcp->bytesToWrite();
}

qint64 TlsSocket::readData(char *data, qint64 size)
{
    const qint64 take = qMin<qint64>(size, m_in.size());
    memcpy(data, m_in.constData(), size_t(take));
    m_in.remove(0, take);
    if (take > 0 && m_in.size() < m_limit) {
        readAgain();
    }
    return take;
}

qint64 TlsSocket::readLineData(char *data, qint64 size)
{
    const qsizetype end = m_in.indexOf('\n');
    return readData(data, end < 0 ? size : qMin<qint64>(size, end + 1));
}

qint64 TlsSocket::writeData(const char *data, qint64 size)
{
    if (!isEncrypted() || m_writeDone) {
        return -1;
    }
    qint64 done = 0;
    while (done < size) {
        ERR_clear_error();
        const int written = SSL_write(m_ssl, data + done, int(qMin<qint64>(size - done, Chunk)));
        if (written <= 0) {
            return -1;
        }
        done += written;
    }
    sendOut();
    return done;
}
