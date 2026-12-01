#pragma once

#include <QHash>
#include <QObject>

class Service;

// What a linked phone shares with this computer (kdeconnect.share.request):
// a file lands in Downloads, a link or text arrives as a notification that
// opens or copies it. Nothing opens by itself.
class Share : public QObject
{
    Q_OBJECT

public:
    explicit Share(Service *service);

private Q_SLOTS:
    void onActionInvoked(uint id, const QString &key);
    void onClosed(uint id, uint reason);

private:
    void onPacket(const QString &type, const QString &deviceId, const QString &body, qint64 packetId, bool hasPayload);
    // photo: a new photo the phone sends by itself, which goes quietly into
    // Pictures/<phone name> rather than Downloads with a notification.
    void receiveFile(const QString &deviceId, const QString &name, qint64 packetId, bool photo);
    void notify(const QString &title, const QString &text, const QStringList &actions, const QString &target);
    QString deviceName(const QString &deviceId) const;
    // Adds a file to received.json, which the taskbar's phone flyout lists.
    void remember(const QString &path);

    Service *m_service;
    // Notification id to what its action opens, copies or shows.
    QHash<uint, QString> m_targets;
};
