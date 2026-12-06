#pragma once

#include <QList>
#include <QObject>
#include <QString>
#include <QUrl>
#include <QVariantMap>

struct Drive {
    QString udi;
    QString name;
    QString themeIcon;
    QString lineIcon;
    QString mountPath;
    // What kind of drive it is, as a chip on its card: "Encrypted" for a
    // Wild OS disk or a USB stick behind LUKS, "Windows" for NTFS,
    // "Removable".
    QString chip;
    bool mounted = false;
    bool removable = false;
    bool system = false;
    // Plugged in but with nothing readable on it: it can only be formatted.
    bool blank = false;
    qint64 total = 0;
    qint64 free = -1;
    // A network drive the person mapped: the share's address, opened
    // through KIO. Its udi is "network:" and the address.
    QUrl url;
};

// The drives a person would recognise, labelled as ThisComputer.dc.html
// does: the system disk is "Wild OS", the Windows system partition is
// "Windows (C:)", others go by their label or size.
// Boot, swap, loop and other plumbing mounts never appear, except a disc
// image the person opened.
class Drives : public QObject
{
    Q_OBJECT

public:
    static Drives *instance();

    QList<Drive> list() const;
    // The drive a local path lives on, for breadcrumbs and properties.
    Drive driveFor(const QString &path) const;
    void mount(const QString &udi);
    void eject(const QString &udi);
    // Disc images (.iso) open as a drive, as on Windows: attached read
    // only, listed with the drives while attached, and gone when ejected.
    // mounted() follows with imageUdi(path) once it can be opened.
    static bool isDiscImage(const QString &path);
    static QString imageUdi(const QString &path) { return QStringLiteral("image:") + path; }
    void mountImage(const QString &path);
    // Free space changes without any device event; this reads it again.
    void refresh() { m_dirty = true; }

    // Network drives, as Windows maps them: shares on another computer or a
    // NAS, listed with the drives until they are disconnected. Kept in
    // wildosfilesrc.
    QList<QUrl> networkDrives() const;
    // What an address the person typed means: { ok, url, name, message }.
    // Takes \\nas\Media, //nas/Media, nas/Media or smb://nas/Media.
    static QVariantMap checkNetworkAddress(const QString &text);
    // Adds the share and returns its address, or an empty one when the
    // address is not one.
    QUrl mapNetworkDrive(const QString &text);
    void disconnectNetworkDrive(const QUrl &url);
    static QString networkUdi(const QUrl &url);

Q_SIGNALS:
    void changed();
    void mounted(const QString &udi, const QString &path);
    void failed(const QString &message);
    // Opening a blank drive: Files offers to format it, as Windows does.
    void needsFormat(const QString &udi, const QString &name);

private:
    explicit Drives(QObject *parent = nullptr);
    void watch(const QString &udi);
    QList<Drive> scan() const;
    void mountImageBlock(const QString &path, const QString &block, int tries);

    mutable QList<Drive> m_cache;
    mutable bool m_dirty = true;
};
