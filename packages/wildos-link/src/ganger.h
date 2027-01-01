#pragma once

#include "packet.h"

#include <QHash>
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QSet>

class QFileSystemWatcher;
class QLocalSocket;
class QTimer;
class Service;
class Splice;
class TlsSocket;

// Carries Ganger between linked devices: its jobs to a phone, and one PC's
// Ganger to another's. This side understands none of it. Ganger listens on
// link.sock in its own folder and this connects there, never the other way
// round. Each connection starts with one JSON line that says what it is:
// - control, one that stays open, with a JSON line for each thing said:
//   who is linked, packets for and from the main session, streams to open
// - stream, the bytes of a stream Ganger asked to open
// - incoming, the bytes of a stream a device opened
//
// Who may reach Ganger: only a paired device, over a session its pinned key
// opened, and only while the ganger feature is on at both ends. The stream
// kinds host and share are between PCs only, never for a phone. Switching it
// off at either end, or losing the device, ends its streams at once. So does
// the device turning up at another address, as nothing reaches it at the one
// before.
class Ganger : public QObject
{
    Q_OBJECT

public:
    // folder empty: WILDOS_GANGER_HOME, GANGER_HOME or ~/.ganger.
    explicit Ganger(Service *service, const QString &folder = {}, QObject *parent = nullptr);

    static QString defaultFolder();

private:
    struct Stream {
        QString deviceId;
        QPointer<Splice> splice;
        QString sessionAddress;
    };

    void look();
    void connectControl();
    void controlLost();
    void readControl();
    void handle(const QJsonObject &message);
    void open(const QJsonObject &message);
    void say(const QJsonObject &message);
    void sayDevices();
    void update();
    // A connected link.sock, or -1 while Ganger is not running.
    int connectLocal() const;
    void incoming(const QString &deviceId, const Packet &first, TlsSocket *socket);
    void join(const QString &deviceId, TlsSocket *socket, int local, const QJsonObject &first);

    Service *m_service;
    QString m_folder;
    QFileSystemWatcher *m_watcher;
    QTimer *m_soon;
    QLocalSocket *m_control = nullptr;
    QJsonObject m_said;
    QList<Stream> m_streams;
    // Asked for on this control connection and not yet open.
    QSet<qint64> m_opening;
    int m_connected = 0;
};
