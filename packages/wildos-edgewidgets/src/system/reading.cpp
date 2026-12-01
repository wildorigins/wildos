#include "reading.h"

SystemReading::SystemReading(QObject *parent)
    : QObject(parent)
{
    m_timer.setInterval(1000);
    // A reading a moment late is fine; waking with other timers is cheaper.
    m_timer.setTimerType(Qt::VeryCoarseTimer);
    connect(&m_timer, &QTimer::timeout, this, &SystemReading::read);
}

void SystemReading::hold()
{
    if (++m_holders > 1) {
        return;
    }
    start();
    if (m_firstReadAfter > 0) {
        QTimer::singleShot(m_firstReadAfter, this, [this] {
            if (active()) {
                read();
            }
        });
    } else {
        read();
    }
    m_timer.start();
    Q_EMIT activeChanged();
}

void SystemReading::release()
{
    if (m_holders == 0 || --m_holders > 0) {
        return;
    }
    m_timer.stop();
    stop();
    Q_EMIT activeChanged();
}

ReadingUse::ReadingUse(QObject *parent)
    : QObject(parent)
{
}

ReadingUse::~ReadingUse()
{
    if (m_held) {
        m_held->release();
    }
}

void ReadingUse::setReading(SystemReading *reading)
{
    if (m_reading == reading) {
        return;
    }
    m_reading = reading;
    apply();
    Q_EMIT readingChanged();
}

void ReadingUse::setWhen(bool when)
{
    if (m_when == when) {
        return;
    }
    m_when = when;
    apply();
    Q_EMIT whenChanged();
}

void ReadingUse::apply()
{
    SystemReading *wanted = m_when ? m_reading.data() : nullptr;
    if (wanted == m_held) {
        return;
    }
    if (m_held) {
        m_held->release();
    }
    m_held = wanted;
    if (m_held) {
        m_held->hold();
    }
}
