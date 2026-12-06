import QtQuick
import QtQuick.Templates as T
import WildOS.ScreenSavers as Savers
import WildOS.UI as UI

// One screen saver to pick: the saver itself running small, in the same
// frame as a wallpaper thumbnail (2px accent edge and a tick when chosen),
// with its name under it.
T.AbstractButton {
    id: tile

    property string saverId
    property string name
    property bool selected: false
    // The page is on screen; previews stop when it is not.
    property bool live: true

    padding: 0
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    Accessible.role: Accessible.RadioButton
    Accessible.checked: selected
    Accessible.name: name

    background: Item {
        Item {
            id: frame
            width: parent.width
            height: Math.round(width * 9 / 16)

            Rectangle {
                anchors.fill: parent
                anchors.margins: 3
                radius: UI.Style.radiusSm - 2
                color: "black"
                clip: true

                Savers.Saver {
                    anchors.fill: parent
                    saver: tile.saverId
                    small: true
                    // Smooth enough at this size; the selected and hovered
                    // ones move, the rest hold a frame.
                    fps: 20
                    running: tile.live && (tile.hovered || tile.selected)
                }
            }

            Rectangle {
                anchors.fill: parent
                radius: UI.Style.radiusSm
                color: "transparent"
                border.width: tile.selected ? 2 : 1
                border.color: tile.selected ? UI.Style.accent : tile.hovered ? UI.Style.borderControl : UI.Style.borderGlass
                Behavior on border.color {
                    ColorAnimation { duration: UI.Style.hoverDuration }
                }
            }

            Rectangle {
                visible: tile.selected
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.margins: 8
                width: 22
                height: 22
                radius: 11
                color: UI.Style.accent

                UI.Icon {
                    anchors.centerIn: parent
                    name: "check"
                    size: 14
                    strokeWidth: 2.4
                    color: UI.Style.textOnAccent
                }
            }

            UI.FocusRing {
                visible: tile.visualFocus
                targetRadius: UI.Style.radiusSm
            }
        }

        UI.Label {
            anchors.top: frame.bottom
            anchors.topMargin: 6
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            text: tile.name
            color: tile.selected ? UI.Style.ink : UI.Style.inkMuted
            font.weight: tile.selected ? UI.Style.weightSemiBold : UI.Style.weightRegular
        }
    }
}
