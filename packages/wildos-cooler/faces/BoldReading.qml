import QtQuick

// A new face's main reading: the lead temperature with its name under it,
// or, with both temperatures on (FaceBase.paired), the CPU's and the GPU's
// side by side at Pair's size, each named, centred where the one stood.
Item {
    id: reading

    property string value: ""
    property string label: ""
    property string pair: ""
    property real cx: 320
    property real baseY: 0
    property real size: 176
    property real labelSize: 36
    property color colour: "#ffffff"

    readonly property bool paired: pair !== ""
    // At Dial's size this is Pair's: 112 with labels at 32, 91 either side.
    readonly property real pairSize: size * 0.64
    readonly property real pairStep: pairSize * 0.8125

    BoldNumber {
        visible: !reading.paired
        value: reading.value
        label: reading.label
        cx: reading.cx
        baseY: reading.baseY
        size: reading.size
        labelSize: reading.labelSize
        colour: reading.colour
    }

    Repeater {
        model: reading.paired ? [[reading.value, qsTr("CPU")], [reading.pair, qsTr("GPU")]] : []

        BoldNumber {
            required property var modelData
            required property int index
            value: modelData[0]
            label: modelData[1]
            cx: reading.cx + (index === 0 ? -reading.pairStep : reading.pairStep)
            baseY: reading.baseY - (reading.size - reading.pairSize) * 0.16
            size: reading.pairSize
            labelSize: reading.labelSize * 0.89
            colour: reading.colour
        }
    }
}
