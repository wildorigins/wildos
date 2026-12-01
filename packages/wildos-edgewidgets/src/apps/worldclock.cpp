#include "worldclock.h"

#include <QDateTime>
#include <QLocale>
#include <QTimeZone>

#include <algorithm>

namespace
{
// Settings' own words for the offset (wildos-settings src/clock.cpp).
QString offsetText(int seconds)
{
    const int minutes = std::abs(seconds) / 60;
    return QStringLiteral("(UTC%1%2:%3)")
        .arg(seconds < 0 ? QLatin1Char('-') : QLatin1Char('+'))
        .arg(minutes / 60, 2, 10, QLatin1Char('0'))
        .arg(minutes % 60, 2, 10, QLatin1Char('0'));
}
}

WorldClock::WorldClock(QObject *parent)
    : QObject(parent)
{
}

QString WorldClock::city(const QString &zoneId) const
{
    QString place = zoneId.section(QLatin1Char('/'), -1);
    place.replace(QLatin1Char('_'), QLatin1Char(' '));
    return place;
}

QVariantList WorldClock::timeZones() const
{
    struct Zone {
        int offset;
        QString id;
        QString text;
    };
    QList<Zone> zones;
    const QDateTime now = QDateTime::currentDateTimeUtc();
    const auto ids = QTimeZone::availableTimeZoneIds();
    for (const QByteArray &raw : ids) {
        const QString id = QString::fromUtf8(raw);
        // The same Region/City names Settings offers; the old aliases are
        // the same zones under names nobody looks for.
        if (!id.contains(QLatin1Char('/')) || id.startsWith(QLatin1String("Etc/")) || id.startsWith(QLatin1String("SystemV/"))) {
            continue;
        }
        const QTimeZone zone(raw);
        const int offset = zone.offsetFromUtc(now);
        const QString region = id.section(QLatin1Char('/'), 0, 0);
        zones.append({offset, id, QStringLiteral("%1 %2, %3").arg(offsetText(offset), city(id), region)});
    }
    std::sort(zones.begin(), zones.end(), [](const Zone &a, const Zone &b) {
        return a.offset != b.offset ? a.offset < b.offset : a.text < b.text;
    });
    QVariantList list;
    for (const Zone &zone : std::as_const(zones)) {
        list.append(QVariantMap{{QStringLiteral("value"), zone.id}, {QStringLiteral("text"), zone.text}, {QStringLiteral("city"), city(zone.id)}});
    }
    return list;
}

QString WorldClock::timeIn(const QString &zoneId, const QString &format) const
{
    const QTimeZone zone(zoneId.toUtf8());
    if (!zone.isValid()) {
        return {};
    }
    const QDateTime there = QDateTime::currentDateTime().toTimeZone(zone);
    return QLocale().toString(there.time(), format.isEmpty() ? QLocale().timeFormat(QLocale::ShortFormat) : format);
}

int WorldClock::dayOffset(const QString &zoneId) const
{
    const QTimeZone zone(zoneId.toUtf8());
    if (!zone.isValid()) {
        return 0;
    }
    const QDateTime here = QDateTime::currentDateTime();
    const qint64 days = here.date().daysTo(here.toTimeZone(zone).date());
    return int(std::clamp<qint64>(days, -1, 1));
}
