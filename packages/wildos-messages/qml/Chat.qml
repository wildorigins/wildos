import QtQuick
import QtQuick.Controls.Basic
import WildOS.UI as UI

// An open conversation.
Item {
    id: chat

    property bool slim: false
    property bool detailsOpen: false
    property int waiting: 0
    readonly property bool holding: composer.dialogOpen || menu.visible
    readonly property alias emojiOpen: composer.emojiOpen
    readonly property var conversation: Phone.conversation
    // Nothing that is there as it opens rises in.
    property bool settled: false

    signal back()
    signal detailsWanted()
    signal pictureWanted(var message, var part)

    function focusField(): void {
        composer.focusField();
    }
    function closeEmoji(): void {
        composer.closeEmoji();
    }
    function type(letters: string): void {
        if (composer.visible) {
            composer.type(letters);
        }
    }
    function reply(message: var): void {
        Phone.can(message.id, may => {
            if (may.reply && conversation.locked !== true) {
                composer.answer(message);
            }
        });
    }
    // The newest of one's own, when it can still be changed.
    function amendLast(): void {
        for (let row = 0; row < Math.min(list.count, 30); ++row) {
            const message = list.itemAtIndex(row)?.entry;
            if (message?.out) {
                Phone.can(message.id, may => {
                    if (may.edit && composer.empty) {
                        composer.amend(message);
                    }
                });
                return;
            }
        }
    }
    // What Escape puts away first. False when there was nothing.
    function cancel(): bool {
        return visible && composer.cancel();
    }
    property string writing
    function keepDraft(): void {
        draftSoon.stop();
        if (writing.length > 0 && drafted !== composer.draft.trim()) {
            drafted = composer.draft.trim();
            Phone.setDraft(writing, drafted);
        }
    }
    property string drafted
    function begin(): void {
        keepDraft();
        settled = false;
        writing = Phone.open;
        drafted = Phone.conversation.draft ?? "";
        composer.load(drafted);
        settle.restart();
    }
    Component.onCompleted: begin()
    Connections {
        target: Phone
        function onOpenChanged() {
            chat.begin();
        }
        function onFound(row) {
            list.positionViewAtIndex(row, ListView.Center);
            Qt.callLater(() => list.itemAtIndex(row)?.flash());
        }
    }
    Timer {
        id: settle
        interval: 400
        onTriggered: chat.settled = true
    }
    Timer {
        id: draftSoon
        interval: 1000
        onTriggered: chat.keepDraft()
    }

    PaneHead {
        id: head
        width: parent.width
        slim: chat.slim
        waiting: chat.waiting
        title: chat.conversation.name ?? ""
        detail: Look.about(chat.conversation)
        onBack: chat.back()
        lead: Face {
            size: 34
            service: chat.conversation.service ?? ""
            name: chat.conversation.name ?? ""
            group: chat.conversation.group === true
            photo: chat.conversation.photo ?? ""
        }
        UI.IconButton {
            compact: true
            iconName: "info"
            iconSize: 18
            stroke: 1.7
            iconColor: chat.detailsOpen ? UI.Style.accent : UI.Style.inkMuted
            tip: qsTr("Details")
            onClicked: chat.detailsWanted()
        }
    }

    ListView {
        id: list
        anchors.top: head.bottom
        anchors.bottom: closed.visible ? closed.top : composer.top
        x: 18
        width: parent.width - 36
        clip: true
        model: Phone.messages
        verticalLayoutDirection: ListView.BottomToTop
        boundsBehavior: Flickable.StopAtBounds
        cacheBuffer: 600
        header: Column {
            width: list.width
            Item { width: 1; height: 8 }
            Loader {
                width: parent.width
                active: chat.conversation.sponsored !== undefined
                sourceComponent: Sponsored { message: chat.conversation.sponsored }
            }
        }
        footer: Item { height: 14 }
        ScrollBar.vertical: UI.ScrollBar {
            parent: chat
            anchors.right: parent?.right
            anchors.top: list.top
            anchors.bottom: list.bottom
        }

        // At the newest message, a new one is shown as it comes. Further
        // up, reading, nothing moves.
        property bool atNewest: true
        // Judged once everything has settled, so that a message coming in does
        // not count as scrolling away. The wheel and the scroll bar do not
        // show in moving or flicking.
        function judge(): void {
            atNewest = contentY + height >= originY + contentHeight - 8;
        }
        onMovementEnded: judge()
        onContentYChanged: {
            Qt.callLater(judge);
            if (Phone.more && contentY - originY < 400 && count > 0) {
                Phone.loadMore();
            }
        }
        onCountChanged: if (atNewest) Qt.callLater(list.positionViewAtBeginning)
        onHeightChanged: if (atNewest) positionViewAtBeginning()

        delegate: Bubble {
            id: bubble
            width: list.width
            onScreen: Phone.looking && y + height > list.contentY && y < list.contentY + list.height
            messenger: chat.conversation.service ?? ""
            group: chat.conversation.group === true
            onPictureWanted: part => chat.pictureWanted(entry, part)
            onMenuWanted: (x, y) => menu.show(bubble, entry, x, y)
            answerable: messenger.length > 0 && chat.conversation.locked !== true
            onReplyWanted: chat.reply(entry)
            required property int index
            ListView.onAdd: if (chat.settled && index < 4 && list.atNewest) rise()
        }
    }

    // Back to the newest from further up, with how many came meanwhile.
    UI.IconButton {
        id: down
        readonly property bool wanted: !list.atNewest && list.contentHeight > list.height * 1.5
        property int missed: 0
        onWantedChanged: if (!wanted) missed = 0
        anchors.right: list.right
        anchors.bottom: list.bottom
        anchors.bottomMargin: 10
        z: 1
        enabled: wanted
        opacity: wanted ? 1 : 0
        visible: opacity > 0
        Behavior on opacity { NumberAnimation { duration: UI.Style.motionFast } }
        iconName: "chevron-down"
        iconSize: 18
        tip: qsTr("Jump to the newest")
        onClicked: {
            list.atNewest = true;
            list.positionViewAtBeginning();
            composer.focusField();
        }
        background: Rectangle {
            radius: height / 2
            // Solid, as the messages pass behind it.
            color: UI.Style.windowOpaque
            border.width: 1
            border.color: UI.Style.borderGlass
            Rectangle {
                anchors.fill: parent
                radius: parent.radius
                color: down.hovered ? UI.Style.surfaceSubtleHover : UI.Style.surfaceRaised
            }
        }
        Badge {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.verticalCenter: parent.top
            count: down.missed
        }
        Connections {
            target: Phone
            function onArrived() {
                if (down.wanted) {
                    ++down.missed;
                }
            }
        }
    }

    UI.Menu {
        id: menu
        minimumWidth: 190
        property string message
        property var reactions: []
        property var chosen: []
        // Closing gives the keyboard back to what opened the menu, which is
        // the button by the message. Once something is picked it is the
        // field's, whatever had it before.
        property bool picked: false
        onAboutToShow: picked = false
        onRunningChanged: picked = true
        onClosed: {
            if (picked && composer.visible) {
                Qt.callLater(composer.focusField);
            }
        }

        // The ones Telegram and Signal offer first, in a row over the rest.
        Item {
            visible: menu.reactions.length > 0
            implicitWidth: strip.width + 8
            implicitHeight: visible ? 42 : 0
            height: implicitHeight
            Row {
                id: strip
                x: 4
                y: 2
                Repeater {
                    model: menu.reactions
                    delegate: Rectangle {
                        id: reaction
                        required property string modelData
                        readonly property bool on: menu.chosen.includes(modelData)
                        width: 36
                        height: 36
                        radius: 18
                        color: on ? UI.Style.surfaceSelected : over.containsMouse ? UI.Style.surfaceSubtleHover : UI.Style.surfaceSubtleHoverClear
                        Accessible.role: Accessible.Button
                        Accessible.name: qsTr("React with %1").arg(modelData)
                        Text {
                            anchors.centerIn: parent
                            text: reaction.modelData
                            font.family: "Noto Color Emoji"
                            font.pixelSize: 21
                            scale: grow.value
                            UI.Spring {
                                id: grow
                                motion: UI.Style.springRelease
                                to: over.containsMouse && !UI.Style.reducedMotion ? 1.18 : 1
                            }
                        }
                        MouseArea {
                            id: over
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: {
                                menu.picked = true;
                                Phone.react(menu.message, reaction.modelData, !reaction.on);
                                menu.dismiss();
                            }
                        }
                    }
                }
            }
        }

        function show(bubble: Item, message: var, x: real, y: real): void {
            Phone.can(message.id, may => {
                if (!bubble) {
                    return;
                }
                const open = chat.conversation.locked !== true;
                const all = [];
                if (may.reply && open) {
                    all.push({ text: qsTr("Reply"), icon: "back", run: () => composer.answer(message) });
                }
                if (may.edit && open) {
                    all.push({ text: qsTr("Edit"), icon: "pencil", run: () => composer.amend(message) });
                }
                if (message.code) {
                    all.push({ text: qsTr("Copy %1").arg(message.code), icon: "copy", run: () => Phone.copyCode(message.id) });
                } else if (message.text) {
                    all.push({ text: qsTr("Copy"), icon: "copy", run: () => Phone.copyText(message.text) });
                }
                for (const part of message.kind === "sticker" ? [] : message.parts ?? []) {
                    all.push({ text: qsTr("Save"), icon: "download", run: () => Phone.attachment(message.id, part, "save") });
                }
                if (may.everyone) {
                    all.push({ text: qsTr("Delete for everyone"), icon: "trash", danger: true, run: () => Phone.removeMessage(message.id, true) });
                }
                if (may.delete !== false) {
                    all.push({ text: may.everyone ? qsTr("Delete for me") : qsTr("Delete"), icon: "trash", danger: true, run: () => Phone.removeMessage(message.id) });
                }
                menu.message = message.id;
                menu.reactions = may.reactions ?? [];
                menu.chosen = (message.reactions ?? []).filter(r => r.mine).map(r => r.emoji);
                entries = all;
                popup(bubble, x, y);
            });
        }
    }

    // In place of the field where only some may write.
    Item {
        id: closed
        visible: chat.conversation.locked === true
        anchors.bottom: parent.bottom
        width: parent.width
        height: visible ? 52 : 0
        UI.Label {
            anchors.centerIn: parent
            width: parent.width - 36
            horizontalAlignment: Text.AlignHCenter
            text: chat.conversation.kind === "channel" ? qsTr("Only its admins write in this channel") : qsTr("You cannot write here")
            size: 13
            color: Look.sub
        }
    }

    Composer {
        id: composer
        service: chat.conversation.service ?? ""
        visible: !closed.visible
        anchors.bottom: parent.bottom
        width: parent.width
        onTextChanged: {
            draftSoon.restart();
            if (chat.settled) {
                Phone.typing(composer.text.trim().length > 0 ? "text" : "");
            }
        }
        onLastWanted: chat.amendLast()
        onSent: {
            chat.drafted = "";
            draftSoon.stop();
            list.atNewest = true;
            list.positionViewAtBeginning();
        }
    }

    DropArea {
        anchors.fill: parent
        keys: ["text/uri-list"]
        enabled: composer.visible
        onDropped: drop => composer.add(drop.urls)
        Rectangle {
            anchors.fill: parent
            anchors.margins: 8
            visible: parent.containsDrag
            radius: 12
            color: Qt.alpha(UI.Style.accent, 0.12)
            border.width: 2
            border.color: UI.Style.accent
        }
    }
}
