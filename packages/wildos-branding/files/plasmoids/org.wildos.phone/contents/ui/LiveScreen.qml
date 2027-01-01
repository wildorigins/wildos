pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI

// The phone's picture, used with the mouse and keyboard, with what is said
// over it when an app hides its screen.
FocusScope {
    id: live

    required property var session
    required property var input
    readonly property bool usable: input.state === "ready"

    Loader {
        anchors.fill: parent
        visible: !live.session.hidden
        Component.onCompleted: setSource("ScreenView.qml", { session: live.session })
    }

    Rectangle {
        anchors.fill: parent
        visible: live.session.hidden
        color: "#0e0f13"

        PhoneMessage {
            anchors.centerIn: parent
            width: Math.min(parent.width - 32, 260)
            big: true
            iconName: "eye-off"
            title: qsTr("This app hides its screen")
            detail: qsTr("It's still open on your phone. Carry on there, or go back home.")
        }
    }

    Item {
        id: keys
        focus: true
        Keys.onShortcutOverride: event => event.accepted = live.usable && event.key !== Qt.Key_Escape
        Keys.onPressed: event => {
            if (live.usable) {
                event.accepted = live.input.key(event.key, event.text, event.modifiers);
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        enabled: live.usable
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        preventStealing: true

        onPressed: mouse => {
            live.forceActiveFocus();
            if (mouse.button === Qt.RightButton) {
                live.input.button("back");
                return;
            }
            dot.x = mouse.x - dot.width / 2;
            dot.y = mouse.y - dot.height / 2;
            fade.stop();
            dot.opacity = 0.35;
            live.input.press(mouse.x / width, mouse.y / height);
        }
        onPositionChanged: mouse => {
            if (pressedButtons & Qt.LeftButton) {
                dot.x = mouse.x - dot.width / 2;
                dot.y = mouse.y - dot.height / 2;
                live.input.move(mouse.x / width, mouse.y / height);
            }
        }
        onReleased: mouse => {
            if (mouse.button === Qt.LeftButton) {
                live.input.release();
                fade.restart();
            }
        }
        onCanceled: {
            live.input.release();
            fade.restart();
        }
        onWheel: wheel => {
            // A notch moves about a tenth of the screen; a trackpad's own
            // distance stays as it is.
            const fine = wheel.pixelDelta.x !== 0 || wheel.pixelDelta.y !== 0;
            live.input.scroll(wheel.x / width, wheel.y / height,
                fine ? wheel.pixelDelta.x / width : wheel.angleDelta.x / 1200,
                fine ? wheel.pixelDelta.y / height : wheel.angleDelta.y / 1200);
        }
    }

    Rectangle {
        id: dot
        width: 34
        height: 34
        radius: 17
        color: "#ffffff"
        border.width: 1
        border.color: Qt.rgba(0, 0, 0, 0.5)
        opacity: 0

        NumberAnimation {
            id: fade
            target: dot
            property: "opacity"
            to: 0
            duration: UI.Style.reducedMotion ? 0 : 400
        }
    }
}
