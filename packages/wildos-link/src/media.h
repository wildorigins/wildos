#pragma once

#include <QDBusMessage>
#include <QHash>
#include <QObject>
#include <QVariantMap>

class Service;

// The phone as a remote for what plays on this computer: the players on
// the session bus (MPRIS), what each is playing, and play, pause, next,
// previous, seek and volume from the phone. KDE Connect's
// kdeconnect.mpris and kdeconnect.mpris.request.
class Media : public QObject
{
    Q_OBJECT

public:
    explicit Media(Service *service);

private Q_SLOTS:
    void onNameOwnerChanged(const QString &name, const QString &oldOwner, const QString &newOwner);
    void onPropertiesChanged(const QDBusMessage &message);

private:
    void onPacket(const QString &type, const QString &deviceId, const QString &body);
    void refreshPlayers();
    void sendPlayerList(const QString &deviceId);
    void sendNowPlaying(const QString &deviceId, const QString &player);
    QVariantMap properties(const QString &service) const;
    QString serviceFor(const QString &player) const;
    void broadcast(const QString &player);

    Service *m_service;
    // Shown name (the player's Identity) to its bus name.
    QHash<QString, QString> m_players;
};
