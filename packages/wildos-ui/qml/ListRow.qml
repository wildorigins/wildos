import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T

// One row of a grouped list: an optional line icon, theme icon or icon on a
// glass tile, a 14px title over a 12px muted description, a status word,
// whatever control belongs on the right, and a chevron when the row opens
// a page (or the external arrow when it opens another app). 48px tall, 62
// with a description, 18px side padding, 16px gaps (Settings.dc rows). Rows
// after the first draw the divider above themselves, so a group never ends
// in a stray line whichever rows are hidden. From wildos-settings
// SettingRow; Welcome's PrivacyRow, FilesStep and WelcomeStep rows and the
// Security flyout's SecurityRow are the same row.
//
// A row is clickable only when it has a chevron, opens something
// (`external`) or sets `interactive`; a row holding a toggle is not, and
// its title dims with the control when `enabled` is false. A clickable row
// is reached with Tab, opened with Enter or Space, and shows the focus ring.
//
// A switch, drop-down, slider or field placed on the right is announced by
// the row's title, unless it was given an `accessibleName` of its own.
//
// When the window is too narrow to keep the words readable beside the
// control, the control and status move under the description, as a
// Windows 11 SettingsCard does. `wrapBelow` is the least room the title
// and description keep before that happens; 0 never asks to wrap.
//
// Rows in one list decide together: when one of them has no room for its
// control or status, they all move theirs under the words, so nothing sits
// lower in one row than in the next. A Card is such a list by itself. Any
// other item that holds the rows of a list says so with
//     property bool rowGroup: true
//     property int tightRows: 0
T.AbstractButton {
    id: row

    property string iconName
    property string themeIcon
    property bool iconTile: false
    // A row that asks something, with its answers beside it: the title is
    // the question, a little larger.
    property bool question: false
    // Lets a long title go on to a second line instead of being cut short.
    property bool wrapTitle: question
    property color iconColor: Style.iconInk
    property string title
    property string description
    property string status
    property color statusColor: Style.inkMuted
    property real statusSize: 12
    // The status right beside the chevron, for a list whose rows never hold
    // a control between the two.
    property bool statusByChevron: false
    // A description that is itself the news (Security's "This disk isn't
    // encrypted") can take the warning or accent text colour.
    property color descriptionColor: Style.inkMuted
    property bool chevron: false
    property bool external: false
    property bool interactive: chevron || external
    property bool divider: y > 0
    property real radius: 0
    property int minHeight: description.length > 0 ? 62 : 48
    property bool previewHover: false
    default property alias trailing: trailingRow.data
    property alias below: belowFlow.data
    // A control that belongs before the title, such as the radio of a row
    // that is one choice of a set (radios sit left of their label).
    property alias leading: leadingRow.data

    readonly property bool lit: interactive && (hovered || previewHover) && enabled
    property real wrapBelow: 200
    // The room right of the icons, and what the status and controls need
    // at their natural size. Both come from implicit widths and the text's
    // place, none of which moves when the row wraps or a control is
    // narrowed below, so the choice cannot feed back into itself.
    readonly property real wrapRoom: width - 18
        - (LayoutMirroring.enabled ? width - textColumn.x - textColumn.width : textColumn.x)
        - (endIcon.visible ? endIcon.implicitWidth + layout.columnSpacing : 0)
    readonly property real endWidth: {
        let total = statusLabel.visible ? statusLabel.implicitWidth : 0;
        let count = statusLabel.visible ? 1 : 0;
        for (const control of trailingRow.visibleChildren) {
            // A tooltip put in the row is there too, but takes no room.
            if (control.implicitWidth > 0) {
                total += control.implicitWidth;
                count += 1;
            }
        }
        return total + Math.max(0, count - 1) * 12 + (statusLabel.visible && count > 1 ? 4 : 0);
    }
    // Words that already fit on their lines in less than wrapBelow, such as
    // a short title in a 400px taskbar flyout, keep the controls beside them.
    readonly property real wordsWidth: Math.max(titleLabel.implicitWidth,
        descriptionLabel.visible ? descriptionLabel.implicitWidth : 0,
        belowFlow.visible ? wrapBelow : 0)
    readonly property bool tight: wrapBelow > 0 && endWidth > 0 && width > 0
        && wrapRoom - layout.columnSpacing - endWidth < Math.min(wrapBelow, wordsWidth)
    // The list this row belongs to, and the one it has told it is tight.
    property Item group: null
    property Item toldGroup: null
    // Decided once the row has its place: a width of nothing on the way
    // there would wrap it and undo that again.
    property bool placed: false
    readonly property bool wrapped: placed && (group ? endWidth > 0 && group.tightRows > 0 : tight)
    // A status by itself goes right under the title, as a description does,
    // and the icons stay in the middle of the two.
    readonly property bool statusUnder: wrapped && statusLabel.visible && endWidth === statusLabel.implicitWidth

    function findGroup(): void {
        let item = parent;
        while (item && item.rowGroup !== true) {
            item = item.parent;
        }
        group = item;
        tellGroup();
    }
    function tellGroup(): void {
        const next = tight && visible ? group : null;
        if (next === toldGroup) {
            return;
        }
        if (toldGroup) {
            toldGroup.tightRows -= 1;
        }
        toldGroup = next;
        if (toldGroup) {
            toldGroup.tightRows += 1;
        }
    }
    // After the layout pass that found it, as the answer moves this row too.
    onTightChanged: if (placed) Qt.callLater(tellGroup)
    onVisibleChanged: if (placed) Qt.callLater(tellGroup)
    onParentChanged: findGroup()
    Component.onDestruction: if (toldGroup) toldGroup.tightRows -= 1
    // The words keep their 10px above but give up the 10px below once the
    // controls move under them, so the icons, centred in that first line of
    // the grid, take the same 10px above to stay level with the words.
    readonly property real iconTop: wrapped && !statusUnder ? 10 : 0
    readonly property int iconRows: statusUnder ? 2 : 1
    // Controls narrowed to fit under the words, with the width each had.
    property var narrowed: []

    // A control wider than the room under the words (a drop-down sized to
    // a long choice) is narrowed to fit while wrapped, then given back the
    // width it had.
    function fitControls(): void {
        for (const entry of narrowed) {
            if (entry.words) {
                entry.control.wrapLabel = false;
            }
            entry.control.width = entry.natural ? Qt.binding(() => entry.control.implicitWidth) : entry.width;
        }
        const kept = [];
        if (wrapped) {
            const room = Math.max(0, wrapRoom - (statusLabel.visible ? statusLabel.implicitWidth + 16 : 0));
            for (const control of trailingRow.children) {
                if (control.width > room) {
                    kept.push({ control: control, width: control.width, natural: control.width === control.implicitWidth, words: control.wrapLabel === false });
                    control.width = room;
                    // A button's words go on to a second line.
                    if (control.wrapLabel === false) {
                        control.wrapLabel = true;
                    }
                }
            }
        }
        narrowed = kept;
    }
    onWrappedChanged: fitControls()
    onWrapRoomChanged: if (wrapped || narrowed.length > 0) fitControls()
    property bool namesControls: false

    function nameControls(): void {
        for (const control of Array.from(trailingRow.children)) {
            if (control.accessibleName === "") {
                control.accessibleName = Qt.binding(() => row.title);
            }
        }
    }

    // Not before this: a name the page binds is still empty while the row
    // is being put together, and would be replaced.
    Component.onCompleted: {
        namesControls = true;
        nameControls();
        findGroup();
        placed = true;
    }

    implicitWidth: 360
    // The text column carries the 10px above and below, so larger text
    // grows the row from 62 without padding it twice.
    // Layouts size a wrapped description by its one-line height, so the
    // laid-out text height is counted too; without it larger text or a
    // narrow row overflows into the next row.
    // Asked again once the words have settled. When the status moves under a
    // title that had wrapped beside it, the title goes back to one line while
    // this is being worked out, and the row would keep the taller height.
    property int settled: 0
    function settle(): void {
        settled += 1;
    }
    readonly property real textHeight: settled * 0 + titleLabel.contentHeight
        + (descriptionLabel.visible ? 2 + descriptionLabel.contentHeight : 0)
        + (belowFlow.visible ? 4 + belowFlow.height : 0)
        + (wrapped ? layout.rowSpacing + endRow.implicitHeight + 2 : 0)
    // For a row that sets its own height, such as one with a field under it.
    readonly property real neededHeight: Math.max(minHeight, layout.implicitHeight, textHeight + 20)
    implicitHeight: neededHeight
    width: parent ? parent.width : implicitWidth
    padding: 0
    hoverEnabled: interactive
    focusPolicy: interactive ? Qt.StrongFocus : Qt.NoFocus
    Accessible.role: interactive ? Accessible.Button : Accessible.ListItem
    // Space already presses a button; Enter opens a row too, as on Windows.
    Keys.onReturnPressed: event => row.pressFromKey(event)
    Keys.onEnterPressed: event => row.pressFromKey(event)

    function pressFromKey(event: var): void {
        event.accepted = interactive;
        if (interactive && !event.isAutoRepeat) {
            click();
        }
    }
    Accessible.name: title
    Accessible.description: description

    background: Rectangle {
        radius: row.radius
        // Fades both ways in Fluent's 83ms, short enough that moving along
        // a list never shows two lit rows.
        Behavior on color {
            ColorAnimation { duration: Style.hoverDuration }
        }
        color: row.interactive && row.down ? Style.surfaceControlPressed : row.lit ? Style.surfaceHover : Style.surfaceHoverClear

        Rectangle {
            visible: row.divider && row.radius === 0
            anchors.left: parent.left
            anchors.right: parent.right
            height: 1
            color: Style.divider
        }

        FocusRing {
            visible: row.visualFocus
            anchors.margins: 2
            targetRadius: Math.max(row.radius - 2, 4)
        }
    }

    contentItem: GridLayout {
        id: layout
        columnSpacing: 16
        rowSpacing: row.statusUnder ? 1 : 8

        Item {
            Layout.row: 0
            Layout.column: 0
            Layout.leftMargin: 18 - layout.columnSpacing
            Layout.preferredWidth: 0
        }

        Row {
            id: leadingRow
            Layout.row: 0
            Layout.column: 1
            visible: children.length > 0
            Layout.alignment: Qt.AlignVCenter
            Layout.topMargin: row.iconTop
            Layout.rowSpan: row.iconRows
            spacing: 12
        }

        Icon {
            Layout.row: 0
            Layout.column: 2
            visible: row.iconName.length > 0 && row.themeIcon.length === 0 && !row.iconTile
            name: row.iconName
            size: 20
            color: row.iconColor
            opacity: row.enabled ? 1 : Style.disabledOpacity
            Layout.topMargin: row.iconTop
            Layout.rowSpan: row.iconRows
        }

        Rectangle {
            Layout.row: 0
            Layout.column: 3
            visible: row.iconTile
            Layout.preferredWidth: 38
            Layout.topMargin: row.iconTop
            Layout.rowSpan: row.iconRows
            Layout.preferredHeight: 38
            radius: 10
            color: Style.surfaceTile

            Icon {
                anchors.centerIn: parent
                visible: row.themeIcon.length === 0
                name: row.iconName
                size: 20
            }

            ThemeIcon {
                anchors.centerIn: parent
                visible: row.themeIcon.length > 0
                width: 24
                height: 24
                name: row.themeIcon
            }
        }

        ThemeIcon {
            Layout.row: 0
            Layout.column: 4
            visible: row.themeIcon.length > 0 && !row.iconTile
            Layout.preferredWidth: 24
            Layout.topMargin: row.iconTop
            Layout.rowSpan: row.iconRows
            Layout.preferredHeight: 24
            name: row.themeIcon
        }

        ColumnLayout {
            id: textColumn
            Layout.row: 0
            Layout.column: 5
            Layout.fillWidth: true
            Layout.topMargin: 10
            Layout.bottomMargin: row.wrapped ? 0 : 10
            spacing: 2
            opacity: row.enabled ? 1 : Style.disabledOpacity

            Label {
                id: titleLabel
                Layout.fillWidth: true
                text: row.title
                // In a mirrored row a title in Latin letters starts at the right too.
                horizontalAlignment: row.LayoutMirroring.enabled ? Text.AlignLeft : undefined
                size: row.question ? 15 : 14
                font.weight: row.question ? Style.weightMedium : Style.weightRegular
                wrapMode: row.wrapTitle ? Text.Wrap : Text.NoWrap
                color: row.interactive && row.down ? Style.inkPressed : Style.ink
                onContentHeightChanged: Qt.callLater(row.settle)
            }

            Label {
                id: descriptionLabel
                Layout.fillWidth: true
                visible: row.description.length > 0
                text: row.description
                horizontalAlignment: row.LayoutMirroring.enabled ? Text.AlignLeft : undefined
                size: 12
                color: row.descriptionColor
                wrapMode: Text.Wrap
                elide: Text.ElideNone
                onContentHeightChanged: Qt.callLater(row.settle)
            }

            Flow {
                id: belowFlow
                Layout.fillWidth: true
                Layout.topMargin: 4
                visible: children.length > 0
                spacing: 6
            }
        }

        // The status and the controls, beside the words or, once wrapped,
        // under them.
        RowLayout {
            id: endRow
            Layout.row: row.wrapped ? 1 : 0
            Layout.column: row.wrapped ? 5 : 6
            // Text puts an Arabic title at the right by itself, even in a row
            // that isn't mirrored, and the status goes below its start.
            Layout.alignment: !row.wrapped ? Qt.AlignVCenter
                : Qt.AlignTop | (row.statusUnder && !row.LayoutMirroring.enabled && Qt.locale().textDirection === Qt.RightToLeft ? Qt.AlignRight : Qt.AlignLeft)
            Layout.bottomMargin: row.statusUnder ? 10 : row.wrapped ? 12 : 0
            Layout.maximumWidth: row.wrapped ? row.wrapRoom : Number.POSITIVE_INFINITY
            // A layout fills by default when a child does, and the status
            // must not take room from the words.
            Layout.fillWidth: false
            // Never hidden by what it holds: visibleChildren counts only
            // children shown on screen, so a row first made inside a hidden
            // card, or whose button starts hidden, would hide this for good
            // and keep its controls hidden once they should show.
            spacing: row.statusByChevron ? 0 : 16

            Label {
                id: statusLabel
                visible: row.status.length > 0
                text: row.status
                size: row.statusSize
                color: row.statusColor
            }

            Row {
                id: trailingRow
                Layout.alignment: Qt.AlignVCenter
                spacing: 12
                onChildrenChanged: if (row.namesControls) row.nameControls()
            }
        }

        Icon {
            id: endIcon
            Layout.row: 0
            Layout.column: 7
            visible: row.chevron || row.external
            name: row.external ? "external" : row.LayoutMirroring.enabled ? "chevron-left" : "chevron"
            Layout.topMargin: row.iconTop
            Layout.rowSpan: row.iconRows
            size: 14
            strokeWidth: 2
            color: Style.iconMuted
        }

        Item {
            Layout.row: 0
            Layout.column: 8
            Layout.rightMargin: 18 - layout.columnSpacing
            Layout.preferredWidth: 0
        }
    }
}
