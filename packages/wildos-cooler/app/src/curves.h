#pragma once

#include "backend.h"
#include "modecurves.h"

#include <algorithm>

// The curves of the three built-in cooling modes, and what the options on
// the Cooling page do to a curve before it goes to the cooler.
namespace Cooler
{
inline Curve builtInCurve(const QString &mode, Channel channel)
{
    Curve curve;
    for (const SpeedPoint &point : modeCurve(mode, channel == Channel::Fans)) {
        curve << CurvePoint{point.temperature, point.percent};
    }
    return curve;
}

// The speed a curve gives at a temperature, on the straight line between
// the points either side.
inline int speedAt(const Curve &curve, int temperature)
{
    if (curve.isEmpty()) {
        return 100;
    }
    if (temperature <= curve.first().temperature) {
        return curve.first().percent;
    }
    for (qsizetype i = 1; i < curve.size(); ++i) {
        const CurvePoint &left = curve.at(i - 1);
        const CurvePoint &right = curve.at(i);
        if (temperature <= right.temperature) {
            const int span = right.temperature - left.temperature;
            return span <= 0 ? right.percent : left.percent + (right.percent - left.percent) * (temperature - left.temperature) / span;
        }
    }
    return curve.last().percent;
}

// "Never slower than": no point of the curve is below the floor.
inline Curve withFloor(Curve curve, int floor)
{
    for (CurvePoint &point : curve) {
        point.percent = std::max(point.percent, floor);
    }
    return curve;
}

// "Stop the fans when cool": nothing below fanStopBelow, then straight onto
// the curve as it was.
inline Curve stoppedWhenCool(const Curve &curve)
{
    if (curve.isEmpty() || curve.first().temperature >= fanStopBelow) {
        return curve;
    }
    Curve stopped{{curve.first().temperature, 0}, {fanStopBelow - 1, 0}, {fanStopBelow, speedAt(curve, fanStopBelow)}};
    for (const CurvePoint &point : curve) {
        if (point.temperature > fanStopBelow) {
            stopped << point;
        }
    }
    return stopped;
}
}
