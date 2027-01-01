pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.Settings
import WildOS.UI as UI

// Turns on encryption on a PC that was installed without it. Settings makes
// the password and the recovery key, the next start begins it, and the rest
// of the disk is done while the PC is used (wildos-protect's encrypt.py).
UI.Card {
    id: card

    readonly property var status: ProtectPC.state.encrypt || ({})
    readonly property string stage: status.stage || ""
    readonly property bool offered: ProtectPC.available && (stage === "off" || stage === "prepared" || stage === "running")
    readonly property bool blocked: stage === "off" && (status.blocked || "").length > 0
    readonly property int percent: Math.floor((status.fraction || 0) * 100)

    signal notice(string title, string text, bool warning)

    visible: offered

    function why(reason) {
        switch (reason) {
        case "several-disks":
            return qsTr("Wild OS is spread over more than one disk here, and that can only be encrypted by installing again.");
        case "boot-room":
            return qsTr("The start-up partition is too full. Remove an old version under System, Start-up disk, and look here again.");
        case "room":
            return qsTr("The disk is almost full. Free some space and look here again.");
        default:
            return qsTr("The way this disk is laid out can only be encrypted by installing Wild OS again.");
        }
    }

    // How far it is only changes on its own while it runs.
    Timer {
        interval: 5000
        repeat: true
        running: card.visible && card.stage === "running"
        onTriggered: ProtectPC.refresh()
    }

    ColumnLayout {
        width: parent.width
        spacing: 12

        RowLayout {
            Layout.fillWidth: true
            Layout.margins: 18
            spacing: 16

            PathIcon {
                Layout.alignment: Qt.AlignTop
                Layout.topMargin: 2
                name: "hard-drive"
                size: 20
                color: card.stage === "off" ? UI.Style.warning : UI.Style.accent
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.preferredWidth: 0
                spacing: 4

                UI.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: card.stage === "running" ? qsTr("Encrypting this disk, %1% done").arg(card.percent)
                        : card.stage === "prepared" ? qsTr("Ready to start encrypting")
                        : qsTr("Encrypt this disk")
                    size: 14
                    font.weight: UI.Style.weightSemiBold
                }

                UI.Label {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    size: 13
                    color: UI.Style.inkMuted
                    text: card.stage === "running" ? qsTr("Carry on using the PC, and restart or shut down whenever you like. It continues where it stopped.")
                        : card.stage === "prepared" ? qsTr("It begins at the next start, once you've typed your new disk password.")
                        : card.blocked ? card.why(card.status.blocked)
                        : qsTr("Without it, anyone who takes this PC or its drive can read your files. You can keep using the PC while it's done.")
                }

                UI.ProgressBar {
                    visible: card.stage === "running"
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    value: card.status.fraction || 0
                }
            }

            RowLayout {
                Layout.fillWidth: false
                Layout.alignment: Qt.AlignVCenter
                spacing: 8

                UI.Button {
                    visible: card.stage === "off" && !card.blocked
                    text: qsTr("Turn on")
                    enabled: !ProtectPC.busy
                    onClicked: dialog.open()
                }

                UI.Button {
                    visible: card.stage === "prepared"
                    text: qsTr("Cancel")
                    busy: dialog.cancelling
                    enabled: !ProtectPC.busy
                    onClicked: {
                        dialog.cancelling = true;
                        ProtectPC.apply("encrypt-cancel", {});
                    }
                }

                UI.Button {
                    visible: card.stage === "prepared"
                    kind: "primary"
                    text: qsTr("Restart now")
                    enabled: !ProtectPC.busy
                    onClicked: Updates.restart()
                }
            }
        }
    }

    UI.Dialog {
        id: dialog

        // 0 what it means, 1 the password, 2 the recovery key.
        property int page: 0
        property string recoveryKey
        property string error
        property bool working: false
        property bool cancelling: false
        readonly property var groups: recoveryKey.length > 0 ? recoveryKey.split("-") : []
        readonly property bool onBattery: card.status.on_battery === true
        readonly property bool passwordFine: first.text.length >= 8 && first.text === second.text
        readonly property bool keyChecked: groups.length === 6 && check3.text === groups[2] && check6.text === groups[5]

        keepInHistory: false
        severity: "warning"
        title: page === 0 ? qsTr("Encrypt this disk?") : page === 1 ? qsTr("Choose a disk password") : qsTr("Save your recovery key")
        text: page === 0 ? [
                qsTr("Back up your files first. This rewrites everything on the disk, and a drive that fails while it's being done could lose what's on it."),
                qsTr("You'll type a password every time the PC starts. If you lose both the password and the recovery key, nobody can get your files back, us included.")
            ].join("\n\n")
            : page === 1 ? qsTr("You'll type it when the PC starts, before you sign in. Use at least 8 characters.")
            : qsTr("It opens the disk if you forget the password. It's shown only now, so write it down or print it, and keep it away from the PC.")
        closePolicy: working ? T.Popup.NoAutoClose : T.Popup.CloseOnEscape

        function clean(value) {
            return String(value).toUpperCase().replace(/[^A-HJ-NP-Z2-9]/g, "");
        }

        function forget() {
            recoveryKey = "";
            for (const field of [first, second, check3, check6]) {
                field.text = "";
            }
        }

        onOpened: {
            page = 0;
            error = "";
            backedUp.checked = false;
            forget();
        }
        onClosed: forget()

        Connections {
            target: ProtectPC
            function onStepDone(step, result) {
                if (step === "encrypt-key") {
                    dialog.working = false;
                    dialog.recoveryKey = result.key || "";
                    dialog.page = 2;
                    check3.forceActiveFocus();
                } else if (step === "encrypt") {
                    dialog.working = false;
                    dialog.close();
                    card.notice(qsTr("Ready to start encrypting"), qsTr("Restart when it suits you. The next start asks for your new disk password."), false);
                } else if (step === "encrypt-cancel") {
                    dialog.cancelling = false;
                    card.notice(qsTr("Encryption is off"), qsTr("Nothing on the disk was changed."), false);
                }
            }
            function onStepFailed(step, message) {
                if (step === "encrypt" || step === "encrypt-key") {
                    dialog.working = false;
                    dialog.error = message;
                } else if (step === "encrypt-cancel") {
                    dialog.cancelling = false;
                    card.notice(qsTr("Nothing was changed"), message, true);
                }
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 12

            UI.CheckBox {
                id: backedUp
                visible: dialog.page === 0
                Layout.fillWidth: true
                text: qsTr("My files are backed up")
            }

            UI.Label {
                visible: dialog.page === 0 && dialog.onBattery
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                size: 13
                color: UI.Style.warning
                text: qsTr("Plug the charger in first.")
            }

            UI.TextField {
                id: first
                visible: dialog.page === 1
                Layout.fillWidth: true
                revealable: true
                placeholderText: qsTr("New disk password")
                accessibleName: qsTr("New disk password")
            }

            UI.TextField {
                id: second
                visible: dialog.page === 1
                Layout.fillWidth: true
                revealable: true
                placeholderText: qsTr("Type it again")
                accessibleName: qsTr("Type it again")
                error: text.length > 0 && !first.text.startsWith(text)
                onAccepted: if (nextButton.enabled) nextButton.clicked()
            }

            GridLayout {
                visible: dialog.page === 2
                Layout.fillWidth: true
                columns: 3
                rowSpacing: 8
                columnSpacing: 8

                Repeater {
                    model: dialog.groups

                    Rectangle {
                        id: group
                        required property int index
                        required property string modelData
                        Layout.fillWidth: true
                        implicitHeight: 42
                        radius: 8
                        color: UI.Style.tone(0.06)
                        border.width: 1
                        border.color: UI.Style.borderSubtle

                        Row {
                            anchors.centerIn: parent
                            spacing: 8

                            UI.Label {
                                anchors.verticalCenter: parent.verticalCenter
                                text: group.index + 1
                                size: 12
                                color: UI.Style.inkSubtle
                            }

                            UI.Label {
                                anchors.verticalCenter: parent.verticalCenter
                                text: group.modelData
                                size: 16
                                font.family: "monospace"
                            }
                        }
                    }
                }
            }

            UI.Label {
                visible: dialog.page === 2
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                size: 13
                color: UI.Style.inkMuted
                text: qsTr("Type groups 3 and 6 from your copy, not from the screen.")
            }

            RowLayout {
                visible: dialog.page === 2
                Layout.fillWidth: true
                spacing: 8

                UI.TextField {
                    id: check3
                    Layout.fillWidth: true
                    font.family: "monospace"
                    placeholderText: qsTr("Group 3")
                    accessibleName: placeholderText
                    maximumLength: 5
                    textMenu: false
                    enabled: !dialog.working
                    onTextEdited: text = dialog.clean(text)
                }

                UI.TextField {
                    id: check6
                    Layout.fillWidth: true
                    font.family: "monospace"
                    placeholderText: qsTr("Group 6")
                    accessibleName: placeholderText
                    maximumLength: 5
                    textMenu: false
                    enabled: !dialog.working
                    onTextEdited: text = dialog.clean(text)
                }

                UI.Button {
                    iconName: "printer"
                    text: qsTr("Print")
                    onClicked: ProtectPrint.print(qsTr("Wild OS recovery key"),
                        [qsTr("Made on %1.").arg(Format.longDate(new Date())),
                         qsTr("This key opens the encrypted disk on its own. Keep it away from the PC, ideally in two places, and don't photograph it.")],
                        dialog.recoveryKey, qr.rows)
                }
            }

            ProtectQrCode {
                id: qr
                visible: false
                text: dialog.recoveryKey
            }

            UI.Label {
                visible: dialog.error.length > 0
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                size: 13
                color: UI.Style.warning
                text: dialog.error
            }

            UI.Label {
                visible: dialog.working && dialog.page === 2
                Layout.fillWidth: true
                wrapMode: Text.Wrap
                size: 13
                color: UI.Style.inkMuted
                text: qsTr("Getting ready. This takes about a minute.")
            }
        }

        buttons: [
            UI.Button {
                text: qsTr("Cancel")
                enabled: !dialog.working
                onClicked: dialog.close()
            },
            UI.Button {
                id: nextButton
                kind: "primary"
                text: dialog.page === 2 ? qsTr("Finish") : qsTr("Next")
                busy: dialog.working
                enabled: !dialog.working && (dialog.page === 0 ? backedUp.checked && !dialog.onBattery
                    : dialog.page === 1 ? dialog.passwordFine : dialog.keyChecked)
                onClicked: {
                    dialog.error = "";
                    if (dialog.page === 0) {
                        dialog.page = 1;
                        first.forceActiveFocus();
                    } else if (dialog.page === 1) {
                        dialog.working = true;
                        ProtectPC.apply("encrypt-key", {});
                    } else {
                        dialog.working = true;
                        ProtectPC.apply("encrypt", { password: first.text, recovery: dialog.recoveryKey });
                    }
                }
            }
        ]
    }
}
