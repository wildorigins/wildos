import QtQuick
import QtQuick.Controls.Basic as C
import WildOS.UI as UI

// What is right of the subjects: a column of content that scrolls, with the
// mouse, the touchpad or the keyboard.
Flickable {
    id: page

    // {kind, ...} from Main's history, and the window that keeps it.
    property var view
    property var app
    default property alias content: column.data
    property alias spacing: column.spacing
    readonly property real margin: app && app.small ? 18 : 28

    contentHeight: column.implicitHeight + 44
    contentWidth: width
    clip: true
    boundsBehavior: Flickable.StopAtBounds
    C.ScrollBar.vertical: UI.ScrollBar {}
    activeFocusOnTab: false

    function scrollTo(y: real): void {
        contentY = Math.max(0, Math.min(y, contentHeight - height));
    }
    function scrollBy(step: real): void {
        scrollTo(contentY + step);
    }
    // Brings something with the focus into view, clear of the edges.
    function reveal(item: Item, top: real, tall: real): void {
        const at = item.mapToItem(contentItem, 0, top).y;
        if (at < contentY + 12) {
            scrollTo(at - 12);
        } else if (at + tall > contentY + height - 12) {
            scrollTo(at + tall + 12 - height);
        }
    }
    function scrollKey(event: var): bool {
        const plain = (event.modifiers & (Qt.ControlModifier | Qt.AltModifier | Qt.MetaModifier)) === 0;
        const shift = (event.modifiers & Qt.ShiftModifier) !== 0;
        if (!plain || (shift && event.key !== Qt.Key_Space)) {
            return false;
        }
        switch (event.key) {
        case Qt.Key_Up: scrollBy(-60); break;
        case Qt.Key_Down: scrollBy(60); break;
        case Qt.Key_PageUp: scrollBy(40 - height); break;
        case Qt.Key_PageDown: scrollBy(height - 40); break;
        case Qt.Key_Space: scrollBy(shift ? 40 - height : height - 40); break;
        case Qt.Key_Home: scrollTo(0); break;
        case Qt.Key_End: scrollTo(contentHeight); break;
        default: return false;
        }
        return true;
    }
    Keys.onPressed: event => event.accepted = scrollKey(event)

    // A row reached with Tab may be out of sight.
    Connections {
        target: page.Window.window
        function onActiveFocusItemChanged() {
            const item = page.Window.activeFocusItem;
            for (let up = item ? item.parent : null; up; up = up.parent) {
                if (up === column) {
                    // The guide itself takes the focus whole; its links ask
                    // for their own place.
                    if (!(item instanceof Prose) && item.height < page.height) {
                        page.reveal(item, 0, item.height);
                    }
                    return;
                }
            }
        }
    }

    Column {
        id: column
        x: Math.max(page.margin, Math.round((page.width - width) / 2))
        y: 14
        // Wide enough for a table, and no wider than reads well.
        width: Math.floor(Math.min(page.width - 2 * page.margin, UI.Style.px(820)))
    }
}
