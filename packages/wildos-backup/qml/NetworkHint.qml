import QtQuick
import QtQuick.Layouts
import WildOS.Backup
import WildOS.UI as UI

// How a shared folder on a NAS or another PC gets into the list of drives.
GridLayout {
    // The button goes under the words where it would squeeze them.
    columns: width < openFiles.implicitWidth + 14 + 260 * UI.Style.textScale ? 1 : 2
    columnSpacing: 14
    rowSpacing: 8

    UI.Label {
        Layout.fillWidth: true
        text: qsTr("To back up to a NAS or another PC, open This computer in Files and map its shared folder as a network drive. Then it shows up here.")
        size: 12.5
        color: UI.Style.inkMuted
        wrapMode: Text.Wrap
    }
    UI.Button {
        id: openFiles
        implicitHeight: 32
        text: qsTr("Open Files")
        onClicked: Drives.openNetwork()
    }
}
