import QtQuick
import WildOS.UI as UI

// The bar a copy's start and end are chosen on: the part that is kept in
// the accent between two handles, and a line where the picture is now. A
// handle being dragged, or moved with the arrow keys, shows its place in
// the video.
Item {
    id: bar

    property real duration: 0
    property real start: 0
    property real end: 0
    property real position: 0
    // The shortest copy, in seconds.
    readonly property real least: Math.min(0.5, duration)
    readonly property real grip: 14

    // Someone moved a handle, or picked a place between them.
    signal startMoved(real seconds)
    signal endMoved(real seconds)
    signal seekRequested(real seconds)

    implicitHeight: 44

    function placeOf(seconds) {
        return grip + (duration > 0 ? Math.max(0, Math.min(1, seconds / duration)) : 0) * rail.width;
    }
    function timeAt(x) {
        return duration > 0 ? Math.max(0, Math.min(1, (x - grip) / rail.width)) * duration : 0;
    }
    function moveStart(seconds) {
        startMoved(Math.max(0, Math.min(end - least, seconds)));
    }
    function moveEnd(seconds) {
        endMoved(Math.min(duration, Math.max(start + least, seconds)));
    }

    Rectangle {
        id: rail
        x: bar.grip
        y: 4
        width: parent.width - 2 * bar.grip
        height: parent.height - 8
        radius: UI.Style.radiusXs
        color: UI.Style.surfaceTrack
    }

    MouseArea {
        anchors.fill: rail
        cursorShape: Qt.PointingHandCursor
        preventStealing: true
        onPressed: event => bar.seekRequested(bar.timeAt(event.x + bar.grip))
        onPositionChanged: event => bar.seekRequested(bar.timeAt(event.x + bar.grip))
    }

    Rectangle {
        x: bar.placeOf(bar.start)
        y: rail.y
        width: bar.placeOf(bar.end) - x
        height: rail.height
        color: UI.Style.accentSelected
        border.width: 2
        border.color: UI.Style.accent
    }

    Rectangle {
        visible: bar.duration > 0
        x: Math.round(bar.placeOf(bar.position)) - 1
        y: 0
        width: 2
        height: parent.height
        radius: 1
        color: UI.Style.inkStrong
    }

    component Handle: Rectangle {
        id: handle

        property bool first: false
        readonly property real seconds: first ? bar.start : bar.end

        function move(to) {
            if (first) {
                bar.moveStart(to);
            } else {
                bar.moveEnd(to);
            }
        }

        x: bar.placeOf(seconds) - (first ? width : 0)
        y: rail.y
        width: bar.grip
        height: rail.height
        topLeftRadius: first ? UI.Style.radiusXs : 0
        bottomLeftRadius: topLeftRadius
        topRightRadius: first ? 0 : UI.Style.radiusXs
        bottomRightRadius: topRightRadius
        color: mouse.pressed ? UI.Style.accentPressed : mouse.containsMouse ? UI.Style.accentHover : UI.Style.accent
        activeFocusOnTab: true
        Accessible.role: Accessible.Slider
        Accessible.focusable: true
        Accessible.name: (first ? qsTr("Start, %1") : qsTr("End, %1")).arg(VideosStyle.fine(seconds))
        Accessible.onIncreaseAction: move(seconds + 0.1)
        Accessible.onDecreaseAction: move(seconds - 0.1)

        Keys.onPressed: event => {
            const step = event.modifiers & Qt.ShiftModifier ? 1 : 0.1;
            if (event.key === Qt.Key_Left) {
                move(seconds - step);
            } else if (event.key === Qt.Key_Right) {
                move(seconds + step);
            } else if (event.key === Qt.Key_PageDown) {
                move(seconds - 10);
            } else if (event.key === Qt.Key_PageUp) {
                move(seconds + 10);
            } else if (event.key === Qt.Key_Home) {
                move(0);
            } else if (event.key === Qt.Key_End) {
                move(bar.duration);
            } else {
                return;
            }
            event.accepted = true;
        }

        Rectangle {
            anchors.centerIn: parent
            width: 2
            height: 14
            radius: 1
            color: UI.Style.textOnAccent
        }

        UI.FocusRing {
            visible: handle.activeFocus && !mouse.byMouse
            targetRadius: UI.Style.radiusXs
        }

        MouseArea {
            id: mouse
            property bool byMouse: false
            property real held: 0
            anchors.fill: parent
            anchors.margins: -5
            hoverEnabled: true
            cursorShape: Qt.SizeHorCursor
            preventStealing: true
            onPressed: event => {
                byMouse = true;
                handle.forceActiveFocus();
                held = mapToItem(bar, event.x, 0).x - bar.placeOf(handle.seconds);
            }
            onPositionChanged: event => {
                if (pressed) {
                    handle.move(bar.timeAt(mapToItem(bar, event.x, 0).x - held));
                }
            }
        }
        Keys.onReleased: mouse.byMouse = false
        onActiveFocusChanged: if (!activeFocus) mouse.byMouse = false

        Rectangle {
            visible: mouse.pressed || handle.activeFocus
            x: Math.round(Math.max(-handle.x, Math.min(bar.width - width - handle.x, (handle.width - width) / 2)))
            y: -height - 8
            width: label.implicitWidth + 18
            height: label.implicitHeight + 10
            radius: UI.Style.radiusXs
            color: VideosStyle.tipGlass
            border.width: 1
            border.color: VideosStyle.tipEdge

            UI.Label {
                id: label
                anchors.centerIn: parent
                size: 12
                color: VideosStyle.overPicture
                text: VideosStyle.fine(handle.seconds)
            }
        }
    }

    Handle { first: true }
    Handle {}
}
