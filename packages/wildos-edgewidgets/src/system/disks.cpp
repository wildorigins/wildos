#include "disks.h"

#include <QFile>
#include <QFileInfo>
#include <QSet>
#include <QStorageInfo>

#include <algorithm>

namespace
{
// Local file systems a person keeps files on. Network shares are left out:
// asking a share that has gone away can hang for a long time.
const QSet<QByteArray> &kept()
{
    static const QSet<QByteArray> types = {"ext4", "ext3", "ext2", "btrfs", "xfs", "f2fs", "vfat", "exfat", "ntfs", "ntfs3", "fuseblk", "bcachefs", "zfs"};
    return types;
}

bool systemsOwn(const QString &path)
{
    if (path == QLatin1String("/boot") || path == QLatin1String("/boot/efi") || path == QLatin1String("/efi")) {
        return true;
    }
    static const QStringList inside = {
        QStringLiteral("/boot/"), QStringLiteral("/snap/"), QStringLiteral("/var/"), QStringLiteral("/tmp/"),
        QStringLiteral("/sys/"),  QStringLiteral("/proc/"), QStringLiteral("/dev/"),
    };
    for (const QString &prefix : inside) {
        if (path.startsWith(prefix)) {
            return true;
        }
    }
    // /run holds the live image and the system's own mounts; only the
    // drives plugged in and mounted for the person are theirs.
    return path.startsWith(QLatin1String("/run/")) && !path.startsWith(QLatin1String("/run/media/"));
}

// /proc/self/mounts writes a space in a path as \040.
QString unescape(const QByteArray &text)
{
    QByteArray out;
    out.reserve(text.size());
    for (qsizetype i = 0; i < text.size(); ++i) {
        if (text.at(i) == '\\' && i + 3 < text.size()) {
            bool ok = false;
            const int code = text.mid(i + 1, 3).toInt(&ok, 8);
            if (ok) {
                out += char(code);
                i += 3;
                continue;
            }
        }
        out += text.at(i);
    }
    return QString::fromUtf8(out);
}

int rank(const QString &path)
{
    return path == QLatin1String("/") ? 0 : path == QLatin1String("/home") ? 1 : 2;
}
}

Disks *Disks::instance()
{
    static Disks *self = new Disks;
    return self;
}

Disks *Disks::create(QQmlEngine *, QJSEngine *engine)
{
    Disks *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

Disks::Disks(QObject *parent)
    : SystemReading(parent)
{
}

void Disks::read()
{
    QFile mounts(QStringLiteral("/proc/self/mounts"));
    if (!mounts.open(QIODevice::ReadOnly)) {
        return;
    }
    struct Mount {
        QString device;
        QString path;
    };
    QList<Mount> found;
    const QList<QByteArray> lines = mounts.readAll().split('\n');
    for (const QByteArray &line : lines) {
        const QList<QByteArray> fields = line.split(' ');
        if (fields.size() < 3 || !fields.at(0).startsWith("/dev/") || !kept().contains(fields.at(2))) {
            continue;
        }
        const QString path = unescape(fields.at(1));
        if (!systemsOwn(path)) {
            found << Mount{unescape(fields.at(0)), path};
        }
    }
    std::stable_sort(found.begin(), found.end(), [](const Mount &a, const Mount &b) {
        return rank(a.path) != rank(b.path) ? rank(a.path) < rank(b.path) : a.path < b.path;
    });

    QVariantList disks;
    // One disk can be mounted in several places (Btrfs's / and /home are
    // one file system); it is shown once, under its first name.
    QSet<QString> seen;
    for (const Mount &mount : std::as_const(found)) {
        if (seen.contains(mount.device)) {
            continue;
        }
        seen.insert(mount.device);
        const QStorageInfo storage(mount.path);
        if (!storage.isValid() || storage.bytesTotal() <= 0) {
            continue;
        }
        QString name;
        if (mount.path == QLatin1String("/")) {
            name = tr("System");
        } else if (mount.path == QLatin1String("/home")) {
            name = tr("Home");
        } else {
            name = storage.name().isEmpty() ? QFileInfo(mount.path).fileName() : storage.name();
        }
        disks << QVariantMap{
            {QStringLiteral("name"), name},
            {QStringLiteral("total"), storage.bytesTotal()},
            {QStringLiteral("free"), storage.bytesAvailable()},
        };
    }
    if (disks != m_disks) {
        m_disks = disks;
        Q_EMIT changed();
    }
}
