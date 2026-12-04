import QtQuick
import QtQuick.Templates as T

// A slim bar that only shows while scrolling or hovered, like Windows 11:
// a 3px thumb that widens to 6px once the pointer rests on it for a moment
// (Style.expandDelay), so passing over it leaves it thin. From wildos-files
// and wildos-store ThinScrollBar (the plasmoid copies stay 4px and never
// widen). Attach it as `ScrollBar.vertical: UI.ScrollBar {}`.
T.ScrollBar {
    id: control

    // Wide while held, and after the pointer has rested on it.
    property bool wide: false

    implicitWidth: orientation === Qt.Vertical ? 10 : 100
    implicitHeight: orientation === Qt.Horizontal ? 10 : 100
    padding: 2
    minimumSize: 0.08
    policy: T.ScrollBar.AsNeeded
    visible: policy === T.ScrollBar.AlwaysOn || size < 1

    onPressedChanged: wide = pressed || hovered && wide
    onHoveredChanged: if (!hovered && !pressed) wide = false

    Timer {
        interval: Style.expandDelay
        running: control.hovered && !control.wide
        onTriggered: control.wide = true
    }

    // Drawn at its full 6px and narrowed by a scale towards the outer edge,
    // so widening moves no layout and only changes a transform.
    contentItem: Rectangle {
        id: thumb
        readonly property bool vertical: control.orientation === Qt.Vertical
        implicitWidth: vertical ? 6 : 100
        implicitHeight: vertical ? 100 : 6
        radius: Math.min(width, height) / 2
        color: control.pressed ? Style.scrollThumbPressed : Style.scrollThumb
        opacity: control.policy === T.ScrollBar.AlwaysOn || control.active || control.hovered ? 1 : 0
        Behavior on opacity {
            id: fade
            NumberAnimation {
                duration: Style.motionNormal
                easing.type: fade.targetValue > 0 ? Easing.BezierSpline : Style.easeExit
                easing.bezierCurve: Style.easeOutCurve
            }
        }
        transform: Scale {
            readonly property real across: control.wide ? 1 : 0.5
            origin.x: thumb.vertical ? thumb.width : 0
            origin.y: thumb.vertical ? 0 : thumb.height
            xScale: thumb.vertical ? across : 1
            yScale: thumb.vertical ? 1 : across
            Behavior on xScale {
                NumberAnimation { duration: Style.motionFast; easing: Style.easeOut }
            }
            Behavior on yScale {
                NumberAnimation { duration: Style.motionFast; easing: Style.easeOut }
            }
        }
    }
}
