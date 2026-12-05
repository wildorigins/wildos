#include "mediakeys.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QDBusConnection>
#include <QFileInfo>

namespace
{
bool gaming()
{
    return QFileInfo::exists(qEnvironmentVariable("XDG_RUNTIME_DIR") + QStringLiteral("/wildos-gaming"));
}
}

MediaKeys::MediaKeys(QObject *parent)
    : QObject(parent)
{
    // Any sender: kglobalaccel can restart and come back under a new
    // unique name, and only it emits on this path and interface.
    QDBusConnection::sessionBus().connect(QString(), QStringLiteral("/component/mediacontrol"), QStringLiteral("org.kde.kglobalaccel.Component"),
                                          QStringLiteral("globalShortcutPressed"), this, SLOT(onShortcut(QString, QString, qlonglong)));

    m_watcher = KConfigWatcher::create(KSharedConfig::openConfig(QStringLiteral("wildosrc")));
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, [this](const KConfigGroup &group) {
        if (group.name() == QLatin1String("Sound")) {
            readSettings();
        }
    });
    readSettings();
}

void MediaKeys::readSettings()
{
    const bool on = KSharedConfig::openConfig(QStringLiteral("wildosrc"))->group(QStringLiteral("Sound")).readEntry("MediaWithVolume", true);
    if (on != m_withVolume) {
        m_withVolume = on;
        Q_EMIT withVolumeChanged();
    }
}

void MediaKeys::onShortcut(const QString &component, const QString &action, qlonglong timestamp)
{
    Q_UNUSED(timestamp)
    // The media volume keys bring up the on-screen display's own level.
    if (component != QLatin1String("mediacontrol") || action.startsWith(QLatin1String("mediavolume"))) {
        return;
    }
    // A card over a game would take its pointer.
    if (gaming()) {
        return;
    }
    Q_EMIT pressed(action);
}
