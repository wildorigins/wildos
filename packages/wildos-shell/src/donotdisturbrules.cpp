#include "donotdisturbrules.h"

#include <KConfigGroup>
#include <KSharedConfig>

DoNotDisturbRules::DoNotDisturbRules(QObject *parent)
    : QObject(parent)
    , m_watcher(KConfigWatcher::create(KSharedConfig::openConfig(QStringLiteral("wildosrc"))))
{
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, [this](const KConfigGroup &group) {
        if (group.name() == QLatin1String("DoNotDisturb")) {
            read();
        }
    });
    read();
}

void DoNotDisturbRules::read()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    const bool fullScreen = config->group(QStringLiteral("DoNotDisturb")).readEntry("WhenFullScreen", true);
    if (fullScreen != m_fullScreen) {
        m_fullScreen = fullScreen;
        Q_EMIT changed();
    }
}
