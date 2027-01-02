pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Templates as T
import "code/helpers.js" as Helpers
import WildOS.UI as UI

// Every installed app, A to Z by the name Start shows, grouped under its
// first letter. Kicker sorts by the desktop file name, which would file
// "Files" under D for Dolphin, so the list is sorted again here. An accented
// first letter goes with its plain one, and other alphabets get letters of
// their own after Z. Choosing a letter heading (or Left or Right in the
// list) shows every letter to jump to, as on Windows.
FocusScope {
    id: page

    required property var launcher

    property alias backButton: header.button
    property alias list: list

    signal backRequested()
    signal leaveUp()
    signal leaveDown()
    signal menuRequested(var model, int index, Item item, real x, real y, bool pinned)

    // The letters to jump to: { letter, row }, row -1 with no apps there.
    property var letters: []
    property bool picking: false
    // Whether the apps hidden from Start are listed at the end. Only until
    // Start closes or goes back to its first page.
    property bool showHidden: false
    onVisibleChanged: {
        if (!visible && showHidden) {
            showHidden = false;
            rebuildTimer.restart();
        }
    }

    // The row that opens the hidden apps, and has no app of its own.
    readonly property int hiddenToggle: -2

    function letterOf(name: string): string {
        const base = name.trim().charAt(0).normalize("NFD").toUpperCase().charAt(0);
        return base.length > 0 && base.toLowerCase() !== base ? base : "#";
    }

    function showLetters(letter: string): void {
        letterGrid.currentIndex = Math.max(0, letters.findIndex(entry => entry.letter === letter));
        picking = true;
        if (Nav.keyboard) {
            letterGrid.forceActiveFocus(Qt.TabFocusReason);
        }
    }

    function jumpTo(row: int): void {
        if (row < 0) {
            return;
        }
        picking = false;
        list.currentIndex = row;
        list.positionViewAtIndex(row, ListView.Beginning);
        if (Nav.keyboard) {
            list.forceActiveFocus(Qt.TabFocusReason);
        }
    }

    function enter(fromBelow: bool): void {
        if (picking) {
            letterGrid.enter(fromBelow);
            return;
        }
        if (list.count === 0) {
            return;
        }
        if (list.currentIndex < 0) {
            list.currentIndex = 0;
        }
        list.forceActiveFocus(fromBelow ? Qt.BacktabFocusReason : Qt.TabFocusReason);
    }

    function rebuild(): void {
        const items = [];
        const hidden = [];
        for (let i = 0; i < apps.count; i++) {
            const entry = apps.objectAt(i);
            if (!entry || entry.model.isSeparator || entry.model.hasChildren) {
                continue;
            }
            const name = Helpers.appName(entry.model.favoriteId, entry.model.display);
            const isHidden = launcher.isHidden(String(entry.model.favoriteId ?? ""));
            (isHidden ? hidden : items).push({ name: name, row: i, letter: isHidden ? qsTr("Hidden") : letterOf(name), source: Helpers.appSource(entry.model.favoriteId) });
        }
        // By letter first, so each letter's apps stay together however the
        // language orders accents.
        items.sort((a, b) => a.letter === b.letter ? a.name.localeCompare(b.name)
            : a.letter === "#" ? -1 : b.letter === "#" ? 1 : a.letter.localeCompare(b.letter));
        // Hiding an app leaves the list where it was scrolled to.
        const scrolled = list.contentY - list.originY;
        sorted.clear();
        const firstRow = {};
        const all = ["#"].concat("ABCDEFGHIJKLMNOPQRSTUVWXYZ".split(""));
        for (let i = 0; i < items.length; i++) {
            const letter = items[i].letter;
            sorted.append(items[i]);
            if (firstRow[letter] === undefined) {
                firstRow[letter] = i;
            }
            if (all.indexOf(letter) < 0) {
                all.push(letter);
            }
        }
        if (hidden.length > 0) {
            hidden.sort((a, b) => a.name.localeCompare(b.name));
            sorted.append({ name: showHidden ? qsTr("Close hidden apps") : qsTr("See hidden apps"), row: hiddenToggle, letter: qsTr("Hidden"), source: "" });
            if (showHidden) {
                sorted.append(hidden);
            }
        }
        list.forceLayout();
        list.contentY = list.originY + Math.max(0, Math.min(scrolled, list.contentHeight - list.height));
        letters = all.map(letter => ({ letter: letter, row: firstRow[letter] !== undefined ? firstRow[letter] : -1 }));
    }

    Instantiator {
        id: apps
        model: page.launcher.appsModel
        delegate: QtObject {
            required property var model
            required property int index
        }
        onObjectAdded: rebuildTimer.restart()
        onObjectRemoved: rebuildTimer.restart()
    }

    Connections {
        target: page.launcher
        function onHiddenAppsChanged(): void {
            rebuildTimer.restart();
        }
    }

    Timer {
        id: rebuildTimer
        interval: 0
        onTriggered: page.rebuild()
    }

    ListModel {
        id: sorted
    }

    SectionHeader {
        id: header
        width: parent.width
        title: qsTr("All apps")
        buttonText: qsTr("Back")
        backward: true
        onActivated: page.backRequested()
    }

    ListView {
        id: list
        anchors.top: header.bottom
        anchors.topMargin: 8
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        visible: !page.picking
        clip: true
        model: sorted
        currentIndex: -1
        keyNavigationEnabled: false
        highlightFollowsCurrentItem: false
        boundsBehavior: Flickable.StopAtBounds
        spacing: 2

        T.ScrollBar.vertical: UI.ScrollBar {}

        SmoothWheel {
            view: list
            rowHeight: 44 + list.spacing
        }

        section.property: "letter"
        section.criteria: ViewSection.FullString
        section.delegate: Item {
            id: heading

            required property string section
            width: ListView.view.width
            height: 30

            Accessible.role: Accessible.Button
            Accessible.name: qsTr("%1, jump to a letter").arg(section)

            Rectangle {
                y: 2
                width: Math.max(28, letterLabel.implicitWidth + 16)
                height: 24
                radius: 6
                // Fades in on hover and clears at once, so moving along a list
                // never lights two items. It comes before the colour so it sees
                // the change in hover first.
                Behavior on color {
                    enabled: headingMouse.containsMouse
                    ColorAnimation { duration: UI.Style.hoverDuration }
                }
                color: headingMouse.pressed ? UI.Style.surfacePressed : headingMouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear

                MouseArea {
                    id: headingMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: page.showLetters(heading.section)
                }
            }

            UI.Label {
                id: letterLabel
                x: 8
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 6
                size: 12
                font.weight: UI.Style.weightSemiBold
                color: UI.Style.inkMuted
                text: heading.section
            }
        }

        onActiveFocusChanged: {
            if (activeFocus && currentIndex < 0 && count > 0) {
                currentIndex = 0;
            }
        }

        function activate(index: int): void {
            const row = sorted.get(index).row;
            if (row === page.hiddenToggle) {
                page.showHidden = !page.showHidden;
                page.rebuild();
                currentIndex = index;
                positionViewAtIndex(Math.min(count - 1, index + 4), ListView.Contain);
                return;
            }
            if (page.launcher.appsModel.trigger(row, "", null)) {
                page.launcher.close();
            }
        }

        function requestMenu(index: int, item: Item, x: real, y: real): void {
            if (sorted.get(index).row === page.hiddenToggle) {
                return;
            }
            page.menuRequested(page.launcher.appsModel, sorted.get(index).row, item, x, y, false);
        }

        Keys.onPressed: event => {
            switch (event.key) {
            case Qt.Key_Up:
                if (currentIndex > 0) {
                    currentIndex--;
                } else {
                    page.leaveUp();
                }
                break;
            case Qt.Key_Down:
                if (currentIndex < count - 1) {
                    currentIndex++;
                } else {
                    page.leaveDown();
                }
                break;
            case Qt.Key_PageUp:
                currentIndex = Math.max(0, currentIndex - 8);
                break;
            case Qt.Key_PageDown:
                currentIndex = Math.min(count - 1, currentIndex + 8);
                break;
            case Qt.Key_Home:
                currentIndex = 0;
                break;
            case Qt.Key_End:
                currentIndex = count - 1;
                break;
            case Qt.Key_Return:
            case Qt.Key_Enter:
            case Qt.Key_Space:
                activate(currentIndex);
                break;
            case Qt.Key_Menu:
                if (currentItem) {
                    requestMenu(currentIndex, currentItem, currentItem.width / 2, currentItem.height / 2);
                }
                break;
            case Qt.Key_Left:
            case Qt.Key_Right:
                Nav.keyboard = true;
                page.showLetters(currentIndex >= 0 ? sorted.get(currentIndex).letter : "#");
                event.accepted = true;
                return;
            default:
                return;
            }
            Nav.keyboard = true;
            positionViewAtIndex(currentIndex, ListView.Contain);
            event.accepted = true;
        }

        delegate: Item {
            id: appRow

            required property int index
            required property string name
            required property int row
            required property string source

            readonly property var app: apps.objectAt(row) ? apps.objectAt(row).model : null

            width: ListView.view.width - 12
            height: 44

            Accessible.role: Accessible.Button
            Accessible.name: tag.visible ? name + ", " + tag.text : name

            Rectangle {
                anchors.fill: parent
                radius: Style.radiusItem
                // Fades in on hover and clears at once, so moving along a list
                // never lights two items. It comes before the colour so it sees
                // the change in hover first.
                Behavior on color {
                    enabled: mouse.containsMouse
                    ColorAnimation { duration: UI.Style.hoverDuration }
                }
                color: mouse.pressed ? UI.Style.surfacePressed : mouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear
            }

            AppIcon {
                id: icon
                x: 12
                anchors.verticalCenter: parent.verticalCenter
                width: 28
                height: 28
                visible: appRow.row !== page.hiddenToggle
                source: appRow.app ? appRow.app.decoration : ""
            }

            UI.Icon {
                anchors.centerIn: icon
                visible: !icon.visible
                name: page.showHidden ? "eye-off" : "eye"
                size: 18
            }

            Row {
                anchors.left: icon.right
                anchors.leftMargin: 12
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                spacing: 6

                UI.Label {
                    width: Math.min(implicitWidth, parent.width - (tag.visible ? tag.width + parent.spacing : 0))
                    anchors.verticalCenter: parent.verticalCenter
                    font.weight: UI.Style.weightMedium
                    text: appRow.name
                }

                SourceTag {
                    id: tag
                    anchors.verticalCenter: parent.verticalCenter
                    source: appRow.source
                }
            }

            MouseArea {
                id: mouse
                anchors.fill: parent
                hoverEnabled: true
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                property point pressedAt: Qt.point(0, 0)
                property bool dragged: false
                onPressed: event => {
                    list.currentIndex = appRow.index;
                    pressedAt = Qt.point(event.x, event.y);
                    dragged = false;
                    // A mouse takes the app with it; a finger scrolls.
                    preventStealing = event.source === Qt.MouseEventNotSynthesized;
                }
                onPositionChanged: event => {
                    if (!dragged && preventStealing && (pressedButtons & Qt.LeftButton) && appRow.app
                            && Math.hypot(event.x - pressedAt.x, event.y - pressedAt.y) >= Qt.styleHints.startDragDistance) {
                        dragged = dragOut.start(String(appRow.app.favoriteId || ""), icon, () => mouse.pressed);
                    }
                }
                onClicked: event => {
                    if (dragged) {
                        return;
                    }
                    if (event.button === Qt.RightButton) {
                        list.requestMenu(appRow.index, appRow, event.x, event.y);
                    } else {
                        list.activate(appRow.index);
                    }
                }
                onPressAndHold: event => {
                    if (!dragged) {
                        list.requestMenu(appRow.index, appRow, event.x, event.y);
                    }
                }
            }

            UI.FocusRing {
                anchors.margins: -2
                radius: Style.radiusItem + 2
                visible: appRow.ListView.isCurrentItem && list.activeFocus && Nav.keyboard
            }
        }
    }

    DragOut {
        id: dragOut
        launcher: page.launcher
    }

    NavGrid {
        id: letterGrid
        anchors.top: header.bottom
        anchors.topMargin: 8
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.rightMargin: -gap
        height: Math.min(implicitHeight, parent.height - header.height - 8)
        visible: page.picking
        columns: 7
        rowHeight: 48
        maxRows: Math.max(1, Math.floor((parent.height - header.height - 8 + gap) / cellHeight))
        model: page.letters
        onActivated: index => page.jumpTo(page.letters[index].row)
        onExitUp: page.leaveUp()
        onExitDown: page.leaveDown()

        delegate: Item {
            id: cell

            required property var modelData
            required property int index
            readonly property bool used: modelData.row >= 0

            width: letterGrid.cellWidth - letterGrid.gap
            height: letterGrid.rowHeight

            Accessible.role: Accessible.Button
            Accessible.name: modelData.letter
            Accessible.onPressAction: page.jumpTo(modelData.row)

            Rectangle {
                anchors.fill: parent
                radius: Style.radiusItem
                // Fades in on hover and clears at once, so moving along a list
                // never lights two items. It comes before the colour so it sees
                // the change in hover first.
                Behavior on color {
                    enabled: cellMouse.containsMouse
                    ColorAnimation { duration: UI.Style.hoverDuration }
                }
                color: !cell.used ? "transparent"
                    : cellMouse.pressed ? UI.Style.surfacePressed
                    : cellMouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceRest
            }

            UI.Label {
                anchors.centerIn: parent
                size: 14
                font.weight: UI.Style.weightMedium
                color: cell.used ? UI.Style.ink : UI.Style.inkDisabled
                text: cell.modelData.letter
            }

            MouseArea {
                id: cellMouse
                anchors.fill: parent
                enabled: cell.used
                hoverEnabled: true
                onPressed: letterGrid.currentIndex = cell.index
                onClicked: page.jumpTo(cell.modelData.row)
            }

            UI.FocusRing {
                visible: cell.GridView.isCurrentItem && letterGrid.activeFocus && Nav.keyboard
                targetRadius: Style.radiusItem
            }
        }
    }
}
