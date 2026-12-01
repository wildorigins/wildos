import QtQuick
import "FaceMath.js" as FaceMath

// The CPU and the GPU at once: a thick arc down each side, filled to its
// temperature, and the two numbers between them.
FaceBase {
    id: face

    followsChoice: false

    readonly property real cpu: number("cpuTemp", 54)
    readonly property real gpu: number("gpuTemp", 61)
    readonly property real span: Math.PI * 2 * 0.2

    Repeater {
        // Middle of the arc, temperature, colour.
        model: [
            [Math.PI, face.cpu, face.hot(face.cpu) ? face.hotTo : face.ringFrom],
            [0, face.gpu, face.hot(face.gpu) ? face.hotTo : face.ringTo]
        ]

        Item {
            required property var modelData
            width: 640
            height: 640

            RingArc {
                radius: 246
                thickness: 44
                from: modelData[0] - face.span / 2
                to: modelData[0] + face.span / 2
                colour: Qt.rgba(1, 1, 1, 0.09)
            }

            RingArc {
                radius: 246
                thickness: 44
                from: modelData[0] + face.span / 2 - face.span * face.filled(modelData[1])
                to: modelData[0] + face.span / 2
                colour: modelData[2]
            }
        }
    }

    Mark {
        visible: face.showMark
        x: 320 - size / 2
        y: 206 - size / 2
        size: 36
    }

    BoldNumber {
        cx: 232
        baseY: 362
        size: 112
        labelSize: 32
        value: FaceMath.digits(face.cpu)
        label: qsTr("CPU")
    }

    BoldNumber {
        cx: 414
        baseY: 362
        size: 112
        labelSize: 32
        value: FaceMath.digits(face.gpu)
        label: qsTr("GPU")
    }
}
