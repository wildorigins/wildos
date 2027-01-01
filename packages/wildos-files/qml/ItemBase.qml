import QtQuick
import WildOS.Files
import WildOS.UI as UI
import "clicks.js" as Clicks

// What a file or folder does under the pointer in either view: Windows
// selection rules, open on double click (or one click, with pointing to
// select, when Click items as follows says so), the context menu, middle
// click for a new tab, dragging out and dropping into folders.
Item {
    id: entry

    required property var view
    required property int index
    required property string name
    required property string fileName
    required property string iconName
    required property url url
    required property bool isDir
    required property bool isDrive
    required property string col2
    required property string col3
    required property string sizeText
    required property bool selected
    required property bool preview
    required property bool shortcut
    required property var modified
    required property bool faded
    required property string subtitle
    required property real usage
    required property string group
    required property bool collapsed
    required property var extra
    property bool renaming: false
    // Space left under the item that still belongs to it in the list, so
    // a folded group leaves no gaps behind.
    property real gap: 0
    // The label that draws the name. When it has to cut the name short,
    // resting the pointer on the item shows the whole of it.
    property Item nameLabel: null
    // A folder, or a drive that is mounted.
    readonly property bool opensInTab: isDrive ? url.toString().length > 0 : isDir
    readonly property bool hovered: mouse.containsMouse
    readonly property bool highlighted: hovered || drop.containsDrag
    // The views underline their name label with this, as Windows does for
    // single-click items.
    readonly property bool underlined: Settings.singleClick && !renaming && (Settings.underlineTitles === "always" || hovered)
    // Where the keyboard is, selected or not, once the keyboard has been
    // used: with Ctrl held the focus moves without changing the selection,
    // so it has to show on its own.
    readonly property bool focusMarked: view.keyboardUsed && view.contentFocused && !renaming && !!view.folder && view.folder.currentIndex === index
    // The corner of the item's highlight, which the focus outline follows.
    property real corner: 6

    Accessible.role: Accessible.ListItem
    Accessible.name: name
    Accessible.selected: selected

    // What the pointer moves so that the MouseArea knows a drag has begun.
    // The drag itself belongs to the view: this item goes away with its tab
    // when the files are held over another one, and Qt aborts if the item
    // running the drag is destroyed during it.
    Item {
        id: proxy
        width: 1
        height: 1
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        anchors.bottomMargin: entry.gap
        hoverEnabled: true
        preventStealing: true
        // The middle button only where it does something, so that over a
        // file it scrolls the page instead.
        acceptedButtons: Qt.LeftButton | Qt.RightButton | (entry.opensInTab ? Qt.MiddleButton : Qt.NoButton)
        enabled: !entry.renaming
        drag.target: entry.isDrive || !draggable ? null : proxy
        drag.threshold: 8
        cursorShape: Settings.singleClick ? Qt.PointingHandCursor : Qt.ArrowCursor
        property bool pendingSingle: false
        property bool dragged: false
        // Not with the middle button, which opens a folder in a new tab.
        property bool draggable: false
        // Pressed on the name of the one item that was already selected.
        property bool onChosenName: false
        // Ctrl or Shift as the pointer last moved: pointing then leaves a
        // selection being built alone.
        property bool modifiersHeld: false

        onPositionChanged: m => {
            modifiersHeld = (m.modifiers & (Qt.ControlModifier | Qt.ShiftModifier)) !== 0;
        }
        onContainsMouseChanged: {
            if (containsMouse && Settings.singleClick) {
                pointTimer.restart();
            } else {
                pointTimer.stop();
            }
        }

        onPressed: m => {
            pointTimer.stop();
            renameTimer.stop();
            dragged = false;
            onChosenName = m.button === Qt.LeftButton && m.modifiers === Qt.NoModifier && !Settings.singleClick
                && entry.selected && entry.view.folder.selectedCount === 1 && !entry.isDrive
                && entry.view.contentFocused && entry.Window.active && overName(m.x, m.y);
            entry.view.keyboardUsed = false;
            entry.view.focusContent();
            draggable = m.button !== Qt.MiddleButton;
            if (m.button === Qt.MiddleButton) {
                return;
            }
            if (m.button === Qt.RightButton) {
                if (!entry.selected) {
                    entry.view.folder.select(entry.index, 0);
                }
                prepareDrag(true);
                return;
            }
            pendingSingle = entry.selected && !(m.modifiers & (Qt.ControlModifier | Qt.ShiftModifier));
            if (!pendingSingle) {
                entry.view.folder.select(entry.index, m.modifiers);
            }
            prepareDrag(false);
        }
        function overName(x: real, y: real): bool {
            const label = entry.nameLabel;
            if (!label || !label.visible) {
                return false;
            }
            const at = mapToItem(label, x, y);
            const spare = label.horizontalAlignment === Text.AlignHCenter ? (label.width - label.contentWidth) / 2 : 0;
            return at.y >= 0 && at.y <= label.height && at.x >= spare && at.x <= spare + label.contentWidth;
        }
        function prepareDrag(rightButton) {
            const mime = {
                "text/uri-list": entry.view.folder.selectedUrls().map(u => u.toString()).join("\r\n")
            };
            if (rightButton) {
                mime[entry.view.rightDragFormat] = "1";
            }
            const moving = entry.view.folder.selectedCount;
            entry.view.prepareDrag(mime, moving > 1 ? Qt.size(64, 64) : Qt.size(48, 48), moving > 1
                ? "image://dragicon/" + moving + "/" + encodeURIComponent(String(UI.Style.accent)) + "/" + encodeURIComponent(String(UI.Style.textOnAccent)) + "/" + encodeURIComponent(entry.iconName)
                : "image://icon/" + App.iconRevision + "/" + encodeURIComponent(entry.iconName));
        }
        onReleased: m => {
            entry.view.cancelDrag();
            if (pendingSingle && !drag.active && m.button === Qt.LeftButton) {
                entry.view.folder.select(entry.index, 0);
            }
            pendingSingle = false;
        }
        onClicked: m => {
            if (m.button === Qt.LeftButton) {
                if (Settings.singleClick && !dragged && !(m.modifiers & (Qt.ControlModifier | Qt.ShiftModifier))
                        && !Clicks.tooSoon(Qt.styleHints.mouseDoubleClickInterval)) {
                    Clicks.opened();
                    entry.view.folder.activate(entry.index);
                } else if (onChosenName && !dragged) {
                    renameTimer.start();
                }
            } else if (m.button === Qt.MiddleButton) {
                entry.view.newTab(entry.url, false);
            } else if (m.button === Qt.RightButton) {
                entry.view.openItemMenu(entry, m.x, m.y);
            }
        }
        onDoubleClicked: m => {
            renameTimer.stop();
            onChosenName = false;
            if (!Settings.singleClick && m.button === Qt.LeftButton && !(m.modifiers & (Qt.ControlModifier | Qt.ShiftModifier))) {
                entry.view.folder.activate(entry.index);
            }
        }
    }

    Connections {
        target: mouse.drag
        function onActiveChanged() {
            if (mouse.drag.active) {
                mouse.dragged = true;
                entry.view.startDrag();
            } else {
                proxy.x = 0;
                proxy.y = 0;
            }
        }
    }

    // Point to select: resting the pointer on an item selects it alone,
    // after Windows' hover time. Not while a name is being edited, a menu
    // is open (so moving to it never changes what it acts on) or a box is
    // being drawn.
    Timer {
        id: pointTimer
        interval: 400
        onTriggered: {
            const view = entry.view;
            if (!Settings.singleClick || !mouse.containsMouse || mouse.pressed || mouse.modifiersHeld || (entry.selected && view.folder.selectedCount === 1)
                    || view.renamingItem || view.menuOpen || view.backgroundPressed) {
                return;
            }
            view.pointSelecting = true;
            view.folder.select(entry.index, 0);
            view.pointSelecting = false;
        }
    }

    // A click on the name of a file already selected renames it, as in
    // Windows, once it is sure not to be the first half of a double click.
    Timer {
        id: renameTimer
        interval: Qt.styleHints.mouseDoubleClickInterval + 50
        onTriggered: {
            const view = entry.view;
            if (entry.selected && view.folder.selectedCount === 1 && view.contentFocused && !view.menuOpen && entry.Window.active) {
                view.rename();
            }
        }
    }

    // Drawn on the item's own edge, not outside it as on a button: the
    // items sit 2px apart and the list clips at its sides.
    UI.FocusRing {
        visible: entry.focusMarked
        anchors.margins: 0
        anchors.bottomMargin: entry.gap
        targetRadius: entry.corner - 4
        z: 1
    }

    Loader {
        anchors.fill: parent
        active: entry.hovered && !mouse.pressed && !entry.renaming && entry.nameLabel !== null && entry.nameLabel.truncated
        sourceComponent: UI.Tooltip {
            text: entry.name
            visible: true
        }
    }

    DropArea {
        id: drop
        anchors.fill: parent
        anchors.bottomMargin: entry.gap
        enabled: entry.isDir && !entry.selected
        onEntered: dragEvent => dragEvent.accept(dragEvent.proposedAction)
        onDropped: dropEvent => entry.view.dropUrls(dropEvent, entry.url)
    }
}
