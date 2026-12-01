import QtQuick

// A line of text placed by its middle, as the new faces' design places its
// smaller lines and clocks. For Albert Sans the middle of the em box is
// 0.2917 of the size above the baseline, measured in the browser the
// design was drawn in.
FaceText {
    property real midY: 0

    baseY: midY + size * 0.2917
}
