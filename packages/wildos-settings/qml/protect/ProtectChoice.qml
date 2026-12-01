pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.Settings
import WildOS.UI as UI

// A card that is picked by clicking it (Your needs' levels, the start-up
// unlock methods): the icon tile and the tick box on the top line, then
// whatever the card says. Picked, it takes the accent edge and tint.
T.AbstractButton {
    id: choice

    property string iconName
    property bool picked: false
    property bool locked: false
    default property alias content: column.data

    implicitHeight: implicitContentHeight + topPadding + bottomPadding
    padding: 18
    hoverEnabled: true
    opacity: enabled ? 1 : UI.Style.disabledOpacity
    focusPolicy: Qt.StrongFocus
    checkable: false
    Accessible.role: Accessible.CheckBox
    Accessible.checked: picked

    background: Rectangle {
        radius: 12
        color: choice.picked ? Qt.alpha(UI.Style.accent, 0.09) : choice.hovered && !choice.locked ? UI.Style.surfaceHover : UI.Style.surfaceRaised
        border.width: choice.picked ? 1.5 : 1
        border.color: choice.picked ? UI.Style.accent : UI.Style.borderSubtle

        UI.FocusRing {
            visible: choice.visualFocus
            targetRadius: 12
        }
    }

    contentItem: ColumnLayout {
        id: column
        spacing: 12

        RowLayout {
            Layout.fillWidth: true

            ProtectTile {
                tileSize: 38
                iconSize: 19
                iconName: choice.iconName
                tint: choice.picked ? UI.Style.accent : UI.Style.iconInk
            }

            Item {
                Layout.fillWidth: true
            }

            Rectangle {
                Layout.preferredWidth: 20
                Layout.preferredHeight: 20
                radius: 6
                color: choice.picked ? UI.Style.accent : "transparent"
                border.width: choice.picked ? 0 : 1.5
                border.color: UI.Style.tone(0.35)

                UI.Icon {
                    visible: choice.picked
                    anchors.centerIn: parent
                    name: "check"
                    size: 13
                    strokeWidth: 3
                    color: UI.Style.textOnAccent
                }
            }
        }
    }
}
