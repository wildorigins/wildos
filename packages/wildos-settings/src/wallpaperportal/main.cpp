// wildos-wallpaper-portal: lets an app set the background, through
// org.freedesktop.impl.portal.Wallpaper (#949). Plasma 6.3's own portal
// leaves that interface out, so picture of the day apps from the Store
// changed nothing and were told nothing.
//
// The portal itself asks the person the first time an app wants to do this
// and keeps the answer. Only an app that asks for a preview comes without
// one, and that is asked about here. Started by D-Bus for a request and gone
// again a little later.

#include "wallpaperpair.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusContext>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QProcess>
#include <QStandardPaths>
#include <QTimer>
#include <QUrl>

namespace
{
const QString portalPath = QStringLiteral("/org/freedesktop/portal/desktop");
enum Response : uint { Done = 0, Cancelled = 1, Failed = 2 };

constexpr int idleQuitMs = 30 * 1000;
constexpr int askLongestMs = 60 * 60 * 1000;
constexpr qint64 largestFile = 200LL * 1024 * 1024;
// Earlier pictures kept, for a desktop on a screen that isn't plugged in.
constexpr int kept = 5;

QString folder()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wildos/app-wallpapers");
}

// In the person's language. The sentences are in the scripts' list, which is
// the one wildos-text reads.
QString say(const char *english, const QStringList &values = {})
{
    const QString sentence = QString::fromUtf8(english);
    QProcess text;
    text.start(QStringLiteral("wildos-text"), QStringList{sentence} + values);
    if (text.waitForFinished(5000) && text.exitStatus() == QProcess::NormalExit && text.exitCode() == 0) {
        return QString::fromUtf8(text.readAllStandardOutput()).trimmed();
    }
    return values.isEmpty() ? sentence : sentence.arg(values.constFirst());
}

QString appName(const QString &id)
{
    const QString file = QStandardPaths::locate(QStandardPaths::ApplicationsLocation, id + QStringLiteral(".desktop"));
    const QString name = file.isEmpty() ? QString() : KConfig(file, KConfig::SimpleConfig).group(QStringLiteral("Desktop Entry")).readEntry("Name");
    return name.isEmpty() ? id : name;
}

// The app's own copy can go at any moment, and Plasma takes no notice of a
// new picture under the name it already shows.
QString keepCopy(const QString &uri)
{
    const QUrl url(uri);
    const QFileInfo info(url.toLocalFile());
    if (!url.isLocalFile() || !info.isFile() || info.size() > largestFile) {
        return {};
    }
    QImageReader reader(info.filePath());
    reader.setDecideFormatFromContent(true);
    const QString format = QString::fromLatin1(reader.format());
    if (!reader.canRead() || format.isEmpty() || !QDir().mkpath(folder())) {
        return {};
    }
    const QString copy = folder() + QStringLiteral("/%1.%2").arg(QDateTime::currentMSecsSinceEpoch()).arg(format);
    return QFile::copy(info.filePath(), copy) ? copy : QString();
}

void dropOld()
{
    QByteArray inUse;
    const QString config = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation);
    for (const auto &name : {QStringLiteral("/plasma-org.kde.plasma.desktop-appletsrc"), QStringLiteral("/kscreenlockerrc"), QStringLiteral("/wildosrc")}) {
        QFile file(config + name);
        if (file.open(QIODevice::ReadOnly)) {
            inUse += file.readAll();
        }
    }
    const QFileInfoList files = QDir(folder()).entryInfoList(QDir::Files, QDir::Name | QDir::Reversed);
    for (qsizetype i = kept; i < files.size(); ++i) {
        if (!inUse.contains(files.at(i).fileName().toUtf8())) {
            QFile::remove(files.at(i).filePath());
        }
    }
}

bool showOnDesktop(const QString &picture)
{
    QDBusMessage call = QDBusMessage::createMethodCall(QStringLiteral("org.kde.plasmashell"), QStringLiteral("/PlasmaShell"),
                                                       QStringLiteral("org.kde.PlasmaShell"), QStringLiteral("evaluateScript"));
    call << WallpaperPair::showScript(picture);
    if (QDBusConnection::sessionBus().call(call, QDBus::Block, 20000).type() != QDBusMessage::ReplyMessage) {
        return false;
    }
    WallpaperPair::adopt(picture);
    return true;
}

uint apply(const QString &uri, const QString &where)
{
    const QString picture = keepCopy(uri);
    if (picture.isEmpty()) {
        return Failed;
    }
    bool ok = true;
    if (where != QLatin1String("lockscreen")) {
        ok = showOnDesktop(picture);
    }
    if (where != QLatin1String("background")) {
        WallpaperPair::showOnLockScreen(picture);
    }
    dropOld();
    return ok ? Done : Failed;
}
}

class WallpaperPortal : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.impl.portal.Wallpaper")

public:
    WallpaperPortal()
    {
        m_idle.setSingleShot(true);
        m_idle.setInterval(idleQuitMs);
        connect(&m_idle, &QTimer::timeout, qApp, &QCoreApplication::quit);
        m_idle.start();
    }

public Q_SLOTS:
    uint SetWallpaperURI(const QDBusObjectPath &handle, const QString &app_id, const QString &parent_window, const QString &uri, const QVariantMap &options)
    {
        m_idle.start();
        const QString where = options.value(QStringLiteral("set-on"), QStringLiteral("both")).toString();
        // A program outside a sandbox comes without a name, and can change the
        // background by itself anyway.
        if (app_id.isEmpty() || !options.value(QStringLiteral("show-preview")).toBool()) {
            return apply(uri, where);
        }

        setDelayedReply(true);
        const QDBusMessage request = message();
        QDBusMessage ask = QDBusMessage::createMethodCall(QStringLiteral("org.freedesktop.impl.portal.desktop.kde"), portalPath,
                                                          QStringLiteral("org.freedesktop.impl.portal.Access"), QStringLiteral("AccessDialog"));
        ask << QVariant::fromValue(handle) << app_id << parent_window
            << say(QT_TRANSLATE_NOOP("Scripts", "Let %1 change your background?"), {appName(app_id)}) << QString()
            << QString()
            << QVariantMap{{QStringLiteral("modal"), true},
                           {QStringLiteral("icon"), QStringLiteral("preferences-desktop-wallpaper")},
                           {QStringLiteral("grant_label"), say(QT_TRANSLATE_NOOP("Scripts", "Allow"))},
                           {QStringLiteral("deny_label"), say(QT_TRANSLATE_NOOP("Scripts", "Don't allow"))}};
        ++m_asking;
        m_idle.stop();
        auto watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(ask, askLongestMs), this);
        connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, request, uri, where](QDBusPendingCallWatcher *done) {
            done->deleteLater();
            const QDBusPendingReply<uint, QVariantMap> answer = *done;
            uint response = Failed;
            if (answer.isValid()) {
                response = answer.argumentAt<0>() == 0 ? apply(uri, where) : uint(Cancelled);
            }
            QDBusConnection::sessionBus().send(request.createReply(response));
            if (--m_asking == 0) {
                m_idle.start();
            }
        });
        return 0;
    }

private:
    QTimer m_idle;
    int m_asking = 0;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    WallpaperPortal portal;
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.registerObject(portalPath, &portal, QDBusConnection::ExportAllSlots)
        || !bus.registerService(QStringLiteral("org.freedesktop.impl.portal.desktop.wildos.wallpaper"))) {
        return 1;
    }
    return app.exec();
}

#include "main.moc"
