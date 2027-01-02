import QtQuick
import QtQuick.Window

// The arrival of a page, a view or a pop-up: it fades in while a spring
// brings it the last few pixels into place. Set it as the item's transform so the slide
// stays on the GPU and never moves the layout:
//
//     Item { id: page; transform: UI.Reveal { item: page; dx: UI.Style.travelSmall } }
//
// It plays whenever the item becomes visible, and whenever `key` changes
// (for a Loader whose page is swapped while the Loader stays visible). It
// owns the item's opacity, so the item must not bind opacity itself.
// Nothing plays while the window is hidden, so a pop-up that is reset as
// it closes is already in place when it next opens.
Translate {
    id: reveal

    property Item item
    // Where the item starts, relative to where it ends up.
    property real dx: 0
    property real dy: 0
    property springMotion motion: Style.springPage
    property var key
    // With a numeric key (a step or a month), going back to a lower key
    // arrives from the opposite side, so back feels like back.
    property bool directional: false
    // For pages that are not numbered: says where one lies in its list, so
    // that it arrives from the way the selection moved.
    property var place: null
    property bool enabled: true
    // Has no effect: the spring decides. Here for apps that still set it.
    property int duration: 0

    property var _lastKey
    property real _lastPlace: 0

    function play(reverse: bool): void {
        if (!item) {
            return;
        }
        const window = item.Window.window;
        if (!enabled || Style.reducedMotion || !item.visible || !window || !window.visible) {
            settle();
            return;
        }
        side = reverse ? -1 : 1;
        travel.jump(0);
        travel.to = 1;
    }

    function settle(): void {
        travel.jump(1);
    }

    property int side: 1
    // Whole screen pixels only: letters are drawn on the screen's own pixels,
    // so between two of them each word jumps on its own (#1011).
    readonly property real dpr: item && item.Screen.devicePixelRatio > 0 ? item.Screen.devicePixelRatio : 1
    x: Math.round(dx * side * (1 - travel.value) * dpr) / dpr
    y: Math.round(dy * side * (1 - travel.value) * dpr) / dpr

    readonly property Spring travel: Spring {
        motion: reveal.motion
        to: 1
        // Readable before it has finished moving.
        onValueChanged: {
            if (reveal.item) {
                reveal.item.opacity = Style.clamp01(value * 1.4);
            }
        }
    }

    onKeyChanged: {
        const now = place ? place() : 0;
        const back = place ? now < _lastPlace
            : directional && typeof key === "number" && typeof _lastKey === "number" && key < _lastKey;
        _lastPlace = now;
        _lastKey = key;
        play(back);
    }
    Component.onCompleted: {
        _lastKey = key;
        _lastPlace = place ? place() : 0;
    }

    readonly property Connections watcher: Connections {
        target: reveal.item
        function onVisibleChanged() {
            if (reveal.item.visible) {
                reveal.play(false);
            } else {
                reveal.settle();
            }
        }
    }
}
