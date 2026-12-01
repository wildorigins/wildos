#include "battery.h"
#include "sysfiles.h"

#include <QDir>

#include <algorithm>
#include <cmath>

namespace
{
constexpr int drawSamples = 30;
// Enough of a draw to trust the time left from it.
constexpr int steadyAfter = 5;
}

Battery *Battery::instance()
{
    static Battery *self = new Battery;
    return self;
}

Battery *Battery::create(QQmlEngine *, QJSEngine *engine)
{
    Battery *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

Battery::Battery(QObject *parent)
    : SystemReading(parent)
{
    const QDir supplies(QStringLiteral("/sys/class/power_supply"));
    const QStringList entries = supplies.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QString &entry : entries) {
        const QString dir = supplies.filePath(entry);
        if (SysFiles::firstLine(dir + QStringLiteral("/type")) == "Battery" && SysFiles::firstLine(dir + QStringLiteral("/scope")) != "Device") {
            m_batteries << dir;
        }
    }
}

void Battery::start()
{
    m_draw.clear();
}

// Batteries report in energy (microwatt hours, microwatts) or in charge
// (microamp hours, microamps); charge is turned into energy with the
// battery's voltage so two batteries of either kind add up.
void Battery::read()
{
    double now = 0;
    double full = 0;
    double power = 0;
    double capacity = 0;
    int charging = 0;
    int discharging = 0;
    int fullCount = 0;
    for (const QString &dir : std::as_const(m_batteries)) {
        const auto file = [&dir](const char *name) {
            return dir + QLatin1Char('/') + QLatin1String(name);
        };
        double energyNow = SysFiles::number(file("energy_now"));
        double energyFull = SysFiles::number(file("energy_full"));
        double draw = SysFiles::number(file("power_now"));
        if (energyNow < 0) {
            const double volts = SysFiles::number(file("voltage_now"), 0) / 1e6;
            energyNow = SysFiles::number(file("charge_now")) * volts;
            energyFull = SysFiles::number(file("charge_full")) * volts;
            draw = SysFiles::number(file("current_now")) * volts;
        }
        now += std::max(0.0, energyNow);
        full += std::max(0.0, energyFull);
        // Some report the draw as negative while discharging.
        power += std::abs(draw);
        capacity += std::max<qint64>(0, SysFiles::number(file("capacity"), 0));
        const QByteArray status = SysFiles::firstLine(file("status"));
        charging += status == "Charging";
        discharging += status == "Discharging";
        fullCount += status == "Full";
    }
    if (m_batteries.isEmpty()) {
        return;
    }
    m_level = full > 0 ? std::min(100.0, 100.0 * now / full) : capacity / double(m_batteries.size());

    QString state;
    if (charging > 0) {
        state = QStringLiteral("charging");
    } else if (discharging > 0) {
        state = QStringLiteral("discharging");
    } else if (fullCount == m_batteries.size() || m_level >= 99) {
        state = QStringLiteral("full");
    } else {
        state = QStringLiteral("plugged");
    }
    if (state != m_state) {
        m_state = state;
        m_draw.clear();
    }

    m_minutesLeft = -1;
    if (power > 0 && (state == QLatin1String("charging") || state == QLatin1String("discharging"))) {
        m_draw << power;
        if (m_draw.size() > drawSamples) {
            m_draw.removeFirst();
        }
        if (m_draw.size() >= steadyAfter) {
            double average = 0;
            for (double sample : std::as_const(m_draw)) {
                average += sample;
            }
            average /= double(m_draw.size());
            const double energy = state == QLatin1String("charging") ? full - now : now;
            if (average > 0 && energy > 0) {
                m_minutesLeft = int(std::lround(energy / average * 60.0));
            }
        }
    }
    Q_EMIT changed();
}
