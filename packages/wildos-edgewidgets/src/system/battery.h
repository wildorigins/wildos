#pragma once

#include "reading.h"

#include <QList>
#include <QStringList>

// The laptop's battery from /sys/class/power_supply: level, whether it is
// charging and the time left. Batteries of a mouse or headset (scope
// Device) are not this PC's; two batteries count as one.
class Battery : public SystemReading
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Whether this PC has a battery, known without reading.
    Q_PROPERTY(bool available READ available CONSTANT)
    // Per cent.
    Q_PROPERTY(double level READ level NOTIFY changed)
    // "charging", "discharging", "full" or "plugged" (on the charger but
    // not charging, as a laptop holding its charge below full does).
    Q_PROPERTY(QString state READ state NOTIFY changed)
    // Minutes to empty while discharging, to full while charging; negative
    // while there is no steady figure yet.
    Q_PROPERTY(int minutesLeft READ minutesLeft NOTIFY changed)

public:
    static Battery *instance();
    static Battery *create(QQmlEngine *, QJSEngine *engine);

    bool available() const { return !m_batteries.isEmpty(); }
    double level() const { return m_level; }
    QString state() const { return m_state; }
    int minutesLeft() const { return m_minutesLeft; }

protected:
    void start() override;
    void read() override;

private:
    explicit Battery(QObject *parent = nullptr);

    QStringList m_batteries;
    // The last half minute of power draw, for a time left that does not
    // jump with every spike.
    QList<double> m_draw;
    double m_level = 0;
    QString m_state;
    int m_minutesLeft = -1;
};
