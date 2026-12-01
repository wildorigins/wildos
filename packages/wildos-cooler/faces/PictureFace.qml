import QtQuick
import QtQuick.Effects
import "FaceMath.js" as FaceMath

// A picture or animated GIF of the person's own, filling the screen or
// shown whole, with the reading on top if they want it: one temperature
// as Dial sets it, or the CPU's and the GPU's as Pair does, without the
// rings. The picture can be dimmed so the reading stands out.
FaceBase {
    id: face

    property string picture: ""
    // "fill" or "fit".
    property string fit: "fill"
    // "none", "one" or "both".
    property string overlay: "one"
    property bool dim: true
    property bool moving: true

    followsChoice: overlay === "one"
    canPair: false

    readonly property real lead: number("cpuTemp", 54)
    readonly property real cpu: number("cpuTemp", 54)
    readonly property real gpu: number("gpuTemp", 61)

    AnimatedImage {
        width: 640
        height: 640
        source: face.picture
        fillMode: face.fit === "fit" ? Image.PreserveAspectFit : Image.PreserveAspectCrop
        // Decoded at the face's size, however large the file.
        sourceSize.width: 640
        sourceSize.height: 640
        asynchronous: false
        cache: false
        smooth: true
        playing: face.moving
    }

    Rectangle {
        visible: face.dim && face.overlay !== "none"
        width: 640
        height: 640
        color: Qt.rgba(0, 0, 0, 0.4)
    }

    Item {
        id: reading
        visible: face.overlay !== "none"
        width: 640
        height: 640

        layer.enabled: visible
        layer.effect: MultiEffect {
            shadowEnabled: true
            shadowColor: Qt.rgba(0, 0, 0, 0.6)
            shadowBlur: 0.8
            blurMax: 26
        }

        Mark {
            visible: face.showMark
            x: 320 - size / 2
            y: (face.overlay === "both" ? 206 : 196) - size / 2
            size: face.overlay === "both" ? 36 : 38
        }

        BoldNumber {
            visible: face.overlay === "one"
            baseY: 372
            size: 176
            labelSize: 36
            value: FaceMath.digits(face.lead)
            label: face.leadName
        }

        BoldNumber {
            visible: face.overlay === "both"
            cx: 232
            baseY: 362
            size: 112
            labelSize: 32
            value: FaceMath.digits(face.cpu)
            label: qsTr("CPU")
        }

        BoldNumber {
            visible: face.overlay === "both"
            cx: 414
            baseY: 362
            size: 112
            labelSize: 32
            value: FaceMath.digits(face.gpu)
            label: qsTr("GPU")
        }
    }
}
