import QtQuick
import QtQuick.Window
import WildOS.UI as UI

// Where a dragged window will land when dropped on a zone (Snap.dc): an
// accent-tinted rounded area with a 2px accent edge. Drawn by the effect
// itself rather than through KWin's shared outline, which is the stock
// Plasma frame and which KWin's own edge tiling hides and shows at will.
//
// The window covers the whole work area and the zone moves inside it, so
// going from one zone to the next glides like the docked windows' landing
// outline does; resizing the window itself on every frame would make KWin
// reallocate its buffer each time.
Window {
    id: preview

    readonly property bool _q_showWithoutActivating: true
    property bool shown: false
    property bool glide: false

    // r is the zone and area the work area it lies in, both global.
    function showAt(r: rect, area: rect): void {
        const sameArea = preview.visible && preview.x === area.x && preview.y === area.y
            && preview.width === area.width && preview.height === area.height;
        // A zone on a different screen, or the first one, appears where it
        // is rather than sliding in from the last.
        preview.glide = sameArea && preview.shown;
        if (!sameArea) {
            preview.x = area.x;
            preview.y = area.y;
            preview.width = Math.max(1, area.width);
            preview.height = Math.max(1, area.height);
        }
        zone.x = r.x - area.x;
        zone.y = r.y - area.y;
        zone.width = Math.max(1, r.width);
        zone.height = Math.max(1, r.height);
        preview.shown = true;
    }

    function hide(): void {
        preview.glide = false;
        preview.shown = false;
    }

    visible: shown || zone.opacity > 0
    color: "transparent"
    flags: Qt.FramelessWindowHint | Qt.BypassWindowManagerHint | Qt.WindowDoesNotAcceptFocus
           | Qt.WindowTransparentForInput

    Rectangle {
        id: zone

        radius: UI.Style.windowRadius
        color: UI.Style.accentAlpha(0.16, 0.12)
        border.width: 2
        border.color: UI.Style.accentAlpha(0.70, 0.60)
        opacity: preview.shown ? 1 : 0

        Behavior on x { enabled: preview.glide; NumberAnimation { duration: UI.Style.motionFast; easing: UI.Style.easeOut } }
        Behavior on y { enabled: preview.glide; NumberAnimation { duration: UI.Style.motionFast; easing: UI.Style.easeOut } }
        Behavior on width { enabled: preview.glide; NumberAnimation { duration: UI.Style.motionFast; easing: UI.Style.easeOut } }
        Behavior on height { enabled: preview.glide; NumberAnimation { duration: UI.Style.motionFast; easing: UI.Style.easeOut } }
        Behavior on opacity {
            NumberAnimation {
                duration: UI.Style.motionFast
                easing: preview.shown ? UI.Style.easeOut : ({ type: UI.Style.easeExit })
            }
        }
    }
}
