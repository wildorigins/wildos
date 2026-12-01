import QtQuick
import "FaceMath.js" as FaceMath

// The CPU's load: a heavy percentage over a bar for each core, the first
// half in the ring's first colour and the rest in its second.
FaceBase {
    id: face

    followsChoice: false

    readonly property var coreLoads: list("coreLoads", [20, 35, 12, 60, 8, 22, 40, 15])
    readonly property real cpuLoad: number("cpuLoad", coreLoads.length
                                           ? coreLoads.reduce((a, b) => a + b, 0) / coreLoads.length : 23)
    // The model's eight bars are 18 wide and 33 apart. More cores share the
    // same width, each bar and gap narrower.
    readonly property int cores: coreLoads.length
    readonly property real pitch: cores > 1 ? Math.min(33, 231 / (cores - 1)) : 33
    readonly property real barWidth: pitch * 18 / 33
    readonly property real firstX: 320 - (pitch * (cores - 1) + barWidth) / 2

    Mark {
        visible: face.showMark
        x: 320 - size / 2
        y: 112 - size / 2
        size: 36
        colour: Qt.rgba(1, 1, 1, 0.62)
    }

    TextMetrics {
        id: loadMetrics
        font.family: "Albert Sans"
        font.pixelSize: 168
        font.weight: 700
        text: FaceMath.digits(face.cpuLoad)
    }

    FaceText {
        baseY: 300
        size: 168
        font.weight: 700
        text: FaceMath.digits(face.cpuLoad)
    }

    FaceText {
        visible: face.has(face.cpuLoad)
        centred: false
        cx: 320 + loadMetrics.advanceWidth / 2 + 6
        baseY: 300
        size: 60
        font.weight: 500
        color: Qt.rgba(1, 1, 1, 0.62)
        text: "%"
    }

    MidText {
        midY: 348
        size: 28
        font.weight: 600
        color: Qt.rgba(1, 1, 1, 0.62)
        text: qsTr("CPU load")
    }

    Repeater {
        model: face.cores

        Item {
            required property int index
            readonly property real share: FaceMath.clamp(face.coreLoads[index] / 100, 0, 1)
            readonly property real barHeight: 18 + share * 100

            x: face.firstX + face.pitch * index
            y: 400
            width: face.barWidth
            height: 120

            Rectangle {
                anchors.fill: parent
                radius: Math.min(9, width / 2)
                color: Qt.rgba(1, 1, 1, 0.14)
            }

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: parent.barHeight
                radius: Math.min(9, width / 2, height / 2)
                color: index < face.cores / 2 ? face.ringFrom : face.ringTo
            }
        }
    }
}
