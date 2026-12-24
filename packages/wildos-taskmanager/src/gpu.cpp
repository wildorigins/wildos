#include "gpu.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>

namespace
{
QByteArray readFile(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

qint64 readLong(const QString &path)
{
    return readFile(path).trimmed().toLongLong();
}

double readDouble(const QString &path)
{
    return readFile(path).trimmed().toDouble();
}

// The clock the card is running at now, from pp_dpm_sclk: the line whose
// level carries the "*" marker. "1: 2987Mhz *" reads 2987. While the card is
// asleep the driver marks a sleep level ("S: 0Mhz *") or a 0/garbled line, so
// a non-positive figure is skipped; if no real level is marked the card is
// idle and its lowest DPM level ("0: 500Mhz") is reported instead of 0, so an
// idle card shows a clock rather than "Unknown".
double currentClock(const QString &path)
{
    double lowest = 0;
    for (const QByteArray &line : readFile(path).split('\n')) {
        const QString text = QString::fromUtf8(line).trimmed();
        const auto match = QRegularExpression(QStringLiteral("([0-9]+)\\s*Mhz")).match(text);
        if (!match.hasMatch()) {
            continue;
        }
        const double mhz = match.captured(1).toDouble();
        if (mhz <= 0) {
            continue;
        }
        if (text.endsWith(QLatin1Char('*'))) {
            return mhz;
        }
        if (lowest == 0 || mhz < lowest) {
            lowest = mhz;
        }
    }
    return lowest;
}
}

GpuReader::GpuReader(const QString &card, const QString &slot)
    : m_card(card)
    , m_slot(slot)
{
}

QString GpuReader::hwmon() const
{
    if (m_hwmonFound) {
        return m_hwmon;
    }
    const auto chips = QDir(QStringLiteral("/sys/class/hwmon")).entryList({QStringLiteral("hwmon*")}, QDir::Dirs | QDir::System);
    for (const QString &chip : chips) {
        const QString device = QStringLiteral("/sys/class/hwmon/") + chip + QStringLiteral("/device");
        // The chip's device symlink resolves to its PCI slot, which is the
        // card's own slot; a chip on another card or on the CPU differs.
        const QString slot = QFileInfo(device).symLinkTarget().section(QLatin1Char('/'), -1);
        if (slot == m_slot) {
            m_hwmon = QStringLiteral("/sys/class/hwmon/") + chip;
            m_hwmonFound = true;
            return m_hwmon;
        }
    }
    m_hwmonFound = true;
    return {};
}

GpuReader::Reading GpuReader::read()
{
    Reading out;
    const QString card = QStringLiteral("/sys/class/drm/") + m_card + QStringLiteral("/device");
    // The card's own figures from the DRM layer. A card that is not there, or
    // whose driver gives no busy figure (radeon), stays unknown.
    const qint64 busy = readLong(card + QStringLiteral("/gpu_busy_percent"));
    if (busy >= 0) {
        out.valid = true;
        out.usage = qBound(0.0, double(busy), 100.0);
    }
    const qint64 used = readLong(card + QStringLiteral("/mem_info_vram_used"));
    const qint64 total = readLong(card + QStringLiteral("/mem_info_vram_total"));
    if (used >= 0 && total > 0) {
        out.usedVram = used;
        out.totalVram = total;
    }
    out.clock = currentClock(card + QStringLiteral("/pp_dpm_sclk"));

    // The chip's figures: temperature and power. power1_input is the instant
    // reading; some cards carry only power1_average, so that is the fallback.
    const QString chip = hwmon();
    if (!chip.isEmpty()) {
        const double temp = readDouble(chip + QStringLiteral("/temp1_input"));
        if (temp > 0) {
            out.temperature = temp / 1000.0;
        }
        double power = readDouble(chip + QStringLiteral("/power1_input"));
        if (power <= 0) {
            power = readDouble(chip + QStringLiteral("/power1_average"));
        }
        if (power > 0) {
            out.power = power / 1000000.0;
        }
    }
    return out;
}
