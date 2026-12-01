pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P01 Your needs: four levels, from a desktop that never leaves the house
// to Peak protection. The box under them says what the chosen level sets
// up, worked out from wildos-protectd's plan for this PC.
ProtectPage {
    id: page

    readonly property var levels: [
        { id: "home", icon: "home", title: qsTr("Just a home PC"),
          body: qsTr("A desktop that stays in the house, with nothing on it you would worry about."),
          points: [qsTr("Nothing added at start-up"), qsTr("Lock screen and panic key"), qsTr("Firewall and sign-in stay as they are")] },
        { id: "everyday", icon: "shield", title: qsTr("Everyday"),
          body: qsTr("Most people. Your files, photos and accounts stay private if the PC is stolen."),
          points: [qsTr("Disk encryption"), qsTr("Lockdown with Ctrl+Alt+End"), qsTr("Goes cold after 3 hours asleep")] },
        { id: "move", icon: "send", title: qsTr("On the move"),
          body: qsTr("Laptops that travel, work machines, anything with client or company data."),
          points: [qsTr("Everything in Everyday"), qsTr("Secure Boot and TPM plus PIN"), qsTr("Goes cold after 1 hour asleep")] },
        { id: "peak", icon: "mountain", title: qsTr("Peak protection"),
          body: qsTr("Journalists, people at real risk, or anyone who just wants the strongest set-up there is."),
          points: [qsTr("Everything in On the move"), qsTr("YubiKey plus PIN to start"), qsTr("Goes cold after 15 minutes asleep")] }
    ]
    readonly property bool planned: wizard.planChoice === wizard.choice
    // What Your plan will list: the plan's steps and, on an encrypted
    // disk, keeping encryption on.
    readonly property int things: wizard.planRows.length + (wizard.encrypted ? 1 : 0)
    readonly property int minutes: {
        const each = { "secure-boot": 2, "yubikey": 3, "tpm-pin": 2, "recovery": 2, "lockdown": 2, "sleep-cold": 1 };
        return wizard.planRows.filter(r => r.on && !r.done).reduce((sum, r) => sum + (each[r.step] || 1), 0);
    }
    readonly property int restarts: wizard.planRows.some(r => r.step === "secure-boot" && r.on && !r.done) ? 1 : 0

    heading: qsTr("What does this PC need protecting from?")
    intro: qsTr("Encryption only matters when someone else has your PC in their hands. How likely that is, and who they might be, decides how far to go. You can change this any time.")
    showBack: false
    primaryEnabled: wizard.choice === "home" || planned

    onPrimaryClicked: wizard.next()

    RowLayout {
        Layout.fillWidth: true
        spacing: 12

        Repeater {
            model: page.levels

            ProtectChoice {
                id: card

                required property var modelData

                Layout.fillWidth: true
                Layout.preferredWidth: 1
                Layout.fillHeight: true
                iconName: card.modelData.icon
                picked: page.wizard.choice === card.modelData.id
                Accessible.name: card.modelData.title
                onClicked: page.wizard.choice = card.modelData.id

                UI.Label {
                    Layout.fillWidth: true
                    text: card.modelData.title
                    size: 16
                    font.weight: UI.Style.weightSemiBold
                }

                UI.Label {
                    Layout.fillWidth: true
                    Layout.minimumHeight: UI.Style.px(54)
                    verticalAlignment: Text.AlignTop
                    text: card.modelData.body
                    size: 13
                    lineHeight: 1.35
                    wrapMode: Text.Wrap
                    color: UI.Style.inkMuted
                }

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: 1
                    color: UI.Style.borderSubtle
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 6

                    Repeater {
                        model: card.modelData.points

                        RowLayout {
                            id: point
                            required property string modelData
                            Layout.fillWidth: true
                            spacing: 8

                            PathIcon {
                                Layout.alignment: Qt.AlignTop
                                Layout.topMargin: 2
                                name: "check"
                                size: 14
                                color: card.picked ? UI.Style.accent : UI.Style.iconMuted
                            }

                            UI.Label {
                                Layout.fillWidth: true
                                text: point.modelData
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

    ProtectCard {
        Layout.fillWidth: true

        RowLayout {
            width: parent.width
            spacing: 14

            PathIcon {
                name: "info"
                size: 18
                color: UI.Style.accent
            }

            UI.Label {
                Layout.fillWidth: true
                textFormat: Text.StyledText
                text: page.summary()
                size: 13
                lineHeight: 1.4
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }
    }

    RowLayout {
        spacing: 10

        PathIcon {
            name: "hand"
            size: 16
            color: UI.Style.iconMuted
        }

        UI.Label {
            text: qsTr("Rather pick each setting yourself?")
            size: 13
            color: UI.Style.inkMuted
        }

        UI.LinkButton {
            text: qsTr("Choose settings one by one")
            onClicked: page.wizard.close()
        }
    }

    function summary() {
        const name = "<span style=\"color:" + UI.Style.ink + "\">" + wizard.levelNames[wizard.choice] + "</span>";
        if (wizard.choice === "home") {
            return qsTr("%1 changes nothing on this PC unless you ask it to turn disk encryption off. The lock screen, panic key and firewall stay as they are.").arg(name);
        }
        if (!planned) {
            return qsTr("Working out what %1 needs on this PC.").arg(name);
        }
        let time;
        if (minutes === 0) {
            time = qsTr("Everything is already in place.");
        } else if (restarts === 0) {
            time = qsTr("About %1 minutes, with no restart.").arg(minutes);
        } else {
            time = qsTr("About %1 minutes and one restart.").arg(minutes);
        }
        return qsTr("%1 sets up %2 things. We check this PC first and only ask you for the parts a computer can't do for you, like plugging in a key or choosing a PIN.").arg(name).arg(things) + " " + time;
    }
}
