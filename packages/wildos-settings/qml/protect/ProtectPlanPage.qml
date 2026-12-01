pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P03 Your plan: wildos-protectd's plan for the chosen level, one switch
// per step. The footer adds up what is still switched on. Start asks for
// the administrator password once, before any step runs.
ProtectPage {
    id: page

    readonly property var each: ({ "secure-boot": 2, "yubikey": 3, "tpm-pin": 2, "recovery": 2, "lockdown": 2, "sleep-cold": 1 })
    readonly property var pending: wizard.planRows.filter(r => r.on && !r.done)
    readonly property int minutes: pending.reduce((sum, r) => sum + (each[r.step] || 1), 0)
    readonly property bool restart: pending.some(r => r.step === "secure-boot")
    readonly property bool ready: wizard.planChoice === wizard.choice
    // The plan's steps with keeping encryption on after Secure Boot, where
    // the board puts it.
    readonly property var listed: {
        const disk = { step: "encryption", on: wizard.encrypted, done: wizard.encrypted, blocked: "" };
        const rows = wizard.planRows.slice();
        const at = rows.length > 0 && rows[0].step === "secure-boot" ? 1 : 0;
        rows.splice(at, 0, disk);
        return rows;
    }

    heading: qsTr("Your plan for %1").arg(wizard.levelNames[wizard.choice])
    intro: qsTr("Everything below is switched on for %1. Turn off anything you don't want, and we'll explain what that leaves open before you move on.").arg(wizard.levelNames[wizard.choice])
    primaryText: qsTr("Start")
    primaryEnabled: ready
    primaryBusy: wizard.authorising
    footerNote: wizard.authoriseError.length > 0 ? wizard.authoriseError : totals()
    footerNoteWarning: wizard.authoriseError.length > 0

    onPrimaryClicked: wizard.start()

    function totals() {
        if (!ready) {
            return "";
        }
        if (minutes === 0) {
            return qsTr("Nothing left to set up.");
        }
        return restart ? qsTr("About %1 minutes, 1 restart. Save your work first.").arg(minutes)
                       : qsTr("About %1 minutes, no restarts.").arg(minutes);
    }

    function title(step) {
        switch (step) {
        case "encryption": return wizard.encrypted ? qsTr("Keep disk encryption on") : qsTr("Disk encryption");
        case "secure-boot": return qsTr("Turn on Secure Boot");
        case "yubikey": return qsTr("Open the disk with a YubiKey plus PIN");
        case "tpm-pin": return wizard.has("yubikey") ? qsTr("Also tie the disk to this PC's chip") : qsTr("Open the disk with this PC's chip plus a PIN");
        case "recovery": return qsTr("Check your recovery key");
        case "lockdown": return qsTr("Lockdown");
        case "sleep-cold": return qsTr("Sleep turns cold after %1").arg(wizard.minutesText(wizard.coldMinutes));
        }
        return step;
    }

    function subtitle(step) {
        switch (step) {
        case "encryption": return wizard.encrypted ? qsTr("Already done. Stops anyone reading a PC they took switched off")
                                                   : qsTr("Encrypting a disk in place isn't available yet");
        case "secure-boot": return qsTr("Stops start-up files being swapped while you're away");
        case "yubikey": return qsTr("Needs the key and your memory together, not just one");
        case "tpm-pin": return wizard.has("yubikey") ? qsTr("TPM plus PIN as your second way in, if the key is lost")
                                                      : qsTr("A short PIN, checked by the chip, and only on this PC");
        case "recovery": return qsTr("The way back in if everything else is lost. On paper, never sent anywhere");
        case "lockdown": return qsTr("One gesture throws the key out of memory and blocks fingerprint");
        case "sleep-cold": return qsTr("A sleeping laptop stops being an easy target");
        }
        return "";
    }

    function icon(step) {
        switch (step) {
        case "encryption": return "hard-drive";
        case "secure-boot": return "monitor";
        case "yubikey": return "security-key";
        case "tpm-pin": return "chip";
        case "recovery": return "file-text";
        case "lockdown": return "lock";
        case "sleep-cold": return "moon";
        }
        return "shield";
    }

    function time(r) {
        if (r.step === "encryption") return wizard.encrypted ? qsTr("Nothing to do") : qsTr("Not available");
        if (r.blocked === "no-tpm") return qsTr("No TPM chip");
        if (r.blocked === "no-uefi") return qsTr("Not available");
        if (r.done) return qsTr("Already done");
        if (r.step === "secure-boot") return qsTr("1 restart, %1 min").arg(each[r.step]);
        return qsTr("%1 min").arg(each[r.step] || 1);
    }

    function blockedReason(r) {
        if (r.step === "encryption") return wizard.encrypted ? qsTr("To turn encryption off, choose Just a home PC in Your needs.")
                                                             : qsTr("Encrypting a disk in place isn't available yet.");
        if (r.blocked === "no-tpm") return qsTr("This PC has no TPM chip.");
        if (r.blocked === "no-uefi") return qsTr("This PC started the old way (legacy BIOS), which has no Secure Boot.");
        return "";
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 2

        UI.Label {
            visible: !page.ready
            Layout.fillWidth: true
            text: qsTr("Working out the plan for this PC")
            size: 13
            color: UI.Style.inkMuted
        }

        Repeater {
            model: page.ready ? page.listed : []

            ProtectRow {
                id: planRow

                required property var modelData
                readonly property bool disk: modelData.step === "encryption"

                Layout.fillWidth: true
                tiled: true
                iconName: page.icon(modelData.step)
                title: page.title(modelData.step)
                subtitle: page.subtitle(modelData.step)
                opacity: modelData.on || disk ? 1 : 0.7

                UI.Label {
                    text: page.time(planRow.modelData)
                    size: 12
                    color: UI.Style.inkSubtle
                }

                UI.Toggle {
                    checked: planRow.modelData.on
                    locked: planRow.disk || planRow.modelData.blocked.length > 0
                    lockedReason: page.blockedReason(planRow.modelData)
                    accessibleName: page.title(planRow.modelData.step)
                    onToggled: page.wizard.setOn(planRow.modelData.step, checked)
                }
            }
        }
    }

    // What switching a step off leaves open, said before moving on.
    Repeater {
        model: page.ready ? page.wizard.planRows.filter(r => !r.on && !r.blocked) : []

        RowLayout {
            id: gap

            required property var modelData

            Layout.fillWidth: true
            spacing: 10

            PathIcon {
                Layout.alignment: Qt.AlignTop
                Layout.topMargin: 2
                name: "warning"
                size: 15
                color: UI.Style.warning
            }

            UI.Label {
                Layout.fillWidth: true
                text: page.leavesOpen(gap.modelData.step)
                size: 13
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }
    }

    function leavesOpen(step) {
        switch (step) {
        case "secure-boot": return qsTr("Without Secure Boot, someone with this PC could change how it starts and catch your password the next time you type it. TPM plus PIN needs it too.");
        case "yubikey": return qsTr("Without a YubiKey, a copied disk can be guessed at for as long as someone likes, so your password has to be long.");
        case "tpm-pin": return qsTr("Without TPM plus PIN, there's no short PIN that only works on this PC.");
        case "recovery": return qsTr("Without checking your recovery key, you won't know it still works until the day you need it.");
        case "lockdown": return qsTr("Without Lockdown, a PC taken while it's on is only behind the lock screen.");
        case "sleep-cold": return qsTr("Without cold sleep, a sleeping laptop keeps its key in memory for as long as it sleeps.");
        }
        return "";
    }
}
