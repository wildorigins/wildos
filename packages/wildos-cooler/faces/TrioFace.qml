import QtQuick
import "FaceMath.js" as FaceMath

// The thin ring with a knob at the temperature, the lead number large on
// the left, and the other temperature and the liquid's stacked on the
// right of a divider. With both temperatures on, the CPU leads and the GPU
// is the first of the two on the right.
FaceBase {
    id: face

    followsChoice: choice !== "both"

    readonly property real lead: number("cpuTemp", 54)
    readonly property real other: number("gpuTemp", 61)
    readonly property real liquid: number("liquidTemp", 34)
    readonly property bool isHot: hot(lead)
    readonly property real start: Math.PI * 2 * (0.375 - 0.04)
    readonly property real sweep: Math.PI * 2 * 0.83
    readonly property real knobAt: start + sweep * filled(lead)

    RingArc {
        radius: 268
        thickness: 10
        from: face.start
        to: face.start + face.sweep
        colour: Qt.rgba(1, 1, 1, 0.14)
    }

    RingArc {
        radius: 268
        thickness: 10
        from: face.start
        to: face.knobAt
        blended: true
        gradientAt: face.start - 0.05
        reach: 0.83
        start: face.isHot ? face.hotFrom : face.ringFrom
        end: face.isHot ? face.hotTo : face.ringTo
    }

    Rectangle {
        x: 320 + 268 * Math.cos(face.knobAt) - width / 2
        y: 320 + 268 * Math.sin(face.knobAt) - height / 2
        width: 40
        height: 40
        radius: 20
        color: face.isHot ? face.hotTo : face.ringFrom
        border.width: 6
        border.color: "#000000"
    }

    Mark {
        visible: face.showMark
        x: 320 - size / 2
        y: 150 - size / 2
        size: 40
    }

    BoldNumber {
        cx: 238
        baseY: 366
        size: 176
        labelSize: 32
        value: FaceMath.digits(face.lead)
        label: face.leadName
    }

    Rectangle {
        x: 366.5
        y: 226
        width: 3
        height: 190
        color: Qt.rgba(1, 1, 1, 0.14)
    }

    BoldNumber {
        cx: 444
        baseY: 296
        size: 74
        labelSize: 22
        value: FaceMath.digits(face.other)
        label: face.otherName
    }

    BoldNumber {
        cx: 444
        baseY: 392
        size: 74
        labelSize: 22
        value: FaceMath.digits(face.liquid)
        label: qsTr("Liquid")
    }
}
