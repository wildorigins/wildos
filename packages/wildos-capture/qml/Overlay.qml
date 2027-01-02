pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Effects
import QtQuick.Shapes
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.overlays

// One screen frozen under a dimmed layer (AppCapture.dc). Area: drag one
// out, then move it or pull its handles, and Enter or Capture takes it;
// window: the window under the pointer lights up, click it; full screen:
// click anywhere; freeform: draw round what you want. What is picked shows
// at full brightness inside a white edge, with its size in pixels under
// its bottom left corner. Escape or the cross leaves without a capture.
//
// The frozen screen and the dim behind it read as a photograph in either
// scheme, so the edge, handles and labels on it keep the wallpaper tokens.
Window {
    id: overlay

    required property var screenInfo
    readonly property string screenName: screenInfo ? screenInfo.name : ""
    readonly property bool primary: screenName === CaptureApp.primaryScreen
    readonly property real pixelRatio: screenInfo ? screenInfo.devicePixelRatio : 1
    readonly property string mode: CaptureApp.mode
    // The board's dim: plain black, so the frozen screen keeps its colours.
    readonly property color dim: Qt.rgba(0, 0, 0, 0.5)

    property var hoveredWindow: null
    // While a drag is under way: "new", "move" or "resize".
    property string dragKind: ""
    property rect selection: Qt.rect(0, 0, 0, 0)
    property var freehandPoints: []
    property point pointer: Qt.point(-1, -1)
    property bool spaceHeld: false

    // Where this screen sits on the desktop.
    readonly property real originX: screenInfo ? screenInfo.virtualX : 0
    readonly property real originY: screenInfo ? screenInfo.virtualY : 0

    // The picked area, the one being dragged too, in this screen's
    // coordinates. The app holds it in the desktop's, so it can reach over
    // several screens as on Windows (#373), and each screen shows its part.
    readonly property rect area: CaptureApp.pickedScreen.length > 0
        ? Qt.rect(CaptureApp.pickedArea.x - originX, CaptureApp.pickedArea.y - originY, CaptureApp.pickedArea.width, CaptureApp.pickedArea.height)
        : Qt.rect(0, 0, 0, 0)

    function toDesktop(r: rect): rect {
        return Qt.rect(r.x + originX, r.y + originY, r.width, r.height);
    }

    // Sets the area being dragged; every screen follows it.
    function select(r: rect): void {
        selection = r;
        CaptureApp.pickArea(screenName, toDesktop(r));
    }

    // Every screen together, in this screen's coordinates: how far a drag
    // that started here can reach.
    readonly property rect desktop: {
        const screens = Qt.application.screens;
        let l = 0, t = 0, r = width, b = height;
        for (let i = 0; i < screens.length; i++) {
            const s = screens[i];
            l = Math.min(l, s.virtualX - originX);
            t = Math.min(t, s.virtualY - originY);
            r = Math.max(r, s.virtualX - originX + s.width);
            b = Math.max(b, s.virtualY - originY + s.height);
        }
        return Qt.rect(l, t, r - l, b - t);
    }

    // The size under the area shows on one screen only: the one under its
    // bottom left corner, or, when that falls between screens of different
    // sizes, the first the area is on.
    readonly property bool labelHere: {
        const a = area;
        if (a.width <= 0 || a.height <= 0) {
            return false;
        }
        const cx = a.x + originX;
        const cy = a.y + a.height + originY - 1;
        const screens = Qt.application.screens;
        let first = "";
        for (let i = 0; i < screens.length; i++) {
            const s = screens[i];
            if (cx >= s.virtualX && cx < s.virtualX + s.width && cy >= s.virtualY && cy < s.virtualY + s.height) {
                return s.name === screenName;
            }
            const gx = a.x + originX, gy = a.y + originY;
            if (first.length === 0 && gx < s.virtualX + s.width && gx + a.width > s.virtualX && gy < s.virtualY + s.height && gy + a.height > s.virtualY) {
                first = s.name;
            }
        }
        return first === screenName;
    }

    // Pixels per point of the picture taken: the sharpest screen the area
    // is on.
    readonly property real areaScale: {
        const a = area;
        const screens = Qt.application.screens;
        let scale = 0;
        for (let i = 0; i < screens.length; i++) {
            const s = screens[i];
            const gx = a.x + originX, gy = a.y + originY;
            if (gx < s.virtualX + s.width && gx + a.width > s.virtualX && gy < s.virtualY + s.height && gy + a.height > s.virtualY) {
                scale = Math.max(scale, s.devicePixelRatio);
            }
        }
        return scale > 0 ? scale : pixelRatio;
    }

    // The screen, and its position: on first show Qt moves a window to the
    // screen that holds its position, so at 0,0 every screen's overlay went
    // to the first screen. Given once the window exists rather than bound,
    // as Qt can reset a bound screen while the window is being made.
    Component.onCompleted: screen = screenInfo
    x: screenInfo ? screenInfo.virtualX : 0
    y: screenInfo ? screenInfo.virtualY : 0
    width: screenInfo ? screenInfo.width : 0
    height: screenInfo ? screenInfo.height : 0
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
    color: UI.Style.windowOpaque
    visible: false
    title: qsTr("Capture")

    OverlayPlacement {
        id: placement
        window: overlay
        edges: OverlayPlacement.Top | OverlayPlacement.Bottom | OverlayPlacement.Left | OverlayPlacement.Right
        layer: OverlayPlacement.Overlay
        keyboard: overlay.primary ? OverlayPlacement.Exclusive : OverlayPlacement.OnDemand
        scope: "wildos-capture"
    }

    Connections {
        target: CaptureApp
        function onSelectingChanged() {
            if (CaptureApp.selecting) {
                overlay.reset();
                // Under X11 only full screen gets past the taskbar's reserved
                // strip; on Wayland the layer surface covers the output.
                if (placement.wayland) {
                    overlay.visible = true;
                } else {
                    overlay.showFullScreen();
                }
                if (overlay.primary) {
                    overlay.requestActivate();
                    surface.forceActiveFocus();
                }
            } else {
                overlay.visible = false;
            }
        }
    }

    function reset(): void {
        selection = Qt.rect(0, 0, 0, 0);
        dragKind = "";
        freehandPoints = [];
        hoveredWindow = null;
        pointer = Qt.point(-1, -1);
        spaceHeld = false;
    }

    function windowAt(x: real, y: real): var {
        const list = CaptureApp.windows;
        const gx = x + screenInfo.virtualX;
        const gy = y + screenInfo.virtualY;
        for (let i = list.length - 1; i >= 0; i--) {
            const w = list[i];
            if (gx >= w.x && gx < w.x + w.width && gy >= w.y && gy < w.y + w.height) {
                return w;
            }
        }
        return null;
    }

    // Which handle of the picked area is at a point: "l", "tr" and so on,
    // "inside", or "".
    function zoneAt(x: real, y: real): string {
        const a = area;
        if (a.width <= 0 || a.height <= 0) {
            return "";
        }
        const reach = 8;
        const nearL = Math.abs(x - a.x) <= reach;
        const nearR = Math.abs(x - (a.x + a.width)) <= reach;
        const nearT = Math.abs(y - a.y) <= reach;
        const nearB = Math.abs(y - (a.y + a.height)) <= reach;
        const midX = Math.abs(x - (a.x + a.width / 2)) <= reach;
        const midY = Math.abs(y - (a.y + a.height / 2)) <= reach;
        if (nearT && nearL) return "tl";
        if (nearT && nearR) return "tr";
        if (nearB && nearL) return "bl";
        if (nearB && nearR) return "br";
        if (nearT && midX) return "t";
        if (nearB && midX) return "b";
        if (nearL && midY) return "l";
        if (nearR && midY) return "r";
        if (x > a.x && x < a.x + a.width && y > a.y && y < a.y + a.height) return "inside";
        return "";
    }

    function cursorFor(zone: string): int {
        switch (zone) {
        case "tl": case "br": return Qt.SizeFDiagCursor;
        case "tr": case "bl": return Qt.SizeBDiagCursor;
        case "t": case "b": return Qt.SizeVerCursor;
        case "l": case "r": return Qt.SizeHorCursor;
        case "inside": return Qt.SizeAllCursor;
        }
        return Qt.CrossCursor;
    }

    readonly property bool windowLit: mode === "window" && hoveredWindow !== null && dragKind.length === 0 && CaptureApp.pickedScreen.length === 0
    // Whether what is lit is the picked area, which may go on over the
    // other screens.
    readonly property bool litIsArea: (mode === "rectangle" || mode === "window") && !windowLit

    // What is lit: the area, the hovered window or the whole screen.
    readonly property rect lit: {
        if (mode === "screen") {
            return pointer.x >= 0 ? Qt.rect(0, 0, width, height) : Qt.rect(0, 0, 0, 0);
        }
        if (windowLit) {
            const w = hoveredWindow;
            const x = Math.max(0, w.x - screenInfo.virtualX);
            const y = Math.max(0, w.y - screenInfo.virtualY);
            const r = Math.min(width, w.x - screenInfo.virtualX + w.width);
            const b = Math.min(height, w.y - screenInfo.virtualY + w.height);
            return Qt.rect(x, y, Math.max(0, r - x), Math.max(0, b - y));
        }
        if (mode === "rectangle" || mode === "window") {
            return area;
        }
        return Qt.rect(0, 0, 0, 0);
    }
    // The part of it on this screen; the rest is on the others.
    readonly property rect litHere: {
        const l = Math.max(0, lit.x);
        const t = Math.max(0, lit.y);
        const r = Math.min(width, lit.x + lit.width);
        const b = Math.min(height, lit.y + lit.height);
        return r > l && b > t ? Qt.rect(l, t, r - l, b - t) : Qt.rect(0, 0, 0, 0);
    }
    readonly property bool hasLit: litHere.width > 0 && litHere.height > 0
    readonly property bool showHandles: mode === "rectangle" && hasLit

    Item {
        id: surface
        anchors.fill: parent
        focus: true

        Keys.onEscapePressed: CaptureApp.cancel()
        Keys.onPressed: event => {
            if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                CaptureApp.capture(overlay.screenName);
                event.accepted = true;
            } else if (event.matches(StandardKey.Copy)) {
                // A recording has nothing to copy.
                if (!CaptureApp.recordMode) {
                    CaptureApp.copyPicked(overlay.screenName);
                }
                event.accepted = true;
            } else if (event.key === Qt.Key_Space) {
                overlay.spaceHeld = true;
                event.accepted = true;
            }
        }
        Keys.onReleased: event => {
            if (event.key === Qt.Key_Space && !event.isAutoRepeat) {
                overlay.spaceHeld = false;
                event.accepted = true;
            }
        }

        Image {
            id: frozen
            anchors.fill: parent
            source: overlay.visible ? "image://frozen/" + overlay.screenName + "/" + CaptureApp.serial : ""
            cache: false
            smooth: true
            fillMode: Image.Stretch
        }

        // Dim everything but what is lit, in four bands round it, so the
        // picked part shows the frozen screen itself.
        Item {
            anchors.fill: parent
            visible: overlay.mode !== "freehand"

            Rectangle {
                width: parent.width
                height: overlay.hasLit ? overlay.litHere.y : parent.height
                color: overlay.dim
            }
            Rectangle {
                visible: overlay.hasLit
                y: overlay.litHere.y
                width: overlay.litHere.x
                height: overlay.litHere.height
                color: overlay.dim
            }
            Rectangle {
                visible: overlay.hasLit
                x: overlay.litHere.x + overlay.litHere.width
                y: overlay.litHere.y
                width: parent.width - x
                height: overlay.litHere.height
                color: overlay.dim
            }
            Rectangle {
                visible: overlay.hasLit
                y: overlay.litHere.y + overlay.litHere.height
                width: parent.width
                height: parent.height - y
                color: overlay.dim
            }
        }

        // The edge: 1.5px white, with a faint dark hairline outside it so it
        // reads on white windows too.
        Rectangle {
            visible: overlay.hasLit && overlay.mode !== "screen"
            x: overlay.lit.x - 2.5
            y: overlay.lit.y - 2.5
            width: overlay.lit.width + 5
            height: overlay.lit.height + 5
            color: "transparent"
            border.width: 1
            border.color: Qt.rgba(0, 0, 0, 0.3)

            Rectangle {
                anchors.fill: parent
                anchors.margins: 1
                color: "transparent"
                border.width: 1.5
                border.color: UI.Style.inkOnWallpaper
            }
        }

        Repeater {
            model: overlay.showHandles ? [[0, 0], [0.5, 0], [1, 0], [0, 0.5], [1, 0.5], [0, 1], [0.5, 1], [1, 1]] : []

            delegate: Rectangle {
                required property var modelData
                x: overlay.lit.x + overlay.lit.width * modelData[0] - 6
                y: overlay.lit.y + overlay.lit.height * modelData[1] - 6
                width: 12
                height: 12
                radius: 6
                color: Qt.rgba(0, 0, 0, 0.35)

                Rectangle {
                    anchors.centerIn: parent
                    width: 10
                    height: 10
                    radius: 5
                    color: UI.Style.inkOnWallpaper
                }
            }
        }

        // Freeform: the drawn shape lit through a mask, with a white line.
        Item {
            anchors.fill: parent
            visible: overlay.mode === "freehand"

            Rectangle {
                anchors.fill: parent
                color: overlay.dim
            }

            Item {
                anchors.fill: parent
                visible: overlay.freehandPoints.length > 2

                Image {
                    id: litCopy
                    anchors.fill: parent
                    source: frozen.source
                    cache: false
                    visible: false
                }

                Shape {
                    id: freehandMask
                    anchors.fill: parent
                    visible: false
                    layer.enabled: true
                    ShapePath {
                        strokeColor: "transparent"
                        fillColor: UI.Style.inkOnWallpaper
                        PathPolyline { path: overlay.freehandPoints }
                    }
                }

                MultiEffect {
                    anchors.fill: parent
                    source: litCopy
                    maskEnabled: true
                    maskSource: freehandMask
                }
            }

            Shape {
                anchors.fill: parent
                preferredRendererType: Shape.CurveRenderer
                ShapePath {
                    strokeColor: UI.Style.inkOnWallpaper
                    strokeWidth: 1.5
                    fillColor: "transparent"
                    joinStyle: ShapePath.RoundJoin
                    capStyle: ShapePath.RoundCap
                    PathPolyline { path: overlay.freehandPoints }
                }
            }
        }

        // The size of what you get, in pixels, under the bottom left corner.
        Rectangle {
            visible: overlay.hasLit && overlay.mode !== "screen" && (!overlay.litIsArea || overlay.labelHere)
            x: Math.max(0, Math.min(overlay.lit.x, overlay.width - width - 8))
            y: overlay.lit.y + overlay.lit.height + 10 + height < overlay.height
                ? overlay.lit.y + overlay.lit.height + 10 : overlay.lit.y + overlay.lit.height - height - 10
            width: sizeLabel.implicitWidth + 16
            height: sizeLabel.implicitHeight + 8
            radius: UI.Style.radiusXs
            color: UI.Style.glassOnWallpaper

            UI.Label {
                id: sizeLabel
                anchors.centerIn: parent
                size: 12
                color: UI.Style.inkOnWallpaper
                font.features: { "tnum": 1 }
                readonly property real pxScale: overlay.litIsArea ? overlay.areaScale : overlay.pixelRatio
                text: Math.round(overlay.lit.width * pxScale) + " × " + Math.round(overlay.lit.height * pxScale)
            }
        }

        MouseArea {
            id: picker
            anchors.fill: parent
            hoverEnabled: true
            property point origin
            property point last
            property rect start
            property string zone
            property string hoverZone
            // The drag began on the toolbar, which has handed it over.
            property bool fromBar: false

            cursorShape: overlay.mode === "window" || overlay.mode === "screen" ? Qt.PointingHandCursor
                : overlay.mode === "rectangle" ? overlay.cursorFor(pressed || fromBar ? zone : hoverZone) : Qt.CrossCursor

            // Inside the desktop, which reaches past this screen when there
            // are others: a drag goes on over them.
            function clamp(r: rect): rect {
                const d = overlay.desktop;
                const x = Math.max(d.x, Math.min(r.x, d.x + d.width - r.width));
                const y = Math.max(d.y, Math.min(r.y, d.y + d.height - r.height));
                return Qt.rect(x, y, r.width, r.height);
            }
            function clampX(x: real): real {
                return Math.max(overlay.desktop.x, Math.min(overlay.desktop.x + overlay.desktop.width, x));
            }
            function clampY(y: real): real {
                return Math.max(overlay.desktop.y, Math.min(overlay.desktop.y + overlay.desktop.height, y));
            }

            onPositionChanged: mouse => moved(mouse.x, mouse.y)
            function moved(x: real, y: real): void {
                overlay.pointer = Qt.point(x, y);
                if (!pressed && !fromBar) {
                    hoverZone = overlay.mode === "rectangle" ? overlay.zoneAt(x, y) : "";
                    if (overlay.mode === "window") {
                        const w = overlay.windowAt(x, y);
                        if (w !== overlay.hoveredWindow) {
                            overlay.hoveredWindow = w;
                            if (w) {
                                CaptureApp.pickWindow(w);
                            }
                        }
                    }
                    return;
                }
                if (overlay.mode === "freehand") {
                    const points = overlay.freehandPoints;
                    const end = points[points.length - 1];
                    if (!end || Math.abs(end.x - x) + Math.abs(end.y - y) >= 2) {
                        overlay.freehandPoints = points.concat([Qt.point(x, y)]);
                    }
                    return;
                }
                const dx = x - last.x;
                const dy = y - last.y;
                last = Qt.point(x, y);
                if (overlay.mode === "window" && overlay.dragKind.length === 0) {
                    // A drag in window mode, as in Snipping Tool, picks an
                    // area instead.
                    if (Math.abs(x - origin.x) + Math.abs(y - origin.y) < 6) {
                        return;
                    }
                    overlay.dragKind = "new";
                    overlay.hoveredWindow = null;
                }
                // The pointer stays with the screen the drag began on even
                // over the next one, so the area can reach across.
                const mx = clampX(x);
                const my = clampY(y);
                if (overlay.dragKind === "new") {
                    // Space held moves the area being drawn instead of
                    // growing it.
                    if (overlay.spaceHeld) {
                        origin = Qt.point(origin.x + dx, origin.y + dy);
                    }
                    overlay.select(Qt.rect(Math.min(origin.x, mx), Math.min(origin.y, my),
                                           Math.abs(mx - origin.x), Math.abs(my - origin.y)));
                } else if (overlay.dragKind === "move") {
                    overlay.select(clamp(Qt.rect(start.x + x - origin.x, start.y + y - origin.y, start.width, start.height)));
                } else if (overlay.dragKind === "resize") {
                    let l = start.x, t = start.y, r = start.x + start.width, b = start.y + start.height;
                    if (zone.indexOf("l") >= 0) l = mx;
                    if (zone.indexOf("r") >= 0) r = mx;
                    if (zone.indexOf("t") >= 0) t = my;
                    if (zone.indexOf("b") >= 0) b = my;
                    overlay.select(Qt.rect(Math.min(l, r), Math.min(t, b), Math.abs(r - l), Math.abs(b - t)));
                }
            }
            onExited: {
                overlay.pointer = Qt.point(-1, -1);
                hoverZone = "";
            }
            onPressed: mouse => begin(mouse.x, mouse.y)
            function begin(x: real, y: real): void {
                origin = Qt.point(x, y);
                last = origin;
                overlay.dragKind = "";
                if (overlay.mode === "freehand") {
                    overlay.freehandPoints = [Qt.point(x, y)];
                    return;
                }
                if (overlay.mode !== "rectangle") {
                    return;
                }
                zone = overlay.zoneAt(x, y);
                start = overlay.area;
                if (zone === "inside") {
                    overlay.selection = start;
                    overlay.dragKind = "move";
                } else if (zone.length > 0) {
                    overlay.selection = start;
                    overlay.dragKind = "resize";
                } else {
                    overlay.dragKind = "new";
                    overlay.select(Qt.rect(x, y, 0, 0));
                }
            }
            onReleased: mouse => finish(mouse.x, mouse.y)
            function finish(x: real, y: real): void {
                if (overlay.mode === "freehand") {
                    if (overlay.freehandPoints.length > 2) {
                        CaptureApp.takeFreehand(overlay.screenName, overlay.freehandPoints);
                    }
                    return;
                }
                if (overlay.mode === "screen") {
                    CaptureApp.takeScreen(overlay.screenName);
                    return;
                }
                const kind = overlay.dragKind;
                const r = overlay.selection;
                overlay.dragKind = "";
                if (overlay.mode === "window" && kind.length === 0) {
                    const w = overlay.windowAt(x, y);
                    if (w) {
                        CaptureApp.takeWindow(w.id, Qt.rect(w.x, w.y, w.width, w.height));
                    }
                    return;
                }
                if (r.width >= 4 && r.height >= 4) {
                    // A drag in window mode takes its area straight away;
                    // an area waits for Enter or Capture.
                    if (overlay.mode === "window") {
                        CaptureApp.takeArea(overlay.screenName, overlay.toDesktop(r));
                    } else {
                        CaptureApp.pickArea(overlay.screenName, overlay.toDesktop(r));
                    }
                } else if (kind === "new") {
                    CaptureApp.pickArea("", Qt.rect(0, 0, 0, 0));
                }
                hoverZone = overlay.zoneAt(x, y);
            }
            onDoubleClicked: mouse => {
                if (overlay.mode === "rectangle" && overlay.zoneAt(mouse.x, mouse.y) === "inside") {
                    CaptureApp.capture(overlay.screenName);
                }
            }
        }

        // Window mode has nothing to light when KWin could not list the
        // windows; say so rather than leave clicks doing nothing.
        readonly property string hint: {
            if (overlay.mode === "window" && CaptureApp.windows.length === 0) {
                return qsTr("No windows to pick here. Drag over an area instead.");
            }
            const verb = CaptureApp.recordMode ? qsTr("record") : qsTr("capture");
            switch (overlay.mode) {
            case "window":
                return CaptureApp.recordMode ? qsTr("Click a window to record it · Esc to cancel") : qsTr("Click a window to capture it · Esc to cancel");
            case "screen":
                return CaptureApp.recordMode ? qsTr("Click or press Enter to record the screen · Esc to cancel")
                    : qsTr("Click or press Enter to capture the screen · Esc to cancel");
            case "freehand":
                return qsTr("Draw round what you want · Esc to cancel");
            }
            return qsTr("Drag to pick an area · Space to move it · Enter to %1 · Esc to cancel").arg(verb);
        }

        // As in Windows' Snipping Tool the bar steps aside while you drag,
        // and drops to the bottom when the picked area reaches under it, so
        // it never covers what you are taking or the area's top handles.
        Toolbar {
            id: toolbar
            readonly property bool underArea: overlay.area.width > 0
                && overlay.area.y < 24 + height + 40
                && overlay.area.x < x + width && overlay.area.x + overlay.area.width > x
            visible: overlay.primary && !picker.pressed
            // Out of sight rather than gone while a drag that began on it goes
            // on, or it would lose the pointer.
            opacity: picker.fromBar ? 0 : 1
            keyTarget: surface
            anchors.horizontalCenter: parent.horizontalCenter
            // Where it was when a drag began on it, until that is over.
            property real heldY: 24
            y: picker.fromBar ? heldY : underArea ? parent.height - height - 64 : 24

            // A click is the bar's. A drag that begins on it picks what is
            // under it, which could not be started from there otherwise.
            DragHandler {
                property point at
                target: null
                enabled: overlay.mode !== "screen"
                acceptedButtons: Qt.LeftButton
                dragThreshold: 6
                onActiveChanged: {
                    if (active) {
                        toolbar.heldY = toolbar.y;
                        picker.fromBar = true;
                        at = picker.mapFromItem(null, centroid.scenePressPosition);
                        picker.begin(at.x, at.y);
                    } else if (picker.fromBar) {
                        picker.fromBar = false;
                        picker.finish(at.x, at.y);
                    }
                }
                onCentroidChanged: {
                    if (active && picker.fromBar) {
                        at = picker.mapFromItem(null, centroid.scenePosition);
                        picker.moved(at.x, at.y);
                    }
                }
            }
        }

        Rectangle {
            visible: overlay.primary && overlay.dragKind.length === 0
            anchors.horizontalCenter: parent.horizontalCenter
            y: toolbar.y + toolbar.height + 6
            width: hints.implicitWidth + 24
            height: hints.implicitHeight + 12
            radius: UI.Style.radiusSm
            color: UI.Style.glassOnWallpaper

            Column {
                id: hints
                anchors.centerIn: parent
                spacing: 4

                UI.Label {
                    anchors.horizontalCenter: parent.horizontalCenter
                    size: 12
                    color: UI.Style.inkOnWallpaperMuted
                    text: surface.hint
                }
                // How to end a recording with its bar hidden, said before
                // it starts.
                UI.Label {
                    anchors.horizontalCenter: parent.horizontalCenter
                    visible: CaptureApp.recordMode && CaptureApp.hideBar && !CaptureApp.returning
                    size: 13
                    font.weight: UI.Style.weightSemiBold
                    color: UI.Style.inkOnWallpaper
                    text: CaptureApp.barHidden ? qsTr("The recording bar is hidden. Press %1 to stop.").arg(CaptureApp.stopKeys)
                        : qsTr("The recording bar will show, as no shortcut is set to stop with.")
                }
            }
        }
    }
}
