#include "home.h"

#include "settings.h"

#include <KConfigGroup>
#include <KRecentDocument>
#include <KSharedConfig>
#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCall>
#include <QDir>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QMimeDatabase>
#include <QStandardPaths>
#include <QXmlStreamReader>
#include <QtConcurrentRun>

#include <algorithm>
#include <sys/stat.h>

namespace
{
constexpr int recentLimit = 40;
constexpr int frequentLimit = 8;
constexpr int visitLimit = 200;

QString listPath()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/recently-used.xbel");
}

// The system-wide switch in Settings > Privacy > Activity history; with it
// off nothing new is recorded, so nothing old is shown either.
bool systemRemembers()
{
    return KSharedConfig::openConfig(QStringLiteral("kdeglobals"))->group(QStringLiteral("RecentDocuments")).readEntry("UseRecent", true);
}

// What KFileItem needs to show a file without looking at the disk again
// on the window's thread.
KIO::UDSEntry describe(const QUrl &url, const QMimeDatabase &mimes, bool *isDir)
{
    KIO::UDSEntry entry;
    *isDir = false;
    if (!url.isLocalFile()) {
        entry.fastInsert(KIO::UDSEntry::UDS_NAME, url.fileName());
        entry.fastInsert(KIO::UDSEntry::UDS_FILE_TYPE, S_IFREG);
        entry.fastInsert(KIO::UDSEntry::UDS_MIME_TYPE, mimes.mimeTypeForFile(url.fileName(), QMimeDatabase::MatchExtension).name());
        return entry;
    }
    const QFileInfo info(url.toLocalFile());
    if (!info.exists()) {
        return {};
    }
    *isDir = info.isDir();
    entry.fastInsert(KIO::UDSEntry::UDS_NAME, info.fileName());
    entry.fastInsert(KIO::UDSEntry::UDS_LOCAL_PATH, info.absoluteFilePath());
    entry.fastInsert(KIO::UDSEntry::UDS_FILE_TYPE, *isDir ? S_IFDIR : S_IFREG);
    entry.fastInsert(KIO::UDSEntry::UDS_ACCESS, *isDir ? 0755 : 0644);
    entry.fastInsert(KIO::UDSEntry::UDS_SIZE, info.size());
    entry.fastInsert(KIO::UDSEntry::UDS_MODIFICATION_TIME, info.lastModified().toSecsSinceEpoch());
    if (const QDateTime born = info.birthTime(); born.isValid()) {
        entry.fastInsert(KIO::UDSEntry::UDS_CREATION_TIME, born.toSecsSinceEpoch());
    }
    entry.fastInsert(KIO::UDSEntry::UDS_MIME_TYPE, *isDir ? QStringLiteral("inode/directory") : mimes.mimeTypeForFile(info).name());
    return entry;
}

// The recent list, newest first: each bookmark's latest of added,
// modified and visited.
QList<QPair<QUrl, QDateTime>> readList()
{
    QFile file(listPath());
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    QHash<QUrl, QDateTime> latest;
    QXmlStreamReader xml(&file);
    while (!xml.atEnd()) {
        if (xml.readNext() != QXmlStreamReader::StartElement || xml.name() != QLatin1String("bookmark")) {
            continue;
        }
        const auto attributes = xml.attributes();
        const QUrl url(attributes.value(QLatin1String("href")).toString());
        if (!url.isValid() || url.scheme() == QLatin1String("trash")) {
            continue;
        }
        QDateTime when;
        for (const char *name : {"added", "modified", "visited"}) {
            const QDateTime stamp = QDateTime::fromString(attributes.value(QLatin1String(name)).toString(), Qt::ISODateWithMs);
            if (stamp.isValid() && (!when.isValid() || stamp > when)) {
                when = stamp;
            }
        }
        if (when.isValid() && (!latest.contains(url) || latest.value(url) < when)) {
            latest.insert(url, when);
        }
    }
    QList<QPair<QUrl, QDateTime>> list;
    list.reserve(latest.size());
    for (auto it = latest.cbegin(); it != latest.cend(); ++it) {
        list.append({it.key(), it.value()});
    }
    std::sort(list.begin(), list.end(), [](const auto &a, const auto &b) {
        return a.second > b.second;
    });
    return list;
}

// Where a folder is, for the line under its name in Quick access.
QString whereIs(const QString &path)
{
    const QString home = QDir::homePath();
    const QString parent = QFileInfo(path).absolutePath();
    if (parent == home || parent.startsWith(home + QLatin1Char('/'))) {
        return QDir::home().dirName() + parent.mid(home.size());
    }
    return parent;
}

QVariantMap tile(const QString &name, const QUrl &url, const QString &icon, const QString &where, bool pinned, bool userPinned)
{
    return {{QStringLiteral("name"), name},           {QStringLiteral("url"), url},
            {QStringLiteral("iconName"), icon},       {QStringLiteral("subtitle"), where},
            {QStringLiteral("pinned"), pinned},       {QStringLiteral("userPinned"), userPinned}};
}

bool isNetwork(const QUrl &url)
{
    return !url.isLocalFile() && !url.host().isEmpty();
}
}

Home *Home::instance()
{
    static Home *home = new Home;
    return home;
}

Home *Home::create(QQmlEngine *, QJSEngine *)
{
    auto home = instance();
    QJSEngine::setObjectOwnership(home, QJSEngine::CppOwnership);
    return home;
}

QUrl Home::pageUrl()
{
    return QUrl(QStringLiteral("wildos:home"));
}

Home::Home(QObject *parent)
    : QObject(parent)
    , m_visits(Settings::instance()->folderVisits())
{
    // Visits are written a moment after the last one, not on every click.
    m_save.setSingleShot(true);
    m_save.setInterval(3000);
    connect(&m_save, &QTimer::timeout, this, [this] {
        Settings::instance()->setFolderVisits(m_visits);
    });
    connect(qApp, &QCoreApplication::aboutToQuit, this, [this] {
        if (m_save.isActive()) {
            m_save.stop();
            Settings::instance()->setFolderVisits(m_visits);
        }
    });
    // Apps rewrite the recent list in bursts; one reload after they settle.
    m_settle.setSingleShot(true);
    m_settle.setInterval(800);
    connect(&m_settle, &QTimer::timeout, this, [this] {
        const QDateTime stamp = QFileInfo(listPath()).lastModified();
        if (stamp != m_listStamp) {
            refresh();
        }
    });
    connect(&m_watcher, &QFutureWatcher<Result>::finished, this, [this] {
        const Result result = m_watcher.result();
        m_favourites = result.favourites;
        m_recent = result.recent;
        m_quickAccess = result.quickAccess;
        m_loaded = true;
        Q_EMIT changed();
        if (m_again) {
            m_again = false;
            refresh();
        }
    });
}

bool Home::showRecent() const
{
    return Settings::instance()->showRecent();
}

void Home::setShowRecent(bool on)
{
    if (on != showRecent()) {
        Settings::instance()->setShowRecent(on);
        Q_EMIT optionsChanged();
        refresh();
    }
}

bool Home::showFrequent() const
{
    return Settings::instance()->showFrequent();
}

void Home::setShowFrequent(bool on)
{
    if (on != showFrequent()) {
        Settings::instance()->setShowFrequent(on);
        Q_EMIT optionsChanged();
        refresh();
    }
}

void Home::refresh()
{
    if (m_watcher.isRunning()) {
        m_again = true;
        return;
    }
    m_listStamp = QFileInfo(listPath()).lastModified();
    const bool recent = showRecent() && systemRemembers();
    m_watcher.setFuture(QtConcurrent::run(&Home::load, Settings::instance()->favourites(), Settings::instance()->pinnedPlaces(), m_visits, recent,
                                          showFrequent()));
}

Home::Result Home::load(const QStringList &favourites, const QStringList &pinned, const QHash<QString, QPair<int, qint64>> &visits, bool recent,
                        bool frequent)
{
    Result result;
    const QMimeDatabase mimes;
    QSet<QUrl> starred;
    for (const QString &address : favourites) {
        const QUrl url(address);
        bool isDir = false;
        const KIO::UDSEntry entry = describe(url, mimes, &isDir);
        if (entry.count() > 0 && !isDir) {
            result.favourites.append({url, entry, {}});
            starred.insert(url);
        }
    }

    if (recent) {
        const auto list = readList();
        for (const auto &[url, when] : list) {
            if (result.recent.size() >= recentLimit) {
                break;
            }
            // A favourite is listed once, under Favourites.
            if (starred.contains(url) || (!url.isLocalFile() && !isNetwork(url))) {
                continue;
            }
            bool isDir = false;
            const KIO::UDSEntry entry = describe(url, mimes, &isDir);
            if (entry.count() > 0 && !isDir) {
                result.recent.append({url, entry, when});
            }
        }
    }

    // Quick access: the folders Windows pins to begin with, then the ones
    // pinned to the sidebar, then the most opened.
    QSet<QString> shown;
    const QString home = QDir::homePath();
    shown.insert(home);
    struct Standard {
        QStandardPaths::StandardLocation location;
        const char *name;
        const char *icon;
    };
    // The names the sidebar gives them.
    static const Standard standard[] = {
        {QStandardPaths::DesktopLocation, QT_TRANSLATE_NOOP("PlacesModel", "Desktop"), "user-desktop,folder"},
        {QStandardPaths::DownloadLocation, QT_TRANSLATE_NOOP("PlacesModel", "Downloads"), "folder-download,folder"},
        {QStandardPaths::DocumentsLocation, QT_TRANSLATE_NOOP("PlacesModel", "Documents"), "folder-documents,folder"},
        {QStandardPaths::PicturesLocation, QT_TRANSLATE_NOOP("PlacesModel", "Pictures"), "folder-pictures,folder"},
        {QStandardPaths::MusicLocation, QT_TRANSLATE_NOOP("PlacesModel", "Music"), "folder-music,folder"},
        {QStandardPaths::MoviesLocation, QT_TRANSLATE_NOOP("PlacesModel", "Videos"), "folder-videos,folder"},
    };
    for (const Standard &folder : standard) {
        const QString path = QDir::cleanPath(QStandardPaths::writableLocation(folder.location));
        if (path.isEmpty() || shown.contains(path) || !QFileInfo(path).isDir()) {
            continue;
        }
        shown.insert(path);
        result.quickAccess.append(tile(QCoreApplication::translate("PlacesModel", folder.name), QUrl::fromLocalFile(path), QString::fromLatin1(folder.icon),
                                       whereIs(path), true, false));
    }
    for (const QString &address : pinned) {
        const QUrl url(address);
        if (isNetwork(url)) {
            const QString name = url.adjusted(QUrl::StripTrailingSlash).fileName();
            result.quickAccess.append(tile(name.isEmpty() ? url.host() : name, url, QStringLiteral("folder-network,folder-remote,folder"),
                                           url.host(), true, true));
            continue;
        }
        if (!url.isLocalFile()) {
            continue;
        }
        const QString path = QDir::cleanPath(url.toLocalFile());
        if (shown.contains(path) || !QFileInfo(path).isDir()) {
            continue;
        }
        shown.insert(path);
        const QString name = QFileInfo(path).fileName();
        result.quickAccess.append(tile(name.isEmpty() ? path : name, QUrl::fromLocalFile(path), QStringLiteral("folder"), whereIs(path), true, true));
    }
    if (frequent) {
        // Opened often and lately: each visit counts for less as the weeks
        // go by, so last month's project gives way to this one.
        const qint64 now = QDateTime::currentSecsSinceEpoch();
        QList<QPair<double, QString>> ranked;
        for (auto it = visits.cbegin(); it != visits.cend(); ++it) {
            if (it.value().first < 2) {
                continue;
            }
            const double weeks = double(std::max<qint64>(0, now - it.value().second)) / (7 * 86400);
            ranked.append({it.value().first / (1.0 + weeks), it.key()});
        }
        std::sort(ranked.begin(), ranked.end(), [](const auto &a, const auto &b) {
            return a.first > b.first;
        });
        int added = 0;
        for (const auto &[score, address] : std::as_const(ranked)) {
            if (added >= frequentLimit) {
                break;
            }
            const QString path = QDir::cleanPath(QUrl(address).toLocalFile());
            if (path.isEmpty() || shown.contains(path) || !QFileInfo(path).isDir()) {
                continue;
            }
            shown.insert(path);
            const QString name = QFileInfo(path).fileName();
            result.quickAccess.append(tile(name.isEmpty() ? path : name, QUrl::fromLocalFile(path), QStringLiteral("folder"), whereIs(path), false, false));
            ++added;
        }
    }
    return result;
}

void Home::recordVisit(const QUrl &url)
{
    if (!url.isLocalFile() || !showFrequent()) {
        return;
    }
    const QString path = QDir::cleanPath(url.toLocalFile());
    // The top of a drive and the home folder are a click away anyway.
    if (path == QLatin1String("/") || path == QDir::homePath()) {
        return;
    }
    const QString key = QUrl::fromLocalFile(path).toString();
    auto &visit = m_visits[key];
    visit.first += 1;
    visit.second = QDateTime::currentSecsSinceEpoch();
    if (m_visits.size() > visitLimit) {
        // The folder visited longest ago makes room.
        auto oldest = m_visits.begin();
        for (auto it = m_visits.begin(); it != m_visits.end(); ++it) {
            if (it.value().second < oldest.value().second) {
                oldest = it;
            }
        }
        m_visits.erase(oldest);
    }
    scheduleSave();
}

void Home::scheduleSave()
{
    m_save.start();
}

void Home::attach(const void *user)
{
    m_users.insert(user);
    if (!m_files) {
        const QString path = listPath();
        m_files = new QFileSystemWatcher(this);
        // Apps replace the list rather than write into it, so its folder
        // is watched too.
        m_files->addPath(QFileInfo(path).absolutePath());
        if (QFileInfo::exists(path)) {
            m_files->addPath(path);
        }
        auto changed = [this] {
            if (!m_users.isEmpty()) {
                if (QFileInfo::exists(listPath()) && !m_files->files().contains(listPath())) {
                    m_files->addPath(listPath());
                }
                m_settle.start();
            }
        };
        connect(m_files, &QFileSystemWatcher::fileChanged, this, changed);
        connect(m_files, &QFileSystemWatcher::directoryChanged, this, changed);
    }
    refresh();
}

void Home::detach(const void *user)
{
    m_users.remove(user);
}

bool Home::isFavourite(const QUrl &url) const
{
    return Settings::instance()->favourites().contains(url.toString());
}

bool Home::canFavourite(const QList<QUrl> &urls) const
{
    if (urls.isEmpty()) {
        return false;
    }
    return std::all_of(urls.cbegin(), urls.cend(), [](const QUrl &url) {
        return url.isLocalFile() && QFileInfo(url.toLocalFile()).isFile();
    });
}

void Home::addFavourites(const QList<QUrl> &urls)
{
    QStringList list = Settings::instance()->favourites();
    for (const QUrl &url : urls) {
        const QString address = url.toString();
        // The newest favourite comes first, as on Windows.
        list.removeAll(address);
        list.prepend(address);
    }
    Settings::instance()->setFavourites(list);
    refresh();
}

void Home::removeFavourites(const QList<QUrl> &urls)
{
    QStringList list = Settings::instance()->favourites();
    for (const QUrl &url : urls) {
        list.removeAll(url.toString());
    }
    Settings::instance()->setFavourites(list);
    refresh();
}

void Home::forget(const QList<QUrl> &urls)
{
    for (const QUrl &url : urls) {
        KRecentDocument::removeFile(url);
        // Start's recommended files come from kactivitymanagerd's copy of
        // the list (KAStats forgetResource: any activity, any app).
        auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.ActivityManager"), QStringLiteral("/ActivityManager/Resources/Scoring"),
                                                      QStringLiteral("org.kde.ActivityManager.ResourcesScoring"),
                                                      QStringLiteral("DeleteStatsForResource"));
        message << QStringLiteral(":any") << QStringLiteral(":any") << (url.isLocalFile() ? url.toLocalFile() : url.toString());
        QDBusConnection::sessionBus().asyncCall(message);
    }
    m_recent.removeIf([&urls](const File &file) {
        return urls.contains(file.url);
    });
    Q_EMIT changed();
    refresh();
}

void Home::forgetFolder(const QUrl &url)
{
    if (!url.isLocalFile()) {
        return;
    }
    m_visits.remove(QUrl::fromLocalFile(QDir::cleanPath(url.toLocalFile())).toString());
    scheduleSave();
    refresh();
}

void Home::clearHistory()
{
    // The whole recent list, here and in Start, as Settings' Activity
    // history clears it.
    KRecentDocument::clear();
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.ActivityManager"), QStringLiteral("/ActivityManager/Resources/Scoring"),
                                                  QStringLiteral("org.kde.ActivityManager.ResourcesScoring"), QStringLiteral("DeleteRecentStats"));
    message << QString() << 0 << QStringLiteral("everything");
    QDBusConnection::sessionBus().asyncCall(message);
    m_recent.clear();
    m_visits.clear();
    m_save.stop();
    Settings::instance()->setFolderVisits(m_visits);
    refresh();
}
