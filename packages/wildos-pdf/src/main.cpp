// wildos-pdf: Reader, Wild OS's app for PDFs, books, comics and other things
// with pages. It was called PDF and keeps that name inside, so pins and default
// apps still find it. PDFs are drawn by Poppler, and notes, form filling and
// signatures are written back with Poppler too. Nothing goes online.
//
//   wildos-pdf [file]
//   wildos-pdf --sign file.pdf   opens with Sign chosen, for Capture's
//                                Open in PDF to sign
//
// Each file opens in a window of its own.

#include "arranger.h"
#include "comic.h"
#include "document.h"
#include "library.h"
#include "pageprovider.h"
#include "reader.h"
#include "signatures.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QFontDatabase>
#include <QIcon>
#include <QPointer>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
#include <QQmlIncubationController>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTimer>
#include <QUrl>

#include <csignal>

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
    // Read aloud writes to Speech Dispatcher's socket; if Speech Dispatcher
    // goes away mid-reading the write should fail, not end Reader.
    std::signal(SIGPIPE, SIG_IGN);

    // A QApplication, not a QGuiApplication: only then does the KDE
    // platform theme hand open and save dialogs to the Wild OS file dialog,
    // and the print dialog is a widget.
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("wildos-pdf"));
    app.setOrganizationDomain(QStringLiteral("wildos.io"));
    app.setApplicationDisplayName(QStringLiteral("Reader"));
    app.setApplicationVersion(QStringLiteral(WILDOS_PDF_VERSION));
    app.setDesktopFileName(QStringLiteral("org.wildos.pdf"));
    app.setWindowIcon(QIcon::fromTheme(QStringLiteral("wildos-pdf")));

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Wild OS Reader"));
    parser.addHelpOption();
    parser.addVersionOption();
    parser.addPositionalArgument(QStringLiteral("file"), QStringLiteral("A file to open."));
    const QCommandLineOption sign(QStringLiteral("sign"), QStringLiteral("Open with Sign chosen."));
    parser.addOption(sign);
    parser.process(app);
    const QString arg = parser.positionalArguments().value(0);
    const QUrl url = arg.isEmpty() ? QUrl() : QUrl::fromUserInput(arg, QDir::currentPath(), QUrl::AssumeLocalFile);

    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QQuickWindow::setDefaultAlphaBuffer(true);

    // Declared before the engine, which only borrows it.
    Incubation incubation;
    QQmlApplicationEngine engine;
    engine.setIncubationController(&incubation);
    engine.addImageProvider(QStringLiteral("page"), new PageProvider);
    engine.addImageProvider(QStringLiteral("arrange"), new ArrangeProvider);
    engine.addImageProvider(QStringLiteral("signature"), new SignatureProvider);
    engine.addImageProvider(QStringLiteral("comic"), new ComicProvider);
    engine.addImageProvider(QStringLiteral("cover"), new CoverProvider);

    // Opened before the window is built, so its first frame already has the
    // pages laid out. Books and comics are read beside it.
    if (url.isValid() && !url.isEmpty()) {
        Reader::instance()->open(url);
    }
    Signatures::instance()->load();

    QVariantMap initial;
    if (parser.isSet(sign) && Reader::instance()->kind() == QLatin1String("pages")) {
        initial.insert(QStringLiteral("startTool"), QStringLiteral("sign"));
    }

    // The lettering books are set in. It comes with Reader rather than with
    // the PC, so it isn't in every app's list of fonts.
    const QDir fonts(QStringLiteral(WILDOS_PDF_FONTS));
    const QStringList faces = fonts.entryList({QStringLiteral("*.ttf")}, QDir::Files);
    for (const QString &face : faces) {
        QFontDatabase::addApplicationFont(fonts.filePath(face));
    }

    QQmlComponent home(&engine);
    QPointer<QObject> built;
    // Once the event loop runs, which closing or quitting from here needs.
    QMetaObject::invokeMethod(&app, [&]() {
        home.loadFromModule("WildOS.PDF", "Main");
        QObject *object = home.createWithInitialProperties(initial);
        if (!object) {
            qWarning().noquote() << home.errorString();
            QCoreApplication::exit(1);
            return;
        }
        built = object;
        QQmlEngine::setObjectOwnership(object, QQmlEngine::CppOwnership);
        object->setParent(&engine);
        auto *window = qobject_cast<QQuickWindow *>(object);
        if (window) {
            window->show();
        }
    }, Qt::QueuedConnection);
    const int code = app.exec();
    // The window goes while the engine is still whole: as the engine's child
    // it went after the QML state, and a dialog left open crashed the app on
    // its way out.
    delete built;
    return code;
}
