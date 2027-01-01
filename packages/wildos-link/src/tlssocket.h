#pragma once

#include <QByteArray>
#include <QHostAddress>
#include <QIODevice>

class QTcpSocket;
class QTimer;
class Store;
typedef struct ssl_ctx_st SSL_CTX;
typedef struct ssl_st SSL;
typedef struct bio_st BIO;
typedef struct x509_store_ctx_st X509_STORE_CTX;

// One TLS 1.3 connection with this device's identity key as its
// certificate, on OpenSSL. QSslSocket cannot end one direction and go on
// with the other, which a stream passed on to another program needs.
//
// disconnected() comes once, however it ended (a failed dial included), and
// only after everything that arrived could be read. abort() says nothing.
class TlsSocket : public QIODevice
{
    Q_OBJECT

public:
    TlsSocket(Store *store, const QString &deviceName, QObject *parent = nullptr);
    ~TlsSocket() override;

    bool setSocketDescriptor(qintptr descriptor);
    void startServer();
    // Only a peer with this key gets through the handshake. It is checked
    // before this device shows its own certificate, so a stranger at an old
    // address of a linked device learns nothing about this one.
    void connectToPeer(const QString &host, quint16 port, const QByteArray &identityKey);

    bool isEncrypted() const { return m_encrypted && !m_dead; }
    // The peer's raw Ed25519 public key, empty if it showed none.
    QByteArray peerKey() const { return m_peerKey; }
    QHostAddress peerAddress() const { return m_peerAddress; }
    QHostAddress localAddress() const { return m_localAddress; }

    // Reading from the network waits while this much is unread.
    void setReadLimit(qint64 bytes) { m_limit = bytes; }
    // Notices within a minute or two when the other end is gone without a
    // word, for a connection with no keep-alive of its own.
    void setWatched();

    // No more is written; reading goes on until the peer is done too.
    void finishWriting();
    // The peer has said it writes no more.
    bool peerFinished() const { return m_peerFinished; }
    // Sends what is queued, then closes.
    void disconnectFromHost();
    void abort();
    void flush();

    bool isSequential() const override { return true; }
    qint64 bytesAvailable() const override { return m_in.size(); }
    qint64 bytesToWrite() const override;
    bool canReadLine() const override { return m_in.contains('\n'); }

Q_SIGNALS:
    void encrypted();
    void disconnected();

protected:
    qint64 readData(char *data, qint64 size) override;
    qint64 readLineData(char *data, qint64 size) override;
    qint64 writeData(const char *data, qint64 size) override;

private:
    static int verify(X509_STORE_CTX *context, void *self);
    void setUp(bool server);
    void pump();
    bool shake();
    void sendOut();
    void onTcpClosed();
    void end();
    void readAgain();

    Store *m_store;
    QString m_deviceName;
    QTcpSocket *m_tcp;
    QTimer *m_shakeLimit;
    SSL_CTX *m_context = nullptr;
    SSL *m_ssl = nullptr;
    BIO *m_fromPeer = nullptr;
    BIO *m_toPeer = nullptr;
    QByteArray m_expected;
    QByteArray m_peerKey;
    QHostAddress m_peerAddress;
    QHostAddress m_localAddress;
    QByteArray m_in;
    qint64 m_limit;
    bool m_encrypted = false;
    bool m_peerFinished = false;
    bool m_writeDone = false;
    bool m_tcpClosed = false;
    bool m_dead = false;
    bool m_pumping = false;
    bool m_pumpQueued = false;
};
