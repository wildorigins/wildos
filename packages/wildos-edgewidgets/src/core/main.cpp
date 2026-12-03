#include "edgeapp.h"
#include "edgeconfig.h"
#include "shadowprovider.h"

#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QScreen>

#include <cstring>

int main(int argc, char *argv[])
{
    // The user service's ExecCondition: the unit is wanted in every
    // session, and this keeps it from starting at all while widgets are off.
    if (argc > 1 && std::strcmp(argv[1], "--check-enabled") == 0) {
        return EdgeConfig::readEnabled() ? 0 : 1;
    }

    QGuiApplication app(argc, argv);
    app.setOrganizationDomain(QStringLiteral("wildos.org"));
    app.setApplicationName(QStringLiteral("edgewidgets"));
    app.setApplicationDisplayName(QStringLiteral("Widgets"));
    app.setDesktopFileName(QStringLiteral("org.wildos.edgewidgets"));
    app.setQuitOnLastWindowClosed(false);
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QQuickWindow::setDefaultAlphaBuffer(true);

    EdgeApp *edge = EdgeApp::instance();
    if (!edge->registerOnBus()) {
        // Already running; D-Bus reaches that one.
        return 0;
    }

    EdgeConfig *config = EdgeConfig::instance();
    if (QScreen *primary = QGuiApplication::primaryScreen()) {
        config->seedFirstRun(primary->name());
    }
    // Settings stops the service when widgets are turned off; this covers
    // the file being changed any other way.
    QObject::connect(config, &EdgeConfig::settingsChanged, &app, [config] {
        if (!config->enabled()) {
            QCoreApplication::quit();
        }
    });

    QQmlApplicationEngine engine;
    engine.addImageProvider(QStringLiteral("edgeshadow"), new ShadowProvider);
    engine.loadFromModule("org.wildos.edgewidgets", "Main");
    if (engine.rootObjects().isEmpty()) {
        return 1;
    }
    return app.exec();
}
