#include "savememory.h"

#include <QDir>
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
    // A choice made here wins over the one made or offered at the
    // account's first sign-in after this feature arrived.
    QFile::remove(QDir::homePath() + QStringLiteral("/.config/wildos/save-memory-auto"));
    const QString state = QDir::homePath() + QStringLiteral("/.local/state/wildos");
    QDir().mkpath(state);
    QFile asked(state + QStringLiteral("/save-memory-asked"));
    asked.open(QIODevice::WriteOnly);
    QProcess::startDetached(QStringLiteral("systemctl"),
                            {QStringLiteral("--user"), on ? QStringLiteral("enable") : QStringLiteral("disable"), QStringLiteral("--now"), timer});
}
