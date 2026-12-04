import QtQuick
import QtQuick.Templates as T
import WildOS.UI as UI

// Show details, Hide details and Copy at the left of the footer band:
// accent words at 13 px, starting right at the band's edge.
T.AbstractButton {
    id: control

    implicitWidth: label.implicitWidth
    implicitHeight: 36
    focusPolicy: Qt.StrongFocus
    hoverEnabled: true
    Accessible.name: text
    Accessible.role: Accessible.Button

    HoverHandler {
        cursorShape: Qt.PointingHandCursor
    }

    background: Item {
        UI.FocusRing {
            visible: control.visualFocus
            targetRadius: UI.Style.radiusXs
        }
    }

    contentItem: UI.Label {
        id: label
        text: control.text
        size: 13
        color: UI.Style.accent
        verticalAlignment: Text.AlignVCenter
        opacity: control.down ? 0.75 : 1
        font.underline: control.hovered
    }

    Keys.onReturnPressed: clicked()
    Keys.onEnterPressed: clicked()
}
