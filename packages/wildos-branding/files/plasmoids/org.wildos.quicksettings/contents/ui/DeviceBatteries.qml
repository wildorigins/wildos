pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Templates as T
import WildOS.UI as UI

// How much charge the wireless mouse, keyboard, headset and the like have
// left: an icon and a percentage each, with the name in the tip. Not there
// at all without such a device.
Flow {
    id: strip

    required property var power
    required property var quick
    readonly property var devices: power ? power.devices : []
    readonly property bool needed: devices.length > 0

    spacing: 4

    Repeater {
        // Counted, so a new level changes the text and doesn't rebuild the row.
        model: strip.devices.length

        T.AbstractButton {
            id: chip
            required property int index
            readonly property var device: strip.devices[index] || null
            readonly property string level: device ? qsTr("%1%").arg(device.percent) : ""
            readonly property string description: !device ? ""
                : device.charging ? qsTr("%1: %2%, charging").arg(device.name).arg(device.percent)
                : qsTr("%1: %2%").arg(device.name).arg(device.percent)

            implicitWidth: row.implicitWidth + 16
            implicitHeight: 32
            hoverEnabled: true
            focusPolicy: Qt.StrongFocus
            Accessible.role: Accessible.Button
            Accessible.name: description
            onClicked: strip.quick.openSettings("hardware")

            background: Rectangle {
                radius: 8
                color: chip.hovered ? UI.Style.tone(0.08) : "transparent"

                UI.FocusRing {
                    visible: chip.visualFocus
                    targetRadius: 8
                }
            }

            contentItem: Item {
                Row {
                    id: row
                    anchors.centerIn: parent
                    spacing: 7

                    UI.Icon {
                        anchors.verticalCenter: parent.verticalCenter
                        name: chip.device ? chip.device.icon : "battery"
                        size: 16
                        color: chip.device && chip.device.low ? UI.Style.warning : UI.Style.iconInk
                    }

                    UI.Label {
                        anchors.verticalCenter: parent.verticalCenter
                        text: chip.level
                        size: 12
                        font.features: { "tnum": 1 }
                        color: chip.device && chip.device.low ? UI.Style.warning : UI.Style.inkStatus
                    }
                }
            }

            UI.LazyTooltip {
                text: chip.description
                shown: chip.hovered || chip.visualFocus
            }
        }
    }
}
