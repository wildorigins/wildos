import QtQuick
import WildOS.UI as UI

// The frame a copy is cropped with, over the whole picture: what goes is
// dimmed, the edges and corners are dragged, and the inside moves the frame.
// `area` is the part that stays, in parts of the picture (0, 0, 1, 1 is all
// of it). With `ratio` above 0 the frame keeps that shape.
Item {
    id: frame

    property rect area: Qt.rect(0, 0, 1, 1)
    // Width to height, as the eye sees it.
    property real ratio: 0
    // The picture's own.
    property real pictureRatio: 16 / 9
    readonly property bool whole: area.width > 0.9985 && area.height > 0.9985
    // The smallest side, in parts of the picture.
    readonly property real least: 0.05
    // The same shape measured in parts of the picture.
    readonly property real partRatio: ratio > 0 ? ratio / pictureRatio : 0

    // The largest frame of the shape, around the middle of the last one.
    function fit() {
        if (partRatio <= 0) {
            return;
        }
        const w = Math.min(1, partRatio);
        const h = w / partRatio;
        const cx = area.x + area.width / 2;
        const cy = area.y + area.height / 2;
        area = Qt.rect(clamp(cx - w / 2, 0, 1 - w), clamp(cy - h / 2, 0, 1 - h), w, h);
    }
    function clamp(value, low, high) {
        return Math.max(low, Math.min(Math.max(low, high), value));
    }
    function moveTo(x, y) {
        area = Qt.rect(clamp(x, 0, 1 - area.width), clamp(y, 0, 1 - area.height), area.width, area.height);
    }
    // Moves the sides named by `h` and `v` (-1 left or top, 1 right or
    // bottom, 0 neither) of `from` by that much; the opposite ones stay.
    function resize(from, h, v, dx, dy) {
        let l = from.x;
        let t = from.y;
        let r = from.x + from.width;
        let b = from.y + from.height;
        if (h < 0) l = clamp(l + dx, 0, r - least);
        if (h > 0) r = clamp(r + dx, l + least, 1);
        if (v < 0) t = clamp(t + dy, 0, b - least);
        if (v > 0) b = clamp(b + dy, t + least, 1);
        if (partRatio > 0) {
            // An edge on its own takes the other side with it around the
            // middle; a corner follows whichever way was pulled further.
            const cx = from.x + from.width / 2;
            const cy = from.y + from.height / 2;
            let w = h === 0 ? (b - t) * partRatio : v === 0 ? r - l : Math.max(r - l, (b - t) * partRatio);
            const roomX = h < 0 ? from.x + from.width : h > 0 ? 1 - from.x : 2 * Math.min(cx, 1 - cx);
            const roomY = v < 0 ? from.y + from.height : v > 0 ? 1 - from.y : 2 * Math.min(cy, 1 - cy);
            w = Math.min(Math.max(w, least, least * partRatio), roomX, roomY * partRatio);
            const tall = w / partRatio;
            l = h < 0 ? from.x + from.width - w : h > 0 ? from.x : cx - w / 2;
            t = v < 0 ? from.y + from.height - tall : v > 0 ? from.y : cy - tall / 2;
            r = l + w;
            b = t + tall;
        }
        area = Qt.rect(l, t, r - l, b - t);
    }

    readonly property color dim: Qt.rgba(0, 0, 0, 0.6)

    Rectangle { width: parent.width; height: box.y; color: frame.dim }
    Rectangle { y: box.y + box.height; width: parent.width; height: parent.height - y; color: frame.dim }
    Rectangle { y: box.y; width: box.x; height: box.height; color: frame.dim }
    Rectangle { x: box.x + box.width; y: box.y; width: parent.width - x; height: box.height; color: frame.dim }

    Item {
        id: box
        x: Math.round(frame.area.x * frame.width)
        y: Math.round(frame.area.y * frame.height)
        width: Math.round((frame.area.x + frame.area.width) * frame.width) - x
        height: Math.round((frame.area.y + frame.area.height) * frame.height) - y
        activeFocusOnTab: true
        Accessible.role: Accessible.Grouping
        Accessible.focusable: true
        Accessible.name: qsTr("Crop frame")
        Accessible.description: qsTr("The arrow keys move it. With Shift they change its size.")

        Keys.onPressed: event => {
            const step = 0.01;
            const dx = event.key === Qt.Key_Left ? -step : event.key === Qt.Key_Right ? step : 0;
            const dy = event.key === Qt.Key_Up ? -step : event.key === Qt.Key_Down ? step : 0;
            if (dx === 0 && dy === 0) {
                return;
            }
            if (event.modifiers & Qt.ShiftModifier) {
                frame.resize(frame.area, dx !== 0 ? 1 : 0, dy !== 0 ? 1 : 0, dx, dy);
            } else {
                frame.moveTo(frame.area.x + dx, frame.area.y + dy);
            }
            event.accepted = true;
        }

        // Thirds, to line things up by, while the frame is held.
        Repeater {
            model: inside.pressed || frame.pulling ? 2 : 0
            Item {
                required property int index
                anchors.fill: parent
                Rectangle { x: Math.round(parent.width * (parent.index + 1) / 3); width: 1; height: parent.height; color: Qt.rgba(1, 1, 1, 0.45) }
                Rectangle { y: Math.round(parent.height * (parent.index + 1) / 3); height: 1; width: parent.width; color: Qt.rgba(1, 1, 1, 0.45) }
            }
        }

        // White on a dark edge, to show over any picture.
        Rectangle {
            anchors.fill: parent
            color: "transparent"
            border.width: box.activeFocus && !inside.byMouse ? 4 : 3
            border.color: Qt.rgba(0, 0, 0, 0.5)
        }
        Rectangle {
            anchors.fill: parent
            color: "transparent"
            border.width: box.activeFocus && !inside.byMouse ? 3 : 1.5
            border.color: box.activeFocus && !inside.byMouse ? VideosStyle.overPictureAccent : "#ffffff"
        }

        MouseArea {
            id: inside
            property bool byMouse: false
            property point at
            property rect from
            anchors.fill: parent
            enabled: !frame.whole
            cursorShape: enabled ? Qt.SizeAllCursor : Qt.ArrowCursor
            preventStealing: true
            onPressed: event => {
                byMouse = true;
                box.forceActiveFocus();
                at = mapToItem(frame, event.x, event.y);
                from = frame.area;
            }
            onPositionChanged: event => {
                const p = mapToItem(frame, event.x, event.y);
                frame.moveTo(from.x + (p.x - at.x) / frame.width, from.y + (p.y - at.y) / frame.height);
            }
        }
        Keys.onReleased: inside.byMouse = false
        onActiveFocusChanged: if (!activeFocus) inside.byMouse = false

        // Corners last, so they lie over the edges.
        Repeater {
            model: [[0, -1], [0, 1], [-1, 0], [1, 0], [-1, -1], [1, -1], [-1, 1], [1, 1]]

            MouseArea {
                id: side
                required property var modelData
                readonly property int h: modelData[0]
                readonly property int v: modelData[1]
                readonly property bool corner: h !== 0 && v !== 0
                property point at
                property rect from
                objectName: "side" + h + v

                width: h === 0 ? Math.max(0, parent.width - 28) : 28
                height: v === 0 ? Math.max(0, parent.height - 28) : 28
                x: h === 0 ? 14 : (h > 0 ? parent.width : 0) - 14
                y: v === 0 ? 14 : (v > 0 ? parent.height : 0) - 14
                hoverEnabled: true
                preventStealing: true
                cursorShape: v === 0 ? Qt.SizeHorCursor : h === 0 ? Qt.SizeVerCursor : h === v ? Qt.SizeFDiagCursor : Qt.SizeBDiagCursor
                onPressed: event => {
                    inside.byMouse = true;
                    box.forceActiveFocus();
                    at = mapToItem(frame, event.x, event.y);
                    from = frame.area;
                    frame.pulling = true;
                }
                onReleased: frame.pulling = false
                onCanceled: frame.pulling = false
                onPositionChanged: event => {
                    if (pressed) {
                        const p = mapToItem(frame, event.x, event.y);
                        frame.resize(from, h, v, (p.x - at.x) / frame.width, (p.y - at.y) / frame.height);
                    }
                }

                // A bracket on each corner and a short bar on each edge.
                Rectangle {
                    x: side.h > 0 ? 14 - width + 2 : side.h < 0 ? 12 : (parent.width - width) / 2
                    y: side.v > 0 ? 14 - height + 2 : side.v < 0 ? 12 : (parent.height - height) / 2
                    width: side.corner ? 18 : side.h === 0 ? 22 : 4
                    height: side.corner ? 4 : side.h === 0 ? 4 : 22
                    radius: 1
                    color: "#ffffff"
                    visible: side.corner || (side.h === 0 ? box.width : box.height) > 80
                }
                Rectangle {
                    x: side.h > 0 ? 14 - width + 2 : 12
                    y: side.v > 0 ? 14 - height + 2 : 12
                    width: 4
                    height: 18
                    radius: 1
                    color: "#ffffff"
                    visible: side.corner
                }
            }
        }
    }
    property bool pulling: false
}
