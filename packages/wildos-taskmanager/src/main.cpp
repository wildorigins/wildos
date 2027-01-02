#include "prefs.h"

#include <KWindowSystem>

#include <QCommandLineParser>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTemporaryFile>
#include <QTimer>

namespace
{
const QString serviceName = QStringLiteral("org.wildos.TaskManager");
const QString objectPath = QStringLiteral("/TaskManager");

QDBusMessage kwin(const QString &path, const QString &interface, const QString &method, const QVariantList &arguments = {})
{
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.KWin"), path, interface, method);
    message.setArguments(arguments);
    return message;
}

// Runs body in KWin for each of this process's own windows, as w.
void forOwnWindow(const QString &body)
{
    const QString scripting = QStringLiteral("org.kde.kwin.Scripting");
    const QString path = QStringLiteral("/Scripting");
    auto file = new QTemporaryFile(QDir::temp().filePath(QStringLiteral("wildos-taskmanager-XXXXXX.js")));
    if (!file->open()) {
        delete file;
        return;
    }
    file->write(QStringLiteral("for (const w of workspace.windowList()) {\n"
                               "    if (w.pid === %1 && w.normalWindow && !w.transient) {\n"
                               "%2"
                               "    }\n"
                               "}\n")
                    .arg(QString::number(QCoreApplication::applicationPid()), body)
                    .toUtf8());
    file->flush();
    // A name of its own each time, so one still unloading is never in the
    // way. KWin numbers scripts by how many are loaded, so two can share a
    // number and running ours by it could run the other one instead: start
    // runs whichever are loaded and not running yet.
    const QString plugin = QFileInfo(file->fileName()).completeBaseName();
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.asyncCall(kwin(path, scripting, QStringLiteral("loadScript"), {file->fileName(), plugin}));
    bus.asyncCall(kwin(path, scripting, QStringLiteral("start")));
    // KWin reads the file when the script runs.
    QTimer::singleShot(2000, qApp, [file, path, scripting, plugin] {
        QDBusConnection::sessionBus().asyncCall(kwin(path, scripting, QStringLiteral("unloadScript"), {plugin}));
        delete file;
    });
}

// KWin only brings a window forward for an activation token from the app the
// person was using, and the Ctrl+Alt+Del screen, which closes as it starts
// Task Manager, has none to give: an open Task Manager stayed minimised or
// buried (D674). KWin itself is asked instead, for this process's window only.
void bringForward()
{
    forOwnWindow(QStringLiteral("        w.minimized = false;\n"
                                "        workspace.activeWindow = w;\n"
                                "        workspace.raiseWindow(w);\n"));
}

// Wayland has no way for an app to ask for this itself.
void keepAbove(bool on)
{
    forOwnWindow(QStringLiteral("        w.keepAbove = %1;\n").arg(on ? QLatin1String("true") : QLatin1String("false")));
}
}

// Ctrl+Shift+Esc a second time brings the open Task Manager forward, on the
// page asked for, instead of opening another, as Windows does.
class Remote : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.TaskManager")

public:
    explicit Remote(QQmlApplicationEngine *engine)
        : QObject(engine)
        , m_engine(engine)
    {
    }

public Q_SLOTS:
    Q_SCRIPTABLE void show(const QString &page)
    {
        show(page, QString());
    }

    // token: the second launch's XDG activation token, so the window that
    // is already open comes to the front on Wayland instead of only
    // marking its taskbar button.
    Q_SCRIPTABLE void show(const QString &page, const QString &token)
    {
        show(page, QString(), token);
    }

    // topic: what Show me should point at, from Help's showme.json.
    Q_SCRIPTABLE void show(const QString &page, const QString &topic, const QString &token)
    {
        const auto roots = m_engine->rootObjects();
        if (roots.isEmpty()) {
            return;
        }
        QObject *root = roots.constFirst();
        if (!page.isEmpty()) {
            QMetaObject::invokeMethod(root, "showPage", Q_ARG(QVariant, page));
        }
        if (!topic.isEmpty()) {
            QMetaObject::invokeMethod(root, "showTopic", Q_ARG(QVariant, topic));
        }
        if (auto window = qobject_cast<QQuickWindow *>(root)) {
            if (window->visibility() == QWindow::Minimized) {
                window->showNormal();
            }
            window->show();
            window->raise();
            if (KWindowSystem::isPlatformWayland()) {
                if (!token.isEmpty()) {
                    KWindowSystem::setCurrentXdgActivationToken(token);
                }
                KWindowSystem::activateWindow(window);
                bringForward();
            } else {
                window->requestActivate();
            }
        }
    }

private:
    QQmlApplicationEngine *m_engine;
};

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("wildos-taskmanager"));
    app.setOrganizationDomain(QStringLiteral("wildos.io"));
    app.setApplicationDisplayName(QStringLiteral("Task Manager"));
    app.setApplicationVersion(QStringLiteral(WILDOS_TASKMANAGER_VERSION));
    app.setDesktopFileName(QStringLiteral("org.wildos.taskmanager"));
    app.setWindowIcon(QIcon::fromTheme(QStringLiteral("org.wildos.taskmanager")));

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Wild OS Task Manager"));
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption pageOption(QStringLiteral("page"),
                                  QStringLiteral("Open on this page: processes, performance, startup, windowsapps, services or settings. performance/<resource> (cpu, memory, gpu, network, disk-system) picks the resource."),
                                  QStringLiteral("page"));
    parser.addOption(pageOption);
    QCommandLineOption showOption(QStringLiteral("show"), QStringLiteral("Point at what this topic in Help is about."), QStringLiteral("topic"));
    parser.addOption(showOption);
    parser.process(app);
    const QString page = parser.value(pageOption);
    const QString topic = parser.value(showOption);

    QDBusConnection bus = QDBusConnection::sessionBus();
    if (bus.isConnected() && bus.interface()->isServiceRegistered(serviceName)) {
        auto message = QDBusMessage::createMethodCall(serviceName, objectPath, serviceName, QStringLiteral("show"));
        message << page;
        if (!topic.isEmpty()) {
            message << topic;
        }
        message << QString::fromUtf8(qgetenv("XDG_ACTIVATION_TOKEN"));
        // One left open from before an update can't point at anything, but
        // still comes forward.
        if (bus.call(message, QDBus::Block, 5000).type() == QDBusMessage::ErrorMessage && !topic.isEmpty()) {
            message.setArguments({page, message.arguments().constLast()});
            bus.call(message, QDBus::Block, 5000);
        }
        return 0;
    }

    QQuickStyle::setStyle(QStringLiteral("Basic"));
    // The window draws its own title bar and rounded glass sheet.
    QQuickWindow::setDefaultAlphaBuffer(true);

    QQmlApplicationEngine engine;
    engine.setInitialProperties({{QStringLiteral("requestedPage"), page}, {QStringLiteral("requestedTopic"), topic}});
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app, [] {
        QCoreApplication::exit(1);
    }, Qt::QueuedConnection);
    engine.loadFromModule("WildOS.TaskManager", "Main");

    // Started from the power screen or Ctrl+Alt+Del it can open without the
    // keyboard, and Alt+F4 then asked to shut down instead of closing it
    // (#801).
    if (KWindowSystem::isPlatformWayland()) {
        auto *prefs = engine.singletonInstance<Prefs *>("WildOS.TaskManager", "Prefs");
        if (prefs) {
            QObject::connect(prefs, &Prefs::alwaysOnTopChanged, &engine, [prefs] {
                keepAbove(prefs->alwaysOnTop());
            });
        }
        QTimer::singleShot(600, &engine, [&engine, prefs] {
            if (prefs && prefs->alwaysOnTop()) {
                keepAbove(true);
            }
            const auto roots = engine.rootObjects();
            auto window = roots.isEmpty() ? nullptr : qobject_cast<QQuickWindow *>(roots.constFirst());
            if (window && window->isVisible() && !window->isActive()) {
                bringForward();
            }
        });
    }

    if (bus.isConnected()) {
        bus.registerObject(objectPath, new Remote(&engine), QDBusConnection::ExportScriptableSlots);
        bus.registerService(serviceName);
    }
    return app.exec();
}

#include "main.moc"
