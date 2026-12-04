import QtQuick
import QtQuick.Controls as QQC
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI
import "Formats.js" as Formats

// The message list (MailMicrosoft.dc, 392px): the folder's name and the
// filter button over one list, newest first, grouped by day. No Focused
// and Other, and no conversations unless they are turned on in Settings.
Rectangle {
    id: pane

    signal contextMenu(string key, real x, real y)
    signal openMessage(string key)
    // A message clicked in the list, which a narrow window opens in place.
    signal picked(string key)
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

    readonly property var options: MailEngine.searchOptions
    readonly property string scope: options.scope || "all"
    readonly property string scopeText: scope === "current" ? qsTr("Current folder") : scope === "inbox" ? qsTr("Inbox")
        : scope === "sent" ? qsTr("Sent items") : qsTr("All folders")
    // "2026-11-03" as that day here, not as midnight in UTC.
    function day(text) {
        const p = String(text || "").split("-");
        return p.length === 3 ? new Date(+p[0], +p[1] - 1, +p[2]) : new Date();
    }
    readonly property string dateText: {
        switch (options.date || "") {
        case "week":
            return qsTr("Date: this week");
        case "month":
            return qsTr("Date: this month");
        case "year":
            return qsTr("Date: this year");
        case "custom":
            return qsTr("Date: %1 to %2").arg(Qt.locale().toString(day(options.dateFrom), "d MMM")).arg(Qt.locale().toString(day(options.dateTo), "d MMM"));
        }
        return qsTr("Date");
    }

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
            UI.Spinner {
                visible: MailEngine.loading || (pane.inSearch && MailEngine.searchBusy)
                size: 14
            }
            Item {
                Layout.fillWidth: true
            }
            CommandButton {
                visible: !pane.inSearch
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
            CommandButton {
                visible: pane.inSearch
                iconName: "search"
                text: pane.scopeText
                tip: qsTr("Search in")
                menu: searchInMenu
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.rightMargin: 16
            implicitHeight: 1
            color: UI.Style.borderSubtle
        }

        // The buttons that narrow the results (MailSearch board), then how
        // many there are and what was searched.
        // One row that scrolls sideways when the list is narrow, rather than
        // wrapping onto a second line and pushing the results down.
        Item {
            visible: pane.inSearch
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.rightMargin: 16
            Layout.topMargin: 10
            implicitHeight: refiners.height

            Flickable {
                id: refinerStrip
                anchors.fill: parent
                contentWidth: refiners.width
                flickableDirection: Flickable.HorizontalFlick
                boundsBehavior: Flickable.StopAtBounds
                interactive: contentWidth > width
                clip: true

                WheelHandler {
                    enabled: refinerStrip.interactive
                    acceptedDevices: PointerDevice.Mouse
                    onWheel: event => {
                        refinerStrip.contentX = Math.max(0, Math.min(refinerStrip.contentWidth - refinerStrip.width,
                            refinerStrip.contentX - event.angleDelta.y));
                    }
                }

                Row {
                    id: refiners
                    spacing: 6

                    RefinerButton {
                        id: fromButton
                        text: pane.options.from ? qsTr("From: %1").arg(pane.options.fromName || pane.options.from) : qsTr("From")
                        active: !!pane.options.from
                        chevron: true
                        onClicked: {
                            const entries = [{ text: qsTr("Anyone"), radio: true, checked: !pane.options.from, run: () => MailEngine.setSearchOptions({ from: "", fromName: "" }) }];
                            const senders = MailEngine.searchSenders();
                            if (senders.length > 0) {
                                entries.push({ separator: true });
                            }
                            for (const s of senders) {
                                entries.push({ text: s.name, radio: true, checked: pane.options.from === s.address,
                                               run: () => MailEngine.setSearchOptions({ from: s.address, fromName: s.name }) });
                            }
                            fromMenu.entries = entries;
                            fromMenu.popup(fromButton, 0, fromButton.height + 4);
                        }
                    }
                    RefinerButton {
                        text: pane.dateText
                        active: !!pane.options.date
                        menu: dateMenu
                    }
                    RefinerButton {
                        id: folderButton
                        text: pane.options.folder ? qsTr("Folder: %1").arg(pane.options.folderName) : qsTr("Folder: all")
                        active: !!pane.options.folder
                        chevron: true
                        onClicked: {
                            const entries = [{ text: qsTr("All"), radio: true, checked: !pane.options.folder, run: () => MailEngine.setSearchOptions({ folder: "", folderName: "" }) },
                                             { separator: true }];
                            for (const f of MailEngine.searchFolderChoices()) {
                                entries.push({ text: f.name, radio: true, checked: pane.options.folder === f.key,
                                               run: () => MailEngine.setSearchOptions({ folder: f.key, folderName: f.name }) });
                            }
                            folderMenu.entries = entries;
                            folderMenu.popup(folderButton, 0, folderButton.height + 4);
                        }
                    }
                    RefinerButton {
                        text: qsTr("Has attachments")
                        iconName: "paperclip"
                        active: !!pane.options.attachments
                        onClicked: MailEngine.setSearchOption("attachments", !pane.options.attachments)
                    }
                    RefinerButton {
                        text: qsTr("Unread")
                        active: !!pane.options.unread
                        onClicked: MailEngine.setSearchOption("unread", !pane.options.unread)
                    }
                    RefinerButton {
                        text: qsTr("Flagged")
                        active: !!pane.options.flagged
                        onClicked: MailEngine.setSearchOption("flagged", !pane.options.flagged)
                    }
                }
            }
        }
        UI.Label {
            visible: pane.inSearch
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.rightMargin: 16
            Layout.topMargin: 12
            Layout.bottomMargin: 2
            text: MailEngine.messages.count === 1 ? qsTr("1 result, searching subjects and message text")
                : qsTr("%1 results, searching subjects and message text").arg(MailEngine.messages.count)
            size: 13
            color: UI.Style.inkMuted
            elide: Text.ElideRight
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
            // and on the y axis alone, so nothing overlaps and a burst of
            // deletes retargets the same slide instead of stacking. New
            // mail grows in at the top. With Reduce motion the rows settle
            // without sliding (the tokens are 0). There is no remove
            // transition on purpose: with reused rows, even an instant one
            // left the removed row painted over the list.
            removeDisplaced: Transition {
                NumberAnimation { property: "y"; duration: UI.Style.motionFast; easing: UI.Style.easeOut }
            }
            add: Transition {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: UI.Style.motionFast; easing: UI.Style.easeOut }
            }
            addDisplaced: Transition {
                NumberAnimation { property: "y"; duration: UI.Style.motionFast; easing: UI.Style.easeOut }
            }
            // A row that was mid-slide when a reload moved things keeps no
            // half-finished offset.
            displaced: Transition {
                NumberAnimation { property: "y"; duration: UI.Style.motionFast; easing: UI.Style.easeOut }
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
                showFolder: pane.inSearch && MailEngine.inBinOrJunk(key)
                highlight: pane.inSearch ? MailEngine.searchText : ""
                onSelected: function (key) {
                    MailEngine.selected = key;
                    list.forceActiveFocus();
                    pane.picked(key);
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
        id: searchInMenu
        entries: [
            { header: qsTr("Search in") },
            { text: qsTr("All folders"), radio: true, checked: pane.scope === "all", run: () => MailEngine.setSearchOption("scope", "all") },
            { text: qsTr("Current folder"), radio: true, checked: pane.scope === "current", run: () => MailEngine.setSearchOption("scope", "current") },
            { text: qsTr("Inbox"), radio: true, checked: pane.scope === "inbox", run: () => MailEngine.setSearchOption("scope", "inbox") },
            { text: qsTr("Sent items"), radio: true, checked: pane.scope === "sent", run: () => MailEngine.setSearchOption("scope", "sent") },
            { separator: true },
            { text: qsTr("Include Deleted items and Junk"), checked: !!pane.options.includeDeleted,
              run: () => MailEngine.setSearchOption("includeDeleted", !pane.options.includeDeleted) },
            { text: qsTr("Also search the server"), checked: !!pane.options.server,
              run: () => MailEngine.setSearchOption("server", !pane.options.server) }
        ]
    }
    UI.Menu {
        id: fromMenu
    }
    UI.Menu {
        id: folderMenu
    }
    UI.Menu {
        id: dateMenu
        entries: [
            { text: qsTr("Any time"), radio: true, checked: !pane.options.date, run: () => MailEngine.setSearchOptions({ date: "", dateFrom: "", dateTo: "" }) },
            { text: qsTr("This week"), radio: true, checked: pane.options.date === "week", run: () => MailEngine.setSearchOption("date", "week") },
            { text: qsTr("This month"), radio: true, checked: pane.options.date === "month", run: () => MailEngine.setSearchOption("date", "month") },
            { text: qsTr("This year"), radio: true, checked: pane.options.date === "year", run: () => MailEngine.setSearchOption("date", "year") },
            { separator: true },
            { text: qsTr("Custom\u2026"), radio: true, checked: pane.options.date === "custom", run: () => dateRange.ask() }
        ]
    }

    // Custom dates: the first day clicked starts the range and the next
    // one ends it, as in Calendar's small month.
    UI.Dialog {
        id: dateRange
        title: qsTr("Choose dates")

        property date first: new Date()
        property date last: new Date()
        property bool picking: false

        function ask() {
            const today = new Date();
            first = pane.options.dateFrom ? pane.day(pane.options.dateFrom) : new Date(today.getFullYear(), today.getMonth(), today.getDate());
            last = pane.options.dateTo ? pane.day(pane.options.dateTo) : first;
            picking = false;
            rangeMonth.month = new Date(last.getFullYear(), last.getMonth(), 1);
            open();
        }

        MiniMonth {
            id: rangeMonth
            Layout.fillWidth: true
            showBusy: false
            rangeFrom: dateRange.first
            rangeTo: new Date(dateRange.last.getFullYear(), dateRange.last.getMonth(), dateRange.last.getDate() + 1)
            onPicked: function (d) {
                if (!dateRange.picking || d < dateRange.first) {
                    dateRange.first = d;
                    dateRange.last = d;
                    dateRange.picking = true;
                } else {
                    dateRange.last = d;
                    dateRange.picking = false;
                }
            }
        }
        UI.Label {
            Layout.fillWidth: true
            text: qsTr("%1 to %2").arg(Formats.longDate(dateRange.first)).arg(Formats.longDate(dateRange.last))
            size: 13
            elide: Text.ElideRight
        }

        buttons: [
            UI.Button {
                text: qsTr("Cancel")
                onClicked: dateRange.close()
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Search")
                onClicked: {
                    const day = d => Qt.formatDate(d, "yyyy-MM-dd");
                    MailEngine.setSearchOptions({ date: "custom", dateFrom: day(dateRange.first), dateTo: day(dateRange.last) });
                    dateRange.close();
                }
            }
        ]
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
