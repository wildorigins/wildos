import QtQuick
import WildOS.UI as UI

// The backing of a pane opened over the page (Windows' NavigationView in
// its compact mode): the window's own colour, an edge and a soft shadow on
// the side facing the page, and the window's rounded corner at the bottom
// so nothing pokes past the sheet. `onRight` is for a pane at the right.
Item {
    id: sheet

    property bool maximised: false
    property bool onRight: false
    readonly property real corner: maximised ? 0 : UI.Style.windowRadius

    Rectangle {
        anchors.fill: parent
        radius: sheet.corner
        color: UI.Style.windowOpaque
    }
    Rectangle {
        anchors.fill: parent
        anchors.bottomMargin: sheet.corner
        color: UI.Style.windowOpaque
    }
    Rectangle {
        anchors.fill: parent
        anchors.leftMargin: sheet.onRight ? 0 : sheet.corner
        anchors.rightMargin: sheet.onRight ? sheet.corner : 0
        color: UI.Style.windowOpaque
    }
    Rectangle {
        x: sheet.onRight ? 0 : parent.width - 1
        width: 1
        height: parent.height
        color: UI.Style.borderMenu
    }
    Rectangle {
        x: sheet.onRight ? -width : parent.width
        width: 12
        height: parent.height
        gradient: Gradient {
            orientation: Gradient.Horizontal
            GradientStop { position: 0; color: sheet.onRight ? "transparent" : UI.Style.shadowFlyout }
            GradientStop { position: 1; color: sheet.onRight ? UI.Style.shadowFlyout : "transparent" }
        }
    }
}
