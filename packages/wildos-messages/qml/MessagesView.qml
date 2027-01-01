import QtQuick
import QtQuick.Templates as T
import QtQuick.Window
import WildOS.UI as UI

// Everything Messages shows, in the panel at the side and in the window
// alike: one view that is handed from one to the other. Narrow, the chat
// slides over the list; with room for both they sit side by side.
Item {
    id: view

    property bool windowed: false
    property bool pinned: false
    // The width it is on its way to, so the layout turns once.
    property real targetWidth: 400
    property real corner: UI.Style.windowRadius
    readonly property bool wide: windowed && targetWidth >= 700

    // "chat", "new", "settings" or "service", and whether it is in front of the list.
    property string pane: "chat"
    property bool inside: false
    property bool details: false
    // Installing asks for the password in a window of its own, which takes
    // the keyboard.
    readonly property bool holding: chat.holding || web.holding || Phone.installing.length > 0
    readonly property bool webShown: Phone.filter === "whatsapp" && pane === "chat" && !(inside && !wide)
    readonly property bool menuOpen: Window.window?.contentItem !== undefined && T.Overlay.overlay?.visibleChildren.length > 0
    readonly property bool readingChat: pane === "chat" && Phone.filter !== "whatsapp" && Phone.open.length > 0 && (wide || inside)
    readonly property alias strip: strip

    signal closeWanted()

    // Without the slide, for a view that is not on the screen yet.
    function reset(conversation: string): void {
        details = false;
        slide.jump(conversation.length > 0 ? 1 : 0);
        side.jump(0);
        pane = "chat";
        inside = conversation.length > 0;
        list.clearSearch();
        list.toTop();
        viewer.close();
        leaveWeb(conversation);
        if (conversation.length > 0) {
            Phone.open = conversation;
            Qt.callLater(chat.focusField);
        } else {
            Phone.open = "";
            Qt.callLater(focusList);
        }
    }
    // A conversation is never on the page's tab.
    function leaveWeb(conversation: string): void {
        if (conversation.length > 0 && Phone.filter === "whatsapp") {
            Phone.filter = "all";
        }
    }
    function openWeb(): void {
        account.end();
        chat.keepDraft();
        details = false;
        pane = "chat";
        inside = false;
        Phone.filter = "whatsapp";
        Qt.callLater(focusList);
    }
    // From its tab, or from its row in Settings, where Back then goes.
    property bool fromSettings: false
    function setUp(service: string, settings: bool): void {
        // Its page does the signing in.
        if (service === "whatsapp" && !WhatsApp.connected) {
            Phone.connectService(service);
            openWeb();
            return;
        }
        account.end();
        chat.keepDraft();
        details = false;
        fromSettings = settings;
        account.begin(service);
        pane = "service";
        inside = true;
    }
    function focusList(): void {
        if (webShown) {
            web.forceActiveFocus();
        } else {
            list.focusSearch();
        }
    }
    function openChat(conversation: string): void {
        leaveWeb(conversation);
        details = details && wide;
        pane = "chat";
        inside = true;
        Phone.open = conversation;
        Qt.callLater(chat.focusField);
    }
    function leave(): void {
        account.end();
        chat.keepDraft();
        chat.closeEmoji();
        viewer.close();
    }
    function back(): void {
        account.end();
        chat.keepDraft();
        details = false;
        inside = false;
        focusList();
    }
    function openPane(name: string): void {
        account.end();
        chat.keepDraft();
        details = false;
        pane = name;
        inside = true;
        if (name === "new") {
            fresh.begin();
        }
    }
    function fillWide(): void {
        if (wide && pane === "chat" && Phone.filter !== "whatsapp" && Phone.open.length === 0 && Phone.conversations.count > 0) {
            Phone.open = Phone.conversations.at(0).id;
        }
    }
    onWideChanged: fillWide()
    Connections {
        target: Phone.conversations
        function onCountChanged() {
            view.fillWide();
        }
    }
    Connections {
        target: Phone
        function onOpenChanged() {
            // The open conversation was deleted.
            if (Phone.open.length === 0 && view.pane === "chat" && view.inside) {
                view.inside = false;
            }
            Qt.callLater(view.fillWide);
        }
        function onSaid(what, about) {
            toast.show(what === "deleted" ? qsTr("Deleted from this PC")
                : what === "deleted-there" ? qsTr("Deleted")
                : what === "refused" ? qsTr("Could not send it")
                : what === "not-fetched" ? qsTr("Could not get it. Check your internet connection")
                : what === "refused-edit" ? qsTr("This message can no longer be edited")
                : what === "refused-reaction" ? qsTr("That reaction is not allowed here")
                : what === "no-microphone" ? qsTr("No microphone was found")
                : what === "not-recorded" ? qsTr("The recording did not work. Try again")
                : what === "not-installed" ? qsTr("Could not install it. Try again in a moment")
                : what === "code" ? qsTr("Copied. It clears in 30 seconds")
                : what === "copied" ? qsTr("Copied")
                : what === "unreachable" ? qsTr("Your phone is out of reach")
                : what === "not-saved" ? qsTr("Could not save it")
                : what === "saved" ? qsTr("Saved to Downloads")
                : what === "saved-picture" ? qsTr("Saved to Pictures")
                : what === "calendar" ? qsTr("Added for %1, %2", "a day, then a time").arg(Look.longDay(about)).arg(Look.clock(about.getTime()))
                : what === "calendar-failed" ? qsTr("Could not add it to your calendar") : "");
        }
    }

    Keys.onEscapePressed: event => {
        if (viewer.open) {
            viewer.close();
        } else if (chat.cancel()) {
            // The emoji, an answer or an edit went first.
        } else if (view.details) {
            view.details = false;
        } else if (!view.windowed && view.inside) {
            view.back();
        } else if (!view.windowed) {
            view.closeWanted();
        } else {
            event.accepted = false;
        }
    }
    Keys.onPressed: event => {
        if (event.matches(StandardKey.Find)) {
            if (!view.wide) {
                view.back();
            }
            list.focusSearch();
            event.accepted = true;
        } else if (event.matches(StandardKey.New)) {
            view.openPane("new");
            event.accepted = true;
        } else if (view.readingChat && /^[^\s\x00-\x1f\x7f]/.test(event.text) && !(event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier))) {
            // Typing goes to the field from anywhere beside it.
            chat.type(event.text);
            event.accepted = true;
        }
    }

    UI.Spring {
        id: slide
        motion: view.inside ? UI.Style.springShift : UI.Style.springRoll
        to: view.inside ? 1 : 0
        // Slid away, the conversation is closed.
        onRunningChanged: {
            if (!running && !view.inside && !view.wide) {
                Phone.open = "";
                view.pane = "chat";
            }
        }
    }
    UI.Spring {
        id: side
        motion: UI.Style.springShift
        to: view.details ? 1 : 0
    }
    // 0 narrow, 1 with both beside each other.
    UI.Spring {
        id: spread
        motion: UI.Style.springMorph
        to: view.wide ? 1 : 0
    }

    Item {
        id: room
        anchors.fill: parent
        anchors.topMargin: strip.height
        clip: true

        readonly property real p: UI.Style.clamp01(spread.value)
        function mix(narrow: real, broad: real): real {
            return narrow + (broad - narrow) * p;
        }
        readonly property real listWidth: 320
        readonly property real sideWidth: mix(width, 280)
        // The chat gives way to the details while it stays readable;
        // beyond that they go over it.
        readonly property real gives: Math.max(0, Math.min(280, width - listWidth - 360)) * side.value
        readonly property real chatX: mix(width * (1 - slide.value), listWidth)
        readonly property real chatWidth: mix(width, width - listWidth - gives)

        ConversationList {
            id: list
            x: room.mix(-room.width * 0.25 * slide.value, 0)
            width: room.mix(room.width, web.visible ? room.width : room.listWidth)
            height: parent.height
            visible: room.p > 0.02 || slide.value < 0.985
            wide: view.wide
            pane: view.pane
            onPicked: conversation => view.openChat(conversation)
            onHitPicked: (conversation, message) => {
                view.openChat(conversation);
                Phone.reach(message);
            }
            onComposeWanted: view.openPane("new")
            onSettingsWanted: view.openPane("settings")
            web: Phone.filter === "whatsapp"
            webUnread: web.unread
            settingUp: view.wide && view.pane === "service" ? account.service : ""
            onServiceWanted: service => view.setUp(service, false)
            onFilterPicked: {
                view.pane = "chat";
                view.focusList();
            }
        }
        WebTab {
            id: web
            // Beside the filters, whose settings button it leaves alone.
            y: 40
            x: list.x
            width: parent.width
            height: parent.height - y
            z: view.wide ? 1 : 0
            visible: Phone.filter === "whatsapp" && (view.wide ? view.pane === "chat" : slide.value < 0.985)
            shown: view.webShown && visible
            narrow: view.targetWidth < 700
            corner: view.corner
        }

        // Kept inside the window's round corners wherever the chat is.
        Rectangle {
            x: Math.max(0, room.chatX)
            width: Math.max(0, room.width - x)
            height: parent.height
            visible: chat.visible
            color: UI.Style.windowOpaque
            bottomRightRadius: view.corner
            bottomLeftRadius: x < view.corner ? view.corner : 0
            Rectangle {
                anchors.fill: parent
                topLeftRadius: 12
                bottomRightRadius: parent.bottomRightRadius
                bottomLeftRadius: parent.bottomLeftRadius
                color: Look.deep
                opacity: UI.Style.dark ? room.p : 1
                Rectangle {
                    anchors.fill: parent
                    anchors.rightMargin: -2
                    anchors.bottomMargin: -2
                    topLeftRadius: 12
                    color: "transparent"
                    border.width: 1
                    border.color: UI.Style.divider
                    opacity: room.p
                }
            }
        }

        Item {
            id: front
            x: room.chatX
            width: room.chatWidth
            height: parent.height
            visible: room.p > 0.02 || slide.value > 0.005

            Chat {
                id: chat
                anchors.fill: parent
                visible: front.visible && view.pane === "chat" && Phone.open.length > 0 && !(view.wide && view.webShown)
                slim: !view.wide
                detailsOpen: view.details
                waiting: Phone.unread
                onBack: view.back()
                onDetailsWanted: view.details = !view.details
                onPictureWanted: (message, part) => viewer.show(message, part)
            }
            NewMessage {
                id: fresh
                anchors.fill: parent
                visible: view.pane === "new"
                slim: !view.wide
                waiting: Phone.unread
                onBack: view.back()
                onPicked: (number, name) => {
                    list.clearSearch();
                    view.pane = "chat";
                    Phone.writeTo(number, name);
                    Qt.callLater(chat.focusField);
                }
                onPersonPicked: (service, person, name) => {
                    list.clearSearch();
                    view.pane = "chat";
                    Phone.writeToPerson(service, person, name);
                    Qt.callLater(chat.focusField);
                }
            }
            ServicePane {
                id: account
                anchors.fill: parent
                visible: view.pane === "service"
                onBack: {
                    if (view.fromSettings) {
                        view.pane = "settings";
                    } else if (view.wide) {
                        view.pane = "chat";
                        view.fillWide();
                    } else {
                        view.back();
                    }
                }
            }
            SettingsPane {
                anchors.fill: parent
                visible: view.pane === "settings"
                onServiceWanted: service => view.setUp(service, true)
                slim: !view.wide
                waiting: Phone.unread
                onBack: view.back()
            }
        }

        Rectangle {
            x: room.width - room.sideWidth * side.value
            width: Math.max(0, room.width - x)
            height: parent.height
            visible: side.value > 0.005
            color: UI.Style.windowOpaque
            bottomRightRadius: view.corner
            bottomLeftRadius: x < view.corner ? view.corner : 0
        }
        Loader {
            x: room.width - room.sideWidth * side.value
            width: room.sideWidth
            height: parent.height
            active: side.value > 0.005 || view.details
            sourceComponent: Details {
                onCloseWanted: view.details = false
                onPictureWanted: (message, part) => viewer.show(message, part)
            }
        }
    }

    TitleStrip {
        id: strip
        width: parent.width
        windowed: view.windowed
        pinned: view.pinned
        corner: view.corner
    }

    Viewer {
        id: viewer
        anchors.fill: parent
        radius: view.corner
        Keys.onEscapePressed: close()
    }

    UI.Toast {
        id: toast
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 76
        duration: 1900
    }
}
