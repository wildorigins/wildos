pragma Singleton

import QtQuick
import WildOS.UI as UI

// Start's own measurements from the Start artboard. Colours and text sizes
// come from WildOS.UI; the four colour names below are the taskbar button's
// (StartButton.qml), passed through to the shared tokens so the button
// follows the accent and the scheme like everything else.
QtObject {
    readonly property color accentTint: UI.Style.accentAlpha(0.26, 0.20)
    readonly property color hover: UI.Style.surfaceHover
    readonly property color pressed: UI.Style.surfacePressed
    readonly property int hoverDuration: UI.Style.hoverDuration

    readonly property int radiusItem: 10
    readonly property int radiusStart: 22
    readonly property int menuWidth: 740
    readonly property int padTop: 26
    readonly property int padSide: 28
    readonly property int sectionGap: 22
    readonly property int footerHeight: 64
    readonly property int searchHeight: 652

    // How many rows one notch of the mouse wheel moves, from the desktop's
    // mouse settings (Qt reads KDE's WheelScrollLines; 3 when unset).
    readonly property int rowsPerNotch: Math.max(1, Number(Qt.styleHints.wheelScrollLines) || 3)

    // Time constant in milliseconds for easing wheel scrolling; larger is
    // gentler. The smoothing tick is 16 ms (one frame).
    readonly property int wheelSmoothing: 100
    readonly property real wheelFollow: 1 - Math.exp(-16 / wheelSmoothing)

    // How far one wheel event should move a view with rows `rowHeight` tall.
    // On Wayland a wheel reports an angle (120 per notch) as well as a small
    // pixel delta; touchpads report smaller angles. Following the angle keeps
    // both on the same rows-per-notch scale, and pixels when there is no angle.
    function wheelStep(event, rowHeight) {
        const angle = event.angleDelta.y;
        return angle !== 0 ? angle / 120 * rowsPerNotch * rowHeight : event.pixelDelta.y;
    }
}
