import QtQuick
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// One message in the list (MailMicrosoft.dc): the sender's initials, name,
// subject and time, and a line of preview. Unread mail is bold with its
// a small accent bar at the left edge; the text stays plain ink.
Item {
    id: row

    required property int index
    required property string key
    required property string from
    required property string fromAddress
    required property string initials
    required property int avatar
    required property string subject
    required property string preview
    required property string time
    required property bool unread
    required property bool flagged
    required property bool pinned
    required property bool attachment
    required property bool draft
    required property string folderName
    required property int threadCount
    required property var categories

    property bool showFolder: false
    property string highlight

    signal selected(string key)
    signal menuRequested(string key, real x, real y)
    signal openRequested(string key)

    readonly property bool current: MailEngine.selection.indexOf(key) >= 0
    readonly property bool hovered: mouse.containsMouse || actions.hovered
    readonly property bool compact: MailPrefs.density === "compact"
    readonly property real gap: MailPrefs.density === "roomy" ? 13 : compact ? 5 : 9
    readonly property real scale: MailPrefs.textScale

    // Each quick action Settings can choose, as Outlook names them.
    readonly property var actionKinds: ({
        archive: { icon: "archive", tip: qsTr("Archive"), run: () => MailEngine.archiveKeys([row.key]) },
        delete: { icon: "trash", tip: qsTr("Delete"), run: () => MailEngine.removeKeys([row.key]) },
        flag: { icon: "flag", tip: row.flagged ? qsTr("Clear flag") : qsTr("Flag"), run: () => MailEngine.setFlaggedKeys([row.key], !row.flagged) },
        read: { icon: "read-unread", tip: row.unread ? qsTr("Mark as read") : qsTr("Mark as unread"), run: () => MailEngine.setReadKeys([row.key], row.unread) },
        pin: { icon: "pin", tip: row.pinned ? qsTr("Unpin") : qsTr("Pin"), run: () => MailEngine.togglePin(row.key) }
    })

    // Wraps each match in the search in bold (MailMsSearch.dc).
    function marked(text) {
        const plain = text.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
        if (highlight.length === 0) {
            return plain;
        }
        const escaped = highlight.replace(/[.*+?^${}()|[\]\\]/g, "\\$&").replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
        return plain.replace(new RegExp("(" + escaped + ")", "ig"), "<b>$1</b>");
    }

    // The preview line of a search result with the words found marked, as
    // the search board marks them.
    function markedPreview(text) {
        const plain = text.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
        const escaped = highlight.replace(/[.*+?^${}()|[\]\\]/g, "\\$&").replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;");
        const mark = UI.Style.dark ? "#5c4a12" : "#ffe9a8";
        return "<span style=\"white-space:pre\">" + plain.replace(new RegExp("(" + escaped + ")", "ig"),
            "<span style=\"background-color:" + mark + "; color:" + UI.Style.ink + "\">$1</span>") + "</span>";
    }

    implicitHeight: content.implicitHeight + row.gap * 2
    Accessible.role: Accessible.ListItem
    Accessible.name: unread ? qsTr("Unread, %1, %2, %3").arg(from).arg(subject).arg(time) : qsTr("%1, %2, %3").arg(from).arg(subject).arg(time)
    Accessible.selected: current

    Rectangle {
        anchors.fill: parent
        anchors.leftMargin: 6
        anchors.rightMargin: 6
        radius: UI.Style.radiusXs
        // Fades in on hover and clears at once, so moving along a list
        // never lights two items. It comes before the colour so it sees
        // the change in hover first.
        Behavior on color {
            enabled: mouse.containsMouse
            ColorAnimation { duration: UI.Style.hoverDuration }
        }
        color: row.current ? UI.Style.surfaceSelected : mouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear

        Rectangle {
            visible: row.unread
            x: 0
            y: 8
            width: 3
            height: parent.height - 16
            radius: 2
            color: UI.Style.accent
        }
    }

    // What a dragged message carries to a folder: every selected message
    // if it is one of them, otherwise just itself.
    Item {
        id: dragProxy
        width: 1
        height: 1
        property bool dragging: false
        Drag.active: dragging
        Drag.keys: ["wildos-mail-messages"]
        Drag.mimeData: ({ "text/plain": row.subject })
        Drag.hotSpot.x: 0
        Drag.hotSpot.y: 0
        property var keys: MailEngine.selection.indexOf(row.key) >= 0 ? MailEngine.selection : [row.key]
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        // Without this the list takes the pointer to scroll, and a message
        // can't be dragged to a folder.
        preventStealing: true
        property point pressedAt
        onPressed: function (event) {
            pressedAt = Qt.point(event.x, event.y);
        }
        // The dragged point follows the pointer exactly, so the folder under
        // the pointer is the one that takes the drop.
        onPositionChanged: function (event) {
            if (!pressed) {
                return;
            }
            dragProxy.x = event.x;
            dragProxy.y = event.y;
            if (!dragProxy.dragging && Math.abs(event.x - pressedAt.x) + Math.abs(event.y - pressedAt.y) > 10) {
                dragProxy.dragging = true;
            }
        }
        onReleased: {
            if (dragProxy.dragging) {
                dragProxy.Drag.drop();
                dragProxy.dragging = false;
            }
        }
        onCanceled: dragProxy.dragging = false
        onClicked: function (event) {
            if (dragProxy.dragging) {
                return;
            }
            if (event.button === Qt.RightButton) {
                if (MailEngine.selection.indexOf(row.key) < 0) {
                    row.selected(row.key);
                }
                row.menuRequested(row.key, event.x, event.y);
            } else if (event.modifiers & Qt.ControlModifier) {
                MailEngine.toggleSelect(row.key);
            } else if (event.modifiers & Qt.ShiftModifier) {
                MailEngine.extendSelect(row.key);
            } else {
                row.selected(row.key);
            }
        }
        onDoubleClicked: function (event) {
            if (event.button === Qt.LeftButton) {
                row.openRequested(row.key);
            }
        }
    }

    // Outlook's quick actions, shown while the pointer is over the message.
    Row {
        id: actions
        property bool hovered: hoverActions.hovered
        visible: row.hovered && !row.draft
        z: 2
        anchors.right: parent.right
        anchors.rightMargin: 14
        anchors.top: parent.top
        anchors.topMargin: row.gap - 3
        spacing: 2

        HoverHandler {
            id: hoverActions
        }
        Rectangle {
            width: actionRow.implicitWidth + 4
            height: 30
            radius: 7
            color: UI.Style.windowOpaque
            border.width: 1
            border.color: UI.Style.borderSubtle

            Row {
                id: actionRow
                anchors.centerIn: parent
                spacing: 0
                Repeater {
                    model: (MailPrefs.quickActions || []).filter(kind => row.actionKinds[kind] !== undefined).slice(0, 4)
                    delegate: CommandButton {
                        required property string modelData
                        iconOnly: true
                        iconName: row.actionKinds[modelData].icon
                        tip: row.actionKinds[modelData].tip
                        implicitWidth: 28
                        implicitHeight: 26
                        onClicked: row.actionKinds[modelData].run()
                    }
                }
            }
        }
    }

    RowLayout {
        id: content
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.leftMargin: 20
        anchors.rightMargin: 18
        anchors.topMargin: row.gap
        spacing: 11

        SenderBadge {
            Layout.alignment: Qt.AlignTop
            initials: row.initials
            colourIndex: row.avatar
            image: SenderImages.revision >= 0 ? SenderImages.imageFor(row.fromAddress) : ""
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 1

            RowLayout {
                Layout.fillWidth: true
                spacing: 6

                UI.Label {
                    Layout.fillWidth: true
                    text: row.draft ? qsTr("[Draft] ") + row.from : row.from
                    size: 13.5 * row.scale
                    font.weight: row.unread ? UI.Style.weightSemiBold : UI.Style.weightRegular
                    color: row.draft ? UI.Style.danger : UI.Style.ink
                    elide: Text.ElideRight
                }
                UI.Label {
                    visible: row.showFolder
                    text: row.folderName
                    size: 12
                    color: UI.Style.inkMuted
                }
                UI.Label {
                    visible: row.threadCount > 1
                    text: row.threadCount
                    size: 11.5
                    color: UI.Style.inkMuted
                }
                MailIcon {
                    visible: row.pinned
                    opacity: actions.visible ? 0 : 1
                    name: "pin"
                    size: 14
                    color: UI.Style.inkMuted
                }
                MailIcon {
                    visible: row.attachment
                    opacity: actions.visible ? 0 : 1
                    name: "paperclip"
                    size: 14
                    color: UI.Style.inkMuted
                }
                MailIcon {
                    visible: row.flagged
                    opacity: actions.visible ? 0 : 1
                    name: "flag"
                    size: 14
                    color: UI.Style.danger
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                UI.Label {
                    Layout.fillWidth: true
                    text: row.marked(row.subject)
                    textFormat: Text.StyledText
                    size: 13 * row.scale
                    font.weight: row.unread ? UI.Style.weightSemiBold : UI.Style.weightRegular
                    color: UI.Style.ink
                    elide: Text.ElideRight
                }
                // The quick actions sit over this line's end while the
                // pointer is on the row, so the time steps aside for them.
                UI.Label {
                    text: row.time
                    size: 12 * row.scale
                    color: UI.Style.inkMuted
                    opacity: actions.visible ? 0 : 1
                }
            }

            UI.Label {
                id: previewLabel
                Layout.fillWidth: true
                visible: text.length > 0 && !row.compact
                readonly property bool marking: row.highlight.length > 0 && row.preview.toLowerCase().indexOf(row.highlight.toLowerCase()) >= 0
                // Rich text can't elide, so the snippet is cut to the line's
                // width as plain text first and then marked, which keeps the
                // ellipsis of every other row.
                text: marking ? row.markedPreview(previewFit.elidedText) : row.preview
                textFormat: marking ? Text.RichText : Text.PlainText
                size: 12.5 * row.scale
                color: UI.Style.inkMuted
                elide: Text.ElideRight
                wrapMode: Text.NoWrap
                maximumLineCount: 1

                TextMetrics {
                    id: previewFit
                    font: previewLabel.font
                    text: row.preview
                    elide: Text.ElideRight
                    elideWidth: previewLabel.width
                }
            }

            CategoryTags {
                Layout.fillWidth: true
                Layout.topMargin: 4
                model: row.categories
                textSize: 11.5 * row.scale
            }
        }
    }
}
