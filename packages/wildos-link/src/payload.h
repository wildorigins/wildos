#pragma once

#include <QObject>
#include <QPointer>

class QIODevice;
class QSslSocket;
class QTimer;
class Store;

// Fetches one payload from a paired device: a second TLS connection to its
// session port, the same mutual check on its key, then
//   -> wildos.payload.fetch {packetId}
//   <- wildos.payload.start {size}, followed by exactly size raw bytes.
// Lines before wildos.payload.start (the other side's identity) are
// skipped. Sixty seconds without a byte ends it.
class PayloadFetch : public QObject
{
    Q_OBJECT

public:
    PayloadFetch(Store *store, const QString &deviceName, const QByteArray &peerKey, const QString &host, quint16 port,
                 qint64 packetId, qint64 size, QIODevice *target, QObject *parent = nullptr);

    void start();

Q_SIGNALS:
    void finished(bool ok, const QString &error);

private:
    void onReadyRead();
    void done(bool ok, const QString &error);

    QSslSocket *m_socket;
    QByteArray m_peerKey;
    QString m_host;
    quint16 m_port;
    qint64 m_packetId;
    qint64 m_size;
    qint64 m_received = 0;
    bool m_started = false;
    bool m_done = false;
    QIODevice *m_target;
    QTimer *m_idle;
};
