import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Dialogs
import QtQuick.Templates as T
import WildOS.UI as UI

// Where a text is written: pictures to go with it on top, then the field
// with its buttons in one outline.
Item {
    id: composer

    property alias text: field.text
    property var files: []
    readonly property bool dialogOpen: chooser.visible
    property string service
    readonly property int most: service.length > 0 ? 10 : 3

    // The message being answered, or the one of theirs being changed.
    property var replying: null
    property var editing: null
    property string kept
    // What stays with the chat, which an edit is not.
    readonly property string draft: editing ? kept : field.text
    // As far as the field grows before it scrolls.
    readonly property real tallest: Math.max(114, Math.min(260, (parent?.height ?? 0) * 0.35))
    readonly property bool recording: tape.status === Loader.Ready
    readonly property bool empty: field.text.trim().length === 0 && files.length === 0

    signal sent()
    // Up in an empty field, for the message last sent.
    signal lastWanted()

    implicitHeight: box.height + (tray.visible ? tray.height + 8 : 0) + (above.visible ? above.height + 8 : 0) + 20

    function focusField(): void {
        field.forceActiveFocus();
    }
    // A letter typed with the keyboard elsewhere in the chat.
    function type(letters: string): void {
        if (!recording) {
            focusField();
            field.insert(field.cursorPosition, letters);
        }
    }
    function answer(message: var): void {
        stopEditing();
        replying = message;
        focusField();
    }
    function amend(message: var): void {
        if (!editing) {
            kept = field.text;
        }
        replying = null;
        files = [];
        editing = message;
        field.text = message.text;
        field.cursorPosition = field.text.length;
        focusField();
    }
    function stopEditing(): void {
        if (editing) {
            editing = null;
            field.text = kept;
            field.cursorPosition = kept.length;
            kept = "";
        }
    }
    // One thing at a time, the newest first.
    function cancel(): bool {
        if (recording) {
            tape.item.finish(false);
        } else if (picker.visible) {
            closeEmoji();
            focusField();
        } else if (editing) {
            stopEditing();
        } else if (replying) {
            replying = null;
        } else {
            return false;
        }
        return true;
    }
    function record(): void {
        closeEmoji();
        tape.setSource("Recorder.qml", { ending: service === "signal" ? "m4a" : "ogg" });
        Phone.typing("voice");
    }
    function more(extra: var): var {
        return replying ? Object.assign({ reply: replying.id }, extra) : extra;
    }
    function done(): void {
        replying = null;
        sent();
    }
    function add(urls: var): void {
        const all = files.slice();
        for (const url of urls) {
            if (all.length < most && all.indexOf(String(url)) < 0) {
                all.push(String(url));
            }
        }
        files = all;
        focusField();
    }
    function load(draft: string): void {
        tape.source = "";
        editing = null;
        replying = null;
        kept = "";
        field.text = draft;
        field.cursorPosition = draft.length;
        files = [];
        picker.visible = false;
    }
    function send(): void {
        const words = field.text.trim();
        if (editing) {
            if (words.length > 0 || editing.parts?.length > 0) {
                if (words !== editing.text) {
                    Phone.edit(editing.id, words);
                }
                stopEditing();
                picker.visible = false;
            }
            return;
        }
        if (words.length === 0 && files.length === 0) {
            return;
        }
        Phone.send(words, files, more({}));
        field.clear();
        files = [];
        picker.visible = false;
        focusField();
        done();
    }

    Loader {
        id: tape
    }
    Connections {
        target: tape.item
        function onDone(file, seconds) {
            tape.source = "";
            if (seconds > 0) {
                Phone.send("", [file], composer.more({ voice: seconds }));
                composer.done();
            } else {
                Phone.typing("");
            }
            composer.focusField();
        }
        function onFailed(why) {
            tape.source = "";
            Phone.typing("");
            Phone.said(why);
        }
    }

    FileDialog {
        id: chooser
        title: qsTr("Add a picture or file")
        fileMode: FileDialog.OpenFiles
        nameFilters: [qsTr("Pictures") + " (*.jpg *.jpeg *.png *.gif *.webp *.heic *.bmp)", qsTr("All files") + " (*)"]
        onAccepted: composer.add(selectedFiles)
    }

    Item {
        id: above
        visible: composer.replying !== null || composer.editing !== null
        x: 12
        y: 8
        width: parent.width - 24
        height: visible ? quote.implicitHeight + 6 : 0
        Quote {
            id: quote
            x: 4
            y: 3
            width: parent.width - 44
            bar: UI.Style.accentText
            reply: composer.editing ? { out: false, by: qsTr("Editing message"), text: composer.editing.text, kind: composer.editing.kind }
                : composer.replying && !composer.replying.out && !composer.replying.by ? Object.assign({}, composer.replying, { by: Phone.conversation.name }) : composer.replying
        }
        UI.IconButton {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            compact: true
            iconName: "close"
            iconSize: 14
            stroke: 1.7
            iconColor: UI.Style.inkMuted
            tip: qsTr("Cancel")
            onClicked: composer.cancel()
        }
    }

    Row {
        id: tray
        x: 12
        y: above.visible ? above.y + above.height + 8 : 8
        height: 64
        spacing: 8
        visible: composer.files.length > 0
        Repeater {
            model: composer.files
            delegate: Rectangle {
                id: thumb
                required property string modelData
                required property int index
                width: 92
                height: 64
                radius: 8
                color: UI.Style.surfaceControl
                clip: true
                Image {
                    id: shot
                    anchors.fill: parent
                    asynchronous: true
                    fillMode: Image.PreserveAspectCrop
                    sourceSize.width: 184
                    source: /\.(jpe?g|png|gif|webp|heic|bmp)$/i.test(thumb.modelData) ? thumb.modelData : ""
                }
                UI.Label {
                    visible: shot.status !== Image.Ready
                    anchors.fill: parent
                    anchors.margins: 8
                    anchors.rightMargin: 26
                    wrapMode: Text.WrapAnywhere
                    size: 11
                    text: decodeURIComponent(thumb.modelData.split("/").pop())
                }
                Rectangle {
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 4
                    width: 20
                    height: 20
                    radius: 6
                    color: Qt.rgba(16 / 255, 18 / 255, 24 / 255, remove.containsMouse ? 1 : 0.8)
                    Accessible.role: Accessible.Button
                    Accessible.name: qsTr("Remove")
                    UI.Icon {
                        anchors.centerIn: parent
                        name: "close"
                        size: 12
                        color: "#ffffff"
                    }
                    MouseArea {
                        id: remove
                        anchors.fill: parent
                        hoverEnabled: true
                        onClicked: composer.files = composer.files.filter((f, i) => i !== thumb.index)
                    }
                }
            }
        }
    }

    Rectangle {
        id: box
        x: 12
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 12
        width: parent.width - 24
        height: scroll.height + 8
        radius: 11
        color: Look.field
        border.width: 1
        border.color: field.activeFocus ? UI.Style.accent : Look.fieldEdge

        UI.IconButton {
            id: attach
            visible: !composer.recording
            enabled: composer.editing === null
            x: 4
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 4
            compact: true
            glyph: Look.clip
            iconSize: 18
            stroke: 1.7
            iconColor: UI.Style.inkMuted
            tip: qsTr("Add a picture or file")
            onClicked: chooser.open()
        }

        Flickable {
            id: scroll
            visible: !composer.recording
            anchors.left: attach.right
            anchors.leftMargin: 2
            anchors.right: smile.left
            anchors.rightMargin: 2
            y: 4
            height: Math.max(34, Math.min(composer.tallest, field.contentHeight + field.topPadding + field.bottomPadding))
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            contentWidth: width
            ScrollBar.vertical: UI.ScrollBar {}
            T.TextArea.flickable: UI.TextArea {
                id: field
                background: null
                leftPadding: 4
                rightPadding: 4
                topPadding: Math.max(4, (34 - metrics.height) / 2)
                bottomPadding: topPadding
                implicitHeight: contentHeight + topPadding + bottomPadding
                font.pixelSize: UI.Style.px(14)
                font.letterSpacing: UI.Style.tracking(UI.Style.px(14))
                textFormat: TextEdit.PlainText
                placeholderText: composer.service === "telegram" ? qsTr("Telegram message") : composer.service === "signal" ? qsTr("Signal message") : qsTr("Text message")
                accessibleName: qsTr("Message")
                FontMetrics {
                    id: metrics
                    font: field.font
                }
                Keys.priority: Keys.BeforeItem
                Keys.onPressed: event => {
                    if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && !(event.modifiers & Qt.ShiftModifier) && preeditText.length === 0) {
                        composer.send();
                        event.accepted = true;
                    } else if (event.key === Qt.Key_Up && !(event.modifiers & ~Qt.KeypadModifier) && composer.empty && !composer.editing && preeditText.length === 0) {
                        composer.lastWanted();
                        event.accepted = true;
                    } else if (event.matches(StandardKey.Paste)) {
                        const picture = Phone.pastedPicture();
                        if (picture.length > 0) {
                            composer.add([picture]);
                            event.accepted = true;
                        }
                    }
                }
            }
        }

        UI.IconButton {
            id: smile
            visible: !composer.recording
            anchors.right: go.left
            anchors.rightMargin: 2
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 4
            compact: true
            glyph: Look.smile
            iconSize: 18
            stroke: 1.7
            iconColor: UI.Style.inkMuted
            tip: picker.visible ? "" : composer.service === "telegram" ? qsTr("Emoji, GIFs and stickers") : qsTr("Emoji")
            onClicked: {
                if (picker.visible) {
                    composer.closeEmoji();
                } else {
                    picker.begin();
                }
            }
        }

        Row {
            visible: composer.recording
            x: 4
            anchors.verticalCenter: parent.verticalCenter
            spacing: 8
            UI.IconButton {
                compact: true
                iconName: "trash"
                iconSize: 17
                iconColor: UI.Style.inkMuted
                tip: qsTr("Delete recording")
                onClicked: composer.cancel()
            }
            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: 9
                height: 9
                radius: 4.5
                color: UI.Style.danger
                // Once a second, with the time, and nothing in between.
                opacity: UI.Style.reducedMotion || (tape.item?.seconds ?? 0) % 2 === 0 ? 1 : 0.35
            }
            UI.Label {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("Recording, %1", "how long, 0:05").arg(Look.length(tape.item?.seconds ?? 0))
                Accessible.role: Accessible.StaticText
            }
        }
        // So the others see it for as long as it lasts.
        Timer {
            interval: 4500
            running: composer.recording
            repeat: true
            onTriggered: Phone.typing("voice")
        }

        T.AbstractButton {
            id: go
            readonly property bool speaks: composer.service.length > 0 && composer.empty && composer.editing === null && !composer.recording
            anchors.right: parent.right
            anchors.rightMargin: 4
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 4
            width: 34
            height: 34
            enabled: !composer.empty || speaks || composer.recording || composer.editing !== null
            Accessible.name: speaks ? qsTr("Record a voice message") : qsTr("Send")
            onClicked: {
                if (composer.recording) {
                    tape.item.finish(true);
                } else if (speaks) {
                    composer.record();
                } else {
                    composer.send();
                }
            }
            scale: press.value
            UI.Spring {
                id: press
                motion: go.down ? UI.Style.springPress : UI.Style.springRelease
                to: go.down ? 0.9 : 1
            }
            background: Rectangle {
                radius: 8
                color: go.speaks ? (go.hovered ? UI.Style.surfaceSubtleHover : UI.Style.surfaceSubtleHoverClear) : go.enabled ? (go.hovered ? UI.Style.accentHover : UI.Style.accent) : Qt.alpha(UI.Style.accent, 0)
                Behavior on color { ColorAnimation { duration: UI.Style.motionFast } }
                UI.FocusRing { visible: go.visualFocus }
            }
            UI.LazyTooltip {
                text: go.speaks ? go.Accessible.name : ""
                shown: go.speaks && go.hovered
            }
            contentItem: Item {
                UI.Icon {
                    anchors.centerIn: parent
                    name: go.speaks ? "mic" : composer.editing ? "check" : "up"
                    size: 18
                    strokeWidth: 1.8
                    color: go.speaks ? UI.Style.inkMuted : go.enabled ? UI.Style.textOnAccent : Look.sub
                }
            }
        }
    }

    Picker {
        id: picker
        service: composer.service
        anchors.right: parent.right
        anchors.rightMargin: 12
        anchors.bottom: box.top
        anchors.bottomMargin: 6
        width: Math.min(348, parent.width - 24)
        onEmojiPicked: emoji => {
            Phone.usedEmoji(emoji);
            field.insert(field.cursorPosition, emoji);
        }
        onGifPicked: gif => {
            const part = gif.part;
            Phone.send("", [], composer.more({ gif: { query: gif.query, id: gif.id, part: part.id, seconds: part.seconds, width: part.width, height: part.height } }));
            composer.closeEmoji();
            composer.done();
        }
        onStickerPicked: sticker => {
            Phone.send("", [], composer.more({ sticker: { id: sticker.id, emoji: sticker.emoji, width: sticker.width, height: sticker.height } }));
            composer.closeEmoji();
            composer.done();
        }
        onCloseWanted: composer.cancel()
    }
    readonly property bool emojiOpen: picker.visible
    function closeEmoji(): void {
        picker.visible = false;
    }
}
