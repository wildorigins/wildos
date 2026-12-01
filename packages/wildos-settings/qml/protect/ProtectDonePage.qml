pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P13 All done: the strength wildos-protectd now gives this PC, and what
// that means against each way someone might get in, read from the PC as
// it is now rather than from the plan, including the ones no setting can
// stop.
ProtectPage {
    id: page

    readonly property var pc: wizard.pc
    readonly property var score: ProtectPC.strength
    readonly property int level: score.level !== undefined ? score.level : 0
    readonly property var rungs: [qsTr("None"), qsTr("Weak"), qsTr("Fair"), qsTr("Strong"), qsTr("Very strong")]
    readonly property var tokens: (pc.disk || {}).tokens || []
    readonly property bool yubikey: tokens.some(t => t.type === "systemd-fido2")
    readonly property bool tpmPin: tokens.some(t => t.type === "systemd-tpm2" && t.pin)
    readonly property bool lockdown: wizard.results["lockdown"] === "done"
    readonly property bool cold: wizard.results["sleep-cold"] === "done" && wizard.coldMinutes > 0
    readonly property var outcomes: makeOutcomes(pc, yubikey, tpmPin, lockdown, cold)

    eyebrow: qsTr("All done")
    heading: {
        switch (wizard.choice) {
        // Peak only when what's on the disk says so: a skipped YubiKey
        // leaves it at Strong, and the heading mustn't claim more.
        case "peak": return ProtectPC.strength.rung === "very-strong"
            ? qsTr("This PC now has peak protection") : qsTr("Your protection is set up");
        case "move": return qsTr("This PC is now ready to travel");
        default: return qsTr("This PC now has everyday protection");
        }
    }
    intro: qsTr("Here's what that means in practice, including the one thing no setting can promise.")
    showBack: false
    primaryText: qsTr("Done")

    onPrimaryClicked: wizard.close()

    Component.onCompleted: ProtectPC.refresh()

    extraButtons: UI.Button {
        iconName: "printer"
        text: qsTr("Print a summary")
        onClicked: ProtectPrint.print(page.heading, page.summaryLines(), "", [])
    }

    function makeOutcomes(s, yubi, tpm, locked, coldSleep) {
        const out = [];
        const encrypted = (s.disk || {}).encrypted === true;
        const sb = (s.secure_boot || {}).enabled === true;
        const ways = [];
        if (yubi) ways.push(qsTr("YubiKey plus PIN"));
        if (tpm) ways.push(qsTr("TPM plus PIN"));
        out.push({ who: qsTr("Takes it while switched off"), ok: encrypted, result: encrypted ? qsTr("Stopped") : qsTr("Not stopped"),
                   why: !encrypted ? qsTr("The disk isn't encrypted")
                        : ways.length === 2 ? qsTr("%1, or %2").arg(ways[0]).arg(ways[1])
                        : ways.length === 1 ? ways[0] : qsTr("Your disk password") });
        out.push({ who: qsTr("Takes it while asleep"), ok: coldSleep,
                   result: coldSleep ? qsTr("Stopped after %1").arg(wizard.minutesText(wizard.coldMinutes)) : qsTr("Not stopped"),
                   why: coldSleep ? qsTr("Sleep turns cold") : qsTr("The key stays in memory while it sleeps") });
        out.push({ who: qsTr("Takes it while it's on and locked"), ok: locked,
                   result: locked ? qsTr("Stopped by Lockdown") : qsTr("Lock screen only"),
                   why: locked ? qsTr("Lockdown, with Ctrl+Alt+End") : qsTr("The key is in memory behind the lock screen") });
        out.push({ who: qsTr("Changes start-up files while you're away"), ok: sb,
                   result: sb ? qsTr("Stopped") : qsTr("Not stopped"),
                   why: sb ? (tpm ? qsTr("Secure Boot and the security chip") : qsTr("Secure Boot")) : qsTr("Secure Boot is off") });
        // The password slot is always kept, so a copied disk can still be
        // guessed at; Argon2id makes every guess slow, a long password the rest.
        out.push({ who: qsTr("Copies the disk to guess the password"), ok: false, warn: true,
                   result: qsTr("Slowed down"),
                   why: qsTr("Your disk password still opens it. Each guess is slow, so a long password holds") });
        if (locked) {
            out.push({ who: qsTr("Forces you to use your fingerprint"), ok: true, result: qsTr("Stopped after Lockdown"),
                       why: qsTr("Only your memory opens it") });
        }
        out.push({ who: qsTr("Forces you to give up a password"), ok: false, no: true, result: qsTr("Not stopped"),
                   why: qsTr("No software can. In the UK a court can order it") });
        // Going cold wipes the disk's key, not what is open: documents and
        // Windows mode stay in memory while asleep, which only a lab attack
        // on the chips themselves could read.
        out.push({ who: qsTr("Reads the memory chips of a sleeping PC in a lab"), ok: false, no: false,
                   result: qsTr("Very hard"),
                   why: qsTr("What's open stays in memory while asleep. Switching off clears it") });
        return out;
    }

    function summaryLines() {
        const lines = [qsTr("Strength: %1").arg(rungs[level] || "")];
        for (const o of outcomes) {
            lines.push(qsTr("If someone %1: %2. %3.").arg(o.who.charAt(0).toLowerCase() + o.who.slice(1)).arg(o.result).arg(o.why));
        }
        lines.push(qsTr("You can change any part of this in Settings > Privacy and security > Advanced protection."));
        return lines;
    }

    Rectangle {
        Layout.fillWidth: true
        implicitHeight: strengthRow.implicitHeight + 32
        radius: 12
        gradient: Gradient {
            orientation: Gradient.Horizontal
            GradientStop { position: 0; color: Qt.alpha(UI.Style.success, 0.12) }
            GradientStop { position: 1; color: UI.Style.tone(0.03) }
        }
        border.width: 1
        border.color: Qt.alpha(UI.Style.success, 0.3)

        RowLayout {
            id: strengthRow
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 18
            anchors.rightMargin: 18
            spacing: 22

            ProtectTile {
                tileSize: 56
                iconSize: 26
                iconName: "shield"
                tint: UI.Style.success
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 10

                UI.Label {
                    text: page.rungs[page.level] || ""
                    size: 20
                    font.weight: UI.Style.weightSemiBold
                }

                RowLayout {
                    Layout.fillWidth: true
                    Layout.maximumWidth: 520
                    spacing: 6

                    Repeater {
                        model: 5

                        Rectangle {
                            required property int index
                            Layout.fillWidth: true
                            implicitHeight: 10
                            radius: 3
                            color: index <= page.level && page.level > 0 ? UI.Style.accent : UI.Style.tone(0.12)
                        }
                    }
                }

                UI.Label {
                    Layout.fillWidth: true
                    text: qsTr("You can change any part of this in Settings > Privacy and security > Advanced protection.")
                    size: 13
                    wrapMode: Text.Wrap
                    color: UI.Style.inkMuted
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 0

        GridLayout {
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.rightMargin: 16
            Layout.bottomMargin: 8
            columns: 3
            columnSpacing: 16

            UI.Label {
                Layout.fillWidth: true
                Layout.preferredWidth: 12
                text: qsTr("If someone")
                size: 12
                color: UI.Style.inkSubtle
            }

            UI.Label {
                Layout.fillWidth: true
                Layout.preferredWidth: 8
                text: qsTr("Result")
                size: 12
                color: UI.Style.inkSubtle
            }

            UI.Label {
                Layout.fillWidth: true
                Layout.preferredWidth: 14
                text: qsTr("Because of")
                size: 12
                color: UI.Style.inkSubtle
            }
        }

        Repeater {
            model: page.outcomes

            Item {
                id: outcome

                required property var modelData

                Layout.fillWidth: true
                implicitHeight: Math.max(44, cells.implicitHeight + 12)

                GridLayout {
                    id: cells
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    columns: 3
                    columnSpacing: 16

                    UI.Label {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 12
                        text: outcome.modelData.who
                        size: 13
                        wrapMode: Text.Wrap
                    }

                    Item {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 8
                        implicitHeight: result.implicitHeight

                        ProtectStatus {
                            id: result
                            kind: outcome.modelData.ok ? "ready" : outcome.modelData.no ? "no" : "problem"
                            text: outcome.modelData.result
                        }
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        Layout.preferredWidth: 14
                        text: outcome.modelData.why
                        size: 13
                        wrapMode: Text.Wrap
                        color: UI.Style.inkMuted
                    }
                }

                Rectangle {
                    anchors.bottom: parent.bottom
                    width: parent.width
                    height: 1
                    color: UI.Style.borderSubtle
                }
            }
        }
    }

    RowLayout {
        Layout.fillWidth: true
        spacing: 10

        Repeater {
            model: {
                const tips = [];
                if (page.yubikey) {
                    tips.push({ icon: "security-key", title: qsTr("Keep the key off the laptop"), text: qsTr("On your keys, not in the bag the laptop lives in") });
                }
                tips.push({ icon: "file-text", title: qsTr("Recovery key in two places"), text: qsTr("Paper, away from the PC") });
                if (page.lockdown) {
                    tips.push({ icon: "hand", title: qsTr("Practise Lockdown once"), text: qsTr("Ctrl+Alt+End, so it's second nature") });
                }
                return tips;
            }

            ProtectCard {
                id: tip

                required property var modelData

                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.fillHeight: true

                RowLayout {
                    width: parent.width
                    spacing: 12

                    PathIcon {
                        Layout.alignment: Qt.AlignTop
                        name: tip.modelData.icon
                        size: 18
                        color: UI.Style.iconMuted
                    }

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 3

                        UI.Label {
                            Layout.fillWidth: true
                            text: tip.modelData.title
                            size: 13.5
                            font.weight: UI.Style.weightSemiBold
                        }

                        UI.Label {
                            Layout.fillWidth: true
                            text: tip.modelData.text
                            size: 12.5
                            wrapMode: Text.Wrap
                            color: UI.Style.inkMuted
                        }
                    }
                }
            }
        }
    }
}
