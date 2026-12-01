#include "payload.h"

#include "connection.h"
#include "crypto.h"
#include "packet.h"

#include <QIODevice>
#include <QSslSocket>
#include <QTimer>

PayloadFetch::PayloadFetch(Store *store, const QString &deviceName, const QByteArray &peerKey, const QString &host, quint16 port,
                           qint64 packetId, qint64 size, QIODevice *target, QObject *parent)
    : QObject(parent)
    , m_socket(new QSslSocket(this))
    , m_peerKey(peerKey)
    , m_host(host)
    , m_port(port)
    , m_packetId(packetId)
    , m_size(size)
    , m_target(target)
    , m_idle(new QTimer(this))
{
    m_socket->setSslConfiguration(Connection::tlsConfiguration(store, deviceName));
    connect(m_socket, &QSslSocket::sslErrors, this, [this] {
        m_socket->ignoreSslErrors();
    });
    connect(m_socket, &QSslSocket::encrypted, this, [this] {
        if (Crypto::certificatePublicRaw(m_socket->peerCertificate()) != m_peerKey) {
            done(false, QStringLiteral("The device did not prove who it is"));
            return;
        }
        m_socket->write(Packet::make(QStringLiteral("wildos.payload.fetch"), {{QStringLiteral("packetId"), m_packetId}}).serialise());
    });
    connect(m_socket, &QSslSocket::readyRead, this, &PayloadFetch::onReadyRead);
    connect(m_socket, &QSslSocket::disconnected, this, [this] {
        onReadyRead();
        done(m_received == m_size && m_started, QStringLiteral("The connection closed early"));
    });
    connect(m_socket, &QSslSocket::errorOccurred, this, [this] {
        if (m_socket->error() != QAbstractSocket::RemoteHostClosedError) {
            done(false, m_socket->errorString());
        }
    });
    m_idle->setSingleShot(true);
    m_idle->setInterval(60 * 1000);
    connect(m_idle, &QTimer::timeout, this, [this] {
        done(false, QStringLiteral("The device stopped sending"));
    });
}

void PayloadFetch::start()
{
    m_idle->start();
    m_socket->connectToHostEncrypted(m_host, m_port, QStringLiteral("wildos-link"));
}

void PayloadFetch::onReadyRead()
{
    if (m_done) {
        return;
    }
    m_idle->start();
    while (!m_started && m_socket->canReadLine()) {
        const QByteArray line = m_socket->readLine(MaxPacketLine + 1);
        const Packet packet = Packet::parse(line);
        if (packet.type == QLatin1String("wildos.payload.start")) {
            if (packet.body.value(QStringLiteral("size")).toInteger() != m_size) {
                done(false, QStringLiteral("The size does not match"));
                return;
            }
            m_started = true;
        }
    }
    if (!m_started) {
        if (m_socket->bytesAvailable() > MaxPacketLine) {
            done(false, QStringLiteral("Not a payload"));
        }
        return;
    }
    while (m_received < m_size && m_socket->bytesAvailable() > 0) {
        const QByteArray chunk = m_socket->read(qMin<qint64>(m_size - m_received, 256 * 1024));
        if (m_target->write(chunk) != chunk.size()) {
            done(false, QStringLiteral("Could not write the file"));
            return;
        }
        m_received += chunk.size();
    }
    if (m_received == m_size) {
        done(true, QString());
    }
}

void PayloadFetch::done(bool ok, const QString &error)
{
    if (m_done) {
        return;
    }
    m_done = true;
    m_idle->stop();
    m_socket->disconnect(this);
    m_socket->abort();
    Q_EMIT finished(ok, ok ? QString() : error);
    deleteLater();
}
