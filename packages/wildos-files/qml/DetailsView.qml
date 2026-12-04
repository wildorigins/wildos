pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import WildOS.Files
import WildOS.UI as UI

// The details view of FilesDetails.dc.html: Name, Date modified, Type and
// Size in 2.4 : 1.4 : 1.1 : 0.7 columns, 38px rows. Headers sort; the lines
// between them resize the columns, and a right click on them adds more.
// Rows can be grouped under headers that fold away, as in File Explorer.
// Home is this view with Quick access above the rows.
FocusScope {
    id: details

    required property var folder
    required property var view
    property int renameRow: -1
    readonly property bool home: !!folder && folder.kind === "home"
    // Groups and Home's sections put headers between the rows.
    readonly property bool sectioned: !!folder && (folder.grouped || home)
    readonly property int columnCount: folder ? folder.columnTitles.length : 4
    // The four columns Details always has keep their widths in Settings;
    // added ones start at one share each.
    property var extraWeights: []
    property var dragWeights: null
    readonly property var weights: {
        if (dragWeights) {
            return dragWeights;
        }
        const w = Settings.columnWeights.slice(0, 4);
        for (let i = 4; i < columnCount; ++i) {
            w.push(extraWeights[i - 4] ?? 1.0);
        }
        return w;
    }
    readonly property real checkGap: Settings.itemCheckBoxes ? 26 : 0
    readonly property real innerWidth: width - 28 - 24
    readonly property real weightSum: weights.reduce((a, b) => a + b, 0)
    readonly property int rowStride: Metrics.rowHeight + 2
    // Home's Quick access fills in after the page opens; until the rows
    // are scrolled, the page stays at its top while it does.
    property bool keepTop: true

    function colWidth(i) {
        return innerWidth * weights[i] / weightSum;
    }

    function colX(i) {
        let x = 12;
        for (let k = 0; k < i; ++k) {
            x += colWidth(k);
        }
        return x;
    }

    function startRename(row) {
        list.positionViewAtIndex(row, ListView.Contain);
        renameRow = row;
    }

    function columns() {
        return 1;
    }

    function pageRows() {
        return Math.max(1, Math.floor(list.height / rowStride) - 1);
    }

    function itemRect(row) {
        const item = list.itemAtIndex(row);
        return item ? item.mapToItem(details, 0, 0, item.width, item.height) : Qt.rect(0, 0, 0, 0);
    }

    Keys.onPressed: event => view.handleKey(event, details)

    Connections {
        target: details.folder
        function onCurrentIndexChanged() {
            if (details.folder.currentIndex >= 0) {
                details.keepTop = false;
                list.positionViewAtIndex(details.folder.currentIndex, ListView.Contain);
            }
        }
        function onUrlChanged() {
            details.renameRow = -1;
            details.extraWeights = [];
            details.keepTop = true;
            list.positionViewAtBeginning();
        }
        function onModelReset() {
            details.renameRow = -1;
        }
    }

    // The row of column titles: fixed above the rows, or on Home scrolling
    // with them under Quick access.
    component ColumnHeader: Item {
        id: header

        height: Metrics.fit(34, 12) + 1

        Rectangle {
            anchors.bottom: parent.bottom
            width: parent.width
            height: 1
            color: Metrics.rule
        }

        UI.CheckBox {
            id: all
            visible: Settings.itemCheckBoxes && !details.home
            x: 10
            width: 20
            height: 20
            anchors.verticalCenter: parent.verticalCenter
            focusPolicy: Qt.NoFocus
            Accessible.name: qsTr("Select all")
            readonly property int picked: details.folder && details.folder.selectionRevision >= 0 ? details.folder.selectedCount : 0
            checkState: picked === 0 ? Qt.Unchecked : details.folder && picked >= details.folder.count ? Qt.Checked : Qt.PartiallyChecked
            onToggled: {
                if (picked > 0) {
                    details.folder.clearSelection();
                } else {
                    details.folder.selectAll();
                }
                checkState = Qt.binding(() => all.picked === 0 ? Qt.Unchecked : details.folder && all.picked >= details.folder.count ? Qt.Checked : Qt.PartiallyChecked);
            }
        }

        Repeater {
            model: details.folder ? details.folder.columnTitles : []

            delegate: Item {
                id: column

                required property string modelData
                required property int index
                readonly property bool sorted: !details.home && details.folder.sortColumn === index
                readonly property bool lead: index === 0
                readonly property real leadGap: lead ? 12 + details.checkGap : 0
                // Size sits on the right of its column, as numbers do.
                readonly property bool alignRight: index === 3

                x: details.colX(index) - (lead ? 12 : 0) + (lead ? details.checkGap : 0)
                width: details.colWidth(index) + (lead ? 12 - details.checkGap : 0)
                height: parent.height

                Accessible.role: Accessible.ColumnHeader
                Accessible.name: modelData

                Rectangle {
                    anchors.fill: parent
                    anchors.topMargin: 3
                    anchors.bottomMargin: 4
                    radius: 5
                    color: headerMouse.containsMouse && !details.home ? Metrics.hoverSoft : "transparent"
                }

                Row {
                    // Added columns keep clear of the Size figures before
                    // them, as their rows do.
                    x: column.lead || column.index >= 4 ? 12 : 0
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.right: column.alignRight ? parent.right : undefined
                    spacing: 6
                    layoutDirection: column.alignRight ? Qt.RightToLeft : Qt.LeftToRight

                    UI.Label {
                        anchors.verticalCenter: parent.verticalCenter
                        width: Math.min(implicitWidth, column.width - 24)
                        text: column.modelData
                        font.pixelSize: UI.Style.px(12)
                        font.weight: column.sorted ? UI.Style.weightMedium : UI.Style.weightRegular
                        color: column.sorted ? UI.Style.ink : UI.Style.inkMuted
                    }

                    UI.Icon {
                        visible: column.sorted
                        anchors.verticalCenter: parent.verticalCenter
                        name: details.folder.sortDescending ? "chevron-down" : "chevron-up"
                        size: 11
                        strokeWidth: 2.4
                    }
                }

                MouseArea {
                    id: headerMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    onClicked: mouse => {
                        if (details.home) {
                            return;
                        }
                        if (mouse.button === Qt.RightButton) {
                            details.view.openColumnMenu(column, mouse.x, mouse.y);
                        } else if (column.sorted) {
                            details.folder.sortDescending = !details.folder.sortDescending;
                        } else {
                            details.folder.sortColumn = column.index;
                        }
                    }
                }

                // The grip between this column and the next.
                MouseArea {
                    visible: column.index < details.columnCount - 1
                    x: parent.width - 4
                    width: 8
                    height: parent.height
                    cursorShape: Qt.SplitHCursor
                    hoverEnabled: true
                    property real startX
                    property var startWeights
                    onPressed: mouse => {
                        startX = mapToItem(header, mouse.x, 0).x;
                        startWeights = details.weights.slice();
                    }
                    onPositionChanged: mouse => {
                        if (!pressed) {
                            return;
                        }
                        const dx = mapToItem(header, mouse.x, 0).x - startX;
                        const perPx = details.weightSum / details.innerWidth;
                        const minW = 70 * perPx;
                        const i = column.index;
                        let a = startWeights[i] + dx * perPx;
                        let b = startWeights[i + 1] - dx * perPx;
                        if (a < minW) {
                            b -= minW - a;
                            a = minW;
                        }
                        if (b < minW) {
                            a -= minW - b;
                            b = minW;
                        }
                        const w = startWeights.slice();
                        w[i] = a;
                        w[i + 1] = b;
                        details.dragWeights = w;
                    }
                    onReleased: {
                        if (!details.dragWeights) {
                            return;
                        }
                        const w = details.dragWeights;
                        details.extraWeights = w.slice(4);
                        Settings.columnWeights = w.slice(0, 4);
                        details.dragWeights = null;
                    }
                    Rectangle {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 1
                        height: 16
                        anchors.verticalCenter: parent.verticalCenter
                        color: Metrics.rule
                        visible: parent.containsMouse || parent.pressed
                    }
                }
            }
        }
    }

    ColumnHeader {
        id: fixedHeader
        visible: !details.home
        x: 14
        y: 8
        width: parent.width - 28
    }

    ListView {
        id: list
        // Renaming focuses a text box inside the view, which leaves the view
        // holding focus afterwards; its own arrow keys would then move a
        // selection of its own instead of the folder's (#135). Every key goes
        // to FilesView.handleKey.
        keyNavigationEnabled: false
        x: 14
        y: details.home ? 0 : fixedHeader.y + fixedHeader.height + 2
        width: parent.width - 28
        height: parent.height - y - 8
        // Each row carries the 2px below it, so rows folded away under a
        // group header leave no gap.
        spacing: 0
        clip: true
        model: details.folder
        boundsBehavior: Flickable.StopAtBounds
        reuseItems: true
        ScrollBar.vertical: UI.ScrollBar {}
        Accessible.role: Accessible.Table
        Accessible.name: details.folder ? details.folder.title : ""

        header: details.home ? homeTop : null
        onMovementStarted: details.keepTop = false
        section.property: details.sectioned ? "group" : ""
        section.criteria: ViewSection.FullString
        section.delegate: GroupHeader {
            width: ListView.view.width
            folder: details.folder
        }

        WheelHandler {
            acceptedModifiers: Qt.ControlModifier
            onWheel: event => details.view.wheelLayout(event.angleDelta.y)
        }

        Background {
            id: background
            view: details.view
            target: details
            parent: list.contentItem
            width: list.width
            height: Math.max(list.height, list.contentHeight)
            z: -1
            rowsIn: function(rect) {
                const rows = [];
                if (details.sectioned) {
                    // Headers sit between the rows, so the rows are where
                    // the list put them.
                    for (let i = 0; i < list.count; ++i) {
                        const item = list.itemAtIndex(i);
                        if (item && item.visible && item.y + Metrics.rowHeight >= rect.y && item.y <= rect.y + rect.height) {
                            rows.push(i);
                        }
                    }
                    return rows;
                }
                const first = Math.max(0, Math.floor(rect.y / details.rowStride));
                const last = Math.min(list.count - 1, Math.floor((rect.y + rect.height) / details.rowStride));
                for (let i = first; i <= last; ++i) {
                    const top = i * details.rowStride;
                    if (top + Metrics.rowHeight >= rect.y && top <= rect.y + rect.height) {
                        rows.push(i);
                    }
                }
                return rows;
            }
        }

        delegate: ItemBase {
            id: row

            view: details.view
            // A delegate waiting in the reuse pool has index -1, which is
            // also "nothing being renamed".
            renaming: details.renameRow >= 0 && details.renameRow === index
            nameLabel: rowName
            width: ListView.view.width
            height: collapsed ? 0 : details.rowStride
            visible: !collapsed
            gap: 2

            Item {
                id: cell
                width: parent.width
                height: Metrics.rowHeight

                Rectangle {
                    anchors.fill: parent
                    radius: 6
                    color: row.selected ? UI.Style.accentSelected : row.highlighted ? UI.Style.surfaceHover : "transparent"
                    border.width: row.selected ? 1 : 0
                    border.color: UI.Style.accentBorderStrong
                }

                FileIcon {
                    id: fileIcon
                    x: 12 + details.checkGap
                    anchors.verticalCenter: parent.verticalCenter
                    size: 20
                    iconName: row.iconName
                    url: row.url
                    faded: row.faded
                }

                UI.Label {
                    id: rowName
                    // The item shows the whole name itself (ItemBase).
                    tipWhenTruncated: false
                    visible: !row.renaming
                    anchors.left: fileIcon.right
                    anchors.leftMargin: 10
                    width: details.colWidth(0) - 30 - 12 - details.checkGap
                    anchors.verticalCenter: parent.verticalCenter
                    text: row.name
                    color: row.selected ? UI.Style.inkStrong : UI.Style.ink
                }

                Loader {
                    active: row.renaming
                    anchors.left: fileIcon.right
                    anchors.leftMargin: 6
                    width: details.colWidth(0) - 26 - 12 - details.checkGap
                    anchors.verticalCenter: parent.verticalCenter
                    sourceComponent: RenameField {
                        original: row.name
                        isFolder: row.isDir
                        fileName: row.fileName
                        onCommit: text => {
                            details.renameRow = -1;
                            FileOps.rename(row.url, row.fileName, row.isDir, text);
                            details.forceActiveFocus();
                        }
                        onCancel: {
                            details.renameRow = -1;
                            details.forceActiveFocus();
                        }
                    }
                }

                UI.Label {
                    x: details.colX(1)
                    width: details.colWidth(1) - 12
                    anchors.verticalCenter: parent.verticalCenter
                    text: row.col2
                    color: UI.Style.inkMuted
                }

                UI.Label {
                    x: details.colX(2)
                    width: details.colWidth(2) - 12
                    anchors.verticalCenter: parent.verticalCenter
                    text: row.col3
                    color: UI.Style.inkMuted
                }

                UI.Label {
                    x: details.colX(3)
                    width: details.colWidth(3)
                    anchors.verticalCenter: parent.verticalCenter
                    horizontalAlignment: Text.AlignRight
                    text: row.sizeText
                    color: UI.Style.inkMuted
                }

                Repeater {
                    model: details.columnCount > 4 ? row.extra : []

                    delegate: UI.Label {
                        required property string modelData
                        required property int index
                        x: details.colX(4 + index) + 12
                        y: (Metrics.rowHeight - height) / 2
                        width: details.colWidth(4 + index) - 12
                        text: modelData
                        color: UI.Style.inkMuted
                    }
                }

                ItemCheck {
                    x: 10
                    anchors.verticalCenter: parent.verticalCenter
                    owner: row
                }
            }
        }
    }

    Component {
        id: homeTop

        Column {
            width: list.width
            spacing: 0
            onHeightChanged: if (details.keepTop) Qt.callLater(list.positionViewAtBeginning)

            Item {
                width: parent.width
                height: 14
            }

            QuickAccess {
                width: parent.width
                view: details.view
            }

            Item {
                width: parent.width
                height: 18
            }

            ColumnHeader {
                width: parent.width
            }

            Item {
                width: parent.width
                height: 2
            }
        }
    }

    EmptyState {
        anchors.fill: list
        folder: details.folder
    }
}
