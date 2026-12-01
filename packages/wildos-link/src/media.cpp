#include "media.h"

#include "packet.h"
#include "service.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusInterface>
#include <QDBusMetaType>
#include <QDBusObjectPath>
#include <QDBusReply>
#include <QDBusVariant>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

namespace
{
const QString Prefix = QStringLiteral("org.mpris.MediaPlayer2.");
const QString Path = QStringLiteral("/org/mpris/MediaPlayer2");
const QString PlayerInterface = QStringLiteral("org.mpris.MediaPlayer2.Player");
const QString Properties = QStringLiteral("org.freedesktop.DBus.Properties");

QVariant plain(const QVariant &value)
{
    if (value.canConvert<QDBusVariant>()) {
        return value.value<QDBusVariant>().variant();
    }
    return value;
}

QVariantMap demarshal(const QVariant &value)
{
    const QVariant inner = plain(value);
    if (inner.canConvert<QDBusArgument>()) {
        QVariantMap map;
        inner.value<QDBusArgument>() >> map;
        return map;
    }
    return inner.toMap();
}
}

Media::Media(Service *service)
    : QObject(service)
    , m_service(service)
{
    connect(service, &Service::PacketReceived, this, [this](const QString &type, const QString &id, const QString &body) {
        onPacket(type, id, body);
    });
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(QStringLiteral("org.freedesktop.DBus"), QStringLiteral("/org/freedesktop/DBus"), QStringLiteral("org.freedesktop.DBus"),
                QStringLiteral("NameOwnerChanged"), this, SLOT(onNameOwnerChanged(QString, QString, QString)));
    // Every player's changes, whoever sends them; filtered by sender below.
    bus.connect(QString(), Path, Properties, QStringLiteral("PropertiesChanged"), this, SLOT(onPropertiesChanged(QDBusMessage)));
    refreshPlayers();
}

void Media::refreshPlayers()
{
    m_players.clear();
    const QStringList names = QDBusConnection::sessionBus().interface()->registeredServiceNames().value();
    for (const QString &name : names) {
        if (!name.startsWith(Prefix)) {
            continue;
        }
        QDBusInterface root(name, Path, Properties);
        const QDBusReply<QVariant> identity = root.call(QStringLiteral("Get"), QStringLiteral("org.mpris.MediaPlayer2"), QStringLiteral("Identity"));
        QString shown = identity.isValid() ? plain(identity.value()).toString() : name.mid(Prefix.size());
        if (shown.isEmpty()) {
            shown = name.mid(Prefix.size());
        }
        // Two windows of one player: tell them apart.
        while (m_players.contains(shown)) {
            shown += QStringLiteral(" (2)");
        }
        m_players.insert(shown, name);
    }
}

void Media::onNameOwnerChanged(const QString &name, const QString &, const QString &)
{
    if (!name.startsWith(Prefix)) {
        return;
    }
    refreshPlayers();
    for (const DeviceRecord &device : m_service->store()->devices()) {
        sendPlayerList(device.id);
    }
}

QString Media::serviceFor(const QString &player) const
{
    return m_players.value(player);
}

void Media::onPropertiesChanged(const QDBusMessage &message)
{
    if (message.arguments().value(0).toString() != PlayerInterface) {
        return;
    }
    // The signal names the sender's unique name; find the player it is.
    QDBusConnectionInterface *bus = QDBusConnection::sessionBus().interface();
    for (auto it = m_players.cbegin(); it != m_players.cend(); ++it) {
        if (bus->serviceOwner(it.value()).value() == message.service()) {
            broadcast(it.key());
            return;
        }
    }
}

void Media::broadcast(const QString &player)
{
    for (const DeviceRecord &device : m_service->store()->devices()) {
        sendNowPlaying(device.id, player);
    }
}

QVariantMap Media::properties(const QString &service) const
{
    QDBusInterface iface(service, Path, Properties);
    const QDBusReply<QVariantMap> reply = iface.call(QStringLiteral("GetAll"), PlayerInterface);
    return reply.isValid() ? reply.value() : QVariantMap();
}

void Media::sendPlayerList(const QString &deviceId)
{
    QJsonArray list;
    for (auto it = m_players.cbegin(); it != m_players.cend(); ++it) {
        list.append(it.key());
    }
    m_service->sendPacket(deviceId, Packet::make(QStringLiteral("kdeconnect.mpris"), {
        {QStringLiteral("playerList"), list},
        {QStringLiteral("supportAlbumArtPayload"), false},
    }));
}

void Media::sendNowPlaying(const QString &deviceId, const QString &player)
{
    const QString service = serviceFor(player);
    if (service.isEmpty()) {
        return;
    }
    const QVariantMap props = properties(service);
    const QVariantMap meta = demarshal(props.value(QStringLiteral("Metadata")));
    const QStringList artists = plain(meta.value(QStringLiteral("xesam:artist"))).toStringList();
    const qint64 lengthUs = plain(meta.value(QStringLiteral("mpris:length"))).toLongLong();
    const qint64 posUs = plain(props.value(QStringLiteral("Position"))).toLongLong();
    m_service->sendPacket(deviceId, Packet::make(QStringLiteral("kdeconnect.mpris"), {
        {QStringLiteral("player"), player},
        {QStringLiteral("title"), plain(meta.value(QStringLiteral("xesam:title"))).toString()},
        {QStringLiteral("artist"), artists.join(QStringLiteral(", "))},
        {QStringLiteral("album"), plain(meta.value(QStringLiteral("xesam:album"))).toString()},
        {QStringLiteral("isPlaying"), plain(props.value(QStringLiteral("PlaybackStatus"))).toString() == QLatin1String("Playing")},
        {QStringLiteral("pos"), posUs / 1000},
        {QStringLiteral("length"), lengthUs / 1000},
        {QStringLiteral("volume"), int(plain(props.value(QStringLiteral("Volume"))).toDouble() * 100 + 0.5)},
        {QStringLiteral("canPause"), plain(props.value(QStringLiteral("CanPause"))).toBool()},
        {QStringLiteral("canPlay"), plain(props.value(QStringLiteral("CanPlay"))).toBool()},
        {QStringLiteral("canGoNext"), plain(props.value(QStringLiteral("CanGoNext"))).toBool()},
        {QStringLiteral("canGoPrevious"), plain(props.value(QStringLiteral("CanGoPrevious"))).toBool()},
        {QStringLiteral("canSeek"), plain(props.value(QStringLiteral("CanSeek"))).toBool()},
    }));
}

void Media::onPacket(const QString &type, const QString &deviceId, const QString &body)
{
    if (type != QLatin1String("kdeconnect.mpris.request")) {
        return;
    }
    const QJsonObject request = QJsonDocument::fromJson(body.toUtf8()).object();
    if (request.value(QStringLiteral("requestPlayerList")).toBool()) {
        refreshPlayers();
        sendPlayerList(deviceId);
    }
    const QString player = request.value(QStringLiteral("player")).toString();
    const QString service = serviceFor(player);
    if (service.isEmpty()) {
        return;
    }
    QDBusInterface control(service, Path, PlayerInterface);
    static const QStringList actions = {QStringLiteral("Play"), QStringLiteral("Pause"), QStringLiteral("PlayPause"),
                                        QStringLiteral("Next"), QStringLiteral("Previous"), QStringLiteral("Stop")};
    const QString action = request.value(QStringLiteral("action")).toString();
    if (actions.contains(action)) {
        control.call(QDBus::NoBlock, action);
    }
    if (request.contains(QStringLiteral("setVolume"))) {
        const double volume = qBound(0, request.value(QStringLiteral("setVolume")).toInt(), 100) / 100.0;
        QDBusInterface(service, Path, Properties)
            .call(QDBus::NoBlock, QStringLiteral("Set"), PlayerInterface, QStringLiteral("Volume"), QVariant::fromValue(QDBusVariant(volume)));
    }
    if (request.contains(QStringLiteral("Seek"))) {
        control.call(QDBus::NoBlock, QStringLiteral("Seek"), qlonglong(request.value(QStringLiteral("Seek")).toInteger()));
    }
    if (request.contains(QStringLiteral("SetPosition"))) {
        const QVariantMap meta = demarshal(properties(service).value(QStringLiteral("Metadata")));
        const QVariant track = plain(meta.value(QStringLiteral("mpris:trackid")));
        if (track.canConvert<QDBusObjectPath>()) {
            control.call(QDBus::NoBlock, QStringLiteral("SetPosition"), QVariant::fromValue(track.value<QDBusObjectPath>()),
                         qlonglong(request.value(QStringLiteral("SetPosition")).toInteger() * 1000));
        }
    }
    if (request.value(QStringLiteral("requestNowPlaying")).toBool() || request.value(QStringLiteral("requestVolume")).toBool()
        || !action.isEmpty()) {
        sendNowPlaying(deviceId, player);
    }
}
