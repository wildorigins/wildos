#include "diskstats.h"

#include <QFile>
#include <QRegularExpression>
#include <QStorageInfo>

#include <algorithm>

DiskStats::DiskStats(QObject *parent)
    : QObject(parent)
{
    m_timer.setInterval(1000);
    connect(&m_timer, &QTimer::timeout, this, &DiskStats::read);
}

void DiskStats::setLive(bool live)
{
    if (m_live == live) {
        return;
    }
    m_live = live;
    if (live) {
        m_lastRead = m_lastWritten = -1;
        m_spaceIn = 0;
        read();
        m_timer.start();
    } else {
        m_timer.stop();
    }
    Q_EMIT liveChanged();
}

bool DiskStats::wholeDisk(const QByteArray &name)
{
    static const QRegularExpression disks(QStringLiteral("^(nvme\\d+n\\d+|sd[a-z]+|vd[a-z]+|xvd[a-z]+|hd[a-z]+|mmcblk\\d+)$"));
    return disks.match(QString::fromLatin1(name)).hasMatch();
}

void DiskStats::read()
{
    // Space changes slowly; every ten seconds is plenty.
    if (m_spaceIn-- <= 0) {
        m_spaceIn = 9;
        QStorageInfo root(QStringLiteral("/"));
        root.refresh();
        if (root.isValid() && root.isReady()) {
            m_freeBytes = double(root.bytesAvailable());
            m_totalBytes = double(root.bytesTotal());
        }
    }

    QFile file(QStringLiteral("/proc/diskstats"));
    qint64 sectorsRead = 0;
    qint64 sectorsWritten = 0;
    if (file.open(QIODevice::ReadOnly)) {
        for (const QByteArray &line : file.readAll().split('\n')) {
            const QList<QByteArray> fields = line.simplified().split(' ');
            // major minor name reads merged sectors-read ms writes merged sectors-written ...
            if (fields.size() < 10 || !wholeDisk(fields[2])) {
                continue;
            }
            sectorsRead += fields[5].toLongLong();
            sectorsWritten += fields[9].toLongLong();
        }
    }
    qint64 elapsed = 0;
    if (m_clock.isValid()) {
        elapsed = m_clock.restart();
    } else {
        m_clock.start();
    }
    // /proc/diskstats counts 512-byte sectors whatever the disk's own size.
    if (m_lastRead >= 0 && elapsed > 0) {
        m_readRate = std::max<qint64>(0, sectorsRead - m_lastRead) * 512.0 * 1000.0 / elapsed;
        m_writeRate = std::max<qint64>(0, sectorsWritten - m_lastWritten) * 512.0 * 1000.0 / elapsed;
    }
    m_lastRead = sectorsRead;
    m_lastWritten = sectorsWritten;
    m_ready = m_totalBytes > 0;
    Q_EMIT changed();
}
