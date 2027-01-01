pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Effects

// A phone drawn to scale, with whatever is put in it on its screen.
Item {
    id: frame

    property real zoom: Metrics.smallScale
    property real screenWidth: Metrics.phoneWidth * zoom
    property real screenHeight: Metrics.phoneHeight * zoom
    readonly property real border: 8 * zoom
    readonly property real cornerRadius: 42 * zoom
    // Cuts a picture to the screen's round corners. Words alone stay sharper
    // without it.
    property bool cut: false
    default property alias content: screen.data

    implicitWidth: screenWidth + 2 * border
    implicitHeight: screenHeight + 2 * border

    Rectangle {
        anchors.fill: parent
        radius: frame.cornerRadius + frame.border
        color: "#08090b"
        border.width: 1
        border.color: Qt.rgba(1, 1, 1, 0.45)
    }

    Rectangle {
        id: screen
        x: frame.border
        y: frame.border
        width: frame.screenWidth
        height: frame.screenHeight
        radius: frame.cornerRadius
        color: "#0e0f13"
        layer.enabled: frame.cut
        layer.smooth: true
        layer.effect: MultiEffect {
            maskEnabled: true
            maskSource: shape
            maskThresholdMin: 0.5
            maskSpreadAtMin: 1
        }
    }

    Rectangle {
        id: shape
        width: screen.width
        height: screen.height
        radius: screen.radius
        visible: false
        layer.enabled: frame.cut
    }
}
