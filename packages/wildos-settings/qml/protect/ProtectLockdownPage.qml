pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P10 Lockdown: Ctrl+Alt+End takes the PC from warm to cold. With Secure
// Boot on the kernel won't hibernate, so going cold means sleeping with
// the disk's key wiped: apps stay open and waking asks for the start-up
// unlock, or the lockdown password when one is set. Hibernate is offered
// only on a PC that can do it. The choices are carried out in the last
// step; the lockdown password is set here, since it needs the disk.
ProtectPage {
    id: page

    readonly property bool passwordSet: wizard.hasToken("wildos-lockdown")
    property bool askPassword: false
    property bool saving: false
    property string error

    heading: qsTr("Lockdown")
    intro: qsTr("One move that makes the PC need your memory again, for the moments when there's no time to switch off.")
    footerNote: error
    footerNoteWarning: true
    primaryEnabled: !saving

    onPrimaryClicked: {
        if (!wizard.lockdownOn) {
            wizard.mark("lockdown", "skipped");
        }
        wizard.next();
    }

    Component.onCompleted: {
        if (wizard.coldMode === "hibernate" && !wizard.canHibernate) {
            wizard.coldMode = "keep-apps";
        }
    }

    Connections {
        target: ProtectPC

        function onStepDone(step, result) {
            if (step !== "lockdown-password") {
                return;
            }
            page.saving = false;
            page.askPassword = false;
            newPassword.text = "";
            confirmPassword.text = "";
            unlockField.text = "";
            page.wizard.mark("lockdown-password", "done");
        }
        function onStepFailed(step, message) {
            if (step === "lockdown-password") {
                page.saving = false;
                page.error = message;
            }
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 22

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 11
            Layout.alignment: Qt.AlignTop
            spacing: 10

            Rectangle {
                Layout.fillWidth: true
                implicitHeight: Math.max(56, gestureWords.implicitHeight + 16)
                radius: 8
                color: UI.Style.surfaceRaised
                border.width: 1
                border.color: UI.Style.borderSubtle

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    spacing: 14

                    PathIcon {
                        name: "hand"
                        size: 18
                        color: UI.Style.iconMuted
                    }

                    ColumnLayout {
                        id: gestureWords
                        Layout.fillWidth: true
                        spacing: 0

                        UI.Label {
                            text: qsTr("Ctrl+Alt+End")
                            size: 14
                        }

                        UI.Label {
                            Layout.fillWidth: true
                            text: qsTr("Works on the desktop and the lock screen")
                            size: 12
                            color: UI.Style.inkMuted
                        }
                    }

                    UI.Toggle {
                        checked: page.wizard.lockdownOn
                        accessibleName: qsTr("Lockdown with Ctrl+Alt+End")
                        onToggled: page.wizard.lockdownOn = checked
                    }
                }
            }

            UI.Label {
                Layout.topMargin: 6
                text: qsTr("How it goes cold")
                size: 13
                font.weight: UI.Style.weightSemiBold
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Repeater {
                    model: page.wizard.canHibernate
                        ? [{ id: "keep-apps", title: qsTr("Keep my apps open"), text: qsTr("Sleeps with the key wiped. Back where you were once you unlock") },
                           { id: "hibernate", title: qsTr("Hibernate"), text: qsTr("Saves everything to the encrypted disk and powers off") }]
                        : [{ id: "keep-apps", title: qsTr("Keep my apps open"), text: qsTr("Sleeps with the key wiped. Back where you were once you unlock") }]

                    Rectangle {
                        id: mode

                        required property var modelData
                        readonly property bool picked: page.wizard.coldMode === modelData.id

                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        // Side by side the two match heights; alone (no
                        // hibernate with Secure Boot on) it keeps its own.
                        Layout.alignment: Qt.AlignTop
                        Layout.preferredHeight: modeWords.implicitHeight + 24
                        implicitHeight: modeWords.implicitHeight + 24
                        radius: 10
                        color: picked ? Qt.alpha(UI.Style.accent, 0.09) : modeArea.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceRaised
                        border.width: picked ? 1.5 : 1
                        border.color: picked ? UI.Style.accent : UI.Style.borderSubtle
                        Accessible.role: Accessible.RadioButton
                        Accessible.name: modelData.title
                        Accessible.checked: picked

                        ColumnLayout {
                            id: modeWords
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: parent.top
                            anchors.margins: 12
                            anchors.leftMargin: 14
                            anchors.rightMargin: 14
                            spacing: 2

                            UI.Label {
                                text: mode.modelData.title
                                size: 13
                                font.weight: UI.Style.weightSemiBold
                            }

                            UI.Label {
                                Layout.fillWidth: true
                                text: mode.modelData.text
                                size: 12
                                wrapMode: Text.Wrap
                                color: UI.Style.inkMuted
                            }
                        }

                        MouseArea {
                            id: modeArea
                            anchors.fill: parent
                            hoverEnabled: true
                            onClicked: page.wizard.coldMode = mode.modelData.id
                        }
                    }
                }
            }

            ProtectCard {
                Layout.fillWidth: true
                Layout.topMargin: 4

                ColumnLayout {
                    width: parent.width
                    spacing: 14

                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 14

                        PathIcon {
                            name: "key-round"
                            size: 18
                            color: UI.Style.iconMuted
                        }

                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 2

                            UI.Label {
                                text: qsTr("Lockdown password")
                                size: 14
                            }

                            UI.Label {
                                Layout.fillWidth: true
                                text: qsTr("A long password that is the only way back after a lockdown. Your everyday PIN stays short.")
                                size: 12
                                wrapMode: Text.Wrap
                                color: UI.Style.inkMuted
                            }
                        }

                        ProtectStatus {
                            visible: page.passwordSet && !page.askPassword
                            kind: "ready"
                            text: qsTr("Set")
                        }

                        UI.Button {
                            visible: !page.askPassword
                            kind: page.passwordSet ? "secondary" : "primary"
                            text: page.passwordSet ? qsTr("Change") : qsTr("Set password")
                            onClicked: {
                                page.error = "";
                                page.askPassword = true;
                                newPassword.forceActiveFocus();
                            }
                        }
                    }

                    ColumnLayout {
                        visible: page.askPassword
                        Layout.fillWidth: true
                        spacing: 10

                        UI.TextField {
                            id: newPassword
                            Layout.fillWidth: true
                            revealable: true
                            enabled: !page.saving
                            placeholderText: qsTr("Lockdown password, at least 12 characters")
                        }

                        UI.TextField {
                            id: confirmPassword
                            Layout.fillWidth: true
                            revealable: true
                            enabled: !page.saving
                            placeholderText: qsTr("Type it again")
                            error: text.length > 0 && text !== newPassword.text && text.length >= newPassword.text.length
                        }

                        ProtectUnlockField {
                            id: unlockField
                            Layout.fillWidth: true
                            enabled: !page.saving
                        }

                        RowLayout {
                            spacing: 8

                            UI.Button {
                                kind: "primary"
                                text: qsTr("Set password")
                                busy: page.saving
                                enabled: newPassword.text.length >= 12 && confirmPassword.text === newPassword.text && unlockField.text.length > 0 && !page.saving
                                onClicked: {
                                    page.error = "";
                                    page.saving = true;
                                    ProtectPC.apply("lockdown-password", { password: newPassword.text, unlock: unlockField.text });
                                }
                            }

                            UI.Button {
                                text: qsTr("Cancel")
                                enabled: !page.saving
                                onClicked: {
                                    newPassword.text = "";
                                    confirmPassword.text = "";
                                    unlockField.text = "";
                                    page.askPassword = false;
                                }
                            }
                        }
                    }
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 10
            Layout.alignment: Qt.AlignTop
            spacing: 14

            ProtectCard {
                Layout.fillWidth: true

                ColumnLayout {
                    width: parent.width
                    spacing: 10

                    ProtectCaption {
                        text: qsTr("When you trigger it")
                    }

                    Repeater {
                        model: [
                            qsTr("Locks the screen and clears the clipboard"),
                            qsTr("Cuts Wi-Fi, network and Bluetooth"),
                            qsTr("Turns off fingerprint and security keys"),
                            page.wizard.coldMode === "hibernate" ? qsTr("Saves your apps to the encrypted disk and powers off")
                                                                 : qsTr("Wipes the key from memory and sleeps"),
                            page.passwordSet ? qsTr("Waking needs your lockdown password")
                                             : qsTr("Waking needs %1").arg(page.wizard.unlockPhrase())
                        ]

                        RowLayout {
                            id: effect
                            required property int index
                            required property string modelData
                            Layout.fillWidth: true
                            spacing: 10

                            Rectangle {
                                Layout.alignment: Qt.AlignTop
                                Layout.preferredWidth: 20
                                Layout.preferredHeight: 20
                                radius: 6
                                color: UI.Style.tone(0.08)

                                UI.Label {
                                    anchors.centerIn: parent
                                    text: effect.index + 1
                                    size: 11
                                    color: UI.Style.inkMuted
                                }
                            }

                            UI.Label {
                                Layout.fillWidth: true
                                text: effect.modelData
                                size: 13
                                wrapMode: Text.Wrap
                            }
                        }
                    }
                }
            }

            ProtectInfoPanel {
                Layout.fillWidth: true
                protects: [
                    qsTr("Someone grabbing the laptop while it's open in front of you"),
                    qsTr("Being made to unlock with your finger: after Lockdown, only your memory opens it")
                ]
                how: qsTr("It takes the PC from warm, where the key is in memory, to cold in about two seconds.")
            }
        }
    }
}
