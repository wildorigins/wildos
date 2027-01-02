import QtQuick
import WildOS.UI as UI

// Windows Settings' narrow layout, so the window fits half a small screen:
// under `threshold` the navigation (account, search, the categories) steps
// aside and the page takes the whole width. A menu button at the top left
// of the page opens the navigation over it, on the window's own colour with
// an edge and a shadow; picking a page, clicking the page or Escape closes
// it again. Main.qml moves its navigation and page by `minimal` and `open`.
Item {
    id: pane

    required property Item nav
    required property Item search
    required property string currentId
    property real threshold: 900
    property bool maximised: false

    readonly property bool minimal: width < threshold
    property bool open: false
    property real titleHeight: 34
    readonly property int buttonRoom: minimal ? 44 : 0

    // Ctrl+F and the search button: the box lives in the navigation.
    function find() {
        if (minimal) {
            open = true;
        }
        search.forceActiveFocus();
    }

    onMinimalChanged: open = false
    onCurrentIdChanged: open = false

    Shortcut {
        enabled: pane.open
        sequence: "Escape"
        onActivated: pane.open = false
    }

    MouseArea {
        visible: pane.open
        x: pane.nav.width
        y: pane.nav.y
        width: pane.width - x
        height: pane.height - y
        onClicked: pane.open = false
    }

    Item {
        visible: pane.open
        y: pane.nav.y
        width: pane.nav.width
        height: pane.height - y
        readonly property real corner: pane.maximised ? 0 : UI.Style.windowRadius

        Rectangle {
            anchors.fill: parent
            radius: parent.corner
            color: UI.Style.windowOpaque
        }
        Rectangle {
            anchors.fill: parent
            anchors.bottomMargin: parent.corner
            color: UI.Style.windowOpaque
        }
        Rectangle {
            anchors.fill: parent
            anchors.leftMargin: parent.corner
            color: UI.Style.windowOpaque
        }
        Rectangle {
            x: parent.width - 1
            width: 1
            height: parent.height
            color: UI.Style.borderMenu
        }
        Rectangle {
            x: parent.width
            width: 12
            height: parent.height
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0; color: UI.Style.shadowFlyout }
                GradientStop { position: 1; color: "transparent" }
            }
        }
    }

    UI.IconButton {
        visible: pane.minimal && !pane.open
        x: 12
        // Level with the page's title, however tall its letters are.
        y: pane.nav.y + 8 + Math.round((pane.titleHeight - 34) / 2)
        iconName: "list"
        tip: qsTr("Open navigation")
        onClicked: pane.open = true
    }
}
