pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P07 Set up your YubiKey: plug it in, give its PIN and the disk password,
// then touch it twice when it flashes (once to link it, once to check the
// link opens the disk). A second key can be added the same way.
ProtectPage {
    id: page

    readonly property var keys: (wizard.pc.fido2 || {}).devices || []
    readonly property bool plugged: keys.length > 0
    readonly property bool linkedBefore: wizard.hasToken("systemd-fido2")
    property bool backup: false
    property bool working: false
    property bool linked: false
    property string message
    property string error
    readonly property bool done: linked || (linkedBefore && !backup)
    readonly property int current: done ? 4 : working ? 3 : plugged ? 2 : 1

    eyebrow: wizard.has("tpm-pin") ? qsTr("Step 6 of 10, part 1 of 2") : qsTr("Step 6 of 10")
    heading: backup ? qsTr("Add a backup YubiKey") : qsTr("Set up your YubiKey")
    intro: qsTr("Two parts together: a key you carry and a PIN only you know. Either one alone opens nothing.")
    skipStep: done || working ? "" : "yubikey"
    primaryText: done ? qsTr("Continue") : qsTr("Link the key")
    primaryEnabled: done || (plugged && pinField.text.length >= 4 && unlockField.text.length > 0)
    primaryBusy: working
    footerNote: error
    footerNoteWarning: true

    onPrimaryClicked: {
        if (done) {
            wizard.mark("yubikey", "done");
            wizard.next();
            return;
        }
        error = "";
        message = "";
        working = true;
        ProtectPC.apply("yubikey", { pin: pinField.text, unlock: unlockField.text });
    }

    Connections {
        target: ProtectPC

        function onStepProgress(step, fraction, text) {
            if (step === "yubikey") {
                page.message = text;
            }
        }
        function onStepDone(step, result) {
            if (step !== "yubikey") {
                return;
            }
            page.working = false;
            page.linked = true;
            pinField.text = "";
            unlockField.text = "";
            if (page.backup) {
                page.wizard.backupKeyAdded = true;
            }
            page.wizard.mark("yubikey", "done");
        }
        function onStepFailed(step, text) {
            if (step === "yubikey") {
                page.working = false;
                page.error = text;
            }
        }
    }

    function stepTitle(n) {
        switch (n) {
        case 1: return backup ? qsTr("Plug in your backup key") : qsTr("Plug in your key");
        case 2: return qsTr("Type the key's PIN");
        case 3: return qsTr("Touch the key");
        default: return qsTr("Add a backup key (recommended)");
        }
    }

    function stepText(n) {
        switch (n) {
        case 1:
            if (plugged) {
                return keys.length === 1 ? qsTr("%1 found").arg(keys[0].name) : qsTr("%1 keys found. Leave only the one to link plugged in").arg(keys.length);
            }
            return backup ? qsTr("Unplug the first key, then plug in the backup one") : qsTr("Any USB port. A YubiKey 5 or any FIDO2 key works");
        case 2: return qsTr("Kept on the key itself, so it works on any PC. A new key with no PIN takes this one");
        case 3: return qsTr("The key flashes. Touch it to link it to this disk, then once more to check");
        default: return qsTr("A second key kept somewhere safe, in case this one is lost");
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 22

        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 11
            Layout.alignment: Qt.AlignTop
            spacing: 0

            ProtectSubStep {
                Layout.fillWidth: true
                number: 1
                passed: page.current > 1
                here: page.current === 1
                title: page.stepTitle(1)
                text: page.stepText(1)

                UI.Button {
                    visible: !page.plugged && !page.done
                    Layout.topMargin: 6
                    size: "small"
                    iconName: "refresh"
                    text: qsTr("Check again")
                    onClicked: ProtectPC.refresh()
                }
            }

            ProtectSubStep {
                Layout.fillWidth: true
                number: 2
                passed: page.current > 2
                here: page.current === 2
                title: page.stepTitle(2)
                text: page.stepText(2)

                ColumnLayout {
                    visible: !page.done
                    Layout.fillWidth: true
                    Layout.topMargin: 8
                    spacing: 12

                    UI.TextField {
                        id: pinField
                        Layout.fillWidth: true
                        Layout.maximumWidth: 320
                        revealable: true
                        enabled: !page.working
                        placeholderText: qsTr("Key PIN")
                    }

                    ProtectUnlockField {
                        id: unlockField
                        Layout.fillWidth: true
                        Layout.maximumWidth: 320
                        enabled: !page.working
                        onAccepted: {
                            if (page.primaryEnabled) {
                                page.primaryClicked();
                            }
                        }
                    }
                }
            }

            ProtectSubStep {
                Layout.fillWidth: true
                number: 3
                passed: page.current > 3
                here: page.current === 3
                title: page.stepTitle(3)
                text: page.stepText(3)
            }

            ProtectSubStep {
                Layout.fillWidth: true
                number: 4
                passed: page.wizard.backupKeyAdded
                here: page.current === 4 && !page.wizard.backupKeyAdded
                title: page.stepTitle(4)
                text: page.stepText(4)

                UI.Button {
                    visible: page.done && !page.wizard.backupKeyAdded
                    Layout.topMargin: 6
                    size: "small"
                    text: qsTr("Add a backup key")
                    onClicked: {
                        page.backup = true;
                        page.linked = false;
                        page.error = "";
                        ProtectPC.refresh();
                    }
                }
            }

            Rectangle {
                visible: page.working
                Layout.fillWidth: true
                Layout.topMargin: 22
                implicitHeight: touchRow.implicitHeight + 44
                radius: 12
                color: UI.Style.dark ? Qt.rgba(0, 0, 0, 0.2) : Qt.rgba(0, 0, 0, 0.03)
                border.width: 1
                border.color: UI.Style.borderSubtle

                RowLayout {
                    id: touchRow
                    anchors.fill: parent
                    anchors.margins: 22
                    spacing: 22

                    ProtectTile {
                        tileSize: 56
                        iconSize: 28
                        iconName: "security-key"
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        UI.Label {
                            text: qsTr("Touch your key now")
                            size: 16
                            font.weight: UI.Style.weightSemiBold
                        }

                        UI.Label {
                            Layout.fillWidth: true
                            text: page.message.length > 0 ? page.message : qsTr("Waiting for the key")
                            size: 13
                            wrapMode: Text.Wrap
                            color: UI.Style.inkMuted
                        }
                    }

                    UI.Spinner {
                        size: 20
                    }
                }
            }
        }

        ProtectInfoPanel {
            Layout.fillWidth: true
            Layout.preferredWidth: 10
            Layout.alignment: Qt.AlignTop
            protects: [
                qsTr("A thief who has the PC and has watched you type your PIN"),
                qsTr("Someone who has stolen your key but doesn't know the PIN"),
                qsTr("Guessing on another computer: the key itself counts wrong PINs and locks after 8")
            ]
            how: qsTr("The disk key is sealed with a secret that never leaves the YubiKey. At start-up the PC asks the key to unseal it, and the key only answers after the right PIN and a touch from a real finger.")
            limit: qsTr("Keep the backup key and recovery key apart from the PC. If someone takes the laptop and its bag, the key in the bag goes with it.")
        }
    }
}
