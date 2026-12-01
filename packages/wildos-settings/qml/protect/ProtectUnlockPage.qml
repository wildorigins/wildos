pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P06 Start-up unlock: the ways the disk can open, strongest last. Ticking
// a card switches its step in the plan. The password always stays as a
// way in; start-up asks for a YubiKey first, then the TPM PIN, then it.
ProtectPage {
    id: page

    readonly property var tpmRow: wizard.row("tpm-pin")
    readonly property bool tpmBlocked: !tpmRow || tpmRow.blocked.length > 0
    readonly property bool yubi: wizard.has("yubikey")
    readonly property bool tpm: wizard.has("tpm-pin")

    heading: qsTr("How should the disk open at start-up?")
    intro: qsTr("This is what someone would need to get past if they took your PC while it was switched off. Fingerprint is never used here: it can be taken from you.")

    onPrimaryClicked: wizard.next()

    function ensureRow(step) {
        if (!wizard.row(step)) {
            wizard.planRows = wizard.planRows.concat([{ step: step, done: false, blocked: "", on: true }]);
        } else {
            wizard.setOn(step, !wizard.has(step));
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 12

        Repeater {
            model: [
                { id: "password", icon: "keyboard", title: qsTr("Password"), level: 4, strength: qsTr("Strong with 5 or 6 random words"),
                  lines: [qsTr("Works on any PC"), qsTr("Only as strong as the password. A copied disk can be guessed at forever")] },
                { id: "tpm-pin", icon: "chip", title: qsTr("TPM plus PIN"), level: 4, strength: qsTr("Strong"),
                  lines: [qsTr("A short PIN is safe: the chip locks out after a few wrong tries"), qsTr("Only opens on this PC, and only if start-up wasn't changed")] },
                { id: "yubikey", icon: "security-key", title: qsTr("YubiKey plus PIN"), level: 5, strength: qsTr("Very strong"),
                  lines: [qsTr("Needs the key in your hand and the PIN in your head"), qsTr("The key locks itself after 8 wrong PINs")] }
            ]

            ProtectChoice {
                id: method

                required property var modelData
                readonly property bool unavailable: modelData.id === "tpm-pin" && page.tpmBlocked

                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.fillHeight: true
                iconName: modelData.icon
                picked: modelData.id === "password" ? !page.yubi && !page.tpm : page.wizard.has(modelData.id)
                locked: modelData.id === "password" || unavailable
                enabled: !unavailable
                Accessible.name: modelData.title
                onClicked: {
                    if (!locked) {
                        page.ensureRow(method.modelData.id);
                    }
                }

                UI.Label {
                    Layout.fillWidth: true
                    text: method.modelData.title
                    size: 15
                    font.weight: UI.Style.weightSemiBold
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 4

                    Repeater {
                        model: 5

                        Rectangle {
                            required property int index
                            Layout.fillWidth: true
                            implicitHeight: 6
                            radius: 2
                            color: index < method.modelData.level ? UI.Style.accent : UI.Style.tone(0.12)
                        }
                    }
                }

                UI.Label {
                    Layout.fillWidth: true
                    text: method.unavailable ? qsTr("Not on this PC: no TPM chip") : method.modelData.strength
                    size: 12
                    color: method.picked ? UI.Style.ink : UI.Style.inkMuted
                }

                Repeater {
                    model: method.modelData.lines

                    UI.Label {
                        required property string modelData
                        Layout.fillWidth: true
                        text: modelData
                        size: 12.5
                        lineHeight: 1.35
                        wrapMode: Text.Wrap
                        color: UI.Style.inkMuted
                    }
                }
            }
        }
    }

    ProtectCard {
        Layout.fillWidth: true

        RowLayout {
            width: parent.width
            spacing: 14

            PathIcon {
                Layout.alignment: Qt.AlignTop
                Layout.topMargin: 2
                name: "info"
                size: 16
                color: UI.Style.iconMuted
            }

            UI.Label {
                Layout.fillWidth: true
                textFormat: Text.StyledText
                text: page.order()
                size: 13
                lineHeight: 1.4
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 10

        PathIcon {
            name: "close"
            size: 15
            color: UI.Style.danger
        }

        UI.Label {
            Layout.fillWidth: true
            text: qsTr("Not offered: the security chip with no PIN (Windows' default). It opens the disk for anyone who switches the PC on.")
            size: 13
            wrapMode: Text.Wrap
            color: UI.Style.inkMuted
        }
    }

    function order() {
        const strong = s => "<span style=\"color:" + UI.Style.ink + "\">" + s + "</span>";
        if (yubi && tpm) {
            return strong(qsTr("%1 uses all three, in this order.").arg(wizard.levelNames[wizard.choice])) + " "
                + qsTr("The YubiKey is how you start the PC day to day. TPM plus PIN is your way in if the key is lost or left at home. Your password still works after both, as the long way in.");
        }
        if (yubi) {
            return strong(qsTr("YubiKey first, then your password.")) + " "
                + qsTr("The YubiKey is how you start the PC day to day. Your password still works if the key is lost or left at home.");
        }
        if (tpm) {
            return strong(qsTr("PIN first, then your password.")) + " "
                + qsTr("Start-up asks for your PIN, checked by this PC's chip. Your password still works if the chip won't open the disk.");
        }
        return strong(qsTr("Password only.")) + " " + qsTr("Start-up keeps asking for your disk password, as it does now.");
    }
}
