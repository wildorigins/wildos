import QtQuick
import WildOS.UI as UI

// A slider whose wheel moves in whole steps. A high-resolution wheel or a
// touchpad sends fractions of a notch; QQuickSlider turns each into a
// fraction of a step, which the integer percentage behind the slider then
// rounds away, so faster spinning jumps ahead. Accumulate to whole notches
// and emit how many whole steps to move instead.
UI.Slider {
    id: slider

    signal wheelStepped(int steps)

    wheelEnabled: false

    WheelNotch {
        id: notch
    }

    WheelHandler {
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad
        onWheel: event => {
            const angle = event.angleDelta.y !== 0 ? event.angleDelta.y : -event.angleDelta.x;
            const steps = notch.take(angle);
            if (steps === 0) {
                return;
            }
            slider.wheelStepped(steps);
            event.accepted = true;
        }
    }
}
