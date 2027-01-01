#include "clipboard.h"
#include "control.h"
#include "discovery.h"
#include "forward.h"
#include "findme.h"
#include "ganger.h"
#include "hotspot.h"
#include "language.h"
#include "livescreen.h"
#include "media.h"
#include "mirror.h"
#include "notifications.h"
#include "service.h"
#include "share.h"
#include "telephony.h"
#include "texts.h"
#include "store.h"

#include <QCommandLineParser>
#include <QCoreApplication>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("wildos-link"));
    app.setOrganizationDomain(QStringLiteral("wildos.io"));
    loadTranslations();

    QCommandLineParser parser;
    parser.setApplicationDescription(QStringLiteral("Wild OS linked devices"));
    parser.addHelpOption();
    const QCommandLineOption type(QStringLiteral("type"), QStringLiteral("desktop (a user service) or phone (a system service)."),
                                  QStringLiteral("type"), QStringLiteral("desktop"));
    parser.addOption(type);
    parser.process(app);

    const QString deviceType = parser.value(type);
    if (deviceType != QLatin1String("desktop") && deviceType != QLatin1String("phone")) {
        qCritical("wildos-link: --type is desktop or phone");
        return 2;
    }
    // The desktop keeps its state per account; the phone's system service
    // keeps it in /var/lib.
    const QString directory = deviceType == QLatin1String("phone")
        ? QStringLiteral("/var/lib/wildos-link")
        : QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wildos-link");

    Store store(directory);
    store.setPhone(deviceType == QLatin1String("phone"));
    if (!store.load()) {
        return 1;
    }
    Service service(&store, deviceType, 1716);
    service.setDiscoveryPort(Discovery::DefaultPort);
    if (!service.start()) {
        return 1;
    }
    if (deviceType == QLatin1String("desktop")) {
        new Forward(&service);
        auto *clipboard = new Clipboard(&service);
        new Share(&service, clipboard);
        new Media(&service);
        new FindMe(&service);
        new Hotspot(&service);
        auto *notifications = new Notifications(&service, clipboard);
        new Telephony(&service);
        auto *texts = new Texts(&service, clipboard, directory + QStringLiteral("/messages"),
                  QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/wildos/messages.conf"));
        QObject::connect(texts, &Texts::messengersChanged, notifications, &Notifications::setQuiet);
        new Mirror(&service, Mirror::defaultPaths());
        new Ganger(&service);
        new LiveScreen(&service);
        new Control(&service, directory + QStringLiteral("/control.ini"));
    }
    if (!service.announce()) {
        return 1;
    }
    return app.exec();
}
