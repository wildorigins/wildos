import QtQuick

// Scrolls a Flickable by whole rows from the desktop's wheel setting and
// eases towards the target. On Wayland Qt reports every wheel event as a
// touchpad and sends a small pixelDelta as well as the angleDelta, so the
// angle is what gives mouse notches and touchpad movement the same scale.
WheelHandler {
    id: handler

    required property var view
    required property real rowHeight

    readonly property int rowsPerNotch: Metrics.wheelRows
    readonly property int smoothing: 100
    readonly property real follow: 1 - Math.exp(-16 / smoothing)

    property real targetY: view.contentY

    property Timer easeTimer: Timer {
        interval: 16
        repeat: true
        onTriggered: handler.step()
    }

    enabled: view.interactive
    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad

    function bound(y) {
        const minY = view.originY;
        return Math.max(minY, Math.min(minY + Math.max(0, view.contentHeight - view.height), y));
    }

    function step(): void {
        targetY = bound(targetY);
        const diff = targetY - view.contentY;
        if (Math.abs(diff) < 0.5) {
            view.contentY = targetY;
            easeTimer.stop();
            return;
        }
        view.contentY += diff * follow;
    }

    onWheel: event => {
        const angle = event.angleDelta.y;
        const delta = angle !== 0 ? angle / 120 * rowsPerNotch * rowHeight : event.pixelDelta.y;
        if (delta === 0) {
            return;
        }
        if (!easeTimer.running) {
            targetY = view.contentY;
        }
        targetY = bound(targetY - delta);
        view.cancelFlick();
        if (!easeTimer.running) {
            easeTimer.start();
        }
    }

    // Keeps an ongoing ease on course after a model change moves the list.
    function restoreAt(y: real, previousY: real): void {
        const next = bound(y);
        targetY = easeTimer.running ? bound(targetY + next - previousY) : next;
        view.contentY = next;
    }
}
