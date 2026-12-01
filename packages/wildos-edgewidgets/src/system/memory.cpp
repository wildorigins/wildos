#include "memory.h"

#include <QFile>

Memory *Memory::instance()
{
    static Memory *self = new Memory;
    return self;
}

Memory *Memory::create(QQmlEngine *, QJSEngine *engine)
{
    Memory *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

Memory::Memory(QObject *parent)
    : SystemReading(parent)
{
}

void Memory::read()
{
    QFile info(QStringLiteral("/proc/meminfo"));
    if (!info.open(QIODevice::ReadOnly)) {
        return;
    }
    qint64 total = -1;
    qint64 available = -1;
    while (total < 0 || available < 0) {
        const QByteArray line = info.readLine(256);
        if (line.isEmpty()) {
            break;
        }
        // "MemTotal:       16303836 kB"
        const QList<QByteArray> fields = line.simplified().split(' ');
        if (fields.size() < 2) {
            continue;
        }
        if (fields.at(0) == "MemTotal:") {
            total = fields.at(1).toLongLong() * 1024;
        } else if (fields.at(0) == "MemAvailable:") {
            available = fields.at(1).toLongLong() * 1024;
        }
    }
    if (total <= 0 || available < 0) {
        return;
    }
    m_total = total;
    m_used = total - available;
    Q_EMIT changed();
}
