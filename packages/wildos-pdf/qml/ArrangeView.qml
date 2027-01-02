import QtQuick
import QtQuick.Templates as T
import QtQuick.Window
import WildOS.PDF
import WildOS.UI as UI

// Arrange pages: every page on a grid, to drag into another order, take out
// or add to from other PDFs. Saving writes a new file (Arranger).
FocusScope {
    id: view

    property bool maximised: false
    readonly property bool narrow: width < 760

    signal addRequested()
    signal saveRequested()
    signal leaveRequested()
    signal said(string message)

    // Where what is being dragged would go: before this page, or -1.
    property int dropAt: -1
    property int dropColumn: 0
    property int dropRow: 0
    property real dragY: 0

    function aim(x, y) {
        dragY = y;
        const row = Math.max(0, Math.floor((y + grid.contentY) / grid.cellHeight));
        const column = Math.max(0, Math.min(grid.across, Math.round(x / grid.cellWidth)));
        const at = Math.min(grid.count, row * grid.across + column);
        // Past the last page it goes after that page, on its own row.
        dropRow = at === row * grid.across + column ? row : Math.floor(Math.max(0, at - 1) / grid.across);
        dropColumn = at - dropRow * grid.across;
        dropAt = at;
    }
    function indexUnder(point) {
        const x = point.x;
        const y = point.y + grid.contentY;
        const column = Math.floor(x / grid.cellWidth);
        if (x < 0 || column >= grid.across || y < 0) {
            return -1;
        }
        const index = Math.floor(y / grid.cellHeight) * grid.across + column;
        return index < grid.count ? index : -1;
    }
    function addAt(urls, at) {
        const problem = Arranger.add(urls, at);
        if (problem.length > 0) {
            said(problem);
        }
        showChosen();
    }
    function showChosen() {
        const first = Arranger.firstSelected();
        if (first >= 0) {
            grid.currentIndex = first;
            grid.positionViewAtIndex(first, GridView.Contain);
        }
    }
    function remove() {
        if (!Arranger.removeSelected()) {
            said(qsTr("A PDF needs at least one page."));
        }
        showChosen();
    }
    function step(by) {
        Arranger.stepSelected(by);
        showChosen();
    }

    Shortcut { sequences: [StandardKey.Undo]; enabled: view.visible && Arranger.canUndo; onActivated: Arranger.undo() }
    Shortcut { sequences: [StandardKey.Redo, "Ctrl+Y"]; enabled: view.visible && Arranger.canRedo; onActivated: Arranger.redo() }
    Shortcut { sequences: [StandardKey.Save, "Ctrl+Shift+S"]; enabled: view.visible && !Arranger.busy; onActivated: view.saveRequested() }
    Shortcut { sequences: [StandardKey.SelectAll]; enabled: view.visible; onActivated: Arranger.selectAll() }
    Shortcut { sequences: [StandardKey.Delete]; enabled: view.visible && Arranger.selectedCount > 0; onActivated: view.remove() }

    Keys.onPressed: event => {
        const by = event.key === Qt.Key_Left ? -1 : event.key === Qt.Key_Right ? 1 : event.key === Qt.Key_Up ? -grid.across : event.key === Qt.Key_Down ? grid.across : 0;
        if (by !== 0 && event.modifiers & Qt.ControlModifier) {
            if (Math.abs(by) === 1) {
                step(by);
            }
        } else if (by !== 0 || event.key === Qt.Key_Home || event.key === Qt.Key_End) {
            const to = event.key === Qt.Key_Home ? 0 : event.key === Qt.Key_End ? grid.count - 1 : grid.currentIndex + by;
            if (to < 0 || to >= grid.count) {
                event.accepted = true;
                return;
            }
            grid.currentIndex = to;
            if (event.modifiers & Qt.ShiftModifier) {
                Arranger.selectTo(to);
            } else {
                Arranger.selectOnly(to);
            }
            grid.positionViewAtIndex(to, GridView.Contain);
        } else if (event.key === Qt.Key_Space) {
            Arranger.toggle(grid.currentIndex);
        } else if (event.key === Qt.Key_Escape) {
            view.leaveRequested();
        } else {
            return;
        }
        event.accepted = true;
    }

    Rectangle {
        id: bar
        width: parent.width
        height: 46
        color: UI.Style.shade(0.2, 0.02)

        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: UI.Style.divider
        }
        Row {
            id: left
            anchors.left: parent.left
            anchors.leftMargin: 12
            anchors.verticalCenter: parent.verticalCenter
            spacing: 4

            ToolButton {
                iconName: "plus"
                text: qsTr("Add PDFs")
                enabled: !Arranger.busy
                onClicked: view.addRequested()
            }
            Rectangle { width: 1; height: 22; anchors.verticalCenter: parent.verticalCenter; color: UI.Style.divider }
            ToolButton {
                iconName: "back"
                tip: qsTr("Move earlier")
                enabled: Arranger.selectedCount > 0 && !Arranger.busy
                onClicked: view.step(-1)
            }
            ToolButton {
                iconName: "forward"
                tip: qsTr("Move later")
                enabled: Arranger.selectedCount > 0 && !Arranger.busy
                onClicked: view.step(1)
            }
            ToolButton {
                iconName: "bin"
                tip: qsTr("Delete")
                enabled: Arranger.selectedCount > 0 && !Arranger.busy
                onClicked: view.remove()
            }
            Rectangle { width: 1; height: 22; anchors.verticalCenter: parent.verticalCenter; color: UI.Style.divider }
            ToolButton {
                iconName: "undo"
                tip: qsTr("Undo")
                enabled: Arranger.canUndo && !Arranger.busy
                onClicked: Arranger.undo()
            }
        }
        UI.Label {
            readonly property real room: right.x - left.x - left.width - 24
            visible: !view.narrow && implicitWidth <= room
            anchors.verticalCenter: parent.verticalCenter
            x: Math.max(left.x + left.width + 12, Math.min((parent.width - width) / 2, right.x - 12 - width))
            text: qsTr("Arrange pages")
            font.weight: UI.Style.weightMedium
        }
        Row {
            id: right
            anchors.right: parent.right
            anchors.rightMargin: 12
            anchors.verticalCenter: parent.verticalCenter
            spacing: 8

            PaneButton {
                text: qsTr("Cancel")
                enabled: !Arranger.busy
                onClicked: view.leaveRequested()
            }
            PaneButton {
                primary: true
                text: qsTr("Save as")
                enabled: !Arranger.busy
                onClicked: view.saveRequested()
            }
        }
    }

    Rectangle {
        id: canvas
        anchors.top: bar.bottom
        anchors.bottom: parent.bottom
        width: parent.width
        bottomLeftRadius: view.maximised ? 0 : UI.Style.windowRadius - 1
        bottomRightRadius: bottomLeftRadius
        color: UI.Style.shade(0.55, 0.035)

        GridView {
            id: grid
            readonly property int across: Math.max(1, Math.floor(width / cellWidth))
            readonly property int side: 18
            anchors.top: parent.top
            anchors.bottom: hint.top
            anchors.horizontalCenter: parent.horizontalCenter
            width: Math.max(1, Math.floor((canvas.width - 2 * side) / cellWidth)) * cellWidth
            cellWidth: 164
            cellHeight: 190 + number.height + (Arranger.several ? from.height : 0)
            clip: true
            activeFocusOnTab: true
            focus: true
            boundsBehavior: Flickable.StopAtBounds
            keyNavigationEnabled: false
            // Dragging with a mouse moves pages; a finger scrolls.
            acceptedButtons: Qt.NoButton
            model: Arranger
            Accessible.role: Accessible.List
            Accessible.name: qsTr("Arrange pages")

            FontMetrics { id: number; font.family: UI.Style.fontFamily; font.pixelSize: UI.Style.px(12) }
            FontMetrics { id: from; font.family: UI.Style.fontFamily; font.pixelSize: UI.Style.px(11) }

            delegate: Item {
                id: cell
                required property int index
                required property string source
                required property real shape
                required property string from
                required property bool chosen
                // The page at its own shape in a 120 by 152 space.
                readonly property real pageWidth: Math.min(120, 152 / shape)
                readonly property bool under: hover.index === index

                width: grid.cellWidth
                height: grid.cellHeight
                opacity: drag.active && chosen ? 0.45 : 1
                Accessible.role: Accessible.ListItem
                Accessible.name: qsTr("Page %1").arg(index + 1) + (Arranger.several ? ", " + from : "")
                Accessible.selected: chosen

                Rectangle {
                    anchors.fill: parent
                    anchors.margins: 4
                    radius: UI.Style.radiusSm
                    color: cell.chosen ? UI.Style.surfaceSelected : cell.under ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear
                }
                Rectangle {
                    id: paper
                    x: (parent.width - width) / 2
                    y: 16 + (152 - height) / 2
                    width: cell.pageWidth
                    height: cell.pageWidth * cell.shape
                    color: "#ffffff"
                    radius: 2

                    Image {
                        anchors.fill: parent
                        source: cell.source + Math.round(cell.pageWidth * Screen.devicePixelRatio)
                        asynchronous: true
                        retainWhileLoading: true
                    }
                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: cell.chosen ? -4 : -3
                        color: "transparent"
                        radius: 4
                        border.width: cell.chosen ? 2 : 1
                        border.color: cell.chosen ? UI.Style.accent : UI.Style.borderSubtle
                    }
                }
                UI.Label {
                    id: count
                    y: 178
                    width: parent.width
                    horizontalAlignment: Text.AlignHCenter
                    text: cell.index + 1
                    size: 12
                    color: cell.chosen ? UI.Style.ink : UI.Style.inkMuted
                }
                UI.Label {
                    visible: Arranger.several
                    anchors.top: count.bottom
                    x: 12
                    width: parent.width - 24
                    horizontalAlignment: Text.AlignHCenter
                    elide: Text.ElideMiddle
                    text: cell.from
                    size: 11
                    color: UI.Style.inkSubtle
                }
            }

            T.ScrollBar.vertical: scroll
        }

        // Where the pages would go.
        Rectangle {
            visible: view.dropAt >= 0
            x: grid.x + Math.max(0, Math.min(grid.width - width, view.dropColumn * grid.cellWidth - 1.5))
            y: grid.y + view.dropRow * grid.cellHeight - grid.contentY + 10
            width: 3
            height: 164
            radius: 1.5
            color: UI.Style.accent
        }

        Item {
            id: over
            anchors.fill: grid

            HoverHandler {
                id: hover
                readonly property int index: hovered && !drag.active ? view.indexUnder(point.position) : -1
            }
            TapHandler {
                // A press takes the page at once, as in Files.
                acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
                gesturePolicy: TapHandler.DragThreshold
                onPressedChanged: {
                    if (!pressed) {
                        return;
                    }
                    view.forceActiveFocus();
                    const at = view.indexUnder(point.position);
                    if (at >= 0) {
                        grid.currentIndex = at;
                    }
                    if (point.modifiers & Qt.ControlModifier) {
                        Arranger.toggle(at);
                    } else if (point.modifiers & Qt.ShiftModifier) {
                        Arranger.selectTo(at);
                    } else if (!Arranger.isSelected(at)) {
                        Arranger.selectOnly(at);
                    }
                }
                // One of several chosen pages: only a click with no drag
                // after it leaves just that one.
                onTapped: point => {
                    if (!(point.modifiers & (Qt.ControlModifier | Qt.ShiftModifier))) {
                        Arranger.selectOnly(view.indexUnder(point.position));
                    }
                }
            }
            TapHandler {
                acceptedDevices: PointerDevice.TouchScreen
                onTapped: point => Arranger.toggle(view.indexUnder(point.position))
            }
            DragHandler {
                id: drag
                target: null
                acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
                enabled: !Arranger.busy
                onActiveChanged: {
                    if (active) {
                        if (view.indexUnder(centroid.pressPosition) < 0) {
                            return;
                        }
                        view.aim(centroid.position.x, centroid.position.y);
                    } else if (view.dropAt >= 0) {
                        Arranger.moveSelected(view.dropAt);
                        view.dropAt = -1;
                    }
                }
                onCentroidChanged: {
                    if (active && view.dropAt >= 0) {
                        view.aim(centroid.position.x, centroid.position.y);
                    }
                }
                onCanceled: view.dropAt = -1
            }
        }
        // Held near the top or bottom, the pages roll by.
        Timer {
            interval: 16
            repeat: true
            running: view.dropAt >= 0 && (view.dragY < 40 || view.dragY > grid.height - 40)
            onTriggered: {
                const most = Math.max(0, grid.contentHeight - grid.height);
                grid.contentY = Math.max(0, Math.min(most, grid.contentY + (view.dragY < 40 ? -10 : 10)));
                view.aim((view.dropColumn) * grid.cellWidth, view.dragY);
            }
        }
        DropArea {
            anchors.fill: grid
            keys: ["text/uri-list"]
            enabled: view.visible && !Arranger.busy
            onPositionChanged: drop => view.aim(drop.x, drop.y)
            onExited: view.dropAt = -1
            onDropped: drop => {
                const at = view.dropAt;
                view.dropAt = -1;
                view.addAt(drop.urls, at);
                drop.accept();
            }
        }
        UI.ScrollBar {
            id: scroll
            anchors.top: grid.top
            anchors.right: parent.right
            anchors.bottom: grid.bottom
        }

        UI.Label {
            id: hint
            anchors.bottom: parent.bottom
            x: 18
            width: parent.width - 36
            height: implicitHeight
            topPadding: 8
            bottomPadding: 12
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: qsTr("Drag pages to move them. Hold Ctrl to choose several.")
            size: 12
            color: UI.Style.inkMuted
        }
    }
}
