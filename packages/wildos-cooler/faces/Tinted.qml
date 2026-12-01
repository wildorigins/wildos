import QtQuick

// Its children drawn in white and painted through a left to right blend,
// for a line or a number that runs from one colour to another. `first`
// and `last` are where the blend starts and ends, in board units.
Item {
    id: tinted

    property color from: "#ffffff"
    property color to: "#ffffff"
    property real first: 0
    property real last: width

    width: 640
    height: 640

    layer.enabled: true
    layer.smooth: true
    layer.effect: ShaderEffect {
        property color from: tinted.from
        property color to: tinted.to
        property real first: tinted.first / Math.max(1, tinted.width)
        property real last: tinted.last / Math.max(1, tinted.width)
        fragmentShader: Qt.resolvedUrl("shaders/tint.frag.qsb")
    }
}
