#pragma once

#include <QByteArray>
#include <QList>
#include <QString>

// Shared folders on a NAS or another PC, connected as real folders: the
// drives Files maps under ~/Network, and any the system mounts itself.
// Each can hold backups like a drive that's plugged in.
namespace NetDrives
{
struct Mount {
    QString source; // "//nas/Media" or "nas:/volume1/media"
    QString point;
    QString type;
    bool readOnly = false;
    // Names the share wherever it is connected, as a filesystem's UUID does
    // a disk: "net://nas/media".
    QString id() const;
    // The shared folder's own name.
    QString name() const;
    bool shares() const; // SMB or NFS, which backups can go to
};

// Every network mount in a /proc/self/mountinfo.
QList<Mount> parse(const QByteArray &mountinfo);
QList<Mount> mounts();

bool isId(const QString &uuid);
// Whether the server takes a connection now. Blocks for a few seconds at
// most, where a folder on a server that has gone can block for minutes.
bool answers(const Mount &mount);
}
