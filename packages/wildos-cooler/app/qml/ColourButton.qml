import QtQuick
import QtQuick.Dialogs
import QtQuick.Templates as T
import WildOS.Cooler
import WildOS.UI as UI

// A named colour that opens the colour chooser when clicked ("From" and
// "To" of the ring colour).
T.AbstractButton {
    id: button

    property color colour
    signal picked(color colour)

    implicitWidth: label.implicitWidth + 8 + 30
    implicitHeight: 30
    padding: 0
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    Accessible.role: Accessible.Button
    Accessible.name: text

    onClicked: dialog.open()

    contentItem: Item {
        Words {
            id: label
            anchors.verticalCenter: parent.verticalCenter
            text: button.text
            size: 13
            color: UI.Style.inkMuted
        }

        Rectangle {
            x: label.width + 8
            width: 30
            height: 30
            radius: 8
            color: button.colour
            border.width: 1
            border.color: button.hovered ? UI.Style.borderControl : UI.Style.tone(0.25)

            UI.FocusRing {
                visible: button.visualFocus
                targetRadius: 8
            }
        }
    }

    ColorDialog {
        id: dialog
        title: button.text
        selectedColor: button.colour
        onAccepted: button.picked(selectedColor)
    }
}
