import QtQuick
import WildOS.ScreenSavers

// The screen saver on one screen. KWin makes one of these for each monitor
// while the saver runs; each draws its own copy.
Item {
    id: screen

    required property QtObject effect

    anchors.fill: parent

    // It fades in from black over a second; it goes at once.
    Rectangle {
        anchors.fill: parent
        color: "black"
    }

    Saver {
        id: saver
        anchors.fill: parent
        saver: screen.effect.previewSaver !== "" ? screen.effect.previewSaver : ScreenSaverSettings.saver
        running: screen.effect.screensOn
        // Pictures pan slowly and look smoother at the screen's own pace;
        // the drawn savers move fast enough that 30 frames is plenty. Half
        // of each on battery.
        fps: (saver.saver === "wallpapers" || saver.saver === "pictures" ? 60 : 30) / (screen.effect.onBattery ? 2 : 1)
        opacity: 0
        Component.onCompleted: opacity = 1
        Behavior on opacity {
            NumberAnimation { duration: 1000; easing.type: Easing.OutCubic }
        }
    }
}
