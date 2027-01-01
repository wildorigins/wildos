import QtQuick
import WildOS.UI as UI

// The tab of a messenger that is a web page: WhatsApp. The page is made when
// it is first wanted and stays until the app ends.
FocusScope {
    id: tab

    property bool shown: false
    property bool narrow: false
    property real corner: 0
    property bool wanted: false
    readonly property var web: loader.item
    readonly property bool holding: web?.holding ?? false
    readonly property int unread: web?.unread ?? 0
    readonly property bool canGoBack: web?.canGoBack ?? false

    onShownChanged: if (shown) wanted = true

    readonly property bool inView: shown && Window.active
    // WhatsApp's page decides for itself whether to announce a message, and
    // on some accounts never does, permission or not. Until it has once, a
    // rising count in its title is announced in its place.
    property bool announces: false
    property int counted: 0
    // What was unread before the page came up is not news.
    property bool caughtUp: false
    Timer {
        running: !tab.caughtUp && loader.status === Loader.Ready
        interval: 20000
        onTriggered: tab.caughtUp = true
    }
    onUnreadChanged: {
        if (unread > counted && caughtUp && !announces && !inView) {
            unannounced.restart();
        } else if (unread === 0) {
            unannounced.stop();
        }
        counted = unread;
    }
    Timer {
        id: unannounced
        // Time for its own to come first, which says who it is from.
        interval: 2500
        onTriggered: {
            if (!tab.announces && !tab.inView && tab.unread > 0) {
                WhatsApp.popUp("WhatsApp", "", Phone.show === "none" ? "none" : "name", qsTr("New message"));
            }
        }
    }

    function back(): void {
        web?.back();
    }

    PaneHead {
        id: head
        width: parent.width
        visible: tab.canGoBack
        height: visible ? implicitHeight : 0
        slim: true
        title: "WhatsApp"
        onBack: tab.back()
    }

    // What there is to know before signing in, and once after it, when there
    // are chats to miss in All.
    Rectangle {
        id: note
        readonly property bool before: tab.web?.stage === "sign-in"
        anchors.top: head.bottom
        visible: before || !WhatsApp.noted && ["list", "chat"].includes(tab.web?.stage ?? "")
        width: parent.width
        height: visible ? said.height + 24 : 0
        color: UI.Style.surfaceRaised
        Row {
            id: said
            x: 14
            y: 12
            width: parent.width - 28
            spacing: 10
            UI.Label {
                width: note.before ? parent.width : parent.width - close.width - 10
                anchors.verticalCenter: parent.verticalCenter
                wrapMode: Text.Wrap
                size: 13
                text: note.before ? qsTr("Messages is not made by WhatsApp, which can limit accounts that are used in apps it did not make.")
                    : qsTr("WhatsApp chats stay in this tab. This is WhatsApp's own page and Messages does not read it, so they cannot show in All or in search.")
            }
            UI.Button {
                id: close
                visible: !note.before
                size: "small"
                text: qsTr("Got it")
                onClicked: WhatsApp.noted = true
            }
        }
        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: UI.Style.divider
        }
    }

    Loader {
        id: loader
        anchors.top: note.bottom
        anchors.bottom: parent.bottom
        // Room for the window's round corners, which a page does not follow.
        anchors.bottomMargin: tab.corner
        width: parent.width
        focus: true
        active: WhatsApp.connected && (tab.wanted || WhatsApp.keep)
        Component.onCompleted: setSource(WhatsApp.page, {
            folder: WhatsApp.folder,
            words: {
                microphone: qsTr("WhatsApp wants to use the microphone."),
                camera: qsTr("WhatsApp wants to use the camera."),
                allow: qsTr("Allow"),
                refuse: qsTr("Don't allow"),
                failed: qsTr("Could not open WhatsApp. Check your internet connection."),
                again: qsTr("Try again"),
                old: qsTr("%1 is not working right now").arg("WhatsApp") + "\n" + qsTr("Try again after the next update.")
            }
        })
        onLoaded: item.narrow = Qt.binding(() => tab.narrow)
    }
    UI.Spinner {
        anchors.centerIn: parent
        visible: loader.status === Loader.Loading
        large: true
    }
    Connections {
        target: tab.web
        function onStageChanged() {
            if (["list", "chat"].includes(tab.web.stage)) {
                WhatsApp.signedIn();
            }
        }
        function onPopUp(title, body) {
            tab.announces = true;
            unannounced.stop();
            if (!tab.inView) {
                WhatsApp.popUp(title, body, Phone.show, qsTr("New message"));
            }
        }
        function onSaved(ok) {
            Phone.said(ok ? "saved" : "not-saved");
        }
        function onLinkWanted(address) {
            WhatsApp.openLink(address);
        }
    }
    Connections {
        target: WhatsApp
        function onPopUpClicked(title) {
            tab.web?.answered(title);
        }
        function onChanged() {
            if (!WhatsApp.connected) {
                tab.wanted = false;
            }
        }
    }
}
