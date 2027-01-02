import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T

// What a dialog holds between its title and its buttons. In a window too low
// for all of it, this part scrolls and the buttons stay where they can be
// reached.
Flickable {
    id: scroller

    default property alias body: inner.data
    property alias spacing: inner.spacing
    // The dialog's side padding. This reaches into it, as rows that light up
    // across the whole dialog do, and keeps what it holds clear of it.
    property real bleedLeft: 24
    property real bleedRight: 24
    readonly property alias column: inner
    readonly property bool overflows: contentHeight > height + 1

    Layout.fillWidth: true
    Layout.leftMargin: -bleedLeft
    Layout.rightMargin: -bleedRight
    Layout.fillHeight: true
    Layout.preferredHeight: inner.implicitHeight
    implicitWidth: inner.implicitWidth + bleedLeft + bleedRight
    implicitHeight: inner.implicitHeight
    contentWidth: width
    contentHeight: inner.height
    interactive: overflows
    clip: overflows
    boundsBehavior: Flickable.StopAtBounds
    T.ScrollBar.vertical: ScrollBar {
        visible: scroller.overflows
    }

    // Tab can reach a control that is scrolled out of sight.
    readonly property Item focused: overflows ? Window.activeFocusItem : null
    onFocusedChanged: {
        for (let i = focused; i; i = i.parent) {
            if (i === inner) {
                const top = focused.mapToItem(inner, 0, 0).y;
                const lowest = Math.max(contentY, top + focused.height + 8 - height);
                contentY = Math.max(0, Math.min(lowest, top - 8, contentHeight - height));
                return;
            }
        }
    }

    ColumnLayout {
        id: inner
        x: scroller.bleedLeft
        width: scroller.width - scroller.bleedLeft - scroller.bleedRight
        height: Math.max(implicitHeight, scroller.height)
    }
}
