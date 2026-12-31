import QtQuick
import QtQuick.Window

// An icon in the middle of a taskbar button, on whole screen pixels at every
// scale. 30 px is 37.5 screen pixels at 125%, and a picture that is half a
// pixel out, in size or in place, is resampled on its way to the screen,
// which softens every edge in it.
ThemeIcon {
    id: icon

    // The item the icon sits in, and in the middle of.
    property Item within: parent
    property real iconSize: 30

    readonly property real dpr: Screen.devicePixelRatio > 0 ? Screen.devicePixelRatio : 1
    readonly property real side: Math.round(iconSize * dpr) / dpr
    // Where that item's corner is in the window, which every ancestor's
    // move changes.
    property point origin: Qt.point(0, 0)
    property var watched: []

    width: side
    height: side
    x: Math.round((origin.x + ((within ? within.width : 0) - side) / 2) * dpr) / dpr - origin.x
    y: Math.round((origin.y + ((within ? within.height : 0) - side) / 2) * dpr) / dpr - origin.y

    function realign(): void {
        if (within && within.parent) {
            origin = within.mapToItem(null, 0, 0);
        }
    }

    function watch(): void {
        unwatch();
        const items = [];
        for (let item = within; item; item = item.parent) {
            item.xChanged.connect(realign);
            item.yChanged.connect(realign);
            item.parentChanged.connect(watch);
            items.push(item);
        }
        watched = items;
        realign();
    }

    function unwatch(): void {
        // An ancestor may already be gone when the taskbar closes.
        for (const item of watched) {
            try {
                item.xChanged.disconnect(realign);
                item.yChanged.disconnect(realign);
                item.parentChanged.disconnect(watch);
            } catch (error) {
            }
        }
        watched = [];
    }

    onDprChanged: realign()
    onWithinChanged: watch()
    Component.onCompleted: watch()
    Component.onDestruction: unwatch()
}
