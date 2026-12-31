#include "host.h"

#include <QApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QQmlEngine>
#include <QQuickStyle>
#include <QQuickWindow>

#include <cstdio>
#include <cstring>

namespace
{
const QString busName = QStringLiteral("org.wildos.Session");
const QString objectPath = QStringLiteral("/org/wildos/Session");

// wildos-session --start NAME / --stop NAME: what the parts' old units and
// D-Bus activation files run now. The call starts the host first through
// its own activation file if it is not running.
int control(const char *verb, const char *name)
{
    static int noArgs = 0;
    QCoreApplication app(noArgs, nullptr);
    auto message = QDBusMessage::createMethodCall(busName, objectPath, busName,
                                                  std::strcmp(verb, "--start") == 0 ? QStringLiteral("StartPart") : QStringLiteral("StopPart"));
    message << QString::fromLocal8Bit(name);
    // Stopping a part never starts the host just to stop it (at sign-out the
    // host may be on its way down).
    message.setAutoStartService(std::strcmp(verb, "--start") == 0);
    const QDBusMessage reply = QDBusConnection::sessionBus().call(message, QDBus::Block, 30000);
    if (reply.type() != QDBusMessage::ReplyMessage) {
        if (std::strcmp(verb, "--stop") == 0) {
            return 0;
        }
        std::fprintf(stderr, "wildos-session: %s\n", qPrintable(reply.errorMessage()));
        return 1;
    }
    if (std::strcmp(verb, "--start") == 0 && !reply.arguments().value(0).toBool()) {
        return 1;
    }
    return 0;
}
}

int main(int argc, char *argv[])
{
    if (argc == 3 && (std::strcmp(argv[1], "--start") == 0 || std::strcmp(argv[1], "--stop") == 0)) {
        return control(argv[1], argv[2]);
    }

    // The clipboard part's history comes from Plasma's clipboard module, a
    // widgets-era library that wants a QApplication.
    QApplication app(argc, argv);
    app.setOrganizationDomain(QStringLiteral("wildos.org"));
    app.setApplicationName(QStringLiteral("session"));
    // No display name: Qt would add it to every window's title, and the
    // parts' windows must keep exactly the titles they had on their own.
    app.setDesktopFileName(QStringLiteral("org.wildos.session"));
    app.setQuitOnLastWindowClosed(false);
    // Parts decide themselves when their windows and jobs end; a finished
    // background job must not end the whole host.
    app.setQuitLockEnabled(false);
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QQuickWindow::setDefaultAlphaBuffer(true);

    QDBusConnection bus = QDBusConnection::sessionBus();
    QQmlEngine engine;
    Host host(&engine);
    // Before the name, as a call that started this arrives with it.
    bus.registerObject(objectPath, &host, QDBusConnection::ExportScriptableSlots);
    if (!bus.registerService(busName)) {
        std::fprintf(stderr, "wildos-session: already running\n");
        return 0;
    }
    app.installEventFilter(&host);
    host.loadAll();
    return app.exec();
}
