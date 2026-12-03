#include "savememory.h"

#include <QFile>
#include <QProcess>

namespace
{
const QString timer = QStringLiteral("wildos-save-memory.timer");
}

SaveMemory::SaveMemory(QObject *parent)
    : QObject(parent)
{
    m_on = QProcess::execute(QStringLiteral("systemctl"), {QStringLiteral("--user"), QStringLiteral("is-enabled"), QStringLiteral("--quiet"), timer}) == 0;
}

// Without zram there is nowhere to compress to, and the page explains that
// instead of offering the choice.
bool SaveMemory::available() const
{
    QFile swaps(QStringLiteral("/proc/swaps"));
    return swaps.open(QIODevice::ReadOnly) && swaps.readAll().contains("/dev/zram");
}

bool SaveMemory::on() const
{
    return m_on;
}

void SaveMemory::setOn(bool on)
{
    if (on == m_on) {
        return;
    }
    m_on = on;
    Q_EMIT changed();
    QProcess::startDetached(QStringLiteral("systemctl"),
                            {QStringLiteral("--user"), on ? QStringLiteral("enable") : QStringLiteral("disable"), QStringLiteral("--now"), timer});
}
