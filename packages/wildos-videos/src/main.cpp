// wildos-videos: Videos, the Wild OS video player. Plays the videos on
// this PC with libmpv; remembers where you stopped in each. Nothing goes
// online.
//
//   wildos-videos              the library of the Videos folder
//   wildos-videos FILE         plays a video, as Files opens it
//
// One instance: a second start hands its arguments to the running one.

#include "cutter.h"
#include "inhibitor.h"
#include "library.h"
#include "mpris.h"
#include "player.h"
#include "positions.h"
#include "thumbnails.h"
#include "videosapp.h"

#include <KDBusService>

#include <QApplication>
#include <QCommandLineParser>
#include <QDebug>
#include <QDir>
#include <QIcon>
#include <QPointer>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlIncubationController>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QTimer>

#include <clocale>

namespace
{
// Builds what the windows load in the background a little at a time between
// turns of the event loop, whichever of them is open.
class Incubation : public QQmlIncubationController
{
public:
    Incubation()
    {
        m_timer.setInterval(16);
        QObject::connect(&m_timer, &QTimer::timeout, &m_timer, [this]() {
            incubateFor(12);
        });
    }

protected:
    // Runs only while something is being built, so an open app that is
    // doing nothing leaves the processor asleep.
    void incubatingObjectCountChanged(int count) override
    {
        if (count == 0) {
            m_timer.stop();
        } else if (!m_timer.isActive()) {
            m_timer.start();
        }
    }

private:
    QTimer m_timer;
};
}

int main(int argc, char *argv[])
{
    // mpv draws through OpenGL into the scene, so Qt Quick has to use
    // OpenGL too; it does on Linux already, but a QSG_RHI_BACKEND set for
    // other apps must not take Videos to Vulkan.
    QQuickWindow::setGraphicsApi(QSGRendererInterface::OpenGL);

    // A QApplication, not a QGuiApplication: only then does the KDE
    // platform theme hand dialogs to the Wild OS ones.
    QApplication app(argc, argv);
    // libmpv reads numbers with the C locale; Qt has just set the user's.
    std::setlocale(LC_NUMERIC, "C");
    // KDBusService takes the D-Bus name org.wildos.videos from this domain
    // and name, the name in the desktop file.
    app.setOrganizationDomain(QStringLiteral("wildos.org"));
    app.setOrganizationName(QStringLiteral("wildos"));
    app.setApplicationName(QStringLiteral("videos"));
    app.setApplicationDisplayName(QStringLiteral("Videos"));
    app.setApplicationVersion(QStringLiteral(WILDOS_VIDEOS_VERSION));
    app.setDesktopFileName(QStringLiteral("org.wildos.videos"));
    app.setWindowIcon(QIcon::fromTheme(QStringLiteral("wildos-videos")));

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Wild OS Videos"));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument(QStringLiteral("file"), QStringLiteral("The video to play."), QStringLiteral("[file]"));
    parser.process(app);

    KDBusService service(KDBusService::Unique);

    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QQuickWindow::setDefaultAlphaBuffer(true);

    Positions::instance();
    Thumbnails::instance();
    Library::instance();
    Player *player = Player::instance();
    VideosApp *videos = VideosApp::instance();
    Mpris mpris(&app);
    QObject::connect(&mpris, &Mpris::raiseRequested, videos, &VideosApp::showMain);

    // The screen stays on while a video plays, not while one is paused or
    // only sound is playing. The PC also stays awake until a copy is saved.
    Cutter *cutter = Cutter::instance();
    Inhibitor inhibitor(&app);
    auto inhibit = [player, cutter, &inhibitor] {
        inhibitor.setActive((player->playing() && player->hasVideo()) || cutter->saving());
    };
    QObject::connect(player, &Player::playingChanged, &inhibitor, inhibit);
    QObject::connect(player, &Player::tracksChanged, &inhibitor, inhibit);
    QObject::connect(cutter, &Cutter::savingChanged, &inhibitor, inhibit);

    // Declared before the engine, which only borrows it.
    Incubation incubation;
    QQmlApplicationEngine engine;
    engine.setIncubationController(&incubation);
    QObject::connect(&service, &KDBusService::activateRequested, videos, [videos](const QStringList &arguments, const QString &workingDirectory) {
        videos->handle(arguments, workingDirectory);
    });

    QQmlComponent home(&engine);
    QPointer<QObject> built;
    // Once the event loop runs, which closing or quitting from here needs.
    QMetaObject::invokeMethod(&app, [&]() {
        home.loadFromModule("WildOS.Videos", "Main");
        QObject *object = home.create();
        if (!object) {
            qWarning().noquote() << home.errorString();
            QCoreApplication::exit(1);
            return;
        }
        built = object;
        QQmlEngine::setObjectOwnership(object, QQmlEngine::CppOwnership);
        object->setParent(&engine);
        auto *window = qobject_cast<QQuickWindow *>(object);
        videos->setMainWindow(window);
        if (window) {
            window->show();
        }
        const QStringList files = VideosApp::filesFrom(parser.positionalArguments(), QDir::currentPath());
        if (!files.isEmpty()) {
            player->openFiles(files);
        }
    }, Qt::QueuedConnection);
    const int code = app.exec();
    // The window goes while the engine is still whole: as the engine's child
    // it went after the QML state, and a dialog left open crashed the app on
    // its way out.
    delete built;
    return code;
}
