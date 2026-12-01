#include <QQmlEngineExtensionPlugin>

#include "popuprelease.h"

class WildOSShellPlugin : public QQmlEngineExtensionPlugin
{
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlEngineExtensionInterface_iid)

public:
    void initializeEngine(QQmlEngine *engine, const char *uri) override
    {
        QQmlEngineExtensionPlugin::initializeEngine(engine, uri);
        PopupRelease::install();
    }
};

#include "plugin.moc"
