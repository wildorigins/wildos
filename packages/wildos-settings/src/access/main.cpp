// wildos-access: the accessibility shortcuts Plasma has no owner for, and
// the switches the lock and sign-in screens flip.
//
//   wildos-access                       in the session (autostart): Super
//                                       Alt H for high contrast and Super
//                                       Ctrl O for the on-screen keyboard,
//                                       through KDE's global shortcuts
//   wildos-access toggle WHAT           high-contrast, screen-reader or
//                                       sticky-keys, for the lock and
//                                       sign-in screens, where global
//                                       shortcuts do not reach
//   wildos-access show on-screen-keyboard
//                                       brings the keyboard up, for its
//                                       entry in Start
//   wildos-access zoom in|out|reset     the magnifier, for the sign-in
//                                       screen
//   wildos-access restore               starts the screen reader if it was
//                                       left on (sign-in screen start-up)
//
// Super Alt S in the session belongs to kaccess and Super plus and minus
// to KWin; both work as Plasma ships them. Shift pressed five times is
// counted by KWin in the session (wildos-shell's sticky keys shortcut),
// which asks before turning sticky keys on, as Windows does.

#include "accesscore.h"
#include "osklanguages.h"
#include "typingfollower.h"

#include <KGlobalAccel>

#include <QAction>
#include <QCoreApplication>
#include <QDBusConnection>
#include <QGuiApplication>
#include <QKeySequence>
#include <QTimer>

namespace
{
QAction *shortcut(QObject *parent, const QString &name, const QString &text, const QKeySequence &keys)
{
    auto action = new QAction(parent);
    action->setObjectName(name);
    action->setText(text);
    action->setProperty("componentName", QStringLiteral("wildos-access"));
    action->setProperty("componentDisplayName", QStringLiteral("Accessibility"));
    KGlobalAccel::self()->setGlobalShortcut(action, keys);
    return action;
}

int runService(int argc, char **argv)
{
    // No window ever opens here: the shortcuts arrive over D-Bus. Connected
    // to the display, this Qt sets up OpenGL at start-up all the same, which
    // held about 35 MB for as long as the session lasted; without a
    // connection the service takes 2. kaccess, Orca and the on-screen
    // keyboard, started from here, get the session's setting back.
    const QByteArray platform = qgetenv("QT_QPA_PLATFORM");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);
    if (platform.isEmpty()) {
        qunsetenv("QT_QPA_PLATFORM");
    } else {
        qputenv("QT_QPA_PLATFORM", platform);
    }
    app.setApplicationName(QStringLiteral("wildos-access"));
    app.setQuitOnLastWindowClosed(false);

    // One per session, however often it is started.
    if (!QDBusConnection::sessionBus().registerService(QStringLiteral("org.wildos.Access"))) {
        return 0;
    }

    QAction *contrast = shortcut(&app, QStringLiteral("high-contrast"), QStringLiteral("Turn high contrast on or off"), QKeySequence(Qt::META | Qt::ALT | Qt::Key_H));
    QObject::connect(contrast, &QAction::triggered, &app, [&app] {
        AccessCore::setHighContrast(!AccessCore::highContrast(), &app);
    });

    QAction *keyboard = shortcut(&app, QStringLiteral("on-screen-keyboard"), QStringLiteral("Show or hide the on-screen keyboard"),
                                 QKeySequence(Qt::META | Qt::CTRL | Qt::Key_O));
    QObject::connect(keyboard, &QAction::triggered, &app, [&app] {
        AccessCore::setOnScreenKeyboard(!AccessCore::onScreenKeyboard(), &app);
    });

    // Earlier versions registered Shift on its own here for sticky keys.
    // KWin counts it now, so that stale entry is cleared from the list.
    KGlobalAccel::cleanComponent(QStringLiteral("wildos-access"));

    OskLanguages languages(&app);
    TypingFollower typing(&app);

    return app.exec();
}
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        return runService(argc, argv);
    }

    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("wildos-access"));
    const QString command = QString::fromLocal8Bit(argv[1]);
    const QString what = argc > 2 ? QString::fromLocal8Bit(argv[2]) : QString();

    // Settings written with KConfig::Notify are announced on the session
    // bus, and those announcements are sent from the event loop; quitting
    // straight away could lose them, so the tool lingers for a moment.
    const auto finish = [&app] {
        QTimer::singleShot(500, &app, &QCoreApplication::quit);
    };

    if (command == QLatin1String("toggle") && what == QLatin1String("high-contrast")) {
        AccessCore::setHighContrast(!AccessCore::highContrast(), &app, finish);
    } else if (command == QLatin1String("toggle") && what == QLatin1String("screen-reader")) {
        AccessCore::setScreenReader(!AccessCore::screenReader());
        finish();
    } else if (command == QLatin1String("toggle") && what == QLatin1String("sticky-keys")) {
        // Shift pressed five times on the lock or sign-in screen, which has
        // nowhere to ask first, so it simply switches. Settings can turn
        // that shortcut off.
        if (AccessCore::stickyShortcut()) {
            AccessCore::setStickyKeys(!AccessCore::stickyKeys());
        }
        finish();
    } else if (command == QLatin1String("show") && what == QLatin1String("on-screen-keyboard")) {
        AccessCore::setOnScreenKeyboard(true, &app, finish);
    } else if (command == QLatin1String("zoom") && (what == QLatin1String("in") || what == QLatin1String("out") || what == QLatin1String("reset"))) {
        AccessCore::zoom(what);
        finish();
    } else if (command == QLatin1String("restore")) {
        AccessCore::restoreScreenReader();
        finish();
    } else {
        qWarning("Usage: wildos-access [toggle high-contrast|screen-reader|sticky-keys] [show on-screen-keyboard] [zoom in|out|reset] [restore]");
        return 2;
    }
    return app.exec();
}
