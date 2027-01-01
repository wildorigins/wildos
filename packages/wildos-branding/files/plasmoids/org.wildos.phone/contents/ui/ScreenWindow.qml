pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI

// The phone's screen in a window of its own. It keeps the phone's shape and
// carries on with the session the drawer started.
UI.AppWindow {
    id: window

    required property var phone
    readonly property var session: phone.session
    readonly property size shape: session && session.size.width > 0 ? session.size : Qt.size(9, 20)
    readonly property real chrome: bar.height + (nav.visible ? nav.height : 0)
    property bool onTop: false
    property bool puttingBack: false

    title: phone.link.name
    stateKey: "phone"
    rememberSize: false
    helpKey: false
    minimumWidth: 220
    minimumHeight: 220
    width: 300
    height: Math.round(300 * shape.height / shape.width) + chrome

    function fit(): void {
        // As wide as it was made, as tall as the phone is for that, and no
        // taller than the screen.
        const room = window.Screen.desktopAvailableHeight - 24 - chrome;
        const wide = Math.min(width, room * shape.width / shape.height);
        width = Math.round(wide);
        height = Math.round(wide * shape.height / shape.width + chrome);
    }

    onShapeChanged: {
        // Turned over: the long side stays as long as it was.
        const longest = Math.max(width, height - chrome);
        width = Math.round(shape.width > shape.height ? longest : longest * shape.width / shape.height);
        fit();
    }
    onChromeChanged: settle.restart()
    onWidthChanged: if (visible && !maximised) settle.restart()
    onHeightChanged: if (visible && !maximised) settle.restart()

    Timer {
        id: settle
        interval: 200
        onTriggered: if (!window.maximised) window.fit()
    }

    onClosing: {
        if (!puttingBack) {
            phone.stopScreen();
        }
        phone.ownWindow = false;
    }

    Rectangle {
        anchors.fill: picture
        color: "#000000"
    }

    LiveScreen {
        id: picture
        readonly property real room: parent.height - window.chrome
        width: Math.min(parent.width, room * window.shape.width / window.shape.height)
        height: width * window.shape.height / window.shape.width
        x: (parent.width - width) / 2
        y: bar.height + (room - height) / 2
        session: window.session
        input: window.phone.input
        focus: true
        Keys.onEscapePressed: window.phone.input.button("back")
    }

    NavRow {
        id: nav
        visible: window.phone.input.state === "ready"
        width: parent.width
        anchors.bottom: parent.bottom
        input: window.phone.input
    }

    UI.TitleBar {
        id: bar
        width: parent.width
        title: window.title
        frame: window.frame
        buttons.showMinimise: false
        buttons.showMaximise: false

        Row {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            spacing: 2

            UI.IconButton {
                width: 34
                height: 34
                iconName: "pin"
                selected: window.onTop
                tip: qsTr("Keep on top")
                onClicked: {
                    window.onTop = !window.onTop;
                    window.phone.keepOnTop();
                }
            }

            UI.IconButton {
                width: 34
                height: 34
                iconName: "put-back"
                tip: qsTr("Put back in the drawer")
                onClicked: {
                    window.puttingBack = true;
                    window.close();
                    window.phone.expanded = true;
                }
            }
        }
    }
}
