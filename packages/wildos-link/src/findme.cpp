#include "findme.h"

#include "service.h"

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#include <QFile>
#include <QProcess>
#include <QTimer>

namespace
{
const QString Server = QStringLiteral("org.freedesktop.Notifications");
const QString ServerPath = QStringLiteral("/org/freedesktop/Notifications");
const QString Sound = QStringLiteral("/usr/share/sounds/wildos/stereo/bell.oga");
const QString Fallback = QStringLiteral("/usr/share/sounds/freedesktop/stereo/bell.oga");
}

FindMe::FindMe(Service *service)
    : QObject(service)
    , m_service(service)
    , m_limit(new QTimer(this))
{
    m_limit->setSingleShot(true);
    m_limit->setInterval(60 * 1000);
    connect(m_limit, &QTimer::timeout, this, &FindMe::stop);
    connect(service, &Service::PacketReceived, this, [this](const QString &type, const QString &id) {
        if (type == QLatin1String("kdeconnect.findmyphone.request")) {
            start(id);
        }
    });
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(Server, ServerPath, Server, QStringLiteral("ActionInvoked"), this, SLOT(onActionInvoked(uint, QString)));
    bus.connect(Server, ServerPath, Server, QStringLiteral("NotificationClosed"), this, SLOT(onClosed(uint, uint)));
}

void FindMe::start(const QString &deviceId)
{
    m_limit->start();
    if (m_ringing) {
        return;
    }
    m_ringing = true;
    const DeviceRecord *device = m_service->store()->device(deviceId);
    QDBusInterface server(Server, ServerPath, Server);
    const QDBusReply<uint> reply = server.call(
        QStringLiteral("Notify"), tr("Phone"), 0u, QStringLiteral("phone"),
        tr("%1 is looking for this computer").arg(device ? device->name : tr("Your phone")), QString(),
        QStringList{QStringLiteral("stop"), tr("Stop")},
        QVariantMap{{QStringLiteral("urgency"), QVariant::fromValue(uchar(2))}, {QStringLiteral("desktop-entry"), QStringLiteral("org.wildos.Settings")}}, 0);
    m_notification = reply.isValid() ? reply.value() : 0;
    ringOnce();
}

void FindMe::ringOnce()
{
    if (!m_ringing) {
        return;
    }
    if (!m_player) {
        m_player = new QProcess(this);
        connect(m_player, &QProcess::finished, this, [this] {
            QTimer::singleShot(400, this, &FindMe::ringOnce);
        });
    }
    // Full volume for this stream, whatever the system volume is set to.
    m_player->start(QStringLiteral("pw-play"), {QStringLiteral("--volume=1.0"), QFile::exists(Sound) ? Sound : Fallback});
}

void FindMe::stop()
{
    if (!m_ringing) {
        return;
    }
    m_ringing = false;
    m_limit->stop();
    if (m_player) {
        m_player->kill();
    }
    if (m_notification) {
        QDBusInterface(Server, ServerPath, Server).call(QDBus::NoBlock, QStringLiteral("CloseNotification"), m_notification);
        m_notification = 0;
    }
}

void FindMe::onActionInvoked(uint id, const QString &key)
{
    if (id == m_notification && key == QLatin1String("stop")) {
        stop();
    }
}

void FindMe::onClosed(uint id, uint)
{
    if (id == m_notification) {
        m_notification = 0;
        stop();
    }
}
