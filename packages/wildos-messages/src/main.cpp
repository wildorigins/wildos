// wildos-messages: Messages, the texts of a linked phone. wildos-link talks
// to the phone and keeps the conversations; this shows them, in a panel at
// the side of the screen that turns into a window and back.
//
//   wildos-messages                       opens it, or puts it away again
//   wildos-messages --open CONVERSATION   the panel at that conversation
//   wildos-messages --service             started by D-Bus, shows nothing
//
// One instance: a second start hands its arguments to the running one. It
// ends by itself a little after it was put away.

#include "phone.h"
#include "pictures.h"
#include "shell.h"

#include <KDBusService>

#include <QApplication>
#include <QCommandLineParser>
#include <QDebug>
#include <QIcon>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QProcess>
#include <QQuickStyle>
#include <QQuickWindow>

using namespace Qt::StringLiterals;

int main(int argc, char *argv[])
{
    // A QApplication, not a QGuiApplication: only then does the KDE
    // platform theme hand the file dialog to the Wild OS one.
    // For WhatsApp's page: the web engine draws with the
    // window, and this has to be said before there is an app.
    QCoreApplication::setAttribute(Qt::AA_ShareOpenGLContexts);
    QApplication app(argc, argv);
    // Read now: an update that replaces the file changes what this says.
    const QString self = QCoreApplication::applicationFilePath();
    app.setOrganizationDomain(u"wildos.org"_s);
    app.setOrganizationName(u"wildos"_s);
    app.setApplicationName(u"messages"_s);
    app.setApplicationDisplayName(u"Messages"_s);
    app.setApplicationVersion(QStringLiteral(WILDOS_MESSAGES_VERSION));
    app.setDesktopFileName(u"org.wildos.messages"_s);
    app.setWindowIcon(QIcon::fromTheme(u"wildos-messages"_s));
    // It is put away more often than it is closed.
    app.setQuitOnLastWindowClosed(false);

    QCommandLineParser parser;
    parser.setApplicationDescription(u"Wild OS Messages"_s);
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addOption({u"open"_s, u"Open the panel at a conversation."_s, u"conversation"_s});
    parser.addOption({u"service"_s, u"Wait to be asked, for D-Bus."_s});
    parser.process(app);

    KDBusService service(KDBusService::Unique);
    QQuickStyle::setStyle(u"Basic"_s);
    QQuickWindow::setDefaultAlphaBuffer(true);

    QQmlApplicationEngine engine;
    engine.addImageProvider(u"phone"_s, new Pictures);
    Phone::instance();
    Shell *shell = Shell::instance();

    QQmlComponent component(&engine);
    component.loadFromModule("WildOS.Messages", "Main");
    QObject *windows = component.create();
    if (!windows) {
        qWarning().noquote() << component.errorString();
        return 1;
    }

    QObject::connect(&service, &KDBusService::activateRequested, shell, [shell](const QStringList &arguments, const QString &) {
        shell->ask(arguments);
    });
    // org.freedesktop.Application's ActivateAction("open", [conversation]),
    // which a pop-up's click uses.
    QObject::connect(&service, &KDBusService::activateActionRequested, shell, [shell](const QString &action, const QVariant &parameter) {
        if (action == "open"_L1) {
            shell->ask({u"--open"_s, parameter.toString()});
        }
    });
    QMetaObject::invokeMethod(
        shell, [shell, arguments = app.arguments()] {
            shell->ask(arguments);
        },
        Qt::QueuedConnection);
    const int code = app.exec();
    // The windows go while the engine is still whole.
    delete windows;
    // An update ended it, and WhatsApp's messages have to go on popping up.
    if (shell->stay() && Shell::replaced()) {
        service.unregister();
        QProcess::startDetached(self, {u"--service"_s});
    }
    return code;
}
