import QtQuick
import QtQuick.Templates as T
import WildOS.Settings
import WildOS.UI as UI

// "Back to Anti-cheat" under a step's title (AcSecureBoot.dc): accent
// words after a small arrow.
T.AbstractButton {
    id: link

    implicitWidth: row.implicitWidth + 4
    implicitHeight: row.implicitHeight + 4
    padding: 0
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    Accessible.role: Accessible.Link
    Accessible.name: text
    text: qsTr("Back to Anti-cheat")

    background: UI.FocusRing {
        visible: link.visualFocus
        targetRadius: UI.Style.radiusXs
    }

    contentItem: Row {
        id: row
        spacing: 6

        PathIcon {
            anchors.verticalCenter: parent.verticalCenter
            name: "arrow-left"
            size: 14
            strokeWidth: 2.2
            color: UI.Style.accentText
        }

        UI.Label {
            anchors.verticalCenter: parent.verticalCenter
            text: link.text
            size: 13
            color: UI.Style.accentText
            opacity: link.down ? 0.75 : 1
            font.underline: link.hovered
        }
    }
}
