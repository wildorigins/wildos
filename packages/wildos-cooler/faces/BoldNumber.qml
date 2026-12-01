import QtQuick

// The new faces' reading: one heavy number with a small degree sign at its
// top right and a short label under it. `baseY` is the number's baseline.
// With no value the number and its sign are left off and the label stays.
Item {
    id: reading

    property string value: ""
    property string label: ""
    property real cx: 320
    property real baseY: 0
    property real size: 176
    property real labelSize: 30
    property bool degree: true
    property color colour: "#ffffff"
    property color labelColour: Qt.rgba(1, 1, 1, 0.86)

    readonly property real numberWidth: metrics.advanceWidth

    TextMetrics {
        id: metrics
        font: number.font
        text: reading.value
    }

    FaceText {
        id: number
        cx: reading.cx
        baseY: reading.baseY
        size: reading.size
        font.weight: 700
        color: reading.colour
        text: reading.value
    }

    FaceText {
        visible: reading.degree && reading.value !== ""
        centred: false
        cx: reading.cx + reading.numberWidth / 2 + reading.size * 0.03
        baseY: reading.baseY - reading.size * 0.47
        size: reading.size * 0.32
        font.weight: 500
        color: reading.colour
        text: "°"
    }

    MidText {
        visible: reading.label !== ""
        cx: reading.cx
        midY: reading.baseY + reading.size * 0.2 + reading.labelSize * 0.5
        size: reading.labelSize
        font.weight: 700
        color: reading.labelColour
        text: reading.label
    }
}
