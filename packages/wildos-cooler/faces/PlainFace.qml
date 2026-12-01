import QtQuick
import "FaceMath.js" as FaceMath

// Nothing but the number, as large as it goes, the mark soft above it.
FaceBase {
    id: face

    readonly property real lead: number("cpuTemp", 54)

    Mark {
        visible: face.showMark
        x: 320 - size / 2
        y: 132 - size / 2
        size: 40
        colour: Qt.rgba(1, 1, 1, 0.62)
    }

    BoldReading {
        baseY: 400
        size: 280
        labelSize: 38
        value: FaceMath.digits(face.lead)
        label: face.leadName
        pair: face.pairValue
    }
}
