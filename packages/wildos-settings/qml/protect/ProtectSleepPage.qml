pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P11 Sleep that turns cold: once the laptop has slept for the chosen
// time, the firmware's wake alarm brings it up for a moment and it goes
// back to sleep with the disk's key wiped. Apps stay open; waking asks
// for the start-up unlock. Set in the last step with the rest.
ProtectPage {
    id: page

    readonly property var options: [
        { minutes: 15, text: qsTr("15 minutes"), short: qsTr("15 min"), at: 0.22 },
        { minutes: 30, text: qsTr("30 minutes"), short: qsTr("30 min"), at: 0.32 },
        { minutes: 60, text: qsTr("1 hour"), short: qsTr("1 hour"), at: 0.45 },
        { minutes: 180, text: qsTr("3 hours"), short: qsTr("3 hours"), at: 0.7 },
        { minutes: 0, text: qsTr("Never"), short: "", at: 1 }
    ]
    readonly property var chosen: options.find(o => o.minutes === wizard.coldMinutes) || options[0]
    readonly property bool never: wizard.coldMinutes === 0

    heading: qsTr("Sleep that turns cold")
    intro: qsTr("Most laptops are taken asleep, not switched off. This makes a sleeping laptop just as hard to get into as one that's off.")

    onPrimaryClicked: {
        if (never) {
            wizard.mark("sleep-cold", "skipped");
        }
        wizard.next();
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 22

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 11
            Layout.alignment: Qt.AlignTop
            spacing: 14

            ProtectCard {
                Layout.fillWidth: true

                ColumnLayout {
                    width: parent.width
                    spacing: 0

                    UI.Label {
                        text: qsTr("After sleeping for")
                        size: 14
                        font.weight: UI.Style.weightSemiBold
                    }

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.topMargin: 12
                        implicitHeight: 46
                        radius: 10
                        color: UI.Style.dark ? Qt.rgba(0, 0, 0, 0.25) : Qt.rgba(0, 0, 0, 0.04)
                        border.width: 1
                        border.color: UI.Style.borderSubtle

                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 4
                            spacing: 4

                            Repeater {
                                model: page.options

                                Rectangle {
                                    id: segment

                                    required property var modelData
                                    readonly property bool picked: page.wizard.coldMinutes === modelData.minutes

                                    Layout.fillWidth: true
                                    Layout.preferredWidth: 1
                                    Layout.fillHeight: true
                                    radius: 8
                                    color: picked ? UI.Style.accent : segmentArea.containsMouse ? UI.Style.surfaceHover : "transparent"
                                    Accessible.role: Accessible.RadioButton
                                    Accessible.name: modelData.text
                                    Accessible.checked: picked

                                    UI.Label {
                                        anchors.centerIn: parent
                                        text: segment.modelData.text
                                        size: 13
                                        font.weight: segment.picked ? UI.Style.weightSemiBold : UI.Style.weightRegular
                                        color: segment.picked ? UI.Style.textOnAccent : UI.Style.inkMuted
                                    }

                                    MouseArea {
                                        id: segmentArea
                                        anchors.fill: parent
                                        hoverEnabled: true
                                        onClicked: page.wizard.coldMinutes = segment.modelData.minutes
                                    }
                                }
                            }
                        }
                    }

                    // Lid closed, then the key in memory until the cut-off,
                    // then wiped.
                    Item {
                        id: timeline
                        Layout.fillWidth: true
                        Layout.topMargin: 8
                        implicitHeight: 84

                        Rectangle {
                            y: 34
                            width: parent.width
                            height: 10
                            radius: 3
                            color: UI.Style.tone(0.08)
                        }

                        Rectangle {
                            y: 34
                            width: parent.width * page.chosen.at
                            height: 10
                            radius: 3
                            color: UI.Style.warning
                        }

                        Rectangle {
                            visible: !page.never
                            x: parent.width * page.chosen.at
                            y: 34
                            width: parent.width * (1 - page.chosen.at)
                            height: 10
                            radius: 3
                            color: Qt.alpha(UI.Style.success, 0.55)
                        }

                        UI.Label {
                            y: 6
                            text: qsTr("Lid closed")
                            size: 12
                            color: UI.Style.inkMuted
                        }

                        UI.Label {
                            visible: !page.never
                            y: 6
                            x: Math.max(0, Math.min(timeline.width - width, timeline.width * page.chosen.at - width / 2))
                            text: page.chosen.short
                            size: 12
                        }

                        UI.Label {
                            y: 54
                            text: qsTr("Key in memory")
                            size: 12
                            color: UI.Style.warning
                        }

                        UI.Label {
                            visible: !page.never
                            y: 54
                            anchors.right: parent.right
                            text: qsTr("Key wiped, unlock needed")
                            size: 12
                            color: UI.Style.success
                        }
                    }
                }
            }

            ProtectCard {
                visible: !page.never
                Layout.fillWidth: true

                ColumnLayout {
                    width: parent.width
                    spacing: 0

                    ProtectCaption {
                        Layout.bottomMargin: 6
                        text: qsTr("Set up for you")
                    }

                    ProtectCheckLine {
                        Layout.fillWidth: true
                        text: qsTr("Wake alarm set for the time you choose")
                        kind: "todo"
                        statusText: qsTr("To do")
                    }

                    ProtectCheckLine {
                        Layout.fillWidth: true
                        text: qsTr("Critical battery shuts down instead of sleeping on")
                        kind: "todo"
                        statusText: qsTr("To do")
                    }
                }
            }
        }

        ProtectInfoPanel {
            Layout.fillWidth: true
            Layout.preferredWidth: 10
            Layout.alignment: Qt.AlignTop
            protects: [
                qsTr("The most common case: a laptop taken from a bag, a car or a hotel room while asleep"),
                qsTr("Reading the key out of memory from a sleeping PC")
            ]
            how: qsTr("Sleep as normal, so a quick break costs nothing. Once the laptop has been asleep for the time you choose, it wakes for a moment, wipes the key from memory and goes back to sleep.")
            limit: qsTr("Waking after the cut-off takes a few seconds longer and asks for %1. Your apps are still where you left them.").arg(page.wizard.unlockPhrase())
        }
    }
}
