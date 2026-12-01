#include "windowsmodestate.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QStandardPaths>

namespace
{
const QString service = QStringLiteral("org.wildos.WindowsMode1");
const QString path = QStringLiteral("/org/wildos/WindowsMode1");
}

WindowsModeState::WindowsModeState(QObject *parent)
    : QObject(parent)
{
    if (!installed()) {
        return;
    }
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(service, path, service, QStringLiteral("Changed"), this, SLOT(refresh()));
    auto *watcher = new QDBusServiceWatcher(service, bus, QDBusServiceWatcher::WatchForRegistration, this);
    connect(watcher, &QDBusServiceWatcher::serviceRegistered, this, &WindowsModeState::refresh);
    if (setUp() || bus.interface()->isServiceRegistered(service)) {
        refresh();
    }
}

bool WindowsModeState::installed() const
{
    return !QStandardPaths::findExecutable(QStringLiteral("wildos-winmode")).isEmpty();
}

bool WindowsModeState::setUp()
{
    // What the service itself checks before it quits when unused, and what
    // Settings checks before asking it (wildos-settings WindowsMode).
    return QFile::exists(QStringLiteral("/var/lib/wildos/winmode/domain.xml"))
        || QFile::exists(QStringLiteral("/var/lib/wildos/winmode/setting-up"));
}

void WindowsModeState::refresh()
{
    if (m_asking) {
        m_askAgain = true;
        return;
    }
    m_asking = true;
    // A plain call rather than a QDBusInterface, which would introspect the
    // service first.
    const QDBusMessage call = QDBusMessage::createMethodCall(service, path, service, QStringLiteral("Status"));
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(call, 25000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        watcher->deleteLater();
        const QDBusPendingReply<QString> reply = *watcher;
        m_status = reply.isError() ? QVariantMap() : QJsonDocument::fromJson(reply.value().toUtf8()).object().toVariantMap();
        m_asking = false;
        Q_EMIT statusChanged();
        if (m_askAgain) {
            m_askAgain = false;
            refresh();
        }
    });
}

QStringList WindowsModeState::openApps() const
{
    QStringList names;
    const QVariantList apps = m_status.value(QStringLiteral("apps")).toList();
    for (const QVariant &app : apps) {
        const QVariantMap map = app.toMap();
        if (map.value(QStringLiteral("open")).toBool()) {
            names << map.value(QStringLiteral("name")).toString();
        }
    }
    return names;
}

QString WindowsModeState::size(double bytes) const
{
    if (!(bytes > 0)) {
        return {};
    }
    const QLocale locale = QLocale::system();
    const double gb = bytes / 1e9;
    return gb >= 1 ? tr("%1 GB").arg(locale.toString(gb, 'f', 1)) : tr("%1 MB").arg(qRound(bytes / 1e6));
}
