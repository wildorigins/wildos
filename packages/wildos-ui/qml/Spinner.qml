import QtQuick
import QtQuick.Shapes

// A small indeterminate ring for buttons and rows that are working, drawn
// as WinUI's ProgressRing: an arc that grows and shrinks as it turns. With
// reduced motion it keeps turning at a fixed length, since a ring that
// stops would read as stuck.
Item {
    id: spinner

    property real size: 16
    property color color: Style.accent
    // A hidden or minimised window still counts its items as visible, so a
    // spinner in a prompt that is not on screen would keep the animation
    // timer waking its process about 75 times a second.
    property bool running: visible && Window.visibility !== Window.Hidden
        && Window.visibility !== Window.Minimized

    // 0 to 1 over one cycle. The arc's head runs ahead for the first half
    // and its tail catches up in the second, while the whole ring turns
    // 460 degrees; with the tail's 260 that comes to two full turns, so
    // each cycle starts exactly where the last one ended.
    property real phase: 0
    readonly property real shortest: 10
    readonly property real longest: 270

    function ease(t: real): real {
        return t < 0.5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2;
    }
    readonly property real grown: phase < 0.5 ? ease(phase * 2) : 1
    readonly property real caught: phase < 0.5 ? 0 : ease((phase - 0.5) * 2)
    readonly property real sweep: Style.reducedMotion ? longest : shortest + (longest - shortest) * (grown - caught)
    readonly property real start: Style.reducedMotion ? 360 * phase : 460 * phase + (longest - shortest) * caught

    implicitWidth: size
    implicitHeight: size

    NumberAnimation on phase {
        running: spinner.running
        from: 0
        to: 1
        duration: Style.busyCycle
        loops: Animation.Infinite
    }

    Shape {
        anchors.fill: parent
        preferredRendererType: Shape.CurveRenderer

        ShapePath {
            strokeColor: spinner.color
            strokeWidth: Math.max(1.5, spinner.size / 9)
            fillColor: "transparent"
            capStyle: ShapePath.RoundCap
            PathAngleArc {
                centerX: spinner.size / 2
                centerY: spinner.size / 2
                radiusX: spinner.size / 2 - 1.5
                radiusY: spinner.size / 2 - 1.5
                startAngle: spinner.start - 90
                sweepAngle: spinner.sweep
            }
        }
    }
}
