import QtQuick

// Scrolls a Flickable by whole rows from the desktop's wheel setting and
// eases towards the target. On Wayland Qt reports every wheel event as a
// touchpad and sends a small pixelDelta as well as the angleDelta, so the
// angle is what gives mouse notches and touchpad movement the same scale.
WheelHandler {
    id: handler

    required property var view
    required property real rowHeight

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
        view.contentY += diff * Style.wheelFollow;
    }

    onWheel: event => {
        const delta = Style.wheelStep(event, rowHeight);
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
}
