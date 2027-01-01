pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Templates as T
import QtCore as Core
import WildOS.Files
import WildOS.UI as UI
import "clicks.js" as Clicks

// This computer, as ThisComputer.dc.html: the Home folders as a grid of
// tiles, then the drives as cards with how full each one is, then OneDrive,
// Google Drive, Dropbox and Nextcloud. The drives are the folder model's
// rows, so selection, the context menu, Properties and the keyboard work
// as in any other folder; a click picks, a double click or Enter opens, as in
// File Explorer (one click with Click items as follows set to single-click).
FocusScope {
    id: computer

    required property var folder
    required property var view

    readonly property var folders: [
        { name: qsTr("Desktop"), location: Core.StandardPaths.DesktopLocation },
        { name: qsTr("Documents"), location: Core.StandardPaths.DocumentsLocation },
        { name: qsTr("Downloads"), location: Core.StandardPaths.DownloadLocation },
        { name: qsTr("Music"), location: Core.StandardPaths.MusicLocation },
        { name: qsTr("Pictures"), location: Core.StandardPaths.PicturesLocation },
        { name: qsTr("Videos"), location: Core.StandardPaths.MoviesLocation }
    ]

    // Up and Down move a row of drive cards, Left and Right one card.
    function columns() {
        return 2;
    }

    function across() {
        return 1;
    }

    function pageRows() {
        return 4;
    }

    // The cloud drives come after the others in the model, three to a row
    // under cards that are two to a row, so Up and Down go to whichever
    // card is nearest above or below.
    function rowBeside(row, by) {
        let first = 0;
        while (first < drives.count && !(drives.itemAt(first)?.service.length > 0)) {
            ++first;
        }
        const inCloud = row >= first;
        const start = inCloud ? first : 0;
        const end = inCloud ? drives.count : first;
        const across = inCloud ? 3 : 2;
        const next = row + by * across;
        if (next >= start && next < end) {
            return next;
        }
        const line = Math.floor((row - start) / across);
        if (by > 0 && line < Math.floor((end - 1 - start) / across)) {
            return end - 1;
        }
        const middle = ((row - start) % across + 0.5) / across;
        if (by > 0 && !inCloud && first < drives.count) {
            return Math.min(drives.count - 1, first + Math.floor(middle * 3));
        }
        if (by < 0 && inCloud && first > 0) {
            const last = Math.floor((first - 1) / 2) * 2;
            return Math.min(first - 1, last + Math.floor(middle * 2));
        }
        return row;
    }

    function cardAt(row) {
        const card = drives.itemAt(row);
        return card && card.service.length > 0 ? clouds.itemAt(row) : card;
    }

    // Scrolls just far enough to show what the keyboard has reached.
    function reveal(item) {
        if (!item) {
            return;
        }
        const top = item.mapToItem(column, 0, 0).y + column.y;
        const wanted = Math.max(top + item.height + 22 - flick.height, Math.min(flick.contentY, top - 22));
        flick.contentY = Math.max(0, Math.min(flick.contentHeight - flick.height, wanted));
    }

    Connections {
        target: computer.folder
        function onCurrentIndexChanged() {
            if (computer.view.keyboardUsed) {
                computer.reveal(computer.cardAt(computer.folder.currentIndex));
            }
        }
    }

    function itemRect(row) {
        const card = cardAt(row);
        return card ? card.mapToItem(computer, 0, 0, card.width, card.height) : Qt.rect(0, 0, 0, 0);
    }

    function startRename(row) {
    }

    // A drive from the model, picked and opened the same way in either grid.
    component DriveCard: T.AbstractButton {
        id: card

        required property int index
        required property string name
        required property string iconName
        required property string subtitle
        required property string chip
        required property real usage
        required property bool selected
        required property bool removable
        required property string service
        required property url url

        readonly property bool current: computer.folder.currentIndex === index && computer.activeFocus && computer.view.keyboardUsed

        hoverEnabled: true
        focusPolicy: Qt.NoFocus
        Accessible.role: Accessible.ListItem
        Accessible.name: name + (chip.length > 0 && service.length === 0 ? ", " + chip : "") + ", " + subtitle
        Accessible.selected: selected

        onPressed: {
            computer.view.keyboardUsed = false;
            computer.forceActiveFocus();
        }
        onClicked: {
            computer.folder.select(card.index, 0);
            if (Settings.singleClick && !Clicks.tooSoon(Qt.styleHints.mouseDoubleClickInterval)) {
                Clicks.opened();
                computer.folder.activate(index);
            }
        }
        onDoubleClicked: {
            if (!Settings.singleClick) {
                computer.folder.activate(index);
            }
        }
        HoverHandler {
            enabled: Settings.singleClick
            cursorShape: Qt.PointingHandCursor
        }

        background: Rectangle {
            radius: UI.Style.radiusMd
            // Fades in on hover and clears at once, so moving along a list
            // never lights two items. It comes before the colour so it sees
            // the change in hover first.
            Behavior on color {
                enabled: card.hovered
                ColorAnimation { duration: UI.Style.hoverDuration }
            }
            color: card.selected ? UI.Style.accentSelected : card.down ? UI.Style.surfacePressed : card.hovered ? UI.Style.surfaceHover : UI.Style.surfaceRaised
            border.width: 1
            border.color: card.selected ? UI.Style.accentBorderStrong : UI.Style.borderSubtle

            UI.FocusRing {
                visible: card.current
                targetRadius: UI.Style.radiusMd
            }
        }

        TapHandler {
            acceptedButtons: Qt.RightButton
            acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
            onTapped: point => {
                if (!card.selected) {
                    computer.folder.select(card.index, 0);
                }
                computer.view.openItemMenu(card, point.position.x, point.position.y);
            }
        }

        // As Open in new tab in its menu.
        TapHandler {
            enabled: card.url.toString().length > 0
            acceptedButtons: Qt.MiddleButton
            acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
            onTapped: computer.view.newTab(card.url, false)
        }

        DropArea {
            anchors.fill: parent
            enabled: card.url.toString().length > 0
            onEntered: drag => drag.accept(drag.proposedAction)
            onDropped: drop => computer.view.dropUrls(drop, card.url)
        }
    }

    Keys.onPressed: event => view.handleKey(event, computer)

    Flickable {
        id: flick
        anchors.fill: parent
        contentHeight: column.implicitHeight + 44
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        ScrollBar.vertical: UI.ScrollBar {}

        // A click on the empty space clears the selection, as elsewhere.
        MouseArea {
            id: space
            width: flick.width
            height: Math.max(flick.height, flick.contentHeight)
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            onPressed: mouse => {
                computer.view.keyboardUsed = false;
                computer.forceActiveFocus();
                computer.folder.clearSelection();
            }
            onClicked: mouse => {
                if (mouse.button === Qt.RightButton) {
                    computer.view.openFolderMenu(space, mouse.x, mouse.y);
                }
            }
        }

        Column {
            id: column
            x: 26
            y: 22
            width: flick.width - 52
            spacing: 14

            UI.Label {
                text: qsTr("Folders")
                font.weight: UI.Style.weightSemiBold
                color: UI.Style.inkStatus
                Accessible.role: Accessible.Heading
            }

            Grid {
                id: folderGrid
                width: parent.width
                columns: 3
                columnSpacing: 10
                rowSpacing: 10

                Repeater {
                    model: computer.folders

                    delegate: T.AbstractButton {
                        id: tile

                        required property var modelData
                        readonly property url url: Core.StandardPaths.writableLocation(modelData.location)

                        width: (folderGrid.width - 2 * folderGrid.columnSpacing) / 3
                        height: Math.max(56, label.implicitHeight + 24)
                        hoverEnabled: true
                        focusPolicy: Qt.TabFocus
                        Accessible.role: Accessible.Button
                        Accessible.name: modelData.name
                        onClicked: {
                            if (Settings.singleClick && !Clicks.tooSoon(Qt.styleHints.mouseDoubleClickInterval)) {
                                Clicks.opened();
                                computer.folder.openUrl(url);
                            }
                        }
                        onDoubleClicked: {
                            if (!Settings.singleClick) {
                                computer.folder.openUrl(url);
                            }
                        }
                        HoverHandler {
                            enabled: Settings.singleClick
                            cursorShape: Qt.PointingHandCursor
                        }
                        Keys.onReturnPressed: computer.folder.openUrl(url)
                        Keys.onEnterPressed: computer.folder.openUrl(url)
                        onVisualFocusChanged: if (visualFocus) computer.reveal(tile)

                        background: Rectangle {
                            radius: 10
                            // Fades in on hover and clears at once, so moving along a list
                            // never lights two items. It comes before the colour so it sees
                            // the change in hover first.
                            Behavior on color {
                                enabled: tile.hovered
                                ColorAnimation { duration: UI.Style.hoverDuration }
                            }
                            color: tile.down ? UI.Style.surfacePressed : tile.hovered ? UI.Style.surfaceHover : UI.Style.surfaceRest

                            UI.FocusRing {
                                visible: tile.visualFocus
                                targetRadius: 10
                            }
                        }

                        contentItem: Item {
                            UI.ThemeIcon {
                                id: icon
                                x: 14
                                anchors.verticalCenter: parent.verticalCenter
                                width: 32
                                height: 32
                                name: "folder"
                            }

                            UI.Label {
                                id: label
                                anchors.left: icon.right
                                anchors.leftMargin: 12
                                anchors.right: parent.right
                                anchors.rightMargin: 14
                                anchors.verticalCenter: parent.verticalCenter
                                text: tile.modelData.name
                            }
                        }

                        TapHandler {
                            acceptedButtons: Qt.RightButton | Qt.MiddleButton
                            acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
                            onTapped: (point, button) => {
                                if (button === Qt.MiddleButton) {
                                    computer.view.newTab(tile.url, false);
                                } else {
                                    computer.view.openPlaceMenu(tile, point.position.x, point.position.y,
                                                                { name: tile.modelData.name, url: tile.url, kind: "place", removable: false, udi: "" });
                                }
                            }
                        }

                        DropArea {
                            anchors.fill: parent
                            onEntered: drag => drag.accept(drag.proposedAction)
                            onDropped: drop => computer.view.dropUrls(drop, tile.url)
                        }
                    }
                }
            }

            UI.Label {
                topPadding: 8
                text: qsTr("Drives")
                font.weight: UI.Style.weightSemiBold
                color: UI.Style.inkStatus
                Accessible.role: Accessible.Heading
            }

            Grid {
                id: driveGrid
                width: parent.width
                columns: 2
                columnSpacing: 12
                rowSpacing: 12

                Repeater {
                    id: drives
                    model: computer.folder

                    delegate: DriveCard {
                        id: card

                        visible: service.length === 0
                        width: (driveGrid.width - driveGrid.columnSpacing) / 2
                        height: Math.max(78, texts.implicitHeight + 28)

                        contentItem: Item {
                            UI.ThemeIcon {
                                id: driveIcon
                                x: 16
                                anchors.verticalCenter: parent.verticalCenter
                                width: 40
                                height: 40
                                name: card.iconName
                            }

                            Column {
                                id: texts
                                anchors.left: driveIcon.right
                                anchors.leftMargin: 14
                                anchors.right: eject.visible ? eject.left : parent.right
                                anchors.rightMargin: eject.visible ? 8 : 16
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 6

                                Row {
                                    width: parent.width
                                    spacing: 8

                                    UI.Label {
                                        id: driveName
                                        anchors.verticalCenter: parent.verticalCenter
                                        width: Math.min(implicitWidth, parent.width - (chipPill.visible ? chipPill.width + 8 : 0))
                                        text: card.name
                                        size: 14
                                        font.weight: UI.Style.weightSemiBold
                                    }

                                    Rectangle {
                                        id: chipPill
                                        visible: card.chip.length > 0
                                        anchors.verticalCenter: parent.verticalCenter
                                        width: chipText.implicitWidth + 16
                                        height: Math.max(20, chipText.implicitHeight + 4)
                                        radius: height / 2
                                        color: UI.Style.surfaceTile

                                        UI.Label {
                                            id: chipText
                                            anchors.centerIn: parent
                                            text: card.chip
                                            size: 11
                                            color: UI.Style.inkAlpha(0.85, 0.80)
                                        }
                                    }
                                }

                                UI.ProgressBar {
                                    visible: card.usage >= 0
                                    width: parent.width
                                    barHeight: 6
                                    value: Math.max(0, Math.min(1, card.usage))
                                    warning: card.usage > 0.9
                                }

                                UI.Label {
                                    width: parent.width
                                    text: card.subtitle
                                    size: 12
                                    wrapMode: Text.Wrap
                                    color: UI.Style.inkMuted
                                }
                            }

                            UI.IconButton {
                                id: eject
                                visible: card.removable && card.url.toString().length > 0 && (card.hovered || hovered || card.selected)
                                anchors.right: parent.right
                                anchors.rightMargin: 10
                                anchors.verticalCenter: parent.verticalCenter
                                iconName: "eject"
                                tip: qsTr("Eject %1").arg(card.name)
                                focusPolicy: Qt.NoFocus
                                onClicked: FileOps.ejectDrive(computer.folder.udiAt(card.index))
                            }
                        }
                    }
                }
            }

            // OneDrive, Google Drive, Dropbox and Nextcloud: the ones added, then the
            // ones that can be.
            Column {
                id: cloudSection
                readonly property var offered: CloudDrives.canAdd() ? ["onedrive", "drive", "dropbox", "nextcloud"].filter(kind => !CloudDrives.services.includes(kind)) : []

                visible: CloudDrives.any || (CloudDrives.canAdd() && !Settings.hideCloudDrives)
                width: parent.width
                spacing: column.spacing

                HoverHandler {
                    id: cloudHover
                }

                Item {
                    width: parent.width
                    implicitHeight: Math.max(cloudHeading.implicitHeight, cloudAction.implicitHeight - 6)

                    UI.Label {
                        id: cloudHeading
                        anchors.left: parent.left
                        anchors.right: cloudAction.left
                        anchors.rightMargin: 10
                        topPadding: 8
                        text: qsTr("Cloud drives")
                        font.weight: UI.Style.weightSemiBold
                        color: UI.Style.inkStatus
                        Accessible.role: Accessible.Heading
                    }

                    // Add another for a second account, or Hide while there
                    // is nothing here but the offer.
                    T.AbstractButton {
                        id: cloudAction

                        readonly property bool adds: CloudDrives.any

                        anchors.right: parent.right
                        anchors.verticalCenter: cloudHeading.verticalCenter
                        anchors.verticalCenterOffset: 4
                        visible: !adds || CloudDrives.canAdd()
                        opacity: adds || cloudHover.hovered || visualFocus ? 1 : 0
                        Behavior on opacity {
                            NumberAnimation { duration: UI.Style.reducedMotion ? 0 : 120 }
                        }
                        leftPadding: 9
                        rightPadding: 9
                        topPadding: 3
                        bottomPadding: 3
                        implicitWidth: implicitContentWidth + leftPadding + rightPadding
                        implicitHeight: implicitContentHeight + topPadding + bottomPadding
                        hoverEnabled: true
                        focusPolicy: Qt.TabFocus
                        text: adds ? qsTr("Add another") : qsTr("Hide")
                        Accessible.role: Accessible.Button
                        Accessible.name: adds ? qsTr("Add a cloud drive") : qsTr("Hide cloud drives")
                        onClicked: {
                            if (adds) {
                                computer.view.addCloudDrive();
                            } else {
                                computer.forceActiveFocus();
                                Settings.hideCloudDrives = true;
                            }
                        }
                        Keys.onReturnPressed: click()
                        Keys.onEnterPressed: click()
                        onVisualFocusChanged: if (visualFocus) computer.reveal(cloudAction)

                        background: Rectangle {
                            radius: 6
                            color: cloudAction.down ? UI.Style.surfacePressed : cloudAction.hovered ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear

                            UI.FocusRing {
                                visible: cloudAction.visualFocus
                                targetRadius: 6
                            }
                        }

                        contentItem: UI.Label {
                            text: cloudAction.text
                            font.weight: UI.Style.weightMedium
                            color: cloudAction.adds ? UI.Style.accent : UI.Style.inkMuted
                        }
                    }
                }

                Grid {
                    id: cloudGrid
                    readonly property real cardWidth: (width - (columns - 1) * columnSpacing) / columns

                    width: parent.width
                    // The four offers share a row, so none is left on its own
                    // below. rowBeside counts on three once one is added.
                    columns: CloudDrives.any || cloudSection.offered.length !== 4 ? 3 : width >= 640 ? 4 : 2
                    columnSpacing: 10
                    rowSpacing: 10

                    Repeater {
                        id: clouds
                        model: computer.folder

                        delegate: DriveCard {
                            id: cloudCard

                            visible: service.length > 0
                            width: cloudGrid.cardWidth
                            height: Math.max(66, cloudTexts.implicitHeight + 24)

                            contentItem: Item {
                                CloudLogo {
                                    id: cloudLogo
                                    x: 16
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 32
                                    height: 28
                                    service: cloudCard.service
                                }

                                Column {
                                    id: cloudTexts
                                    anchors.left: cloudLogo.right
                                    anchors.leftMargin: 13
                                    anchors.right: parent.right
                                    anchors.rightMargin: 12
                                    anchors.verticalCenter: parent.verticalCenter
                                    spacing: 2

                                    UI.Label {
                                        width: parent.width
                                        text: cloudCard.name
                                        size: 14
                                        font.weight: UI.Style.weightSemiBold
                                    }

                                    UI.Label {
                                        width: parent.width
                                        text: cloudCard.subtitle
                                        size: 12
                                        color: UI.Style.inkMuted
                                    }
                                }
                            }
                        }
                    }

                    Repeater {
                        model: cloudSection.offered

                        delegate: T.AbstractButton {
                            id: offer

                            required property string modelData

                            width: cloudGrid.cardWidth
                            height: Math.max(66, offerTexts.implicitHeight + 24)
                            hoverEnabled: true
                            focusPolicy: Qt.TabFocus
                            Accessible.role: Accessible.Button
                            Accessible.name: offerName.text + ", " + qsTr("Connect")
                            onClicked: computer.view.connectService(modelData)
                            Keys.onReturnPressed: click()
                            Keys.onEnterPressed: click()
                            onVisualFocusChanged: if (visualFocus) computer.reveal(offer)

                            background: Rectangle {
                                radius: UI.Style.radiusMd
                                // Fades in on hover and clears at once, so moving along a list
                                // never lights two items. It comes before the colour so it sees
                                // the change in hover first.
                                Behavior on color {
                                    enabled: offer.hovered
                                    ColorAnimation { duration: UI.Style.hoverDuration }
                                }
                                color: offer.down ? UI.Style.surfacePressed : offer.hovered ? UI.Style.surfaceHover : UI.Style.surfaceRaised
                                border.width: 1
                                border.color: UI.Style.borderSubtle

                                UI.FocusRing {
                                    visible: offer.visualFocus
                                    targetRadius: UI.Style.radiusMd
                                }
                            }

                            contentItem: Item {
                                CloudLogo {
                                    id: offerLogo
                                    x: 16
                                    anchors.verticalCenter: parent.verticalCenter
                                    width: 32
                                    height: 28
                                    service: offer.modelData
                                }

                                // Side by side, or Connect under the name
                                // where a long word for it leaves no room.
                                Item {
                                    id: offerTexts
                                    readonly property bool fits: offerName.implicitWidth + connect.implicitWidth + 18 <= width
                                    anchors.left: offerLogo.right
                                    anchors.leftMargin: 13
                                    anchors.right: parent.right
                                    anchors.rightMargin: 12
                                    anchors.verticalCenter: parent.verticalCenter
                                    implicitHeight: fits ? offerName.implicitHeight : offerName.implicitHeight + 2 + connect.implicitHeight

                                    UI.Label {
                                        id: offerName
                                        width: parent.width
                                        text: CloudDrives.serviceName(offer.modelData)
                                        size: 14
                                        font.weight: UI.Style.weightSemiBold
                                    }

                                    UI.Label {
                                        id: connect
                                        x: offerTexts.fits ? parent.width - width - 10 : 0
                                        y: offerTexts.fits ? (parent.height - height) / 2 : offerName.height + 2
                                        text: qsTr("Connect")
                                        size: 13
                                        font.weight: UI.Style.weightMedium
                                        color: UI.Style.accent
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
