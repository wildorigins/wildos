import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// AutoPlay, after Windows 11: one switch, then what happens when each kind
// of device is plugged in (the session service in wildos-system-dialogs
// shows the toast and does it), then whether drives are made ready in
// Files by themselves, and the drives this PC has seen. "Ready" there is
// what Plasma's automounter does: the drive is mounted and shows in Files
// without a click. Nothing on a drive is ever run.
PageScroll {
    id: page

    readonly property bool mounting: AutoPlay.onPlugin || AutoPlay.onLogin

    function choiceModel(kind) {
        return [
            { value: "ask", text: qsTr("Ask me every time") },
            { value: "open", text: kind === "Phone" ? qsTr("Open device to view files (Files)") : qsTr("Open folder to view files (Files)") },
            { value: "import", text: qsTr("Import photos and videos") },
            { value: "none", text: qsTr("Take no action") }
        ];
    }

    Component.onCompleted: AutoPlay.reload()

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            UI.SettingRow {
                iconName: "play"
                title: qsTr("Use AutoPlay for all media and devices")
                description: qsTr("Choose what happens when you plug in a drive, memory card or phone")
                status: AutoPlay.enabled ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: AutoPlay.enabled
                    Accessible.name: qsTr("Use AutoPlay for all media and devices")
                    onToggled: AutoPlay.setEnabled(checked)
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        visible: AutoPlay.enabled
        spacing: 10

        SectionTitle {
            text: qsTr("Choose AutoPlay defaults")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                Repeater {
                    model: [
                        { kind: "Removable", icon: "usb", title: qsTr("Removable drive") },
                        { kind: "MemoryCard", icon: "storage", title: qsTr("Memory card") },
                        { kind: "Phone", icon: "phone", title: qsTr("Phone or camera") }
                    ]

                    UI.SettingRow {
                        id: kindRow
                        required property var modelData
                        iconName: modelData.icon
                        title: modelData.title

                        UI.ComboBox {
                            anchors.verticalCenter: parent.verticalCenter
                            Accessible.name: kindRow.modelData.title
                            model: page.choiceModel(kindRow.modelData.kind)
                            readonly property string choice: AutoPlay.choices[kindRow.modelData.kind] || "ask"
                            currentIndex: model.findIndex(o => o.value === choice)
                            onActivated: index => AutoPlay.setChoice(kindRow.modelData.kind, model[index].value)
                        }
                    }
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("Ready in Files")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                UI.SettingRow {
                    iconName: "drive"
                    title: qsTr("When you plug in a drive or memory card")
                    description: qsTr("It's ready in Files without a click")
                    status: AutoPlay.onPlugin ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: AutoPlay.onPlugin
                        Accessible.name: qsTr("When you plug in a drive or memory card")
                        onToggled: AutoPlay.setOnPlugin(checked)
                    }
                }

                UI.SettingRow {
                    title: qsTr("When you sign in")
                    description: qsTr("For drives that are already plugged in")
                    status: AutoPlay.onLogin ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: AutoPlay.onLogin
                        Accessible.name: qsTr("When you sign in")
                        onToggled: AutoPlay.setOnLogin(checked)
                    }
                }

                UI.SettingRow {
                    visible: page.mounting
                    title: qsTr("Include drives this PC hasn't seen before")
                    description: qsTr("Otherwise only drives you've opened here before are made ready")
                    status: AutoPlay.unknownDevices ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: AutoPlay.unknownDevices
                        Accessible.name: qsTr("Include drives this PC hasn't seen before")
                        onToggled: AutoPlay.setUnknownDevices(checked)
                    }
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("Drives")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                Repeater {
                    id: driveList
                    model: AutoPlay.drives

                    UI.SettingRow {
                        id: driveRow
                        required property var modelData
                        iconName: "usb"
                        title: modelData.name

                        UI.ComboBox {
                            anchors.verticalCenter: parent.verticalCenter
                            Accessible.name: qsTr("AutoPlay for %1").arg(driveRow.modelData.name)
                            model: [{ value: false, text: qsTr("Use the settings above") }, { value: true, text: qsTr("Always") }]
                            readonly property bool choice: driveRow.modelData.always === true
                            currentIndex: model.findIndex(o => o.value === choice)
                            onActivated: index => AutoPlay.setAlways(driveRow.modelData.udi, model[index].value)
                        }

                        UI.Button {
                            anchors.verticalCenter: parent.verticalCenter
                            text: qsTr("Forget")
                            onClicked: AutoPlay.forget(driveRow.modelData.udi)
                        }
                    }
                }

                UI.SettingRow {
                    visible: driveList.count === 0
                    title: qsTr("No drives yet")
                    description: qsTr("Drives and memory cards you plug in appear here.")
                }
            }
        }
    }
}
