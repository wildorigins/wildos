import QtQuick
import WildOS.UI as UI

// The left column (AppBackup.dc): the five pages. `compact` folds it to
// its icons under a menu button; `open` is the folded column opened over
// the page from that button.
Rectangle {
    id: sidebar

    property string page
    property bool compact: false
    property bool open: false

    signal navigate(string page)
    signal toggle()

    color: BackupStyle.sideShade

    Rectangle {
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: BackupStyle.hairline
    }

    UI.IconButton {
        id: menuButton
        visible: sidebar.compact
        x: 8
        y: 4
        iconName: "list"
        tip: sidebar.open ? qsTr("Close navigation") : qsTr("Open navigation")
        onClicked: sidebar.toggle()
    }

    Column {
        anchors.top: sidebar.compact ? menuButton.bottom : parent.top
        anchors.topMargin: 4
        width: parent.width - 1

        Repeater {
            model: [
                { page: "overview", icon: "overview", text: qsTr("Overview") },
                { page: "restore", icon: "history", text: qsTr("Restore files") },
                { page: "schedule", icon: "schedule", text: qsTr("Schedule") },
                { page: "drives", icon: "drive", text: qsTr("Drives") },
                { page: "settings", icon: "sliders", text: qsTr("Settings") }
            ]
            delegate: NavRow {
                required property var modelData
                width: parent.width
                iconName: modelData.icon
                text: modelData.text
                compact: sidebar.compact && !sidebar.open
                current: sidebar.page === modelData.page
                onClicked: sidebar.navigate(modelData.page)
            }
        }
    }

}
