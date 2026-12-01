import QtQuick
import "FaceMath.js" as FaceMath

// One thick ring, open at the bottom, filled to the temperature, with the
// number heavy in the middle.
FaceBase {
    id: face

    readonly property real lead: number("cpuTemp", 54)
    readonly property bool isHot: hot(lead)
    readonly property real start: Math.PI * 2 * 0.38
    readonly property real sweep: Math.PI * 2 * 0.74

    RingArc {
        radius: 246
        thickness: 44
        from: face.start
        to: face.start + face.sweep
        colour: Qt.rgba(1, 1, 1, 0.09)
    }

    RingArc {
        radius: 246
        thickness: 44
        from: face.start
        to: face.start + face.sweep * face.filled(face.lead)
        blended: true
        gradientAt: face.start - 0.2
        reach: 0.74
        start: face.isHot ? face.hotFrom : face.ringFrom
        end: face.isHot ? face.hotTo : face.ringTo
    }

    Mark {
        visible: face.showMark
        x: 320 - size / 2
        y: 196 - size / 2
        size: 38
    }

    BoldReading {
        baseY: 372
        size: 176
        labelSize: 36
        value: FaceMath.digits(face.lead)
        label: face.leadName
        pair: face.pairValue
    }
}
