import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.overlays

// Win+Print Screen: the screen dims for a moment as the picture is saved,
// as on Windows, and nothing else comes up. Shown after the picture is
// taken, so it is never in it, and it lets clicks through.
Window {
    id: flash

    required property var screenInfo

    // As the overlay places itself: given once the window exists.
    Component.onCompleted: screen = screenInfo
    x: screenInfo ? screenInfo.virtualX : 0
    y: screenInfo ? screenInfo.virtualY : 0
    width: screenInfo ? screenInfo.width : 0
    height: screenInfo ? screenInfo.height : 0
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.WindowTransparentForInput | Qt.WindowDoesNotAcceptFocus
    color: "transparent"
    visible: false
    title: qsTr("Capture")

    OverlayPlacement {
        id: placement
        window: flash
        edges: OverlayPlacement.Top | OverlayPlacement.Bottom | OverlayPlacement.Left | OverlayPlacement.Right
        layer: OverlayPlacement.Overlay
        keyboard: OverlayPlacement.NoKeyboard
        scope: "wildos-capture-flash"
    }

    Rectangle {
        id: shade
        anchors.fill: parent
        color: "black"
        opacity: 0
    }

    // Reduced motion keeps the dim, without the fades.
    SequentialAnimation {
        id: dim
        NumberAnimation { target: shade; property: "opacity"; to: 0.5; duration: UI.Style.reducedMotion ? 0 : 80; easing: UI.Style.easeOut }
        PauseAnimation { duration: 160 }
        NumberAnimation { target: shade; property: "opacity"; to: 0; duration: UI.Style.reducedMotion ? 0 : 260; easing.type: UI.Style.easeExit }
        ScriptAction { script: flash.visible = false }
    }

    Connections {
        target: CaptureApp
        function onFlashRequested() {
            shade.opacity = 0;
            if (placement.wayland) {
                flash.visible = true;
            } else {
                flash.showFullScreen();
            }
            dim.restart();
        }
    }
}
