// wildos-session's edgewidgets part: the stacks run while Settings has
// widgets on, started and stopped as that setting changes, which the old
// user service's start condition and Settings' StartUnit/StopUnit did.

#include "edgecore.h"
#include "edgeconfig.h"

#include <QTimer>

namespace
{
QQmlEngine *sharedEngine = nullptr;
}

extern "C" __attribute__((visibility("default"))) bool wildos_part_start()
{
    if (!EdgeConfig::instance()->enabled()) {
        return false;
    }
    return EdgeCore::start(sharedEngine);
}

extern "C" __attribute__((visibility("default"))) void wildos_part_stop()
{
    EdgeCore::stop();
}

extern "C" __attribute__((visibility("default"))) void wildos_part_load(QQmlEngine *engine)
{
    sharedEngine = engine;
    EdgeConfig *config = EdgeConfig::instance();
    QObject::connect(config, &EdgeConfig::settingsChanged, config, [config] {
        // Later: a stack's own binding may be what changed the setting.
        QTimer::singleShot(0, config, [config] {
            if (config->enabled() && !EdgeCore::running()) {
                EdgeCore::start(sharedEngine);
            } else if (!config->enabled() && EdgeCore::running()) {
                EdgeCore::stop();
            }
        });
    });
    if (config->enabled()) {
        EdgeCore::start(sharedEngine);
    }
}
