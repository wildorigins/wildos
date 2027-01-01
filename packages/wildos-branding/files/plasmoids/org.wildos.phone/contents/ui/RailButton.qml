import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// A small button beside the phone: an icon with its name under it.
Item {
    id: button

    property string iconName
    property string text
    signal clicked

    implicitWidth: 64
    implicitHeight: Math.max(54, words.implicitHeight + 12)
    opacity: enabled ? 1 : 0.5
    activeFocusOnTab: true

    Accessible.role: Accessible.Button
    Accessible.name: text
    Accessible.onPressAction: clicked()
    Keys.onReturnPressed: clicked()
    Keys.onSpacePressed: clicked()

    Rectangle {
        anchors.fill: parent
        radius: 10
        color: area.pressed ? UI.Style.surfacePressed : area.containsMouse ? UI.Style.surfaceHover : "transparent"
        border.width: button.activeFocus ? 2 : 0
        border.color: UI.Style.accent
    }

    ColumnLayout {
        id: words
        anchors.centerIn: parent
        width: parent.width - 4
        spacing: 5

        UI.Icon {
            Layout.alignment: Qt.AlignHCenter
            name: button.iconName
            size: 18
            strokeWidth: 1.8
            color: UI.Style.ink
        }

        UI.Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            elide: Text.ElideNone
            text: button.text
            size: 11
        }
    }

    MouseArea {
        id: area
        anchors.fill: parent
        hoverEnabled: true
        onClicked: button.clicked()
    }
}
