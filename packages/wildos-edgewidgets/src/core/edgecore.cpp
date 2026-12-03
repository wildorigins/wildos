#include "edgecore.h"
#include "edgeapp.h"
#include "edgeconfig.h"
#include "shadowprovider.h"

#include <QGuiApplication>
#include <QPointer>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QScreen>

namespace
{
QPointer<QObject> root;
QPointer<QQmlContext> context;
}

bool EdgeCore::start(QQmlEngine *engine)
{
    if (root) {
        return true;
    }
    EdgeApp *edge = EdgeApp::instance();
    if (!edge->registerOnBus()) {
        return false;
    }
    if (QScreen *primary = QGuiApplication::primaryScreen()) {
        EdgeConfig::instance()->seedFirstRun(primary->name());
    }
    if (!engine->imageProvider(QStringLiteral("edgeshadow"))) {
        engine->addImageProvider(QStringLiteral("edgeshadow"), new ShadowProvider);
    }
    // Inside wildos-session, the host shows this part's windows under its
    // own app id by this name.
    context = new QQmlContext(engine->rootContext());
    context->setContextProperty(QStringLiteral("wildosPart"), QStringLiteral("edgewidgets"));
    QQmlComponent component(engine);
    component.loadFromModule("org.wildos.edgewidgets", "Main");
    root = component.create(context);
    if (!root) {
        qWarning().noquote() << component.errorString();
        delete context;
        edge->unregisterFromBus();
        return false;
    }
    return true;
}

void EdgeCore::stop()
{
    if (!root) {
        return;
    }
    // Deleting the root takes every display's stacks and their windows.
    delete root;
    delete context;
    EdgeApp::instance()->unregisterFromBus();
}

bool EdgeCore::running()
{
    return root;
}
