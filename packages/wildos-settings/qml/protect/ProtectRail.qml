pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// The set-up's left rail: the shield tile with the chosen level under the
// name, the ten steps, and the promise at the foot. Steps behind the
// current one carry a green tick; steps the plan leaves out stay dim.
Rectangle {
    id: rail

    required property var wizard
    readonly property int current: wizard.pageRail[wizard.page] || 1

    color: UI.Style.dark ? Qt.rgba(0, 0, 0, 0.12) : Qt.rgba(0, 0, 0, 0.025)

    Rectangle {
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: UI.Style.borderSubtle
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.topMargin: 22
        anchors.bottomMargin: 20
        anchors.leftMargin: 20
        anchors.rightMargin: 16
        spacing: 2

        RowLayout {
            Layout.leftMargin: 6
            Layout.rightMargin: 6
            Layout.bottomMargin: 22
            spacing: 12

            ProtectTile {
                tileSize: 36
                iconName: "shield"
                iconSize: 18
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 0

                UI.Label {
                    text: qsTr("Protect this PC")
                    size: 15
                    font.weight: UI.Style.weightSemiBold
                }

                UI.Label {
                    Layout.fillWidth: true
                    text: rail.wizard.levelNames[rail.wizard.choice] || ""
                    size: 12
                    color: UI.Style.inkMuted
                }
            }
        }

        Repeater {
            model: rail.wizard.railSteps

            Rectangle {
                id: item

                required property int index
                required property string modelData
                readonly property int number: index + 1
                readonly property bool here: number === rail.current
                readonly property bool passed: rail.wizard.railDone(number) && rail.wizard.inFlow(number)
                readonly property bool included: rail.wizard.inFlow(number)

                Layout.fillWidth: true
                implicitHeight: 38
                radius: 8
                color: here ? UI.Style.surfaceSelected : "transparent"
                opacity: included || here ? 1 : 0.5

                Rectangle {
                    visible: item.here
                    x: -4
                    y: 11
                    width: 3
                    height: 16
                    radius: 2
                    color: UI.Style.accent
                }

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 8
                    anchors.rightMargin: 8
                    spacing: 12

                    Rectangle {
                        Layout.preferredWidth: 22
                        Layout.preferredHeight: 22
                        radius: 6
                        color: item.passed ? Qt.alpha(UI.Style.success, 0.18) : item.here ? UI.Style.accent : "transparent"
                        border.width: item.passed || item.here ? 0 : 1
                        border.color: UI.Style.tone(0.22)

                        UI.Icon {
                            visible: item.passed
                            anchors.centerIn: parent
                            name: "check"
                            size: 13
                            strokeWidth: 2.4
                            color: UI.Style.success
                        }

                        UI.Label {
                            visible: !item.passed
                            anchors.centerIn: parent
                            text: item.number
                            size: 12
                            font.weight: item.here ? UI.Style.weightBold : UI.Style.weightRegular
                            color: item.here ? UI.Style.textOnAccent : UI.Style.inkSubtle
                        }
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        text: item.modelData
                        size: 13
                        color: item.here ? UI.Style.ink : UI.Style.inkMuted
                    }
                }
            }
        }

        Item {
            Layout.fillHeight: true
        }

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 1
            color: UI.Style.borderSubtle
        }

        UI.Label {
            Layout.fillWidth: true
            Layout.topMargin: 12
            Layout.leftMargin: 8
            Layout.rightMargin: 8
            text: qsTr("You can stop at any point. Nothing changes until you confirm each step.")
            size: 12
            lineHeight: 1.4
            wrapMode: Text.Wrap
            color: UI.Style.inkSubtle
        }
    }
}
