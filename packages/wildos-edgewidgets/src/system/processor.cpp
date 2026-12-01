#include "processor.h"
#include "sysfiles.h"

#include <QFile>

#include <algorithm>

namespace
{
constexpr int mostBars = 16;
}

Processor *Processor::instance()
{
    static Processor *self = new Processor;
    return self;
}

Processor *Processor::create(QQmlEngine *, QJSEngine *engine)
{
    Processor *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

Processor::Processor(QObject *parent)
    : SystemReading(parent)
{
    m_firstReadAfter = 300;
    m_history.fill(0, historyLength);
}

bool Processor::sample(Ticks &all, QList<Ticks> &cores) const
{
    QFile stat(QStringLiteral("/proc/stat"));
    if (!stat.open(QIODevice::ReadOnly)) {
        return false;
    }
    while (true) {
        const QByteArray line = stat.readLine(512);
        if (!line.startsWith("cpu")) {
            break;
        }
        const QList<QByteArray> fields = line.simplified().split(' ');
        Ticks ticks;
        // user nice system idle iowait irq softirq steal; the two idle ones
        // are the fourth and fifth.
        for (int i = 1; i < fields.size() && i <= 8; ++i) {
            const quint64 value = fields.at(i).toULongLong();
            ticks.total += value;
            if (i != 4 && i != 5) {
                ticks.busy += value;
            }
        }
        if (fields.at(0) == "cpu") {
            all = ticks;
        } else {
            cores << ticks;
        }
    }
    return true;
}

void Processor::start()
{
    m_lastCores.clear();
    sample(m_lastAll, m_lastCores);
    // A minute that ended before a pause is not the last minute.
    m_history.clear();
}

void Processor::read()
{
    Ticks all;
    QList<Ticks> cores;
    if (!sample(all, cores)) {
        return;
    }
    const auto load = [](const Ticks &now, const Ticks &before) {
        const quint64 total = now.total - before.total;
        return total > 0 && now.total >= before.total ? 100.0 * double(now.busy - before.busy) / double(total) : 0.0;
    };
    m_usage = load(all, m_lastAll);
    if (m_lastCores.size() == cores.size() && !cores.isEmpty()) {
        const qsizetype count = cores.size();
        const qsizetype bars = std::min<qsizetype>(count, mostBars);
        QList<double> out;
        out.reserve(bars);
        for (qsizetype bar = 0; bar < bars; ++bar) {
            const qsizetype from = bar * count / bars;
            const qsizetype to = (bar + 1) * count / bars;
            double sum = 0;
            for (qsizetype i = from; i < to; ++i) {
                sum += load(cores.at(i), m_lastCores.at(i));
            }
            out << sum / double(to - from);
        }
        m_cores = out;
    }
    m_lastAll = all;
    m_lastCores = cores;

    if (m_history.isEmpty()) {
        m_history.fill(m_usage, historyLength);
    } else {
        m_history.removeFirst();
        m_history << m_usage;
    }

    const QString sensor = SysFiles::processorTemperatureFile();
    m_temperature = sensor.isEmpty() ? -1 : SysFiles::degrees(sensor);
    Q_EMIT changed();
}
