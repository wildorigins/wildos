import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Templates as T
import WildOS.UI as UI

// Search, the conversations, and the phone they are on.
Item {
    id: list

    property bool wide: false
    property string pane: "chat"
    // A messenger's page covers all but the row of filters.
    property bool web: false
    property int webUnread: 0
    // The messenger that is being set up beside the list.
    property string settingUp
    readonly property bool searching: search.text.trim().length > 0
    property var people: []
    property var hits: []

    readonly property string sought: search.text.trim()

    signal picked(string conversation)
    signal hitPicked(string conversation, string message)
    signal composeWanted()
    signal settingsWanted()
    signal serviceWanted(string service)
    signal filterPicked()

    function clearSearch(): void {
        search.clear();
    }
    function focusSearch(): void {
        search.forceActiveFocus();
    }
    function toTop(): void {
        rows.positionViewAtBeginning();
    }

    property int asked: 0
    function look(): void {
        const words = search.text.trim();
        const mine = ++asked;
        if (words.length === 0) {
            people = [];
            hits = [];
            return;
        }
        Phone.search(words, found => {
            if (mine !== asked) {
                return;
            }
            hits = found;
        });
        const some = [];
        for (const c of Phone.everyConversation()) {
            const numbers = (c.numbers ?? []).join(", ");
            if (c.name.toLowerCase().includes(words.toLowerCase()) || numbers.replace(/ /g, "").includes(words.replace(/ /g, ""))) {
                some.push({ conversation: c.id, name: c.name, detail: numbers, group: c.group, person: true, service: c.service });
            }
        }
        people = some;
    }

    Row {
        id: top
        x: 12
        y: 2
        width: parent.width - 24
        height: list.web ? 0 : 44
        visible: !list.web
        spacing: 6

        UI.SearchField {
            id: search
            width: parent.width - 40
            height: 34
            iconLeading: true
            iconInset: 11
            leftPadding: 34
            placeholderText: qsTr("Search")
            accessibleName: qsTr("Search messages")
            onTextChanged: list.look()
            onDownPressed: {
                if (list.searching) {
                    results.currentIndex = Math.min(1, results.count - 1);
                    results.forceActiveFocus();
                } else {
                    rows.forceActiveFocus();
                }
            }
            onAccepted: {
                const first = results.model[1];
                if (first?.person) {
                    list.picked(first.conversation);
                } else if (first) {
                    list.hitPicked(first.conversation, first.id);
                }
            }
        }
        UI.IconButton {
            compact: true
            glyph: Look.compose
            iconSize: 18
            stroke: 1.7
            iconColor: UI.Style.inkMuted
            tip: qsTr("New message")
            onClicked: list.composeWanted()
        }
    }

    // Which of them to show. One that is not connected is there too, and
    // sets it up.
    Row {
        id: filters
        readonly property bool shown: Phone.services.length > 0
        anchors.top: top.bottom
        x: 12
        height: shown ? 40 : 0
        visible: shown
        spacing: 2
        Repeater {
            model: [{ id: "all", title: qsTr("All") }, { id: "sms", title: qsTr("Texts") }].concat(Phone.services)
            delegate: T.AbstractButton {
                id: choice
                required property var modelData
                readonly property bool unset: modelData.connected === false
                readonly property bool on: list.settingUp.length > 0 ? list.settingUp === modelData.id : Phone.filter === modelData.id
                height: 32
                width: Math.max(38, modelData.id === "all" ? word.implicitWidth + 26 : 38)
                hoverEnabled: true
                Accessible.role: Accessible.RadioButton
                Accessible.name: unset ? modelData.title + ", " + qsTr("Not connected") : modelData.web === true && list.webUnread > 0 ? modelData.title + ", " + qsTr("%1 unread").arg(list.webUnread) : modelData.title
                Accessible.checked: on
                onClicked: {
                    if (unset) {
                        list.serviceWanted(modelData.id);
                        return;
                    }
                    Phone.filter = modelData.id;
                    list.toTop();
                    list.look();
                    list.filterPicked();
                }
                background: Rectangle {
                    radius: 8
                    color: choice.on ? UI.Style.surfaceSelected : choice.down ? UI.Style.surfaceSubtlePressed : choice.hovered ? UI.Style.surfaceSubtleHover : UI.Style.surfaceSubtleHoverClear
                    Behavior on color { ColorAnimation { duration: UI.Style.rowHoverDuration } }
                    UI.FocusRing { visible: choice.visualFocus }
                }
                contentItem: Item {
                    UI.Label {
                        id: word
                        visible: choice.modelData.id === "all"
                        anchors.centerIn: parent
                        text: choice.modelData.title
                        size: 13
                        color: choice.on ? UI.Style.ink : UI.Style.inkMuted
                    }
                    UI.Icon {
                        visible: choice.modelData.id === "sms"
                        anchors.centerIn: parent
                        name: "phone"
                        size: 16
                        strokeWidth: 1.7
                        color: choice.on ? UI.Style.ink : UI.Style.inkMuted
                    }
                    ServiceLogo {
                        anchors.centerIn: parent
                        service: choice.modelData.id
                        opacity: choice.unset && !choice.hovered && !choice.on ? 0.45 : 1
                    }
                    Rectangle {
                        visible: choice.modelData.web === true && list.webUnread > 0
                        anchors.right: parent.right
                        anchors.rightMargin: 5
                        y: 4
                        width: 8
                        height: 8
                        radius: 4
                        color: UI.Style.accent
                    }
                }
                UI.LazyTooltip {
                    shown: choice.hovered && text.length > 0
                    text: choice.modelData.id === "all" ? "" : choice.modelData.title
                }
            }
        }
    }

    UI.IconButton {
        visible: list.web
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.verticalCenter: filters.verticalCenter
        anchors.verticalCenterOffset: -4
        compact: true
        iconName: "cog"
        iconSize: 17
        stroke: 1.7
        iconColor: UI.Style.inkMuted
        tip: qsTr("Settings")
        onClicked: list.settingsWanted()
    }

    component Empty: Column {
        id: empty
        property string title
        property string words
        property bool button: false
        spacing: 6
        UI.Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: empty.title
            font.weight: UI.Style.weightSemiBold
        }
        UI.Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: empty.words
            size: 13
            color: UI.Style.inkMuted
        }
        Item {
            width: 1
            height: 6
            visible: empty.button
        }
        UI.Button {
            anchors.horizontalCenter: parent.horizontalCenter
            visible: empty.button
            kind: "primary"
            text: qsTr("Phone settings")
            onClicked: Phone.openPhoneSettings()
        }
    }

    ListView {
        id: rows
        visible: !list.searching
        anchors.top: filters.bottom
        anchors.bottom: foot.top
        x: 8
        width: parent.width - 16
        clip: true
        model: Phone.conversations
        boundsBehavior: Flickable.StopAtBounds
        keyNavigationEnabled: true
        activeFocusOnTab: true
        reuseItems: true
        // The way to the archived ones, and back.
        header: T.AbstractButton {
            id: archive
            readonly property int count: Phone.archive.count ?? 0
            width: rows.width
            height: visible ? 44 : 0
            visible: count > 0
            leftPadding: 10
            rightPadding: 10
            hoverEnabled: true
            // A click must not hand the first row the focus.
            focusPolicy: Qt.TabFocus
            text: qsTr("Archived")
            Accessible.name: Phone.inArchive ? qsTr("Back to all conversations") : text + ", " + count
            onClicked: {
                Phone.inArchive = !Phone.inArchive;
                list.toTop();
            }
            Keys.onReturnPressed: clicked()
            Keys.onEnterPressed: clicked()
            background: Rectangle {
                radius: 10
                color: archive.down ? UI.Style.surfaceSubtlePressed : archive.hovered ? UI.Style.surfaceSubtleHover : UI.Style.surfaceSubtleHoverClear
                Behavior on color { ColorAnimation { duration: UI.Style.rowHoverDuration } }
                UI.FocusRing { visible: archive.visualFocus }
            }
            contentItem: Item {
                UI.Icon {
                    x: 12
                    anchors.verticalCenter: parent.verticalCenter
                    name: Phone.inArchive ? "back" : "box"
                    size: 18
                    strokeWidth: 1.7
                    color: UI.Style.inkMuted
                }
                UI.Label {
                    x: 54
                    width: parent.width - x - 40
                    anchors.verticalCenter: parent.verticalCenter
                    text: archive.text
                    font.weight: Phone.inArchive ? UI.Style.weightSemiBold : UI.Style.weightMedium
                }
                UI.Label {
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    visible: !Phone.inArchive
                    text: archive.count
                    size: 12
                    color: Look.sub
                }
            }
        }
        ScrollBar.vertical: UI.ScrollBar {}
        // A conversation with something new glides up to its place.
        move: Transition {
            NumberAnimation { properties: "y"; duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
        moveDisplaced: Transition {
            NumberAnimation { properties: "y"; duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
        displaced: Transition {
            NumberAnimation { properties: "y"; duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }

        delegate: ConversationRow {
            required property var entry
            width: rows.width
            name: entry.name
            busy: (entry.typing ?? []).length > 0
            photo: entry.photo ?? ""
            detail: busy ? Look.writing(entry) : entry.draft && !(current && list.wide) ? qsTr("Draft: %1").arg(entry.draft.replace(/\s+/g, " ")) : Look.preview(entry.last)
            time: Look.shortTime(entry.time)
            group: entry.group === true
            service: entry.service ?? ""
            pinned: entry.pinned === true
            muted: entry.muted === true
            unread: entry.unread ?? 0
            current: list.wide && list.pane === "chat" && Phone.open === entry.id
            onClicked: list.picked(entry.id)
            onMenuWanted: (x, y) => rowMenu.show(this, entry, x, y)
        }

        Empty {
            anchors.horizontalCenter: parent.horizontalCenter
            y: parent.height * 0.3
            width: Math.min(parent.width - 40, 280)
            visible: Phone.ready && rows.count === 0
            readonly property bool linked: Phone.phones.length > 0
            readonly property bool off: linked && Phone.phone.on !== true
            title: Phone.mixed ? qsTr("No messages yet") : !linked ? qsTr("Link your phone to see its texts here") : off ? qsTr("Texts are off for %1").arg(Phone.phone.name ?? "") : qsTr("No messages yet")
            words: Phone.mixed ? qsTr("They show up here as they come.") : !linked ? (Phone.computers.length > 0 ? qsTr("Is your phone linked to another of your PCs? Open Messages there, then Settings, and turn on its texts for this PC.") : qsTr("You can read and answer them from this PC.")) : off ? qsTr("Turn on Texts for it here and in Wild OS Link on the phone.")
                 : Phone.phone.connected ? qsTr("Texts on your phone show up here.") : qsTr("They come when your phone is in reach.")
            button: !Phone.mixed && (!linked || off)
        }
    }

    ListView {
        id: results
        visible: list.searching
        anchors.fill: rows
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        // The arrow keys go over the headings, and back up to the search field.
        Keys.onPressed: event => {
            if (event.key !== Qt.Key_Down && event.key !== Qt.Key_Up) {
                return;
            }
            event.accepted = true;
            const step = event.key === Qt.Key_Down ? 1 : -1;
            let to = currentIndex + step;
            while (model[to]?.head !== undefined) {
                to += step;
            }
            if (to < 0) {
                search.forceActiveFocus();
            } else if (to < count) {
                currentIndex = to;
            }
        }
        ScrollBar.vertical: UI.ScrollBar {}
        model: {
            const all = [];
            if (list.people.length > 0) {
                all.push({ head: qsTr("People") }, ...list.people);
            }
            if (list.hits.length > 0) {
                all.push({ head: qsTr("Messages") }, ...list.hits);
            }
            return all.length > 0 ? all : [{ head: qsTr("Nothing found") }];
        }
        delegate: FocusScope {
            id: slot
            required property var modelData
            width: results.width
            height: loader.height
            Loader {
                id: loader
                width: parent.width
                focus: true
                sourceComponent: slot.modelData.head !== undefined ? head : hit
                onLoaded: if (item instanceof ConversationRow) item.focus = true
            }
            Component {
                id: head
                UI.Label {
                    leftPadding: 10
                    topPadding: 10
                    bottomPadding: 4
                    text: slot.modelData.head
                    size: 12.5
                    color: Look.sub
                }
            }
            Component {
                id: hit
                ConversationRow {
                    readonly property var entry: slot.modelData
                    name: entry.name ?? ""
                    nameWords: entry.person ? list.sought : ""
                    detail: entry.person ? entry.detail : entry.text ?? ""
                    words: entry.person ? "" : list.sought
                    time: entry.person ? "" : Look.shortTime(entry.time)
                    group: entry.group === true
                    service: entry.service ?? ""
                    photo: Phone.conversations.at(Phone.conversations.rowOf(entry.conversation ?? ""))?.photo ?? ""
                    onClicked: entry.person ? list.picked(entry.conversation) : list.hitPicked(entry.conversation, entry.id)
                }
            }
        }
    }

    UI.Menu {
        id: rowMenu
        minimumWidth: 190
        function show(row: Item, entry: var, x: real, y: real): void {
            entries = [
                { text: entry.pinned ? qsTr("Take off the top") : qsTr("Keep at the top"), icon: entry.pinned ? "unpin" : "pin", run: () => Phone.setPinned(entry.id, !entry.pinned) },
                { text: entry.muted ? qsTr("Unmute") : qsTr("Mute"), icon: entry.muted ? "bell" : "bell-off", run: () => Phone.setMuted(entry.id, !entry.muted) },
                { text: entry.unread > 0 ? qsTr("Mark as read") : qsTr("Mark as unread"), icon: entry.unread > 0 ? "mail-open" : "mail", run: () => Phone.markRead(entry.id, entry.unread > 0) }
            ];
            // A messenger's would go from the account, not just from here.
            if (entry.service) {
                entries = entries.concat([{ text: entry.archived ? qsTr("Unarchive") : qsTr("Archive"), icon: "box", run: () => Phone.setArchived(entry.id, !entry.archived) }]);
            } else {
                entries = entries.concat([{ text: qsTr("Delete"), icon: "trash", danger: true, run: () => Phone.removeConversation(entry.id) }]);
            }
            popup(row, x, y);
        }
    }

    Item {
        id: foot
        anchors.bottom: parent.bottom
        width: parent.width
        height: 52
        Rectangle {
            width: parent.width
            height: 1
            color: UI.Style.divider
        }
        UI.Icon {
            id: phoneIcon
            x: 20
            anchors.verticalCenter: parent.verticalCenter
            visible: Phone.phones.length > 0
            name: "phone"
            size: 17
            strokeWidth: 1.7
            color: UI.Style.inkMuted
        }
        UI.Label {
            anchors.left: phoneIcon.right
            anchors.leftMargin: 10
            anchors.right: cog.left
            anchors.rightMargin: 10
            anchors.verticalCenter: parent.verticalCenter
            visible: phoneIcon.visible
            text: Phone.phone.connected ? Phone.phone.name ?? "" : qsTr("Phone out of reach")
            size: 13
            color: UI.Style.inkMuted
        }
        UI.IconButton {
            id: cog
            anchors.right: parent.right
            anchors.rightMargin: 10
            anchors.verticalCenter: parent.verticalCenter
            compact: true
            iconName: "cog"
            iconSize: 17
            stroke: 1.7
            iconColor: UI.Style.inkMuted
            tip: qsTr("Settings")
            onClicked: list.settingsWanted()
        }
    }
}
