#pragma once

#include <QList>
#include <QString>
#include <QStringList>

// What the service needs to know about the processes behind an install,
// read from /proc.
namespace Proc
{
struct Entry {
    uint pid = 0;
    uint ppid = 0;
    uint uid = 0;
    QString comm;
};

bool alive(uint pid);
Entry entry(uint pid);
// The process and its parents, nearest first, up to (not including) init.
QList<Entry> ancestry(uint pid);
QStringList cmdline(uint pid);
QString environ(uint pid, const QByteArray &key);
// Whose install this is: the account sudo or pkexec ran it for, or the
// nearest parent that is not root. 0 when root started it on its own.
uint ownerOf(uint pid);
// Every process whose name is one of these.
QList<uint> find(const QStringList &comms);
}
