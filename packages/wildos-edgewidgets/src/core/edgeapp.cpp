#include "edgeapp.h"
#include "edgeconfig.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QFileInfo>
#include <QFileSystemWatcher>

namespace
{
const QString busName = QStringLiteral("org.wildos.EdgeWidgets");
const QString objectPath = QStringLiteral("/org/wildos/EdgeWidgets");
const QString screenSaver = QStringLiteral("org.freedesktop.ScreenSaver");
const QString screenSaverPath = QStringLiteral("/ScreenSaver");
}

EdgeApp *EdgeApp::instance()
{
    static EdgeApp *app = new EdgeApp;
    return app;
}

EdgeApp *EdgeApp::create(QQmlEngine *, QJSEngine *)
{
    auto *app = instance();
    QJSEngine::setObjectOwnership(app, QJSEngine::CppOwnership);
    return app;
}

EdgeApp::EdgeApp(QObject *parent)
    : QObject(parent)
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(QString(), screenSaverPath, screenSaver, QStringLiteral("ActiveChanged"), this, SLOT(screenSaverChanged(bool)));

    // Started while the screen is locked (a restart after an update).
    auto *watcher = new QDBusPendingCallWatcher(
        bus.asyncCall(QDBusMessage::createMethodCall(screenSaver, screenSaverPath, screenSaver, QStringLiteral("GetActive"))), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if (reply.isValid()) {
            screenSaverChanged(reply.value());
        }
    });

    const QString runtime = qEnvironmentVariable("XDG_RUNTIME_DIR");
    if (!runtime.isEmpty()) {
        m_gamingMarker = runtime + QStringLiteral("/wildos-gaming");
        auto *files = new QFileSystemWatcher({runtime}, this);
        connect(files, &QFileSystemWatcher::directoryChanged, this, &EdgeApp::checkGaming);
        checkGaming();
    }
}

void EdgeApp::checkGaming()
{
    const bool on = QFileInfo::exists(m_gamingMarker);
    if (on != m_gaming) {
        m_gaming = on;
        Q_EMIT gamingChanged();
    }
}

bool EdgeApp::registerOnBus()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    // The object first: "Edit widgets" is what starts the widgets the first
    // time, and that call arrives the moment the name is taken. With nothing
    // to answer it yet, the widgets came up without edit mode (#896).
    if (!bus.registerObject(objectPath, this, QDBusConnection::ExportScriptableSlots)) {
        return false;
    }
    if (!bus.registerService(busName)) {
        bus.unregisterObject(objectPath);
        return false;
    }
    return true;
}

void EdgeApp::unregisterFromBus()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.unregisterObject(objectPath);
    bus.unregisterService(busName);
}

void EdgeApp::screenSaverChanged(bool active)
{
    if (active != m_locked) {
        m_locked = active;
        Q_EMIT lockedChanged();
    }
}

void EdgeApp::setEditing(bool on)
{
    if (on != m_editing) {
        m_editing = on;
        Q_EMIT editingChanged();
    }
}

void EdgeApp::edit()
{
    // Asked from the desktop while widgets were off: editing turns them on,
    // as adding a widget on Windows shows the widgets board.
    EdgeConfig::instance()->setEnabled(true);
    setEditing(true);
}

void EdgeApp::finishEditing()
{
    setEditing(false);
}

void EdgeApp::Edit()
{
    edit();
}

void EdgeApp::Done()
{
    finishEditing();
}

bool EdgeApp::Editing() const
{
    return m_editing;
}
