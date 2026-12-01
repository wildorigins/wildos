#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantList>

// The Clock widget's other cities. QML's Date only knows this PC's own
// zone, so the time elsewhere is worked out here.
class WorldClock : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit WorldClock(QObject *parent = nullptr);

    // Every zone as { value: "Asia/Tokyo", text: "(UTC+09:00) Tokyo, Asia",
    // city: "Tokyo" }, in the order and words of Settings > Time and
    // language > Date and time, so a city is found the same way in both.
    Q_INVOKABLE QVariantList timeZones() const;
    // "Tokyo" from "Asia/Tokyo"; "Ho Chi Minh" from "Asia/Ho_Chi_Minh".
    Q_INVOKABLE QString city(const QString &zoneId) const;
    // The time in that zone now, in a Qt time format (WildOS.UI's
    // TimeFormat.shortFormat, so the 12 or 24-hour choice holds).
    Q_INVOKABLE QString timeIn(const QString &zoneId, const QString &format) const;
    // -1, 0 or 1: that zone's date is yesterday, today or tomorrow here.
    Q_INVOKABLE int dayOffset(const QString &zoneId) const;
};
