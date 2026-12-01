pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P08 TPM plus PIN: the security chip keeps a copy of the disk key and
// hands it over for the right PIN, and only while start-up matches what
// Secure Boot allows. wildos-protectd refuses it without Secure Boot, so
// the page says so instead of offering a PIN that can't be set.
ProtectPage {
    id: page

    readonly property bool needsSecureBoot: !wizard.secureBootOn
    readonly property bool setBefore: ((wizard.pc.disk || {}).tokens || []).some(t => t.type === "systemd-tpm2" && t.pin)
    property bool working: false
    property bool setNow: false
    property string message
    property string error

    eyebrow: wizard.has("yubikey") ? qsTr("Step 6 of 10, part 2 of 2") : qsTr("Step 6 of 10")
    heading: wizard.has("yubikey") ? qsTr("Your second way in: TPM plus PIN") : qsTr("Open the disk with TPM plus PIN")
    intro: wizard.has("yubikey") ? qsTr("If your YubiKey is lost or at home, this PC's own security chip and a PIN still let you in, and only on this PC.")
                                 : qsTr("This PC's own security chip and a short PIN open the disk, and only on this PC.")
    skipStep: setNow || working ? "" : "tpm-pin"
    primaryText: setNow || needsSecureBoot ? qsTr("Continue") : setBefore ? qsTr("Change PIN") : qsTr("Set PIN")
    primaryEnabled: setNow || needsSecureBoot || (pin.text.length >= 6 && unlockField.text.length > 0)
    primaryBusy: working
    footerNote: error.length > 0 ? error : working ? message : ""
    footerNoteWarning: error.length > 0

    onPrimaryClicked: {
        if (setNow) {
            wizard.next();
            return;
        }
        if (needsSecureBoot) {
            wizard.skip("tpm-pin");
            return;
        }
        error = "";
        message = "";
        working = true;
        ProtectPC.apply("tpm-pin", { pin: pin.text, unlock: unlockField.text });
    }

    Connections {
        target: ProtectPC

        function onStepProgress(step, fraction, text) {
            if (step === "tpm-pin") {
                page.message = text;
            }
        }
        function onStepDone(step, result) {
            if (step !== "tpm-pin") {
                return;
            }
            page.working = false;
            page.setNow = true;
            pin.clear();
            unlockField.text = "";
            page.wizard.mark("tpm-pin", "done");
        }
        function onStepFailed(step, text) {
            if (step === "tpm-pin") {
                page.working = false;
                page.error = text;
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
            spacing: 14

            ProtectCard {
                visible: page.needsSecureBoot
                Layout.fillWidth: true

                RowLayout {
                    width: parent.width
                    spacing: 14

                    ProtectTile {
                        Layout.alignment: Qt.AlignTop
                        iconName: "warning"
                        tint: UI.Style.warning
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        text: qsTr("TPM plus PIN needs Secure Boot on, so this PC can't use it yet. Turn on Secure Boot first, then come back to this step, or carry on without it.")
                        size: 13
                        lineHeight: 1.4
                        wrapMode: Text.Wrap
                        color: UI.Style.inkMuted
                    }
                }
            }

            ProtectCard {
                visible: page.setNow
                Layout.fillWidth: true

                RowLayout {
                    width: parent.width
                    spacing: 14

                    ProtectTile {
                        iconName: "check"
                        tint: UI.Style.success
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        text: qsTr("Your start-up PIN is set and opened the disk when checked.")
                        size: 14
                        wrapMode: Text.Wrap
                    }
                }
            }

            ProtectCard {
                visible: !page.needsSecureBoot && !page.setNow
                Layout.fillWidth: true

                ColumnLayout {
                    width: parent.width
                    spacing: 0

                    UI.Label {
                        text: qsTr("Choose a start-up PIN")
                        size: 14
                        font.weight: UI.Style.weightSemiBold
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        Layout.topMargin: 6
                        Layout.bottomMargin: 14
                        text: qsTr("6 to 20 digits. It can be short because the chip, not the disk, checks it. Don't reuse your phone PIN.")
                        size: 13
                        lineHeight: 1.4
                        wrapMode: Text.Wrap
                        color: UI.Style.inkMuted
                    }

                    ProtectPinBoxes {
                        id: pin
                        Layout.fillWidth: true
                        enabled: !page.working
                        focus: true
                    }

                    RowLayout {
                        Layout.topMargin: 14
                        spacing: 8

                        PathIcon {
                            name: "check"
                            size: 14
                            color: UI.Style.success
                        }

                        UI.Label {
                            text: qsTr("Letters allowed too, if you'd rather")
                            size: 13
                            color: UI.Style.inkMuted
                        }
                    }

                    ProtectUnlockField {
                        id: unlockField
                        Layout.fillWidth: true
                        Layout.topMargin: 18
                        enabled: !page.working
                        onAccepted: {
                            if (page.primaryEnabled) {
                                page.primaryClicked();
                            }
                        }
                    }
                }
            }

            ProtectCard {
                visible: !page.needsSecureBoot
                Layout.fillWidth: true

                ColumnLayout {
                    width: parent.width
                    spacing: 0

                    ProtectFact {
                        Layout.fillWidth: true
                        rowHeight: 28
                        rule: false
                        label: qsTr("Wrong tries")
                        value: qsTr("The chip makes you wait longer after each one")
                    }

                    ProtectFact {
                        Layout.fillWidth: true
                        rowHeight: 28
                        rule: false
                        label: qsTr("Opens only if")
                        value: qsTr("Secure Boot is on, with the same keys as today")
                    }

                    ProtectFact {
                        Layout.fillWidth: true
                        rowHeight: 28
                        rule: false
                        label: qsTr("After an update")
                        value: qsTr("Keeps working, nothing to redo")
                    }
                }
            }
        }

        ProtectInfoPanel {
            Layout.fillWidth: true
            Layout.preferredWidth: 10
            Layout.alignment: Qt.AlignTop
            protects: [
                qsTr("Taking the drive out and guessing the PIN on another computer: the disk won't open anywhere but here"),
                qsTr("Endless guessing on this PC: the chip counts wrong tries and locks out"),
                qsTr("Start-up files changed while you were away: the chip spots it and keeps the key")
            ]
            how: qsTr("The security chip on the motherboard holds a copy of the disk key. It hands it over only when the PIN is right and start-up matches what Secure Boot allows.")
            limit: qsTr("Never used without a PIN. A chip with no PIN opens the disk for whoever switches the PC on.")
        }
    }
}
