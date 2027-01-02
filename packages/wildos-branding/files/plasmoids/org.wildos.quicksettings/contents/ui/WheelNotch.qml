import QtQuick

// Turns a high-resolution wheel's fractional angleDelta into whole notches
// of 120 units. Reversing direction drops whatever part of the last notch
// was left over.
QtObject {
    id: notch

    property real travel: 0

    function take(angle: real): int {
        if (angle === 0) {
            return 0;
        }
        if (notch.travel * angle < 0) {
            notch.travel = 0;
        }
        notch.travel += angle;
        const whole = Math.trunc(notch.travel / 120);
        if (whole !== 0) {
            notch.travel -= whole * 120;
        }
        return whole;
    }
}
