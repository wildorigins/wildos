#include "clouddrives.h"

#include "settings.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSet>
#include <QSocketNotifier>
#include <QStandardPaths>
#include <QTimer>

#include <algorithm>
#include <sys/inotify.h>
#include <unistd.h>

namespace
{
const QString helper = QStringLiteral("/usr/libexec/wildos/cloud-drive");
const QString nextcloud = QStringLiteral("nextcloud");

QByteArray keyInput(const QString &id, const QString &secret)
{
    return QJsonDocument(QJsonObject{{QStringLiteral("client_id"), id.trimmed()}, {QStringLiteral("client_secret"), secret.trimmed()}}).toJson(QJsonDocument::Compact);
}

// Why a Nextcloud can't be signed in to, for the helper's exit codes of its
// own, or empty for the ones every service has.
QString serverProblem(int code, const QString &server)
{
    switch (code) {
    case 17:
        return QCoreApplication::translate("CloudDrives", "Type an address such as cloud.example.com.");
    case 18:
        return QCoreApplication::translate("CloudDrives", "There's no Nextcloud at %1. Check the address, with any folder after it, such as cloud.example.com/nextcloud.").arg(server);
    case 19:
        return QCoreApplication::translate("CloudDrives", "%1 can't be reached. Check the address, and that the server is on.").arg(server);
    case 20:
        return QCoreApplication::translate("CloudDrives", "The certificate of %1 isn't valid, so Files can't be sure it's the right server. Whoever runs it can fix this.").arg(server);
    case 21:
        return QCoreApplication::translate("CloudDrives", "%1 doesn't use https, so others on the same network could read your files and your sign-in.").arg(server);
    case 22:
        return QCoreApplication::translate("CloudDrives", "%1 doesn't use https and isn't on your local network, so Files won't sign in to it.").arg(server);
    case 23:
        return QCoreApplication::translate("CloudDrives", "%1 gave a sign-in page on another server, so Files stopped. Whoever runs it should check its address settings.").arg(server);
    default:
        return {};
    }
}

// The words of the page the browser ends on, which the helper fills in.
QString pageWords(const QString &kind)
{
    const auto words = [](const char *text) {
        return QCoreApplication::translate("CloudDrives", text);
    };
    const QString service = kind == QLatin1String("onedrive") ? QStringLiteral("OneDrive")
        : kind == QLatin1String("drive")                      ? QStringLiteral("Google Drive")
                                                              : QStringLiteral("Dropbox");
    // As WildOS.UI picks the display language, which can differ from the
    // regional format.
    const QString language = QLocale().uiLanguages().value(0, QStringLiteral("en-GB"));
    return QString::fromUtf8(QJsonDocument(QJsonObject{
        {QStringLiteral("LANG"), language},
        {QStringLiteral("DIR"), QLocale(language).textDirection() == Qt::RightToLeft ? QStringLiteral("rtl") : QStringLiteral("ltr")},
        {QStringLiteral("OK_TITLE"), words(QT_TRANSLATE_NOOP("CloudDrives", "You’re signed in to %1")).arg(service)},
        {QStringLiteral("OK_TEXT"), words(QT_TRANSLATE_NOOP("CloudDrives", "Go back to Files, where your drive is being added. You can close this tab."))},
        {QStringLiteral("NO_TITLE"), words(QT_TRANSLATE_NOOP("CloudDrives", "You’re not signed in to %1")).arg(service)},
        {QStringLiteral("NO_ACCESS"), words(QT_TRANSLATE_NOOP("CloudDrives", "Files wasn’t given access to your %1. Close this tab, then try again from Files.")).arg(service)},
        {QStringLiteral("NO_EXPIRED"), words(QT_TRANSLATE_NOOP("CloudDrives", "This sign-in page is out of date. Close this tab, then try again from Files."))},
    }).toJson(QJsonDocument::Compact));
}

// A handful of folders at a time is all a window shows.
constexpr int MaxWatches = 12;

QString listPath()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/wildos-files/cloud-drives.json");
}

bool under(const QString &path, const QString &root)
{
    return root.isEmpty() || path == root || path.startsWith(root + QLatin1Char('/'));
}

QByteArray unescapeMount(const QByteArray &field)
{
    QByteArray out;
    for (qsizetype i = 0; i < field.size(); ++i) {
        if (field[i] == '\\' && i + 3 < field.size()) {
            bool ok = false;
            const int value = field.mid(i + 1, 3).toInt(&ok, 8);
            if (ok) {
                out.append(char(value));
                i += 3;
                continue;
            }
        }
        out.append(field[i]);
    }
    return out;
}

// rclone's mounts now, read from mountinfo so a drive whose connection has
// gone is never touched.
QSet<QString> rcloneMounts()
{
    QSet<QString> points;
    QFile file(QStringLiteral("/proc/self/mountinfo"));
    if (!file.open(QIODevice::ReadOnly)) {
        return points;
    }
    const QList<QByteArray> lines = file.readAll().split('\n');
    for (const QByteArray &line : lines) {
        const qsizetype dash = line.indexOf(" - ");
        if (dash < 0 || !line.mid(dash + 3).startsWith("fuse.rclone ")) {
            continue;
        }
        const QList<QByteArray> fields = line.left(dash).split(' ');
        if (fields.size() >= 5) {
            points.insert(QString::fromUtf8(unescapeMount(fields[4])));
        }
    }
    return points;
}

// The services' own logos, installed with Files.
QString logoPath(const QString &kind)
{
    const QString file = kind == QLatin1String("onedrive") ? QStringLiteral("onedrive")
        : kind == QLatin1String("drive") ? QStringLiteral("google-drive")
        : kind == QLatin1String("dropbox") ? QStringLiteral("dropbox")
        : kind == QLatin1String("nextcloud") ? QStringLiteral("nextcloud")
        : QString();
    return file.isEmpty() ? QString() : QStringLiteral(WILDOS_FILES_LOGOS "/") + file + QStringLiteral(".png");
}

// What rclone's VFS cache notes next to each copy it keeps: how much of the
// file it holds and whether changes still have to go up.
struct Kept {
    bool exists = false;
    bool folder = false;
    bool full = false;
    bool dirty = false;
};

Kept kept(const QString &cache, const QString &remote, const QString &rel)
{
    Kept k;
    const QString meta = cache + QStringLiteral("/vfsMeta/") + remote + QLatin1Char('/') + rel;
    const QFileInfo info(meta);
    if (!info.exists()) {
        return k;
    }
    k.exists = true;
    if (info.isDir()) {
        k.folder = true;
        return k;
    }
    QFile file(meta);
    if (!file.open(QIODevice::ReadOnly)) {
        return k;
    }
    const QJsonObject o = QJsonDocument::fromJson(file.read(1 << 16)).object();
    const qint64 size = qint64(o.value(QStringLiteral("Size")).toDouble());
    QList<QPair<qint64, qint64>> ranges;
    for (const QJsonValue &v : o.value(QStringLiteral("Rs")).toArray()) {
        const QJsonObject r = v.toObject();
        ranges.append({qint64(r.value(QStringLiteral("Pos")).toDouble()), qint64(r.value(QStringLiteral("Size")).toDouble())});
    }
    std::sort(ranges.begin(), ranges.end());
    qint64 have = 0;
    for (const auto &[pos, length] : ranges) {
        if (pos > have) {
            break;
        }
        have = std::max(have, pos + length);
    }
    k.dirty = o.value(QStringLiteral("Dirty")).toBool();
    k.full = have >= size && QFileInfo::exists(cache + QStringLiteral("/vfs/") + remote + QLatin1Char('/') + rel);
    return k;
}
}

CloudDrives *CloudDrives::instance()
{
    static CloudDrives *drives = new CloudDrives;
    return drives;
}

CloudDrives *CloudDrives::create(QQmlEngine *, QJSEngine *)
{
    auto drives = instance();
    QJSEngine::setObjectOwnership(drives, QJSEngine::CppOwnership);
    return drives;
}

CloudDrives::CloudDrives(QObject *parent)
    : QObject(parent)
{
    load();
}

void CloudDrives::load()
{
    QList<CloudDrive> drives;
    QFile file(listPath());
    if (file.open(QIODevice::ReadOnly)) {
        const QJsonArray list = QJsonDocument::fromJson(file.read(1 << 20)).object().value(QStringLiteral("drives")).toArray();
        for (const QJsonValue &value : list) {
            const QJsonObject o = value.toObject();
            CloudDrive d;
            d.remote = o.value(QStringLiteral("remote")).toString();
            d.kind = o.value(QStringLiteral("kind")).toString();
            d.name = o.value(QStringLiteral("name")).toString();
            d.folder = QDir::cleanPath(o.value(QStringLiteral("folder")).toString());
            d.connected = o.value(QStringLiteral("connected")).toBool();
            for (const QJsonValue &pin : o.value(QStringLiteral("pins")).toArray()) {
                d.pins.append(pin.toString());
            }
            d.sharedKey = d.kind == QLatin1String("drive") && !o.value(QStringLiteral("ownKey")).toBool() && !o.value(QStringLiteral("own")).toBool();
            if (d.remote.isEmpty() || !QDir::isAbsolutePath(d.folder) || d.folder == QStringLiteral("/")) {
                continue;
            }
            if (d.name.isEmpty()) {
                d.name = QFileInfo(d.folder).fileName();
            }
            drives.append(d);
        }
    }
    m_drives = drives;
}

void CloudDrives::changedOnDisk()
{
    load();
    m_mountsRead.invalidate();
    Q_EMIT changed();
    ++m_revision;
    Q_EMIT revisionChanged();
}

QStringList CloudDrives::services() const
{
    QStringList kinds;
    for (const CloudDrive &d : m_drives) {
        if (!kinds.contains(d.kind)) {
            kinds.append(d.kind);
        }
    }
    return kinds;
}

QString CloudDrives::serviceName(const QString &kind) const
{
    return kind == QLatin1String("onedrive") ? QStringLiteral("OneDrive")
        : kind == QLatin1String("drive") ? QStringLiteral("Google Drive")
        : kind == QLatin1String("dropbox") ? QStringLiteral("Dropbox")
        : kind == QLatin1String("nextcloud") ? QStringLiteral("Nextcloud")
        : QString();
}

QUrl CloudDrives::logo(const QString &kind) const
{
    const QString path = logoPath(kind);
    return path.isEmpty() ? QUrl() : QUrl::fromLocalFile(path);
}

QString CloudDrives::icon(const QString &kind)
{
    const QString path = logoPath(kind);
    return path.isEmpty() ? QStringLiteral("folder-cloud") : path + QStringLiteral(",folder-cloud");
}

QString CloudDrives::iconAt(const QString &path) const
{
    for (const CloudDrive &d : m_drives) {
        if (d.folder == path) {
            return icon(d.kind);
        }
    }
    return {};
}

QString CloudDrives::cacheRoot() const
{
    // rclone's own default --cache-dir, which the mount uses.
    return QStandardPaths::writableLocation(QStandardPaths::GenericCacheLocation) + QStringLiteral("/rclone");
}

bool CloudDrives::isMounted(const CloudDrive &drive) const
{
    // Every badge in a folder asks; mountinfo is read once for all of them.
    if (!m_mountsRead.isValid() || m_mountsRead.elapsed() > 1000) {
        m_mounts = rcloneMounts();
        m_mountsRead.start();
    }
    return m_mounts.contains(drive.folder);
}

const CloudDrive *CloudDrives::driveAt(const QString &path, QString *rel) const
{
    for (const CloudDrive &d : m_drives) {
        if (path.size() > d.folder.size() && path.startsWith(d.folder + QLatin1Char('/'))) {
            if (rel) {
                *rel = path.mid(d.folder.size() + 1);
            }
            return &d;
        }
    }
    return nullptr;
}

const CloudDrive *CloudDrives::byUdi(const QString &udi) const
{
    if (!udi.startsWith(QLatin1String("cloud:"))) {
        return nullptr;
    }
    const QString remote = udi.mid(6);
    for (const CloudDrive &d : m_drives) {
        if (d.remote == remote) {
            return &d;
        }
    }
    return nullptr;
}

bool CloudDrives::onlineOnly(const QString &path) const
{
    if (m_drives.isEmpty()) {
        return false;
    }
    QString rel;
    const CloudDrive *d = driveAt(QDir::cleanPath(path), &rel);
    return d && !kept(cacheRoot(), d->remote, rel).full;
}

bool CloudDrives::canAdd() const
{
    static const bool ready = QFileInfo::exists(helper) && !QStandardPaths::findExecutable(QStringLiteral("rclone")).isEmpty();
    return ready;
}

QProcess *CloudDrives::runHelper(const QStringList &args)
{
    auto *p = new QProcess(this);
    p->setProcessChannelMode(QProcess::SeparateChannels);
    connect(p, &QProcess::errorOccurred, this, [this, p](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            p->deleteLater();
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "Cloud drives can't be used on this PC right now. Restart it and try again."));
        }
    });
    // Nextcloud's own page says how signing in went.
    const bool rekey = args.value(0) == QLatin1String("rekey");
    if (rekey || (args.value(0) == QLatin1String("add") && args.value(1) != nextcloud)) {
        QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
        environment.insert(QStringLiteral("WILDOS_CLOUD_PAGE"), pageWords(rekey ? QStringLiteral("drive") : args.value(1)));
        p->setProcessEnvironment(environment);
    }
    p->start(helper, args);
    return p;
}

void CloudDrives::add(const QString &kind, const QString &address, bool insecure)
{
    static const QStringList kinds{QStringLiteral("onedrive"), QStringLiteral("drive"), QStringLiteral("dropbox"), nextcloud};
    if (m_add || !kinds.contains(kind)) {
        return;
    }
    m_addServer.clear();
    QStringList args{QStringLiteral("add"), kind};
    if (kind == nextcloud) {
        const QString typed = address.trimmed();
        m_addServer = typed.mid(typed.contains(QLatin1String("://")) ? typed.indexOf(QLatin1String("://")) + 3 : 0);
        while (m_addServer.endsWith(QLatin1Char('/'))) {
            m_addServer.chop(1);
        }
        args.append(typed);
        if (insecure) {
            args.append(QStringLiteral("--plain"));
        }
    }
    startAdd(kind, args);
}

void CloudDrives::addWithKey(const QString &id, const QString &secret)
{
    if (!m_add) {
        m_addServer.clear();
        startAdd(QStringLiteral("drive"), {QStringLiteral("add"), QStringLiteral("drive"), QStringLiteral("--key")}, keyInput(id, secret));
    }
}

void CloudDrives::rekey(const QString &udi, const QString &id, const QString &secret)
{
    const CloudDrive *drive = byUdi(udi);
    if (drive && !m_add) {
        m_addServer.clear();
        startAdd(drive->kind, {QStringLiteral("rekey"), drive->remote}, keyInput(id, secret));
    }
}

bool CloudDrives::usesSharedKey(const QString &udi) const
{
    const CloudDrive *drive = byUdi(udi);
    return drive && drive->sharedKey;
}

QString CloudDrives::sharedKeyAt(const QUrl &url) const
{
    const QString path = url.isLocalFile() ? QDir::cleanPath(url.toLocalFile()) + QLatin1Char('/') : QString();
    for (const CloudDrive &drive : m_drives) {
        if (drive.sharedKey && path.startsWith(drive.folder + QLatin1Char('/'))) {
            return udi(drive.remote);
        }
    }
    return {};
}

void CloudDrives::startAdd(const QString &kind, const QStringList &args, const QByteArray &input)
{
    m_addFolder.clear();
    m_add = runHelper(args);
    QProcess *p = m_add;
    if (!input.isEmpty()) {
        // Never as an argument, which every program could read.
        p->write(input);
        p->closeWriteChannel();
    }
    Q_EMIT addingChanged();
    connect(p, &QProcess::readyReadStandardOutput, this, [this, p, kind] {
        while (p->canReadLine()) {
            const QJsonObject o = QJsonDocument::fromJson(p->readLine()).object();
            const QString step = o.value(QStringLiteral("step")).toString();
            if (step == QLatin1String("failed")) {
                // The dialog only says that it failed. Why goes to the log,
                // for Report a problem.
                qWarning("cloud drive %s: code %d, %s", qUtf8Printable(kind), o.value(QStringLiteral("code")).toInt(),
                         qUtf8Printable(o.value(QStringLiteral("message")).toString().left(400)));
            } else if (step == QLatin1String("browser")) {
                const QUrl url(o.value(QStringLiteral("url")).toString());
                if (kind == nextcloud) {
                    // The page is on the server that was typed, which the
                    // helper has checked; rclone opens its own for the rest.
                    if (url.isValid() && (url.scheme() == QLatin1String("https") || url.scheme() == QLatin1String("http"))) {
                        QDesktopServices::openUrl(url);
                        Q_EMIT addProgress(step, url, QString(), QUrl());
                    }
                    // Only rclone's own sign-in page on this PC is passed on.
                } else if (url.scheme() == QLatin1String("http") && url.host() == QLatin1String("127.0.0.1")) {
                    Q_EMIT addProgress(step, url, QString(), QUrl());
                }
            } else if (step == QLatin1String("connecting")) {
                m_addFolder = o.value(QStringLiteral("folder")).toString();
                changedOnDisk();
                Q_EMIT addProgress(step, QUrl(), QString(), QUrl());
            }
        }
    });
    connect(p, &QProcess::finished, this, [this, p, kind](int code, QProcess::ExitStatus status) {
        p->deleteLater();
        const bool cancelled = m_add != p;
        if (m_add == p) {
            m_add = nullptr;
            Q_EMIT addingChanged();
        }
        changedOnDisk();
        if (cancelled) {
            return;
        }
        // Whoever hid cloud drives and then added one wants to see them.
        if (any()) {
            Settings::instance()->setHideCloudDrives(false);
        }
        if (status == QProcess::NormalExit && code == 0) {
            Q_EMIT addProgress(QStringLiteral("done"), QUrl(), QString(), QUrl::fromLocalFile(m_addFolder));
            return;
        }
        QString message = status == QProcess::NormalExit ? serverProblem(code, m_addServer) : QString();
        if (!message.isEmpty()) {
            Q_EMIT addProgress(code == 21 ? QStringLiteral("insecure") : QStringLiteral("failed"), QUrl(), message, QUrl());
            return;
        }
        switch (status == QProcess::NormalExit ? code : -1) {
        case 24:
            Q_EMIT addProgress(QStringLiteral("key"), QUrl(), QString(), QUrl());
            return;
        case 25:
            Q_EMIT addProgress(QStringLiteral("key"), QUrl(), QCoreApplication::translate("CloudDrives", "Google doesn't know this key. Copy the client ID and the client secret again, both in full."), QUrl());
            return;
        case 26:
            Q_EMIT addProgress(QStringLiteral("key"), QUrl(), QCoreApplication::translate("CloudDrives", "Google Drive isn't turned on for this key yet. Do the last step, wait a minute, then connect again."), QUrl());
            return;
        case 12:
            message = QCoreApplication::translate("CloudDrives", "Some files are still uploading. Try again when they're done.");
            break;
        case 3:
            message = QCoreApplication::translate("CloudDrives", "Cloud drives need rclone, which is not installed on this PC.");
            break;
        case 10:
            message = QCoreApplication::translate("CloudDrives", "You weren't signed in. Try again, and finish signing in in your browser.");
            break;
        case 14:
            message = kind == QLatin1String("drive")
                ? QCoreApplication::translate("CloudDrives", "Google is limiting sign-ins for now. Nothing is wrong with your account. Try again later.")
                : QCoreApplication::translate("CloudDrives", "The cloud drive couldn't be added. Try again in a moment.");
            break;
        case 11:
            message = QCoreApplication::translate("CloudDrives", "You're signed in, but the drive couldn't connect. Check that you're online, then open it from the sidebar.");
            break;
        case 13:
            message = QCoreApplication::translate("CloudDrives", "There's no free folder for this drive in your Home folder.");
            break;
        default:
            message = QCoreApplication::translate("CloudDrives", "The cloud drive couldn't be added. Try again in a moment.");
        }
        Q_EMIT addProgress(QStringLiteral("failed"), QUrl(), message, QUrl());
    });
}

void CloudDrives::cancelAdd()
{
    if (!m_add) {
        return;
    }
    // The helper puts away what it had when it is stopped.
    QProcess *p = m_add;
    m_add = nullptr;
    Q_EMIT addingChanged();
    p->terminate();
}

bool CloudDrives::isCloudDrive(const QString &udi) const
{
    return byUdi(udi) != nullptr;
}

bool CloudDrives::isConnected(const QString &udi) const
{
    const CloudDrive *d = byUdi(udi);
    return d && isMounted(*d);
}

void CloudDrives::connectDrive(const QString &remote)
{
    const CloudDrive *d = byUdi(udi(remote));
    if (!d) {
        return;
    }
    if (isMounted(*d)) {
        Q_EMIT mounted(udi(remote), d->folder);
        return;
    }
    if (m_connecting.contains(remote)) {
        return;
    }
    m_connecting.append(remote);
    const QString name = d->name;
    QProcess *p = runHelper({QStringLiteral("connect"), remote});
    connect(p, &QProcess::finished, this, [this, p, remote, name](int code, QProcess::ExitStatus status) {
        p->deleteLater();
        m_connecting.removeAll(remote);
        changedOnDisk();
        const CloudDrive *d = byUdi(udi(remote));
        if (d && isMounted(*d)) {
            Q_EMIT mounted(udi(remote), d->folder);
        } else if (status == QProcess::NormalExit && code == 13) {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "%1 can't connect because its folder in Home isn't empty. Move what is in it somewhere else, then try again.").arg(name));
        } else if (status == QProcess::NormalExit && code == 10) {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "The server has signed this PC out of %1. Remove it, then add it again.").arg(name));
        } else {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "%1 couldn't connect. Check that you're online and try again.").arg(name));
        }
    });
}

void CloudDrives::disconnectDrive(const QString &udi)
{
    const CloudDrive *d = byUdi(udi);
    if (!d) {
        return;
    }
    const QString name = d->name;
    QProcess *p = runHelper({QStringLiteral("disconnect"), d->remote});
    connect(p, &QProcess::finished, this, [this, p, name](int code, QProcess::ExitStatus status) {
        p->deleteLater();
        changedOnDisk();
        if (status != QProcess::NormalExit || code != 0) {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "%1 is still in use. Close any files or apps using it, then try again.").arg(name));
        }
    });
}

void CloudDrives::removeDrive(const QString &udi)
{
    const CloudDrive *d = byUdi(udi);
    if (!d) {
        return;
    }
    const QString name = d->name;
    QProcess *p = runHelper({QStringLiteral("remove"), d->remote});
    connect(p, &QProcess::finished, this, [this, p, name](int code, QProcess::ExitStatus status) {
        p->deleteLater();
        changedOnDisk();
        if (status == QProcess::NormalExit && code == 12) {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "Some files in %1 haven't finished uploading. Connect it and wait for them, then remove it.").arg(name));
        } else if (status != QProcess::NormalExit || code != 0) {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "%1 couldn't be removed. Try again in a moment.").arg(name));
        }
    });
}

QString CloudDrives::status(const QUrl &url)
{
    if (m_drives.isEmpty() || !url.isLocalFile()) {
        return {};
    }
    QString rel;
    const QString path = QDir::cleanPath(url.toLocalFile());
    const CloudDrive *d = driveAt(path, &rel);
    if (!d || !isMounted(*d)) {
        return {};
    }
    const QString cache = cacheRoot();
    watchMeta(cache + QStringLiteral("/vfsMeta/") + d->remote + QLatin1Char('/') + QFileInfo(rel).path());
    const bool pinned = std::any_of(d->pins.cbegin(), d->pins.cend(), [&rel](const QString &pin) {
        return under(rel, pin);
    });
    const Kept k = kept(cache, d->remote, rel);
    if (k.folder) {
        // A folder's own state would mean listing everything in it from
        // the cloud; only one kept on this PC says so.
        return pinned ? QStringLiteral("pinned") : QString();
    }
    if (k.dirty) {
        return QStringLiteral("syncing");
    }
    if (pinned) {
        // Pinned and still on its way down.
        return k.full ? QStringLiteral("pinned") : QStringLiteral("syncing");
    }
    return k.full ? QStringLiteral("local") : QStringLiteral("online");
}

bool CloudDrives::inCloud(const QList<QUrl> &urls) const
{
    if (m_drives.isEmpty() || urls.isEmpty()) {
        return false;
    }
    return std::all_of(urls.cbegin(), urls.cend(), [this](const QUrl &url) {
        const CloudDrive *d = url.isLocalFile() ? driveAt(QDir::cleanPath(url.toLocalFile())) : nullptr;
        return d && isMounted(*d);
    });
}

bool CloudDrives::allPinned(const QList<QUrl> &urls) const
{
    if (!inCloud(urls)) {
        return false;
    }
    return std::all_of(urls.cbegin(), urls.cend(), [this](const QUrl &url) {
        QString rel;
        const CloudDrive *d = driveAt(QDir::cleanPath(url.toLocalFile()), &rel);
        return std::any_of(d->pins.cbegin(), d->pins.cend(), [&rel](const QString &pin) {
            return under(rel, pin);
        });
    });
}

void CloudDrives::keepOnDevice(const QList<QUrl> &urls, bool keep)
{
    if (!inCloud(urls)) {
        return;
    }
    QStringList args{keep ? QStringLiteral("pin") : QStringLiteral("unpin")};
    for (const QUrl &url : urls) {
        args.append(QDir::cleanPath(url.toLocalFile()));
    }
    QProcess *p = runHelper(args);
    connect(p, &QProcess::finished, this, [this, p] {
        p->deleteLater();
        changedOnDisk();
    });
}

void CloudDrives::freeUpSpace(const QList<QUrl> &urls)
{
    if (!inCloud(urls)) {
        return;
    }
    QStringList args{QStringLiteral("free")};
    for (const QUrl &url : urls) {
        args.append(QDir::cleanPath(url.toLocalFile()));
    }
    QProcess *p = runHelper(args);
    connect(p, &QProcess::finished, this, [this, p](int code, QProcess::ExitStatus status) {
        p->deleteLater();
        changedOnDisk();
        if (status == QProcess::NormalExit && code == 12) {
            Q_EMIT failed(QCoreApplication::translate("CloudDrives", "Some files are still uploading, so they stay on this PC until they're done."));
        }
    });
}

void CloudDrives::watchMeta(const QString &dir)
{
    // rclone writes its notes in place, which QFileSystemWatcher does not
    // report for a folder, so this asks inotify for closed writes itself.
    QString target = QDir::cleanPath(dir);
    const QString stop = cacheRoot();
    // A folder nothing has been downloaded from has no notes yet: the
    // nearest folder that has says when one appears.
    while (!QFileInfo(target).isDir() && target.size() > stop.size()) {
        target = QFileInfo(target).path();
    }
    if (!QFileInfo(target).isDir() || std::find(m_watches.cbegin(), m_watches.cend(), target) != m_watches.cend()) {
        return;
    }
    if (m_inotify < 0) {
        m_inotify = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
        if (m_inotify < 0) {
            return;
        }
        m_notifier = new QSocketNotifier(m_inotify, QSocketNotifier::Read, this);
        connect(m_notifier, &QSocketNotifier::activated, this, &CloudDrives::readEvents);
        m_settle = new QTimer(this);
        m_settle->setSingleShot(true);
        m_settle->setInterval(400);
        connect(m_settle, &QTimer::timeout, this, [this] {
            ++m_revision;
            Q_EMIT revisionChanged();
        });
    }
    if (m_watchOrder.size() >= MaxWatches) {
        const QString oldest = m_watchOrder.takeFirst();
        for (auto it = m_watches.begin(); it != m_watches.end(); ++it) {
            if (it.value() == oldest) {
                inotify_rm_watch(m_inotify, it.key());
                m_watches.erase(it);
                break;
            }
        }
    }
    const int wd = inotify_add_watch(m_inotify, QFile::encodeName(target).constData(), IN_CLOSE_WRITE | IN_CREATE | IN_DELETE | IN_MOVED_TO);
    if (wd >= 0) {
        m_watches.insert(wd, target);
        m_watchOrder.append(target);
    }
}

void CloudDrives::readEvents()
{
    char buffer[4096] __attribute__((aligned(alignof(struct inotify_event))));
    bool any = false;
    while (true) {
        const ssize_t n = read(m_inotify, buffer, sizeof buffer);
        if (n <= 0) {
            break;
        }
        any = true;
        for (char *at = buffer; at < buffer + n;) {
            const auto *event = reinterpret_cast<const struct inotify_event *>(at);
            if (event->mask & IN_IGNORED) {
                const QString gone = m_watches.take(event->wd);
                m_watchOrder.removeAll(gone);
            }
            at += sizeof(struct inotify_event) + event->len;
        }
    }
    if (any && m_settle) {
        m_settle->start();
    }
}
