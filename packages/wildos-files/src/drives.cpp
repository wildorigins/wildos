#include "drives.h"
#include "driveformat.h"

#include <QCoreApplication>
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusObjectPath>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QDBusUnixFileDescriptor>
#include <QDBusVariant>
#include <QMimeDatabase>
#include <QTimer>
#include <unistd.h>
#include <QLocale>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <KConfigGroup>
#include <KSharedConfig>
#include <QIcon>
#include <QUrl>
#include <QStorageInfo>
#include <Solid/Block>
#include <Solid/Device>
#include <Solid/DeviceNotifier>
#include <Solid/NetworkShare>
#include <Solid/OpticalDisc>
#include <Solid/OpticalDrive>
#include <Solid/StorageAccess>
#include <Solid/StorageDrive>
#include <Solid/StorageVolume>

namespace
{
const QString udisks = QStringLiteral("org.freedesktop.UDisks2");
const QString loopIface = QStringLiteral("org.freedesktop.UDisks2.Loop");
const QString filesystemIface = QStringLiteral("org.freedesktop.UDisks2.Filesystem");
const QString propertiesIface = QStringLiteral("org.freedesktop.DBus.Properties");

QVariant udisksProperty(const QString &object, const QString &iface, const QString &name)
{
    QDBusMessage get = QDBusMessage::createMethodCall(udisks, object, propertiesIface, QStringLiteral("Get"));
    get << iface << name;
    const QDBusReply<QDBusVariant> reply = QDBusConnection::systemBus().call(get, QDBus::Block, 2000);
    return reply.isValid() ? reply.value().variant() : QVariant();
}

// The file a loop device was set up from, when this person set it up:
// Files' own disc images, not the system's loop devices.
QString imageBehind(const QString &object)
{
    if (udisksProperty(object, loopIface, QStringLiteral("SetupByUID")).toUInt() != getuid()) {
        return {};
    }
    QByteArray file = udisksProperty(object, loopIface, QStringLiteral("BackingFile")).toByteArray();
    while (file.endsWith('\0')) {
        file.chop(1);
    }
    return QString::fromLocal8Bit(file);
}
bool userMountPath(const QString &path)
{
    // Places a desktop mounts things for people. Everything else that is
    // mounted (/boot, /home on its own partition, /var) is part of the
    // system and stays out of sight, like the hidden partitions on Windows.
    static const QStringList roots = {QStringLiteral("/media/"), QStringLiteral("/run/media/"), QStringLiteral("/mnt/")};
    for (const QString &root : roots) {
        if (path.startsWith(root)) {
            return true;
        }
    }
    return false;
}

// Whether a block device sits on a LUKS container, directly or through
// LVM: device mapper names its crypt targets CRYPT-LUKS..., and every
// layer lists what it is built on under slaves/.
bool onLuks(const QString &sysName, int depth = 0)
{
    if (depth > 4 || sysName.isEmpty()) {
        return false;
    }
    QFile uuid(QStringLiteral("/sys/class/block/%1/dm/uuid").arg(sysName));
    if (uuid.open(QIODevice::ReadOnly) && uuid.readAll().startsWith("CRYPT-LUKS")) {
        return true;
    }
    const QStringList slaves = QDir(QStringLiteral("/sys/class/block/%1/slaves").arg(sysName)).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &slave : slaves) {
        if (onLuks(slave, depth + 1)) {
            return true;
        }
    }
    return false;
}

bool rootEncrypted()
{
    // /dev/mapper/luks-... is a link to /dev/dm-N, whose name /sys uses.
    const QString device = QString::fromLocal8Bit(QStorageInfo(QStringLiteral("/")).device());
    return onLuks(QFileInfo(QFileInfo(device).canonicalFilePath()).fileName());
}

bool removableDevice(const Solid::Device &device)
{
    for (Solid::Device parent = device.parent(); device.isValid() && parent.isValid(); parent = parent.parent()) {
        if (auto storage = parent.as<Solid::StorageDrive>()) {
            return storage->isRemovable() || storage->isHotpluggable();
        }
    }
    return false;
}

bool isNtfs(const QString &fsType)
{
    return fsType == QLatin1String("ntfs") || fsType == QLatin1String("ntfs3") || fsType == QLatin1String("ntfs-3g");
}

// A network drive by its share and server, as Windows names one:
// "Media (nas)" for smb://nas/Media. Without an address, the folder it is
// mounted on.
QString shareName(const QUrl &url, const QString &mountPath)
{
    const QString share = url.path().section(QLatin1Char('/'), -1, -1, QString::SectionSkipEmpty);
    if (!share.isEmpty() && !url.host().isEmpty()) {
        return QCoreApplication::translate("Drives", "%1 (%2)").arg(share, url.host());
    }
    if (!share.isEmpty()) {
        return share;
    }
    if (!url.host().isEmpty()) {
        return url.host();
    }
    return QFileInfo(mountPath).fileName();
}

const char networkGroup[] = "Network drives";
const char networkKey[] = "Addresses";

QString sizeName(qint64 bytes)
{
    if (bytes <= 0) {
        return QCoreApplication::translate("Drives", "Drive");
    }
    // Drives are sold in decimal sizes, so a 500 GB stick reads 500 GB.
    double value = bytes / 1e9;
    QString unit = QCoreApplication::translate("Drives", "GB");
    if (value >= 1000) {
        value /= 1000;
        unit = QCoreApplication::translate("Drives", "TB");
    }
    const QLocale numbers = QLocale::system();
    QString number = numbers.toString(value, 'f', value < 10 ? 1 : 0);
    if (number.endsWith(numbers.decimalPoint() + QLatin1Char('0'))) {
        number.chop(numbers.decimalPoint().size() + 1);
    }
    return QCoreApplication::translate("Drives", "%1 %2 drive").arg(number, unit);
}
}

Drives *Drives::instance()
{
    static Drives *drives = new Drives;
    return drives;
}

Drives::Drives(QObject *parent)
    : QObject(parent)
{
    connect(this, &Drives::changed, this, [this] {
        m_dirty = true;
    });
    auto notifier = Solid::DeviceNotifier::instance();
    connect(notifier, &Solid::DeviceNotifier::deviceAdded, this, [this](const QString &udi) {
        watch(udi);
        Q_EMIT changed();
    });
    connect(notifier, &Solid::DeviceNotifier::deviceRemoved, this, &Drives::changed);
    const auto devices = Solid::Device::listFromType(Solid::DeviceInterface::StorageAccess);
    for (const Solid::Device &device : devices) {
        watch(device.udi());
    }
}

void Drives::watch(const QString &udi)
{
    Solid::Device device(udi);
    auto access = device.as<Solid::StorageAccess>();
    if (!access) {
        return;
    }
    connect(access, &Solid::StorageAccess::accessibilityChanged, this, &Drives::changed, Qt::UniqueConnection);
}

QList<Drive> Drives::list() const
{
    // Asking udisks is a D-Bus round trip per device, and titles and
    // breadcrumbs ask often; the answer only changes when a device does.
    if (m_dirty) {
        m_cache = scan();
        m_dirty = false;
    }
    return m_cache;
}

QList<Drive> Drives::scan() const
{
    QList<Drive> drives;

    Drive system;
    system.name = QStringLiteral("Wild OS");
    system.chip = rootEncrypted() || qEnvironmentVariableIsSet("WILDOS_FILES_RIG_ENCRYPTED") ? QCoreApplication::translate("Drives", "Encrypted") : QString();
    system.themeIcon = QStringLiteral("drive-harddisk");
    system.lineIcon = QStringLiteral("drive");
    system.mountPath = QStringLiteral("/");
    system.mounted = true;
    system.system = true;
    const QStorageInfo root(QStringLiteral("/"));
    system.total = root.bytesTotal();
    system.free = root.bytesAvailable();
    drives.append(system);

    const auto devices = Solid::Device::listFromType(Solid::DeviceInterface::StorageAccess);
    for (const Solid::Device &device : devices) {
        auto access = device.as<Solid::StorageAccess>();
        auto volume = device.as<Solid::StorageVolume>();
        auto block = device.as<Solid::Block>();
        // Not Solid's StorageAccess::isIgnored(): it says yes to every
        // volume that isn't mounted, which hid a USB stick allowed through
        // USBGuard until something mounted it, and to every mount outside
        // /media, which hid drives Disks mounts under /mnt (#150). Hidden
        // volumes are caught by StorageVolume::isIgnored() below, and mounts
        // outside the user's paths by userMountPath().
        if (!access) {
            continue;
        }
        const bool removable = removableDevice(device);
        // An encrypted USB stick shows as itself, locked or not: opening it
        // asks for its password, and once open the file system inside is
        // not listed a second time.
        const bool encrypted = volume && volume->usage() == Solid::StorageVolume::Encrypted;
        if (volume && (volume->isIgnored() || (volume->usage() != Solid::StorageVolume::FileSystem && !(encrypted && removable)))) {
            continue;
        }
        if (volume && !encrypted && removableDevice(volume->encryptedContainer())) {
            continue;
        }
        QString image;
        if (block && block->device().startsWith(QStringLiteral("/dev/loop"))) {
            image = imageBehind(device.udi());
            if (image.isEmpty()) {
                continue;
            }
        }
        if (volume && (volume->fsType() == QStringLiteral("swap") || volume->fsType() == QStringLiteral("squashfs"))) {
            continue;
        }
        const bool ntfs = volume && isNtfs(volume->fsType());
        const QString path = access->filePath();
        if (access->isAccessible() && !userMountPath(path + QLatin1Char('/'))) {
            continue;
        }

        Drive drive;
        drive.udi = device.udi();
        drive.mounted = access->isAccessible();
        drive.mountPath = drive.mounted ? path : QString();

        const bool optical = device.is<Solid::OpticalDisc>();
        const auto share = device.as<Solid::NetworkShare>();
        drive.removable = removable || optical;
        // Windows keeps its recovery tools on a small NTFS partition it
        // never shows; neither does Files.
        if (ntfs && !drive.removable && volume && volume->size() < 2000000000ULL) {
            continue;
        }
        const bool windowsSystem = ntfs && drive.mounted && QFileInfo::exists(drive.mountPath + QStringLiteral("/Windows/System32"));
        drive.chip = encrypted ? QCoreApplication::translate("Drives", "Encrypted")
            : share ? QCoreApplication::translate("Drives", "Network")
            : drive.removable ? QCoreApplication::translate("Drives", "Removable")
            : ntfs ? QStringLiteral("Windows") : QString();
        QString label = volume ? volume->label().trimmed() : QString();
        if (encrypted && label.isEmpty()) {
            for (const Solid::Device &inner : devices) {
                auto innerVolume = inner.as<Solid::StorageVolume>();
                if (innerVolume && innerVolume->encryptedContainer().udi() == device.udi()) {
                    label = innerVolume->label().trimmed();
                    break;
                }
            }
        }
        drive.total = volume ? qint64(volume->size()) : 0;
        if (drive.mounted) {
            const QStorageInfo info(drive.mountPath);
            drive.free = info.bytesAvailable();
            if (info.bytesTotal() > 0) {
                drive.total = info.bytesTotal();
            }
        }
        if (windowsSystem) {
            drive.name = QStringLiteral("Windows (C:)");
        } else if (!label.isEmpty()) {
            drive.name = label;
        } else if (share) {
            drive.name = shareName(share->url(), path);
        } else if (!image.isEmpty()) {
            drive.name = QFileInfo(image).completeBaseName();
        } else if (optical) {
            drive.name = QCoreApplication::translate("Drives", "Disc");
        } else if (drive.removable) {
            drive.name = QCoreApplication::translate("Drives", "USB drive");
        } else {
            drive.name = sizeName(volume ? qint64(volume->size()) : drive.total);
        }
        if (!image.isEmpty()) {
            drive.removable = true;
            drive.chip = QCoreApplication::translate("Drives", "Disc image");
        }
        static const bool networkIcon = QIcon::hasThemeIcon(QStringLiteral("network-server"));
        drive.themeIcon = optical || !image.isEmpty() ? QStringLiteral("media-optical")
            : drive.removable ? QStringLiteral("drive-removable-media-usb")
            : share && networkIcon ? QStringLiteral("network-server")
            : QStringLiteral("drive-harddisk");
        drive.lineIcon = drive.removable ? QStringLiteral("usb") : share ? QStringLiteral("server") : QStringLiteral("drive");
        drives.append(drive);
    }

    // Network drives the person mapped, after the drives in the PC, as
    // File Explorer lists them.
    for (const QUrl &url : networkDrives()) {
        Drive drive;
        drive.udi = networkUdi(url);
        drive.url = url;
        drive.mounted = true;
        drive.name = shareName(url, QString());
        drive.chip = QCoreApplication::translate("Drives", "Network");
        static const bool networkIcon = QIcon::hasThemeIcon(QStringLiteral("network-server"));
        drive.themeIcon = networkIcon ? QStringLiteral("network-server") : QStringLiteral("drive-harddisk");
        drive.lineIcon = QStringLiteral("server");
        drives.append(drive);
    }

    for (const DriveFormat::Blank &blank : DriveFormat::blankDrives()) {
        Drive drive;
        drive.udi = blank.udi;
        drive.blank = true;
        drive.removable = true;
        drive.total = blank.size;
        drive.name = blank.kind.left(1).toUpper() + blank.kind.mid(1) + QCoreApplication::translate("Drives", " (needs formatting)");
        drive.chip = QCoreApplication::translate("Drives", "Removable");
        drive.themeIcon = QStringLiteral("drive-removable-media-usb");
        drive.lineIcon = QStringLiteral("usb");
        drives.append(drive);
    }

    // The design rig has no udisks to report a Windows partition or a USB
    // stick: WILDOS_FILES_RIG_DRIVES="name|chip|removable|total|free|path;..."
    // adds drives as the code above would have named them.
    const QStringList fakes = qEnvironmentVariable("WILDOS_FILES_RIG_DRIVES").split(QLatin1Char(';'), Qt::SkipEmptyParts);
    for (const QString &fake : fakes) {
        const QStringList f = fake.split(QLatin1Char('|'));
        if (f.size() < 6) {
            continue;
        }
        Drive drive;
        drive.name = f[0];
        drive.chip = f[1];
        drive.removable = f[2] == QLatin1String("1");
        drive.total = f[3].toLongLong();
        drive.free = f[4].toLongLong();
        drive.mountPath = f[5];
        drive.mounted = true;
        drive.udi = QStringLiteral("/rig/") + drive.name;
        drive.themeIcon = drive.removable ? QStringLiteral("drive-removable-media-usb") : QStringLiteral("drive-harddisk");
        drive.lineIcon = drive.removable ? QStringLiteral("usb") : QStringLiteral("drive");
        drives.append(drive);
    }
    return drives;
}

QList<QUrl> Drives::networkDrives() const
{
    const KConfigGroup group = KSharedConfig::openConfig(QStringLiteral("wildosfilesrc"))->group(QLatin1String(networkGroup));
    QList<QUrl> urls;
    for (const QString &text : group.readEntry(networkKey, QStringList())) {
        const QUrl url(text);
        if (url.isValid() && !url.host().isEmpty() && !urls.contains(url)) {
            urls.append(url);
        }
    }
    return urls;
}

QString Drives::networkUdi(const QUrl &url)
{
    return QStringLiteral("network:") + url.toString();
}

QVariantMap Drives::checkNetworkAddress(const QString &text)
{
    QString address = text.trimmed();
    QUrl url;
    if (address.contains(QLatin1String("://"))) {
        url = QUrl(address);
    } else {
        // \\nas\Media as Windows writes it, //nas/Media, or nas/Media.
        address.replace(QLatin1Char('\\'), QLatin1Char('/'));
        while (address.startsWith(QLatin1Char('/'))) {
            address.remove(0, 1);
        }
        url = QUrl(QStringLiteral("smb://") + address);
    }
    static const QStringList schemes{QStringLiteral("smb"), QStringLiteral("sftp"), QStringLiteral("webdav"), QStringLiteral("webdavs"),
                                     QStringLiteral("ftp")};
    QVariantMap result{{QStringLiteral("ok"), false}};
    if (address.isEmpty()) {
        return result;
    }
    if (!url.isValid() || url.host().isEmpty() || !schemes.contains(url.scheme())) {
        result.insert(QStringLiteral("message"),
                      QCoreApplication::translate("Drives", "Type the address as \\\\computer\\folder, such as \\\\nas\\Media"));
        return result;
    }
    while (url.path().endsWith(QLatin1Char('/')) && url.path().size() > 1) {
        url.setPath(url.path().chopped(1));
    }
    result.insert(QStringLiteral("ok"), true);
    result.insert(QStringLiteral("url"), url);
    result.insert(QStringLiteral("name"), shareName(url, QString()));
    return result;
}

QUrl Drives::mapNetworkDrive(const QString &text)
{
    const QVariantMap check = checkNetworkAddress(text);
    if (!check.value(QStringLiteral("ok")).toBool()) {
        return QUrl();
    }
    const QUrl url = check.value(QStringLiteral("url")).toUrl();
    QList<QUrl> urls = networkDrives();
    if (!urls.contains(url)) {
        urls.append(url);
        QStringList texts;
        for (const QUrl &u : urls) {
            texts << u.toString();
        }
        KConfigGroup group = KSharedConfig::openConfig(QStringLiteral("wildosfilesrc"))->group(QLatin1String(networkGroup));
        group.writeEntry(networkKey, texts);
        group.sync();
        Q_EMIT changed();
    }
    return url;
}

void Drives::disconnectNetworkDrive(const QUrl &url)
{
    QList<QUrl> urls = networkDrives();
    if (!urls.removeAll(url)) {
        return;
    }
    QStringList texts;
    for (const QUrl &u : urls) {
        texts << u.toString();
    }
    KConfigGroup group = KSharedConfig::openConfig(QStringLiteral("wildosfilesrc"))->group(QLatin1String(networkGroup));
    group.writeEntry(networkKey, texts);
    group.sync();
    Q_EMIT changed();
}

Drive Drives::driveFor(const QString &path) const
{
    Drive best;
    qsizetype bestLength = -1;
    const auto all = list();
    for (const Drive &drive : all) {
        if (!drive.mounted) {
            continue;
        }
        const QString root = drive.mountPath.endsWith(QLatin1Char('/')) ? drive.mountPath : drive.mountPath + QLatin1Char('/');
        if ((path + QLatin1Char('/')).startsWith(root) && root.size() > bestLength) {
            best = drive;
            bestLength = root.size();
        }
    }
    return best;
}

void Drives::mount(const QString &udi)
{
    for (const Drive &drive : list()) {
        if (drive.udi == udi && drive.blank) {
            Q_EMIT needsFormat(udi, drive.name);
            return;
        }
    }
    Solid::Device device(udi);
    auto access = device.as<Solid::StorageAccess>();
    if (!access) {
        return;
    }
    if (access->isAccessible()) {
        Q_EMIT mounted(udi, access->filePath());
        return;
    }
    connect(access, &Solid::StorageAccess::setupDone, this, [this, udi](Solid::ErrorType error, const QVariant &, const QString &) {
        Solid::Device device(udi);
        auto access = device.as<Solid::StorageAccess>();
        if (error == Solid::NoError && access) {
            Q_EMIT mounted(udi, access->filePath());
        } else if (error != Solid::UserCanceled) {
            Q_EMIT failed(QCoreApplication::translate("Drives", "This drive could not be opened. Check that it is plugged in properly and try again."));
        }
    }, Qt::SingleShotConnection);
    access->setup();
}

bool Drives::isDiscImage(const QString &path)
{
    const QMimeType type = QMimeDatabase().mimeTypeForFile(path);
    return type.inherits(QStringLiteral("application/x-cd-image")) && !type.inherits(QStringLiteral("application/x-iso9660-appimage"))
        && !type.inherits(QStringLiteral("application/vnd.appimage"));
}

// Attached read only through UDisks, which lets the person at the PC do so
// without a password, then mounted like any drive. Opening an image that is
// already attached opens its drive.
void Drives::mountImage(const QString &path)
{
    for (const Solid::Device &device : Solid::Device::listFromType(Solid::DeviceInterface::StorageAccess)) {
        auto block = device.as<Solid::Block>();
        if (block && block->device().startsWith(QStringLiteral("/dev/loop")) && imageBehind(device.udi()) == path) {
            mountImageBlock(path, device.udi(), 0);
            return;
        }
    }
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        Q_EMIT failed(QCoreApplication::translate("Drives", "This disc image could not be opened. Check that you can read it, then try again."));
        return;
    }
    QDBusMessage setup = QDBusMessage::createMethodCall(udisks, QStringLiteral("/org/freedesktop/UDisks2/Manager"), QStringLiteral("org.freedesktop.UDisks2.Manager"),
                                                        QStringLiteral("LoopSetup"));
    setup << QVariant::fromValue(QDBusUnixFileDescriptor(file.handle())) << QVariantMap{{QStringLiteral("read-only"), true}};
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(setup, 30000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, path](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QDBusObjectPath> reply = *watcher;
        if (!reply.isValid()) {
            if (reply.error().name() != QLatin1String("org.freedesktop.UDisks2.Error.NotAuthorizedDismissed")) {
                Q_EMIT failed(QCoreApplication::translate("Drives", "This disc image could not be opened. It may be damaged, or not a kind of disc image Wild OS can read."));
            }
            return;
        }
        mountImageBlock(path, reply.value().path(), 0);
    });
}

void Drives::mountImageBlock(const QString &path, const QString &block, int tries)
{
    const QString token = imageUdi(path);
    // UDisks looks at what is on the image a moment after attaching it;
    // until then it has no file system to mount.
    const QStringList points = [&] {
        QStringList out;
        const QVariant value = udisksProperty(block, filesystemIface, QStringLiteral("MountPoints"));
        const QDBusArgument arg = value.value<QDBusArgument>();
        if (arg.currentType() == QDBusArgument::ArrayType) {
            arg.beginArray();
            while (!arg.atEnd()) {
                QByteArray point;
                arg >> point;
                while (point.endsWith('\0')) {
                    point.chop(1);
                }
                out << QString::fromLocal8Bit(point);
            }
            arg.endArray();
        }
        return out;
    }();
    if (!points.isEmpty()) {
        m_dirty = true;
        Q_EMIT changed();
        Q_EMIT mounted(token, points.constFirst());
        return;
    }
    if (!udisksProperty(block, filesystemIface, QStringLiteral("MountPoints")).isValid()) {
        if (tries < 20) {
            QTimer::singleShot(150, this, [this, path, block, tries]() {
                mountImageBlock(path, block, tries + 1);
            });
        } else {
            QDBusMessage remove = QDBusMessage::createMethodCall(udisks, block, loopIface, QStringLiteral("Delete"));
            remove << QVariantMap();
            QDBusConnection::systemBus().asyncCall(remove);
            Q_EMIT failed(QCoreApplication::translate("Drives", "This disc image could not be opened. It may be damaged, or not a kind of disc image Wild OS can read."));
        }
        return;
    }
    QDBusMessage mount = QDBusMessage::createMethodCall(udisks, block, filesystemIface, QStringLiteral("Mount"));
    mount << QVariantMap();
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(mount, 30000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, token, block](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QString> reply = *watcher;
        if (reply.isValid()) {
            // Gone by itself once it is no longer mounted, so ejecting the
            // drive is all it takes, as on Windows. Only now: set while
            // nothing held it open, the kernel let it go at once.
            QDBusMessage clear = QDBusMessage::createMethodCall(udisks, block, loopIface, QStringLiteral("SetAutoclear"));
            clear << true << QVariantMap();
            QDBusConnection::systemBus().asyncCall(clear);
        }
        if (!reply.isValid()) {
            Q_EMIT failed(QCoreApplication::translate("Drives", "This disc image could not be opened. It may be damaged, or not a kind of disc image Wild OS can read."));
            return;
        }
        m_dirty = true;
        Q_EMIT changed();
        Q_EMIT mounted(token, reply.value());
    });
}

void Drives::eject(const QString &udi)
{
    Solid::Device device(udi);
    if (auto optical = device.as<Solid::OpticalDrive>()) {
        optical->eject();
        return;
    }
    auto access = device.as<Solid::StorageAccess>();
    if (!access) {
        return;
    }
    connect(access, &Solid::StorageAccess::teardownDone, this, [this](Solid::ErrorType error, const QVariant &, const QString &) {
        if (error != Solid::NoError && error != Solid::UserCanceled) {
            Q_EMIT failed(QCoreApplication::translate("Drives", "This drive is still in use. Close any files or apps using it, then try again."));
        }
        Q_EMIT changed();
    }, Qt::SingleShotConnection);
    access->teardown();
}
