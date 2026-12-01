import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs
import QtCore
import WildOS.Settings
import WildOS.UI as UI

// Settings > Phone (Main.dc on the phone link canvas): the paired phone
// with Ring and Unpair, then a switch for each thing it does here. With no
// phone paired, one card that says what linking does and starts pairing.
PageScroll {
    id: page

    readonly property var phone: PhoneLink.phone
    readonly property bool paired: phone.id !== undefined
    readonly property bool reachable: paired && phone.reachable === true

    Component.onCompleted: PhoneLink.refresh()

    Connections {
        target: PhoneLink
        function onFailed(message) {
            errorNotice.show(qsTr("That did not work"), message, true);
        }
    }

    Notice {
        id: errorNotice
        Layout.fillWidth: true
    }

    UI.Card {
        Layout.fillWidth: true
        visible: PhoneLink.loaded && !page.paired

        ColumnLayout {
            width: parent.width
            spacing: 14

            RowLayout {
                Layout.fillWidth: true
                Layout.margins: 20
                spacing: 18

                PhoneOutline {}

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    UI.Label {
                        text: qsTr("Link your phone")
                        size: 18
                        font.weight: UI.Style.weightSemiBold
                    }
                    UI.Label {
                        Layout.fillWidth: true
                        text: qsTr("See your phone's notifications, texts and calls here, share the clipboard and files, and use it as a hotspot. It works with Wild OS Mobile, straight between the two, with no account.")
                        color: UI.Style.inkMuted
                        wrapMode: Text.Wrap
                        elide: Text.ElideNone
                    }
                    UI.Label {
                        Layout.fillWidth: true
                        text: qsTr("Phone link is experimental. For now it only works with phones running Wild OS Mobile.")
                        color: UI.Style.inkMuted
                        size: 12
                        wrapMode: Text.Wrap
                        elide: Text.ElideNone
                    }
                }

                UI.Button {
                    kind: "primary"
                    text: qsTr("Pair a phone")
                    onClicked: pairDialog.start()
                }
            }
        }
    }

    UI.Card {
        Layout.fillWidth: true
        visible: page.paired

        RowLayout {
            width: parent.width
            spacing: 18

            Item {
                Layout.leftMargin: 20
                Layout.topMargin: 18
                Layout.bottomMargin: 18
                implicitWidth: 44
                implicitHeight: 60
                PhoneOutline {}
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 4

                UI.Label {
                    Layout.fillWidth: true
                    text: page.phone.name || ""
                    size: 18
                    font.weight: UI.Style.weightSemiBold
                }

                RowLayout {
                    spacing: 14

                    RowLayout {
                        spacing: 6
                        Rectangle {
                            width: 8
                            height: 8
                            radius: 2
                            color: page.reachable ? UI.Style.accent : UI.Style.inkSubtle
                        }
                        UI.Label {
                            text: page.reachable ? qsTr("Connected nearby") : qsTr("Not connected")
                            color: UI.Style.inkMuted
                        }
                    }

                    RowLayout {
                        visible: page.reachable && (page.phone.battery || -1) >= 0
                        spacing: 6
                        BatteryGlyph {
                            level: page.phone.battery || 0
                            charging: page.phone.charging === true
                        }
                        UI.Label {
                            text: qsTr("%1%").arg(page.phone.battery || 0)
                            color: UI.Style.inkMuted
                        }
                    }

                    UI.Label {
                        text: qsTr("Wild OS Mobile")
                        color: UI.Style.inkMuted
                    }
                }
            }

            UI.Button {
                text: qsTr("Ring phone")
                enabled: page.reachable && (page.phone.features || []).indexOf("findmyphone") >= 0
                onClicked: PhoneLink.ring(page.phone.id)
            }

            UI.Button {
                text: qsTr("Send files")
                enabled: page.reachable && (page.phone.features || []).indexOf("share") >= 0
                onClicked: sendDialog.open()
            }

            UI.Button {
                Layout.rightMargin: 20
                kind: "text"
                text: qsTr("Unpair")
                onClicked: unpairDialog.open()
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10
        visible: page.paired

        SectionTitle {
            text: qsTr("Everyday")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                Repeater {
                    model: [
                        { features: ["notifications"], icon: "bell", title: qsTr("Notifications"),
                          description: qsTr("Phone notifications show here, and you can reply from them") },
                        { features: ["telephony", "sms"], icon: "chat", title: qsTr("Calls and texts"),
                          description: qsTr("Answer calls with this computer's speakers and mic, and send texts") },
                        { features: ["clipboard"], icon: "copy", title: qsTr("Shared clipboard"),
                          description: qsTr("Copy on one, paste on the other. Passwords and codes stay put unless you tap") },
                        { features: ["share"], icon: "folder", title: qsTr("Files and photos"),
                          description: qsTr("New photos and downloads from your phone appear in Files") },
                        { features: ["hotspot"], icon: "hotspot", title: qsTr("Instant hotspot"),
                          description: qsTr("Your phone shows in the network list. No password needed") }
                    ]

                    delegate: UI.SettingRow {
                        id: row
                        required property var modelData
                        readonly property bool on: {
                            // Re-read whenever the phone changes.
                            const enabled = page.phone.enabled || {};
                            return modelData.features.every(f => enabled[f] === true);
                        }

                        width: parent.width
                        iconName: modelData.icon
                        minHeight: 60
                        title: modelData.title
                        description: modelData.description
                        status: on ? qsTr("On") : qsTr("Off")

                        UI.Toggle {
                            anchors.verticalCenter: parent.verticalCenter
                            checked: row.on
                            Accessible.name: row.modelData.title
                            onToggled: {
                                errorNotice.hide();
                                for (const f of row.modelData.features) {
                                    PhoneLink.setFeature(page.phone.id, f, checked);
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10
        visible: page.paired

        SectionTitle {
            text: qsTr("Security")
        }

        UI.Card {
            Layout.fillWidth: true

            UI.SettingRow {
                id: approveRow
                property bool on: page.paired && PhoneLink.approver(page.phone.id)

                width: parent.width
                iconName: "fingerprint"
                minHeight: 60
                title: qsTr("Approve with your phone")
                description: qsTr("Admin prompts and sudo can ask for your fingerprint on the phone. Your password always works too.")
                status: on ? qsTr("On") : qsTr("Off")

                Connections {
                    target: PhoneLink
                    function onApproverChanged() {
                        approveRow.on = page.paired && PhoneLink.approver(page.phone.id);
                        approveToggle.checked = approveRow.on;
                    }
                    function onChanged() {
                        approveRow.on = page.paired && PhoneLink.approver(page.phone.id);
                    }
                }

                UI.Toggle {
                    id: approveToggle
                    anchors.verticalCenter: parent.verticalCenter
                    checked: approveRow.on
                    Accessible.name: approveRow.title
                    onToggled: {
                        errorNotice.hide();
                        PhoneLink.setApprover(page.phone.id, checked);
                    }
                }
            }
        }
    }

    component PhoneOutline: Rectangle {
        implicitWidth: 44
        implicitHeight: 60
        width: 40
        height: 57
        x: 2
        y: 1.5
        radius: 8
        color: "#0c0e12"
        border.width: 1.5
        border.color: Qt.rgba(1, 1, 1, 0.55)

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            y: parent.height - 6.5
            width: 12
            height: 2
            radius: 1
            color: Qt.rgba(1, 1, 1, 0.55)
        }
    }

    component BatteryGlyph: Item {
        property int level: 0
        property bool charging: false
        implicitWidth: 22
        implicitHeight: 11

        Rectangle {
            width: 19.5
            height: 10
            y: 0.5
            radius: 3
            color: "transparent"
            border.width: 1.2
            border.color: Qt.rgba(1, 1, 1, 0.55)

            Rectangle {
                x: 1.6
                y: 1.6
                height: parent.height - 3.2
                width: Math.max(1, (parent.width - 3.2) * Math.min(100, parent.parent.level) / 100)
                radius: 1.6
                color: parent.parent.charging ? UI.Style.accent : UI.Style.ink
            }
        }

        Rectangle {
            x: 20.4
            y: 3.5
            width: 1.4
            height: 4
            radius: 0.7
            color: Qt.rgba(1, 1, 1, 0.55)
        }
    }

    PairDialog {
        id: pairDialog
    }

    FileDialog {
        id: sendDialog
        title: qsTr("Send to %1").arg(page.phone.name || "")
        fileMode: FileDialog.OpenFiles
        currentFolder: StandardPaths.writableLocation(StandardPaths.DocumentsLocation)
        onAccepted: {
            errorNotice.hide();
            PhoneLink.sendFiles(page.phone.id, selectedFiles);
        }
    }

    UI.Dialog {
        id: unpairDialog
        title: qsTr("Unpair %1?").arg(page.phone.name || "")
        text: qsTr("This computer and the phone forget each other, on both sides. You can pair them again at any time.")

        buttons: [
            UI.Button {
                text: qsTr("Cancel")
                onClicked: unpairDialog.close()
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Unpair")
                onClicked: {
                    PhoneLink.unpair(page.phone.id);
                    unpairDialog.close();
                }
            }
        ]
    }
}
