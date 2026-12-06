import QtQuick
import WildOS.ScreenSavers

// One saver, chosen by id, with its choices from Settings and a clock that
// ticks at the given rate while running is set. Used by the screen saver on
// each screen and by the previews in Settings.
Item {
    id: host

    property string saver: ScreenSaverSettings.saver
    property bool running: true
    // Frames a second; the savers are drawn no more often than this.
    property real fps: 30
    property bool small: false
    // Starts each saver part way in, so the first frame already shows it as
    // it looks when running (the board's beams are under way, the lights
    // mid lap).
    property real startAt: 6
    readonly property alias time: clock.time

    QtObject {
        id: clock
        property real time: host.startAt
        property double last: 0
    }

    Timer {
        interval: Math.round(1000 / Math.max(1, host.fps))
        running: host.running && host.visible
        repeat: true
        onRunningChanged: clock.last = Date.now()
        onTriggered: {
            const now = Date.now();
            // A late frame moves on by the time that passed, but never by
            // more than a quarter second, so a pause does not jump.
            clock.time += Math.min(0.25, (now - clock.last) / 1000);
            clock.last = now;
        }
    }

    Loader {
        anchors.fill: parent
        source: Savers.find(host.saver).file
        onLoaded: {
            item.time = Qt.binding(() => clock.time);
            item.small = Qt.binding(() => host.small);
            item.options = Qt.binding(() => (ScreenSaverSettings.revision, ScreenSaverSettings.options(host.saver)));
        }
    }
}
