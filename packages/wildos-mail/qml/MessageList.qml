import QtQuick
import QtQuick.Controls as QQC
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// The message list (MailMicrosoft.dc, 392px): the folder's name and the
// filter button over one list, newest first, grouped by day. No Focused
// and Other, and no conversations unless they are turned on in Settings.
Rectangle {
    id: pane

    signal contextMenu(string key, real x, real y)
    signal openMessage(string key)
    readonly property bool listFocused: list.activeFocus

    radius: UI.Style.radiusPanel
    color: UI.Style.surfaceRest
    border.width: 1
    border.color: UI.Style.borderSubtle
    clip: true

    readonly property bool inSearch: MailEngine.searching
    readonly property var model: MailEngine.messages
    readonly property string categoryFilter: model.filter.startsWith("category:") ? model.filter.slice(9) : ""

    // Each folder keeps its own order, as in Outlook.
    function scopeSort() {
        MailEngine.messages.sortScope = MailEngine.folderAccount + "\x1f" + (MailEngine.folderName || MailEngine.folderRole);
    }
    Connections {
        target: MailEngine
        function onFolderChanged() {
            pane.scopeSort();
        }
    }
    Component.onCompleted: scopeSort()

    function moveSelection(step) {
        const count = list.count;
        if (count === 0) {
            return;
        }
        let i = MailEngine.messages.indexOf(MailEngine.selected);
        i = Math.max(0, Math.min(count - 1, i < 0 ? 0 : i + step));
        MailEngine.selected = MailEngine.messages.keyAt(i);
        list.positionViewAtIndex(i, ListView.Contain);
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 0

        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 44
            Layout.leftMargin: 16
            Layout.rightMargin: 10
            spacing: 8

            UI.Label {
                text: MailEngine.folderTitle
                size: 16
                font.weight: UI.Style.weightSemiBold
                elide: Text.ElideRight
                Layout.maximumWidth: pane.width - 120
            }
            UI.Label {
                visible: pane.inSearch
                text: MailEngine.messages.count === 1 ? qsTr("1 message") : qsTr("%1 messages").arg(MailEngine.messages.count)
                size: 12
                color: UI.Style.inkMuted
            }
            UI.Spinner {
                visible: MailEngine.loading
                size: 14
            }
            Item {
                Layout.fillWidth: true
            }
            CommandButton {
                iconOnly: true
                iconName: "sort-down"
                tip: qsTr("Sort")
                menu: sortMenu
            }
            CommandButton {
                iconOnly: true
                iconName: "filter"
                tip: qsTr("Filter")
                menu: filterMenu
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.rightMargin: 16
            implicitHeight: 1
            color: UI.Style.borderSubtle
        }

        // Filtering keeps a chip on show, so a filtered list is never
        // mistaken for an empty folder.
        RowLayout {
            visible: MailEngine.messages.filter !== "all"
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.rightMargin: 16
            Layout.topMargin: 8

            UI.Chip {
                text: pane.categoryFilter.length > 0 ? pane.categoryFilter
                    : MailEngine.messages.filter === "unread" ? qsTr("Unread") : MailEngine.messages.filter === "flagged" ? qsTr("Flagged") : qsTr("Has attachments")
            }
            UI.LinkButton {
                text: qsTr("Show all")
                onClicked: MailEngine.messages.filter = "all"
            }
            Item {
                Layout.fillWidth: true
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.topMargin: 2
            clip: true
            model: MailEngine.messages
            boundsBehavior: Flickable.StopAtBounds
            keyNavigationEnabled: false
            activeFocusOnTab: true
            reuseItems: true
            QQC.ScrollBar.vertical: UI.ScrollBar {}

            // MailMsMotion.dc: a deleted, archived or moved row goes at once
            // and only then do the rows under it close the gap, quickly
            // (140 ms) and on the y axis alone, so nothing overlaps and a
            // burst of deletes retargets the same slide instead of
            // stacking. New mail grows in at the top (160 ms). With Reduce
            // motion the rows settle without sliding.
            remove: Transition {
                PropertyAction { property: "opacity"; value: 0 }
            }
            removeDisplaced: Transition {
                NumberAnimation { property: "y"; duration: UI.Style.reducedMotion ? 0 : 140; easing: UI.Style.easeOut }
            }
            add: Transition {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 160; easing: UI.Style.easeOut }
            }
            addDisplaced: Transition {
                NumberAnimation { property: "y"; duration: UI.Style.reducedMotion ? 0 : 160; easing: UI.Style.easeOut }
            }
            // A row that was mid-slide when a reload moved things keeps no
            // half-finished offset.
            displaced: Transition {
                NumberAnimation { property: "y"; duration: UI.Style.reducedMotion ? 0 : 140; easing: UI.Style.easeOut }
            }

            Keys.onUpPressed: pane.moveSelection(-1)
            Keys.onDownPressed: pane.moveSelection(1)
            Keys.onDeletePressed: if (MailEngine.selection.length > 0) MailEngine.removeKeys(MailEngine.selection)
            Keys.onReturnPressed: if (MailEngine.selected) pane.openMessage(MailEngine.selected)
            Keys.onPressed: function (event) {
                if ((event.modifiers & Qt.ControlModifier) && event.key === Qt.Key_A) {
                    MailEngine.selectAll();
                    event.accepted = true;
                }
            }

            section.property: pane.inSearch ? "" : "section"
            section.criteria: ViewSection.FullString
            section.delegate: Item {
                required property string section
                width: list.width
                // Sorting by subject or size has no groups.
                height: section.length > 0 ? 32 : 0
                visible: height > 0

                UI.Label {
                    anchors.left: parent.left
                    anchors.leftMargin: 16
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 4
                    text: parent.section
                    size: 12
                    font.weight: UI.Style.weightSemiBold
                    color: UI.Style.inkMuted
                }
            }

            delegate: MessageRowItem {
                width: list.width
                // A row from the pool may still hold where the remove
                // animation left it.
                ListView.onReused: {
                    opacity = 1;
                    x = 0;
                    scale = 1;
                }
                ListView.onPooled: opacity = 1
                showFolder: pane.inSearch
                highlight: pane.inSearch ? MailEngine.searchText : ""
                onSelected: function (key) {
                    MailEngine.selected = key;
                    list.forceActiveFocus();
                }
                onMenuRequested: function (key, x, y) {
                    pane.contextMenu(key, x, y);
                }
                onOpenRequested: function (key) {
                    pane.openMessage(key);
                }
            }

            footer: Item {
                width: list.width
                height: 8
            }
        }
    }

    // Nothing in the folder (MailMsStates.dc).
    ColumnLayout {
        anchors.centerIn: parent
        anchors.verticalCenterOffset: 20
        visible: list.count === 0 && !MailEngine.loading && MailEngine.hasAccounts
        width: pane.width - 64
        spacing: 8

        Image {
            Layout.alignment: Qt.AlignHCenter
            visible: !pane.inSearch && MailEngine.messages.filter === "all"
            source: "qrc:/qt/qml/WildOS/Mail/data/caught-up.svg"
            sourceSize: Qt.size(120, 96)
        }
        UI.Label {
            Layout.alignment: Qt.AlignHCenter
            text: pane.inSearch ? qsTr("Nothing found") : MailEngine.messages.filter !== "all" ? qsTr("Nothing here") : MailEngine.folderRole === "inbox" ? qsTr("You're all caught up") : qsTr("This folder is empty")
            size: 15
            font.weight: UI.Style.weightSemiBold
        }
        UI.Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: pane.inSearch ? qsTr("Try another word, or part of a name or address.") : MailEngine.folderRole === "inbox" && MailEngine.messages.filter === "all" ? qsTr("No new mail. Enjoy the quiet.") : ""
            visible: text.length > 0
            size: 13
            color: UI.Style.inkMuted
        }
    }

    UI.Menu {
        id: filterMenu
        entries: [
            { text: qsTr("All"), radio: true, checked: MailEngine.messages.filter === "all", run: () => MailEngine.messages.filter = "all" },
            { text: qsTr("Unread"), radio: true, checked: MailEngine.messages.filter === "unread", run: () => MailEngine.messages.filter = "unread" },
            { text: qsTr("Flagged"), radio: true, checked: MailEngine.messages.filter === "flagged", run: () => MailEngine.messages.filter = "flagged" },
            { text: qsTr("Has attachments"), radio: true, checked: MailEngine.messages.filter === "attachments", run: () => MailEngine.messages.filter = "attachments" },
            { text: qsTr("Category"), enabled: MailEngine.messages.categories.length > 0, submenu: MailEngine.messages.categories.map(c => ({
                text: c.name, radio: true, checked: pane.categoryFilter === c.name, run: () => MailEngine.messages.filter = "category:" + c.name
            })) }
        ]
    }

    UI.Menu {
        id: sortMenu
        entries: [
            { header: qsTr("Sort by") },
            { text: qsTr("Date"), radio: true, checked: pane.model.sortBy === "date", run: () => pane.model.sortBy = "date" },
            { text: qsTr("From"), radio: true, checked: pane.model.sortBy === "from", run: () => pane.model.sortBy = "from" },
            { text: qsTr("Subject"), radio: true, checked: pane.model.sortBy === "subject", run: () => pane.model.sortBy = "subject" },
            { text: qsTr("Size"), radio: true, checked: pane.model.sortBy === "size", run: () => pane.model.sortBy = "size" },
            { text: qsTr("Flagged first"), radio: true, checked: pane.model.sortBy === "flagged", run: () => pane.model.sortBy = "flagged" },
            { text: qsTr("Unread first"), radio: true, checked: pane.model.sortBy === "unread", run: () => pane.model.sortBy = "unread" },
            { separator: true },
            { text: qsTr("Newest on top"), radio: true, checked: !pane.model.oldestFirst, run: () => pane.model.oldestFirst = false },
            { text: qsTr("Oldest on top"), radio: true, checked: pane.model.oldestFirst, run: () => pane.model.oldestFirst = true }
        ]
    }
}
