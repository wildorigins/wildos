import QtQuick
import QtQuick.Dialogs
import QtQuick.Templates as T
import WildOS.Cooler
import WildOS.UI as UI

// The last tile under Your own: an empty screen with a plus that opens the
// file chooser, and turns to a spinner while a picture is being copied.
T.AbstractButton {
    id: tile

    property real size: 92

    text: CoolerApp.addingPicture ? qsTr("Adding…") : qsTr("Add a picture")
    enabled: !CoolerApp.addingPicture
    implicitWidth: 100
    implicitHeight: 10 + size + 8 + label.implicitHeight + 9
    padding: 0
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    Accessible.role: Accessible.Button
    Accessible.name: text

    onClicked: dialog.open()

    background: Rectangle {
        radius: UI.Style.radiusMd
        Behavior on color {
            enabled: tile.hovered
            ColorAnimation { duration: UI.Style.hoverDuration }
        }
        color: tile.down ? UI.Style.surfacePressed : tile.hovered ? UI.Style.surfaceControl : "transparent"

        UI.FocusRing {
            visible: tile.visualFocus
            targetRadius: UI.Style.radiusMd
        }
    }

    contentItem: Item {
        Rectangle {
            y: 10 + tile.size * 0.065
            anchors.horizontalCenter: parent.horizontalCenter
            width: tile.size * 0.87
            height: width
            radius: width / 2
            color: "transparent"
            border.width: 2
            border.color: UI.Style.tone(0.28)

            CoolerIcon {
                visible: !CoolerApp.addingPicture
                anchors.centerIn: parent
                name: "plus"
                size: Math.round(parent.width * 0.34)
                strokeWidth: 2.4
                color: UI.Style.ink
            }

            UI.Spinner {
                visible: CoolerApp.addingPicture
                running: visible
                anchors.centerIn: parent
            }
        }

        Words {
            id: label
            y: 10 + tile.size + 8
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            text: tile.text
            elide: Text.ElideRight
        }
    }

    FileDialog {
        id: dialog
        title: qsTr("Add a picture")
        nameFilters: [qsTr("Pictures (*.gif *.png *.jpg *.jpeg *.webp)")]
        onAccepted: CoolerApp.addPicture(selectedFile)
    }
}
