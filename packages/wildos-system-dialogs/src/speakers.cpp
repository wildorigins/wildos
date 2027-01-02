#include "speakers.h"

#include <QDBusArgument>
#include <QDBusObjectPath>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QTimer>

namespace
{
const QString bluez = QStringLiteral("org.bluez");
const QString deviceInterface = QStringLiteral("org.bluez.Device1");
const QString adapterInterface = QStringLiteral("org.bluez.Adapter1");
const QString propertiesInterface = QStringLiteral("org.freedesktop.DBus.Properties");
// What a device that plays sound says it can do (Audio Sink).
const QString audioSink = QStringLiteral("0000110b-0000-1000-8000-00805f9b34fb");
}

Speakers::Speakers(const QDBusConnection &bus, const QString &stateFile, const QString &marker, QObject *parent)
    : QObject(parent)
    , m_bus(bus)
    , m_stateFile(stateFile)
    , m_marker(marker)
{
}

void Speakers::watch()
{
    m_bus.connect(bluez, QString(), propertiesInterface, QStringLiteral("PropertiesChanged"), this, SLOT(changed(QDBusMessage)));
    if (QFileInfo::exists(m_marker)) {
        m_settled = true;
        return;
    }
    QFile marker(m_marker);
    if (!marker.open(QIODevice::WriteOnly)) {
        m_settled = true;
        return;
    }
    if (last().isEmpty()) {
        return;
    }
    call(0);
}

void Speakers::call(int attempt)
{
    if (m_settled || attempt >= tries.size()) {
        return;
    }
    const int wait = tries.at(attempt) - (attempt ? tries.at(attempt - 1) : 0);
    QTimer::singleShot(wait, this, [this, attempt] {
        if (m_settled) {
            return;
        }
        auto message = QDBusMessage::createMethodCall(bluez, QStringLiteral("/"), QStringLiteral("org.freedesktop.DBus.ObjectManager"), QStringLiteral("GetManagedObjects"));
        message.setAutoStartService(false);
        auto *watcher = new QDBusPendingCallWatcher(m_bus.asyncCall(message), this);
        connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher, attempt] {
            watcher->deleteLater();
            if (m_settled) {
                return;
            }
            const QDBusMessage reply = watcher->reply();
            QMap<QString, Interfaces> all;
            if (reply.type() == QDBusMessage::ReplyMessage && !reply.arguments().isEmpty()) {
                const QDBusArgument objects = reply.arguments().constFirst().value<QDBusArgument>();
                objects.beginMap();
                while (!objects.atEnd()) {
                    QDBusObjectPath path;
                    Interfaces interfaces;
                    objects.beginMapEntry();
                    objects >> path >> interfaces;
                    objects.endMapEntry();
                    all.insert(path.path(), interfaces);
                }
                objects.endMap();
            }
            const QString wanted = last();
            QString path;
            for (auto it = all.cbegin(); it != all.cend(); ++it) {
                const QVariantMap device = it->value(deviceInterface);
                if (device.isEmpty() || !isSpeaker(device)) {
                    continue;
                }
                // Something is playing already, this one or another.
                if (device.value(QStringLiteral("Connected")).toBool()) {
                    m_settled = true;
                    remember(device);
                    return;
                }
                const QString adapter = device.value(QStringLiteral("Adapter")).value<QDBusObjectPath>().path();
                if (device.value(QStringLiteral("Address")).toString() == wanted && device.value(QStringLiteral("Paired")).toBool()
                    && !device.value(QStringLiteral("Blocked")).toBool()
                    && all.value(adapter).value(adapterInterface).value(QStringLiteral("Powered")).toBool()) {
                    path = it.key();
                }
            }
            if (path.isEmpty()) {
                call(attempt + 1);
                return;
            }
            // Takes some seconds when the speaker is off or away.
            auto *connecting = new QDBusPendingCallWatcher(m_bus.asyncCall(QDBusMessage::createMethodCall(bluez, path, deviceInterface, QStringLiteral("Connect")), 30000), this);
            connect(connecting, &QDBusPendingCallWatcher::finished, this, [this, connecting, attempt] {
                connecting->deleteLater();
                if (connecting->isError()) {
                    call(attempt + 1);
                } else {
                    m_settled = true;
                }
            });
        });
    });
}

void Speakers::changed(const QDBusMessage &message)
{
    const QVariantList args = message.arguments();
    if (args.size() < 2 || args.at(0).toString() != deviceInterface) {
        return;
    }
    const QVariantMap now = qdbus_cast<QVariantMap>(args.at(1));
    if (!now.value(QStringLiteral("Connected")).toBool()) {
        return;
    }
    auto get = QDBusMessage::createMethodCall(bluez, message.path(), propertiesInterface, QStringLiteral("GetAll"));
    get << deviceInterface;
    auto *watcher = new QDBusPendingCallWatcher(m_bus.asyncCall(get), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (!reply.isError() && isSpeaker(reply.value())) {
            m_settled = true;
            remember(reply.value());
        }
    });
}

bool Speakers::isSpeaker(const QVariantMap &device)
{
    return device.value(QStringLiteral("UUIDs")).toStringList().contains(audioSink, Qt::CaseInsensitive);
}

void Speakers::remember(const QVariantMap &device)
{
    const QString address = device.value(QStringLiteral("Address")).toString();
    if (address.isEmpty() || address == last()) {
        return;
    }
    QDir().mkpath(QFileInfo(m_stateFile).path());
    QSaveFile file(m_stateFile);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(address.toLatin1() + '\n');
        file.commit();
    }
}

QString Speakers::last() const
{
    QFile file(m_stateFile);
    return file.open(QIODevice::ReadOnly) ? QString::fromLatin1(file.readAll()).trimmed() : QString();
}
