#pragma once

#include <QByteArray>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QStringList>

class QTimer;
class Store;
class TlsSocket;

// Reaches one paired device at any of the addresses it may have. They are
// tried in order, a moment apart, without waiting for a dead one to give
// up. The first where the device's own key answers wins and the rest are
// closed.
class Dialler : public QObject
{
    Q_OBJECT

public:
    Dialler(Store *store, const QString &deviceName, const QByteArray &identityKey, QObject *parent = nullptr);
    ~Dialler() override;

    void start(const QStringList &addresses, quint16 port);
    // One more, tried at once.
    void add(const QString &address, quint16 port);

Q_SIGNALS:
    // The receiver takes the socket.
    void reached(TlsSocket *socket);
    void failed();

private:
    struct Address {
        QString host;
        quint16 port = 0;
    };
    void next();
    void dial(const Address &address);
    void drop(TlsSocket *socket);

    Store *m_store;
    QString m_deviceName;
    QByteArray m_key;
    QTimer *m_gap;
    QList<Address> m_waiting;
    QList<TlsSocket *> m_open;
    bool m_done = false;
};
