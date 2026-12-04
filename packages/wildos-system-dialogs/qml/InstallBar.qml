import QtQuick
import WildOS.UI as UI

// The card's bar: 4 px, the accent while it works and sand while it waits
// for you. Below 0 it cannot say how far along it is, and a short piece
// sweeps across instead.
Item {
    id: bar

    property real value: 0
    property bool waiting: false

    readonly property color fill: waiting ? InstallInk.sand : UI.Style.accent

    implicitHeight: 4
    clip: true

    Rectangle {
        anchors.fill: parent
        radius: 2
        color: InstallInk.track
    }

    Rectangle {
        visible: bar.value >= 0
        width: Math.max(0, Math.min(1, bar.value)) * bar.width
        height: parent.height
        radius: 2
        color: bar.fill
        Behavior on width {
            NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
    }

    Rectangle {
        id: sweep
        visible: bar.value < 0
        width: bar.width * 0.3
        height: parent.height
        radius: 2
        color: bar.fill

        NumberAnimation on x {
            running: sweep.visible && bar.Window.visibility !== Window.Hidden
            from: -sweep.width
            to: bar.width
            duration: UI.Style.busyCycle
            loops: Animation.Infinite
            easing.type: Easing.InOutQuad
        }
    }
}
