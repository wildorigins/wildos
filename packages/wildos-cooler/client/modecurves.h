#pragma once

#include "coolerclient.h"

#include <algorithm>

// The curves of the three built-in cooling modes, shared by the app and by
// wildos-cooler-faces, which runs one while a game is on.
namespace Cooler
{
// Balanced is the curve board 10.10 draws; Quiet and Performance are the
// same shape moved later and earlier.
inline SpeedCurve modeCurve(const QString &mode, bool fans)
{
    if (mode == QLatin1String("quiet")) {
        return fans ? SpeedCurve{{20, 20}, {32, 25}, {40, 35}, {48, 55}, {55, 100}, {60, 100}}
                    : SpeedCurve{{20, 50}, {32, 55}, {40, 65}, {48, 80}, {55, 100}, {60, 100}};
    }
    if (mode == QLatin1String("performance")) {
        return fans ? SpeedCurve{{20, 35}, {28, 45}, {34, 65}, {40, 85}, {46, 100}, {60, 100}}
                    : SpeedCurve{{20, 70}, {28, 80}, {34, 90}, {40, 100}, {46, 100}, {60, 100}};
    }
    return fans ? SpeedCurve{{20, 25}, {30, 30}, {38, 45}, {46, 70}, {52, 100}, {60, 100}}
                : SpeedCurve{{20, 60}, {30, 65}, {38, 75}, {46, 90}, {52, 100}, {60, 100}};
}

inline SpeedCurve withFloor(SpeedCurve curve, int floor)
{
    for (SpeedPoint &point : curve) {
        point.percent = std::max(point.percent, floor);
    }
    return curve;
}
}
