#include "netdrives.h"

#include <QFile>
#include <QSet>
#include <QTcpSocket>

namespace
{
const QLatin1String prefix("net:");

// mountinfo writes a space as \040, and so on.
QString unescaped(const QByteArray &raw)
{
    QByteArray out;
    for (qsizetype i = 0; i < raw.size(); ++i) {
        bool ok = false;
        const int value = raw[i] == '\\' && i + 3 < raw.size() ? raw.mid(i + 1, 3).toInt(&ok, 8) : 0;
        if (ok) {
            out.append(char(value));
            i += 3;
        } else {
            out.append(raw[i]);
        }
    }
    return QString::fromUtf8(out);
}
}

bool NetDrives::Mount::shares() const
{
    return type != QLatin1String("fuse.sshfs");
}

QString NetDrives::Mount::id() const
{
    // SMB tells no capitals apart, NFS does.
    return prefix + (type.startsWith(QLatin1String("nfs")) ? source : source.toLower());
}

QString NetDrives::Mount::name() const
{
    const QString last = source.section(QLatin1Char('/'), -1, -1, QString::SectionSkipEmpty);
    return last.isEmpty() ? source : last;
}

QList<NetDrives::Mount> NetDrives::parse(const QByteArray &mountinfo)
{
    static const QList<QByteArray> remote{"cifs", "smb3", "nfs", "nfs4", "fuse.sshfs"};
    QList<Mount> out;
    for (const QByteArray &line : mountinfo.split('\n')) {
        const qsizetype dash = line.indexOf(" - ");
        const QList<QByteArray> fields = line.left(qMax<qsizetype>(dash, 0)).split(' ');
        const QList<QByteArray> tail = line.mid(dash + 3).split(' ');
        if (dash < 0 || fields.size() < 6 || tail.size() < 2 || !remote.contains(tail[0])) {
            continue;
        }
        Mount m;
        m.type = QString::fromLatin1(tail[0]);
        m.source = unescaped(tail[1]);
        if (m.type != QLatin1String("fuse.sshfs")) {
            m.source.replace(QLatin1Char('\\'), QLatin1Char('/'));
            while (m.source.size() > 1 && m.source.endsWith(QLatin1Char('/'))) {
                m.source.chop(1);
            }
        }
        m.point = unescaped(fields[4]);
        m.readOnly = fields[5].split(',').contains("ro") || tail.value(2).split(',').contains("ro");
        out << m;
    }
    return out;
}

QList<NetDrives::Mount> NetDrives::mounts()
{
    QFile file(QStringLiteral("/proc/self/mountinfo"));
    return file.open(QIODevice::ReadOnly) ? parse(file.readAll()) : QList<Mount>();
}

bool NetDrives::isId(const QString &uuid)
{
    return uuid.startsWith(prefix);
}

bool NetDrives::answers(const Mount &mount)
{
    const bool nfs = mount.type.startsWith(QLatin1String("nfs"));
    QString server = nfs ? mount.source.section(QLatin1Char(':'), 0, -2) : mount.source.section(QLatin1Char('/'), 2, 2);
    server.remove(QLatin1Char('[')).remove(QLatin1Char(']'));
    QTcpSocket socket;
    socket.connectToHost(server, nfs ? 2049 : 445);
    return socket.waitForConnected(4000);
}
