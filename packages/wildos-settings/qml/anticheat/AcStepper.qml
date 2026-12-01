import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// Where signing has got to (AcSign1.dc to AcSign3.dc): three numbered
// steps joined by short lines, done ones ticked green, the current one in
// the accent, the rest outlined.
RowLayout {
    id: stepper

    property int current: 1
    property var names: []

    spacing: 12

    AcPalette {
        id: colours
    }

    Repeater {
        model: stepper.names

        RowLayout {
            id: item
            required property string modelData
            required property int index
            readonly property int number: index + 1
            readonly property bool done: number < stepper.current
            readonly property bool now: number === stepper.current
            spacing: 12

            Rectangle {
                visible: item.index > 0
                Layout.preferredWidth: 36
                Layout.preferredHeight: 1
                color: UI.Style.borderSubtle
            }

            Rectangle {
                Layout.preferredWidth: 22
                Layout.preferredHeight: 22
                radius: 11
                color: item.done ? colours.green : item.now ? UI.Style.accent : "transparent"
                border.width: item.done || item.now ? 0 : 1.5
                border.color: colours.ring

                UI.Label {
                    anchors.centerIn: parent
                    visible: !item.done
                    text: item.number
                    size: 12
                    font.weight: UI.Style.weightSemiBold
                    color: item.now ? colours.onFill : UI.Style.inkMuted
                }

                PathIcon {
                    anchors.centerIn: parent
                    visible: item.done
                    name: "check"
                    size: 13
                    strokeWidth: 3
                    color: colours.onFill
                }
            }

            UI.Label {
                Layout.leftMargin: -3
                text: item.modelData
                size: 13
                color: item.done || item.now ? UI.Style.ink : UI.Style.inkMuted
            }
        }
    }
}
