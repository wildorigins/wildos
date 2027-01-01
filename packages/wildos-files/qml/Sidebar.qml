pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Templates as T
import WildOS.Files
import WildOS.UI as UI

// The places column from FilesDetails.dc.html: Home, Gallery and the home
// folder, the pinned folders (Desktop, Downloads and the rest to begin
// with), then This computer and the drives, then the Recycle Bin. Each
// opens to its folders underneath, as File Explorer's navigation pane does.
Item {
    id: sidebar

    required property var folder
    required property var view
    readonly property int currentRow: folder && tree.revision >= 0 ? tree.rowFor(folder.url) : -1
    readonly property bool focused: list.activeFocus
    // The width while its edge is being dragged; 0 otherwise.
    property int dragWidth: 0
    // Narrow windows keep room for the files whatever width was chosen.
    readonly property int widest: parent ? Math.max(140, Math.min(420, parent.width - 360)) : 420

    width: dragWidth > 0 ? dragWidth : Math.min(Settings.sidebarWidth, widest)

    // Rearranging the pins, as Quick access in File Explorer: the line
    // shows the gap a pin or a dropped folder lands in, counted from above
    // the first pin; -1 when there is none.
    property int insertGap: -1
    // The pin being dragged up or down the sidebar, or -1.
    property int movingPin: -1
    property point movingAt
    // How far the pins reached when the drag began.
    property real pinsHeight: 0
    readonly property int firstPin: PlacesModel.revision >= 0 ? PlacesModel.firstPinRow() : -1
    readonly property int pinCount: PlacesModel.revision >= 0 ? PlacesModel.pinCount() : 0

    FolderTree {
        id: tree
        onRevealed: row => {
            if (row >= 0) {
                list.positionViewAtIndex(row, ListView.Contain);
            }
        }
    }

    // Expand to open folder: the tree follows the folder that is open.
    function follow() {
        if (NavigationPane.expandToOpen && folder) {
            tree.reveal(folder.url);
        }
    }

    onFolderChanged: follow()

    Connections {
        target: sidebar.folder
        function onUrlChanged() {
            sidebar.follow();
        }
        function onSortChanged() {
            tree.resort(sidebar.folder.url);
        }
    }

    Connections {
        target: NavigationPane
        function onChanged() {
            sidebar.follow();
        }
    }

    // The rows are made again, as when a drive is plugged in, and the pin
    // being dragged goes with them.
    Connections {
        target: tree
        function onModelAboutToBeReset() {
            sidebar.cancelPin();
        }
    }

    function toggleRow(row) {
        tree.toggle(row);
    }

    function takeFocus() {
        view.keyboardUsed = true;
        list.forceActiveFocus(Qt.TabFocusReason);
    }

    // The next place up or down from a row, stepping over the dividers.
    function stepFrom(row, by) {
        for (let i = row + by; i >= 0 && i < list.count; i += by) {
            if (tree.get(i).kind !== "separator") {
                return i;
            }
        }
        return row;
    }

    function handleKey(event) {
        const row = list.currentIndex;
        switch (event.key) {
        case Qt.Key_Up:
            list.currentIndex = stepFrom(row, -1);
            break;
        case Qt.Key_Down:
            list.currentIndex = stepFrom(row, 1);
            break;
        case Qt.Key_Right:
            // Opens a folder, then steps into it, as in File Explorer.
            if (row >= 0) {
                const place = tree.get(row);
                if (place.expanded) {
                    list.currentIndex = stepFrom(row, 1);
                } else if (place.expandable) {
                    tree.expand(row);
                }
            }
            break;
        case Qt.Key_Left:
            if (row >= 0) {
                if (tree.get(row).expanded) {
                    tree.collapse(row);
                } else if (tree.parentRow(row) >= 0) {
                    list.currentIndex = tree.parentRow(row);
                }
            }
            break;
        case Qt.Key_Home:
            list.currentIndex = stepFrom(-1, 1);
            break;
        case Qt.Key_End:
            list.currentIndex = stepFrom(list.count, -1);
            break;
        case Qt.Key_Return:
        case Qt.Key_Enter:
        case Qt.Key_Space:
            if (row >= 0) {
                open(tree.get(row), (event.modifiers & Qt.ControlModifier) !== 0);
            }
            break;
        case Qt.Key_Menu:
            openMenuAt(row);
            break;
        case Qt.Key_F10:
            if (!(event.modifiers & Qt.ShiftModifier)) {
                return;
            }
            openMenuAt(row);
            break;
        case Qt.Key_Escape:
            view.focusContent();
            break;
        default:
            return;
        }
        event.accepted = true;
    }

    // The gap right above a row, or -1 when pins do not go there: above
    // each pin, and above the divider that ends them.
    function gapAbove(row) {
        const gap = firstPin < 0 ? -1 : tree.placeAt(row) - firstPin;
        return gap >= 0 && gap <= pinCount ? gap : -1;
    }

    // The gap a folder dropped at y on a row would be pinned in, or -1 to
    // drop it into the place as before. Only a row's top and bottom edges
    // are gaps, so the middle of a pin still takes files, as on Windows.
    // Below a pin that is open, the gap is under the last of its folders.
    function dropGap(treeRow, y, h, urls) {
        const edge = Math.max(6, Math.round(h / 4));
        let gap = gapAbove(treeRow);
        if (gap !== pinCount && (gap < 0 || y >= edge)) {
            gap = y >= h - edge ? gapAbove(treeRow + 1) : -1;
        }
        return gap >= 0 && PlacesModel.canPinAll(urls) ? gap : -1;
    }

    // Where a gap is in the list's own coordinates. Every row down to the
    // divider under the pins is as tall as the next, so any one of them the
    // list has made places the rest, scrolled out of sight or not.
    function gapY(gap) {
        const last = tree.rowForPlace(firstPin + pinCount);
        const row = tree.rowForPlace(firstPin + gap);
        for (let i = last; i >= 0; --i) {
            const item = list.itemAtIndex(i);
            if (item) {
                return item.y + (row - i) * (Metrics.placeHeight + list.spacing);
            }
        }
        // Scrolled past them all.
        return -Infinity;
    }

    // The gap nearest a point while a pin is dragged; anywhere above the
    // pins is the top, below them the end.
    function reorderGap(y) {
        let nearest = pinCount;
        let distance = Infinity;
        for (let i = 0; i <= pinCount; ++i) {
            const away = Math.abs(y - gapY(i));
            if (away < distance) {
                nearest = i;
                distance = away;
            }
        }
        return nearest;
    }

    function startPin(pin, scenePoint) {
        pinsHeight = gapY(pinCount) - gapY(0);
        movingPin = pin;
        trackPin(scenePoint);
    }

    function trackPin(scenePoint) {
        if (movingPin < 0) {
            return;
        }
        movingAt = sidebar.mapFromItem(null, scenePoint.x, scenePoint.y);
        updateGap();
        // Near the top or bottom the list scrolls on its own.
        const y = movingAt.y - list.y;
        scroller.step = insertGap < 0 ? 0 : y < 24 ? -8 : y > list.height - 24 ? 8 : 0;
    }

    function updateGap() {
        // Taken out sideways, the drag is called off.
        insertGap = movingAt.x < -24 || movingAt.x > width + 24 ? -1 : reorderGap(list.contentItem.mapFromItem(sidebar, movingAt.x, movingAt.y).y);
    }

    // As far as the first and last gaps, not on through the drives.
    function scrollPins(step) {
        if (step < 0) {
            list.contentY = Math.min(list.contentY, Math.max(list.contentY + step, list.originY, gapY(0) - Metrics.placeHeight));
        } else {
            list.contentY = Math.max(list.contentY, Math.min(list.contentY + step, list.originY + list.contentHeight - list.height, gapY(pinCount) + Metrics.placeHeight - list.height));
        }
        updateGap();
    }

    function cancelPin() {
        movingPin = -1;
        insertGap = -1;
        scroller.step = 0;
    }

    function dropPin() {
        const from = movingPin;
        const gap = insertGap;
        cancelPin();
        if (from >= 0 && gap >= 0) {
            PlacesModel.movePin(from, gap > from ? gap - 1 : gap);
        }
    }

    function openMenuAt(row) {
        const item = list.itemAtIndex(row);
        if (item) {
            view.keyboardUsed = true;
            view.openPlaceMenu(item, 24, item.height / 2, tree.get(row));
        }
    }

    Rectangle {
        anchors.fill: parent
        color: Metrics.sidebar
        Rectangle {
            anchors.right: parent.right
            width: 1
            height: parent.height
            color: UI.Style.divider
        }
    }

    ListView {
        id: list
        anchors.fill: parent
        anchors.topMargin: 10
        anchors.bottomMargin: 10
        anchors.leftMargin: 8
        anchors.rightMargin: 9
        spacing: 1
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        model: tree
        ScrollBar.vertical: UI.ScrollBar {}
        Accessible.role: Accessible.List
        Accessible.name: qsTr("Places")
        // Tab and F6 bring the keyboard here; it starts on the place that
        // is open. The arrow keys are handled above so they step over the
        // dividers.
        activeFocusOnTab: true
        keyNavigationEnabled: false
        currentIndex: -1
        // The drag ends if its row is let go of, so scrolling along the
        // pins keeps every one of them.
        cacheBuffer: 320 + (sidebar.movingPin >= 0 ? sidebar.pinsHeight : 0)
        onActiveFocusChanged: {
            if (activeFocus) {
                currentIndex = sidebar.currentRow >= 0 ? sidebar.currentRow : sidebar.stepFrom(-1, 1);
            }
        }
        Keys.onPressed: event => sidebar.handleKey(event)

        Timer {
            id: scroller
            property int step: 0
            interval: 16
            repeat: true
            running: step !== 0 && sidebar.movingPin >= 0
            onTriggered: sidebar.scrollPins(step)
        }

        // In the list's content, so it scrolls with the places.
        Rectangle {
            id: insertLine
            visible: sidebar.insertGap >= 0
            z: 10
            x: 4
            y: visible && tree.revision >= 0 ? Math.round(sidebar.gapY(sidebar.insertGap) - list.spacing / 2 - height / 2) : 0
            width: list.width - 8
            height: 2
            radius: 1
            color: UI.Style.accent
        }

        delegate: Item {
            id: place

            required property string name
            required property string iconName
            required property url url
            required property string kind
            required property string udi
            required property bool removable
            required property int depth
            required property bool expandable
            required property bool expanded
            required property int placeRow
            required property int index
            readonly property bool current: index === sidebar.currentRow
            readonly property bool focusMarked: list.activeFocus && index === list.currentIndex
            readonly property bool moving: kind === "pinned" && sidebar.movingPin === placeRow - sidebar.firstPin

            width: ListView.view.width
            height: kind === "separator" ? 17 : Metrics.placeHeight
            opacity: moving ? 0.45 : 1

            DropArea {
                id: placeDrop
                // The gap a drop here pins in, or -1 to drop into the place.
                property int gap: -1
                readonly property bool into: containsDrag && gap < 0
                readonly property bool takesFiles: place.kind !== "separator" && place.kind !== "computer" && place.kind !== "home" && place.kind !== "gallery" && place.url.toString().length > 0
                anchors.fill: parent
                enabled: place.kind !== "separator" || place.placeRow === sidebar.firstPin + sidebar.pinCount

                function track(drag) {
                    gap = sidebar.dropGap(place.index, drag.y, place.height, drag.urls);
                    sidebar.insertGap = gap;
                    if (gap >= 0) {
                        drag.accept(Qt.LinkAction);
                    } else if (takesFiles) {
                        drag.accept(drag.proposedAction);
                    } else {
                        drag.accepted = false;
                    }
                }

                onEntered: drag => track(drag)
                onPositionChanged: drag => track(drag)
                onExited: {
                    if (gap >= 0 && sidebar.insertGap === gap) {
                        sidebar.insertGap = -1;
                    }
                    gap = -1;
                }
                onDropped: drop => {
                    const at = gap;
                    gap = -1;
                    sidebar.insertGap = -1;
                    if (at >= 0) {
                        drop.accept(Qt.LinkAction);
                        PlacesModel.pinAt(drop.urls, at);
                    } else if (takesFiles) {
                        sidebar.view.dropUrls(drop, place.url);
                    }
                }
            }

            Rectangle {
                visible: place.kind === "separator"
                x: 10
                width: parent.width - 20
                height: 1
                anchors.verticalCenter: parent.verticalCenter
                color: Metrics.rule
            }

            T.AbstractButton {
                id: button
                visible: place.kind !== "separator"
                anchors.fill: parent
                hoverEnabled: true
                focusPolicy: Qt.NoFocus
                Accessible.role: Accessible.Button
                Accessible.name: place.name
                Accessible.focused: place.focusMarked
                Accessible.description: place.expandable ? (place.expanded ? qsTr("Expanded") : qsTr("Collapsed")) : ""
                onClicked: sidebar.open(place, false)

                background: Rectangle {
                    radius: UI.Style.radiusXs
                    // Fades in on hover and clears at once, so moving along
                    // the list never lights two places. It comes before the
                    // colour so it sees the change in hover first.
                    Behavior on color {
                        enabled: button.hovered || eject.hovered || placeDrop.into
                        ColorAnimation { duration: UI.Style.hoverDuration }
                    }
                    color: button.down ? UI.Style.surfacePressed
                         : (button.hovered || eject.hovered) && sidebar.movingPin < 0 || placeDrop.into ? UI.Style.surfaceHover
                         : place.current ? UI.Style.surfaceSelected : UI.Style.surfaceHoverClear

                    // On the row's own edge: the list clips at its sides.
                    UI.FocusRing {
                        visible: place.focusMarked
                        anchors.margins: 0
                        targetRadius: UI.Style.radiusXs - 4
                    }
                }

                TapHandler {
                    acceptedButtons: Qt.MiddleButton | Qt.RightButton
                    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
                    onTapped: (point, pressed) => {
                        if (pressed === Qt.MiddleButton) {
                            if (place.kind !== "cloud") {
                                sidebar.open(place, true);
                            }
                        } else {
                            sidebar.view.openPlaceMenu(button, point.position.x, point.position.y, place);
                        }
                    }
                }

                // Opens the folders underneath without opening the place.
                MouseArea {
                    id: chevron
                    x: 2 + place.depth * 14
                    width: 18
                    height: parent.height
                    visible: place.expandable
                    hoverEnabled: true
                    onClicked: tree.toggle(place.index)

                    UI.Icon {
                        anchors.centerIn: parent
                        name: place.expanded ? "chevron-down" : "chevron-right"
                        size: 10
                        strokeWidth: 2.2
                        color: chevron.containsMouse ? UI.Style.ink : UI.Style.inkMuted
                    }
                }

                UI.Icon {
                    id: icon
                    x: 20 + place.depth * 14
                    anchors.verticalCenter: parent.verticalCenter
                    name: place.iconName
                    size: 16
                    strokeWidth: 1.8
                    color: place.current ? UI.Style.accent : UI.Style.ink
                }

                UI.Label {
                    id: placeName
                    anchors.left: icon.right
                    anchors.leftMargin: 10
                    anchors.right: eject.visible ? eject.left : parent.right
                    anchors.rightMargin: 6
                    anchors.verticalCenter: parent.verticalCenter
                    text: place.name
                    font.weight: place.current ? UI.Style.weightMedium : UI.Style.weightRegular
                }

                UI.IconButton {
                    id: eject
                    visible: place.removable && place.url.toString().length > 0 && (button.hovered || hovered)
                    anchors.right: parent.right
                    anchors.rightMargin: 4
                    anchors.verticalCenter: parent.verticalCenter
                    width: 24
                    height: 24
                    radius: UI.Style.radiusXs
                    iconName: "eject"
                    iconSize: 13
                    tip: qsTr("Eject %1").arg(place.name)
                    focusPolicy: Qt.NoFocus
                    onClicked: FileOps.ejectDrive(place.udi)
                }

                // A pin is dragged up or down within the sidebar only, so
                // dropping it anywhere else never moves the folder itself.
                // The other places take the mouse's drags too, so a drag
                // never scrolls the list the way a finger does; the wheel
                // and the scroll bar do that, as in File Explorer.
                DragHandler {
                    id: reorder
                    readonly property bool movesPin: place.kind === "pinned"
                    enabled: place.kind !== "separator"
                    target: null
                    // A finger on a touch screen scrolls the places.
                    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
                    grabPermissions: PointerHandler.CanTakeOverFromAnything
                    onActiveChanged: {
                        if (!movesPin) {
                            return;
                        }
                        if (active) {
                            sidebar.startPin(place.placeRow - sidebar.firstPin, centroid.scenePosition);
                        } else {
                            sidebar.dropPin();
                        }
                    }
                    onCentroidChanged: {
                        if (active && movesPin) {
                            sidebar.trackPin(centroid.scenePosition);
                        }
                    }
                    onCanceled: sidebar.cancelPin()
                }
            }
        }
    }

    // What follows the pointer while a pin is dragged.
    Rectangle {
        id: ghost
        visible: sidebar.movingPin >= 0
        readonly property var pin: visible ? PlacesModel.get(sidebar.firstPin + sidebar.movingPin) : null
        x: Math.round(Math.max(4, Math.min(sidebar.width - width - 4, sidebar.movingAt.x - 24)))
        y: Math.round(sidebar.movingAt.y - height / 2)
        z: 20
        width: Math.min(sidebar.width - 8, ghostRow.implicitWidth + 24)
        height: Metrics.placeHeight
        radius: UI.Style.radiusXs
        color: UI.Style.surfaceSelected
        border.width: 1
        border.color: UI.Style.accentBorder
        opacity: 0.92

        Row {
            id: ghostRow
            x: 10
            spacing: 10
            anchors.verticalCenter: parent.verticalCenter
            UI.Icon {
                anchors.verticalCenter: parent.verticalCenter
                name: ghost.pin ? ghost.pin.iconName : ""
                size: 16
                strokeWidth: 1.8
                color: UI.Style.ink
            }
            UI.Label {
                anchors.verticalCenter: parent.verticalCenter
                width: Math.min(implicitWidth, sidebar.width - 60)
                text: ghost.pin ? ghost.pin.name : ""
            }
        }
    }

    // The edge between the places and the files: drag it to make the
    // places wider or narrower, double-click to put it back.
    MouseArea {
        id: grip
        anchors.right: parent.right
        anchors.rightMargin: -3
        width: 7
        height: parent.height
        hoverEnabled: true
        cursorShape: Qt.SplitHCursor
        Accessible.role: Accessible.Separator
        Accessible.name: qsTr("Sidebar width")
        property real startX
        property int startWidth

        onPressed: mouse => {
            startX = mapToItem(null, mouse.x, 0).x;
            startWidth = sidebar.width;
        }
        onPositionChanged: mouse => {
            if (pressed) {
                sidebar.dragWidth = Math.max(140, Math.min(sidebar.widest, Math.round(startWidth + mapToItem(null, mouse.x, 0).x - startX)));
            }
        }
        onReleased: {
            if (sidebar.dragWidth > 0) {
                Settings.sidebarWidth = sidebar.dragWidth;
                sidebar.dragWidth = 0;
            }
        }
        onDoubleClicked: Settings.sidebarWidth = Metrics.sidebarWidth

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            width: grip.pressed ? 2 : 1
            height: parent.height
            color: UI.Style.accent
            opacity: grip.pressed ? 1 : grip.containsMouse ? 0.6 : 0
            Behavior on opacity {
                NumberAnimation { duration: UI.Style.hoverDuration }
            }
        }
    }

    function open(place, inNewTab) {
        if (place.kind === "cloud") {
            view.addCloudDrive();
            return;
        }
        if (place.kind === "drive" && place.url.toString().length === 0) {
            if (inNewTab) {
                view.newTab("wildos:computer", true, true);
            }
            view.folder.openDrive(place.udi);
            return;
        }
        if (inNewTab) {
            view.newTab(place.url, true, true);
        } else {
            folder.openUrl(place.url);
            view.focusContent();
        }
    }
}
