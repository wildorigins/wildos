import QtQuick
import WildOS.UI as UI

// The left column (AppBackup.dc): the five pages.
Rectangle {
    id: sidebar

    property string page

    signal navigate(string page)

    color: BackupStyle.sideShade

    Rectangle {
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: BackupStyle.hairline
    }

    Column {
        anchors.top: parent.top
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
                current: sidebar.page === modelData.page
                onClicked: sidebar.navigate(modelData.page)
            }
        }
    }

}
