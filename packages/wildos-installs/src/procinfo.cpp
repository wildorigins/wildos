#include "procinfo.h"

#include <QDir>
#include <QFile>

#include <sys/stat.h>

namespace
{
QByteArray readAll(const QString &path)
{
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        return {};
    }
    return f.readAll();
}
}

namespace Proc
{
bool alive(uint pid)
{
    struct stat st;
    return pid > 0 && ::stat(QStringLiteral("/proc/%1").arg(pid).toLocal8Bit().constData(), &st) == 0;
}

Entry entry(uint pid)
{
    Entry e;
    const QByteArray stat = readAll(QStringLiteral("/proc/%1/stat").arg(pid));
    // "pid (comm) state ppid ...": the name may itself hold spaces and ')'.
    const int open = stat.indexOf('(');
    const int close = stat.lastIndexOf(')');
    if (open < 0 || close < open) {
        return e;
    }
    e.pid = pid;
    e.comm = QString::fromUtf8(stat.mid(open + 1, close - open - 1));
    const QList<QByteArray> rest = stat.mid(close + 2).split(' ');
    if (rest.size() > 1) {
        e.ppid = rest.at(1).toUInt();
    }
    const QByteArray status = readAll(QStringLiteral("/proc/%1/status").arg(pid));
    for (const QByteArray &line : status.split('\n')) {
        if (line.startsWith("Uid:")) {
            const QList<QByteArray> ids = line.mid(4).simplified().split(' ');
            e.uid = ids.value(0).toUInt();
            break;
        }
    }
    return e;
}

QList<Entry> ancestry(uint pid)
{
    QList<Entry> chain;
    while (pid > 1 && chain.size() < 64) {
        const Entry e = entry(pid);
        if (e.pid == 0) {
            break;
        }
        chain.append(e);
        pid = e.ppid;
    }
    return chain;
}

QStringList cmdline(uint pid)
{
    QStringList args;
    QByteArray raw = readAll(QStringLiteral("/proc/%1/cmdline").arg(pid));
    if (raw.endsWith('\0')) {
        raw.chop(1);
    }
    if (raw.isEmpty()) {
        return args;
    }
    for (const QByteArray &a : raw.split('\0')) {
        args.append(QString::fromUtf8(a));
    }
    return args;
}

QString environ(uint pid, const QByteArray &key)
{
    const QByteArray prefix = key + '=';
    for (const QByteArray &kv : readAll(QStringLiteral("/proc/%1/environ").arg(pid)).split('\0')) {
        if (kv.startsWith(prefix)) {
            return QString::fromUtf8(kv.mid(prefix.size()));
        }
    }
    return {};
}

uint ownerOf(uint pid)
{
    for (const QByteArray key : {QByteArrayLiteral("SUDO_UID"), QByteArrayLiteral("PKEXEC_UID")}) {
        bool ok = false;
        const uint uid = environ(pid, key).toUInt(&ok);
        if (ok && uid > 0) {
            return uid;
        }
    }
    for (const Entry &e : ancestry(pid)) {
        if (e.uid != 0) {
            return e.uid;
        }
    }
    return 0;
}

QList<uint> find(const QStringList &comms)
{
    QList<uint> pids;
    const QStringList entries = QDir(QStringLiteral("/proc")).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &name : entries) {
        bool ok = false;
        const uint pid = name.toUInt(&ok);
        if (!ok) {
            continue;
        }
        const QString comm = QString::fromUtf8(readAll(QStringLiteral("/proc/%1/comm").arg(pid))).trimmed();
        if (comms.contains(comm)) {
            pids.append(pid);
        }
    }
    return pids;
}
}
