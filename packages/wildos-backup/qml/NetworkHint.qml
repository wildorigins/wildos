import QtQuick
import QtQuick.Layouts
import WildOS.Backup
import WildOS.UI as UI

// How a shared folder on a NAS or another PC gets into the list of drives.
RowLayout {
    spacing: 14

    UI.Label {
        Layout.fillWidth: true
        text: qsTr("To back up to a NAS or another PC, open This computer in Files and map its shared folder as a network drive. Then it shows up here.")
        size: 12.5
        color: UI.Style.inkMuted
        wrapMode: Text.Wrap
    }
    UI.Button {
        implicitHeight: 32
        text: qsTr("Open Files")
        onClicked: Drives.openNetwork()
    }
}
