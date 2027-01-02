import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.notificationmanager as NotificationManager
import WildOS.Settings
import WildOS.UI as UI

// Privacy and security > Advanced protection (AdvancedProtection.dc,
// AdvancedProtection2.dc): extra protection, none of it needed every day.
// Every choice is kept by the root helper settings-advanced in one store
// (Advanced), and the part of Wild OS that carries it out reads it or runs
// a hook when it changes. A row whose part isn't installed is left out, so
// no switch here does nothing.
//
// Three rows are the same switch as one elsewhere and show that switch's
// own state: USB is Block new USB devices (USBGuard), the VPN row is the
// kill switch in Advanced network settings, and presenting mode is the
// Notifications page's do not disturb while sharing the screen. Strict and
// Maximum protection switch some of these on (settings-advanced level),
// never one the person set here.
PageScroll {
    id: page

    readonly property var values: Advanced.values
    readonly property var installed: Advanced.installed
    readonly property bool ready: Advanced.available && !Advanced.busy

    readonly property bool usbShown: Protection.status.devices !== undefined
    readonly property bool usbOn: Protection.status.devices === "on"
    readonly property bool hasVpn: NetworkSettings.vpns.length > 0
    readonly property bool presentingOn: notifications.inhibitNotificationsWhenScreenSharing && notifications.inhibitNotificationsWhenScreensMirrored


    NotificationManager.Settings {
        id: notifications
        live: true
    }

    Notice {
        id: notice
        Layout.fillWidth: true
    }

    Connections {
        target: Advanced
        function onFailed(key, message) {
            notice.show(qsTr("Nothing was changed"), message, true);
        }
        function onDone(key) {
            notice.hide();
        }
    }

    // A row with a switch, and a drop-down before it when it has one.
    component OptionRow: UI.SettingRow {
        id: optionRow

        property string glyph
        property bool on
        property bool switchEnabled: page.ready
        property bool locked: false
        property string lockedReason
        // What goes before the switch: a drop-down, or the panic key.
        property alias extra: extraRow.data
        signal switched(bool on)

        // The switch back to what is really set, after a choice called off.
        function settle() {
            toggle.checked = Qt.binding(() => optionRow.on);
        }

        width: parent ? parent.width : implicitWidth
        minHeight: 54
        leading: PathIcon {
            anchors.verticalCenter: parent.verticalCenter
            name: optionRow.glyph
            size: 19
            strokeWidth: 1.8
            color: UI.Style.ink
        }

        Row {
            id: extraRow
            anchors.verticalCenter: parent.verticalCenter
            spacing: 10
            visible: children.length > 0
        }

        UI.Toggle {
            id: toggle
            anchors.verticalCenter: parent.verticalCenter
            checked: optionRow.on
            enabled: optionRow.switchEnabled
            locked: optionRow.locked
            lockedReason: optionRow.lockedReason
            Accessible.name: optionRow.title
            onToggled: optionRow.switched(checked)

            // A cancelled password leaves the choice as it was, so the
            // switch goes back to it.
            Connections {
                target: Advanced
                function onChanged() {
                    toggle.checked = Qt.binding(() => optionRow.on);
                }
            }
            Connections {
                target: NetworkSettings
                function onKillSwitchChanged() {
                    toggle.checked = Qt.binding(() => optionRow.on);
                }
            }
        }
    }

    // A note in place of a switch ("Always on").
    component NoteRow: UI.SettingRow {
        id: noteRow

        property string glyph
        property string note

        width: parent ? parent.width : implicitWidth
        minHeight: 54
        leading: PathIcon {
            anchors.verticalCenter: parent.verticalCenter
            name: noteRow.glyph
            size: 19
            strokeWidth: 1.8
            color: UI.Style.ink
        }

        UI.Label {
            anchors.verticalCenter: parent.verticalCenter
            text: noteRow.note
            size: 12.5
            color: UI.Style.inkSubtle
        }
    }

    component Heading: RowLayout {
        property alias text: title.text
        property alias trailing: trailingItems.data

        Layout.fillWidth: true
        Layout.topMargin: 4
        Layout.bottomMargin: -4
        spacing: 12

        SectionTitle {
            id: title
            Layout.fillWidth: true
        }

        Row {
            id: trailingItems
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 16
        // Secure Boot, the disk and automatic sign-in may have changed since
        // Settings opened.
        Component.onCompleted: ProtectPC.refresh()
        onVisibleChanged: if (visible) ProtectPC.refresh()

        // How strong is this PC? (Protect this PC, board Main): how hard it
        // is to get into for someone holding it while it's off, from
        // wildos-protectd's score, and the one step that helps most.
        Rectangle {
            id: strengthCard

            readonly property var score: ProtectPC.strength
            readonly property int level: score.level !== undefined ? score.level : 0
            readonly property var rungs: [qsTr("None"), qsTr("Weak"), qsTr("Fair"), qsTr("Strong"), qsTr("Very strong")]
            property bool testing: false
            property string testError: ""

            Connections {
                target: ProtectPC
                function onStepDone(step, result) {
                    if (step === "cold-test") {
                        strengthCard.testing = false;
                    }
                }
                function onStepFailed(step, message) {
                    if (step === "cold-test") {
                        strengthCard.testing = false;
                        strengthCard.testError = message;
                    }
                }
            }

            visible: ProtectPC.available && score.rung !== undefined
            Layout.fillWidth: true
            implicitHeight: strengthRow.implicitHeight + 48
            radius: 14
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0; color: Qt.alpha(UI.Style.accent, 0.14) }
                GradientStop { position: 1; color: UI.Style.tone(0.04) }
            }
            border.width: 1
            border.color: UI.Style.accentBorder

            function gap(next) {
                switch (next) {
                case "encrypt":
                    return qsTr("Your disk isn't encrypted, so anyone who takes this PC can read everything on it.");
                case "add-tpm-pin":
                    return qsTr("Your disk opens by itself when the PC is switched on. Adding a PIN means it doesn't.");
                case "lockdown":
                    return qsTr("Your disk is encrypted and opens with a password. While the PC is asleep, though, the key stays in memory, so only the lock screen stands in the way. A few minutes of set-up closes that gap.");
                case "secure-boot":
                    return qsTr("Secure Boot is off, so someone with this PC could change how it starts and catch your password the next time you type it.");
                case "yubikey":
                case "tpm-pin":
                    return qsTr("Your disk opens with a password alone. A YubiKey or the TPM chip with a PIN limits guessing, so a short PIN is enough and a copied disk is no use.");
                case "sleep-cold":
                    return qsTr("A PC left asleep keeps its key in memory. Letting it go cold after a while means a lost PC soon needs your PIN again.");
                case "backup-yubikey":
                    return qsTr("Add a second YubiKey and keep it somewhere safe, in case you lose the first.");
                default:
                    return qsTr("This PC has everything Protect this PC can set up.");
                }
            }

            RowLayout {
                id: strengthRow
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.leftMargin: 26
                anchors.rightMargin: 26
                spacing: 28

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 14

                    RowLayout {
                        spacing: 12

                        Rectangle {
                            Layout.preferredWidth: 44
                            Layout.preferredHeight: 44
                            radius: 10
                            color: Qt.alpha(UI.Style.accent, 0.14)

                            PathIcon {
                                anchors.centerIn: parent
                                name: "shield"
                                size: 22
                                color: UI.Style.accent
                            }
                        }

                        ColumnLayout {
                            spacing: 2

                            UI.Label {
                                text: qsTr("How strong is this PC?")
                                size: 18
                                font.weight: UI.Style.weightSemiBold
                            }

                            UI.Label {
                                text: qsTr("If someone else got hold of it while it was switched off")
                                size: 13
                                color: UI.Style.inkMuted
                            }
                        }
                    }

                    // Five segments, one per rung; filled up to this PC's.
                    RowLayout {
                        Layout.maximumWidth: 440
                        Layout.fillWidth: true
                        spacing: 6

                        Repeater {
                            model: 5

                            Rectangle {
                                required property int index
                                Layout.fillWidth: true
                                implicitHeight: 8
                                radius: 3
                                color: index <= strengthCard.level && strengthCard.level > 0 ? UI.Style.accent : UI.Style.tone(0.12)
                            }
                        }
                    }

                    RowLayout {
                        Layout.maximumWidth: 440
                        Layout.fillWidth: true

                        Repeater {
                            model: strengthCard.rungs

                            UI.Label {
                                required property int index
                                required property string modelData
                                Layout.fillWidth: true
                                horizontalAlignment: index === 0 ? Text.AlignLeft : index === 4 ? Text.AlignRight : Text.AlignHCenter
                                text: modelData
                                size: 12
                                color: index === strengthCard.level ? UI.Style.ink : UI.Style.inkSubtle
                                font.weight: index === strengthCard.level ? UI.Style.weightSemiBold : UI.Style.weightRegular
                            }
                        }
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        Layout.maximumWidth: 520
                        text: strengthCard.testError.length > 0 ? strengthCard.testError : strengthCard.gap(strengthCard.score.next)
                        size: 13
                        color: strengthCard.testError.length > 0 ? UI.Style.warning : UI.Style.inkMuted
                        wrapMode: Text.Wrap
                    }
                }

                // One width for all, so their edges line up, and never less
                // than the longest label: the words beside them wrap instead.
                ColumnLayout {
                    Layout.fillWidth: false
                    Layout.minimumWidth: implicitWidth
                    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter
                    spacing: 10

                    UI.Button {
                        Layout.fillWidth: true
                        kind: "primary"
                        iconName: "wand"
                        text: qsTr("Set up")
                        onClicked: ProtectSetup.open()
                    }

                    // The set-up's last check, to run again later: sleeps
                    // with the key wiped and comes back once it's unlocked.
                    UI.Button {
                        Layout.fillWidth: true
                        visible: ProtectPC.state.disk !== undefined && ProtectPC.state.disk.encrypted === true
                        iconName: "moon"
                        text: qsTr("Test sleep")
                        busy: strengthCard.testing
                        enabled: !strengthCard.testing && !ProtectPC.busy
                        onClicked: {
                            strengthCard.testError = "";
                            strengthCard.testing = true;
                            ProtectPC.apply("cold-test", { mode: "sleep" });
                        }
                    }

                    UI.Button {
                        Layout.fillWidth: true
                        text: qsTr("Learn more")
                        onClicked: UI.Help.open("security/protect-this-pc")
                    }
                }
            }
        }

        Heading {
            visible: encryptCard.offered
            text: qsTr("Disk encryption")
        }

        EncryptDiskCard {
            id: encryptCard
            Layout.fillWidth: true
            onNotice: (title, text, warning) => notice.show(title, text, warning)
        }

        Heading {
            visible: openRow.offered
            text: qsTr("When this PC starts")
        }

        // The TPM hands over the disk's key with nothing typed (tpm-open).
        // A password, or a PIN with the TPM, stays the usual way: this is
        // off until somebody asks for it, and says what it costs.
        UI.Card {
            visible: openRow.offered
            Layout.fillWidth: true

            Column {
                width: parent.width

                OptionRow {
                    id: openRow

                    readonly property var disk: ProtectPC.state.disk || ({})
                    readonly property var tokens: disk.tokens || []
                    readonly property bool secureBoot: (ProtectPC.state.secure_boot || {}).enabled === true
                    // Both by themselves would leave nothing to type at all.
                    readonly property var signIn: ProtectPC.state.sign_in || ({})
                    readonly property bool yubikey: tokens.some(t => t.type === "systemd-fido2")

                    readonly property bool offered: ProtectPC.available && disk.encrypted === true && (ProtectPC.state.tpm || {}).present === true

                    glyph: "lock"
                    title: qsTr("Open the disk without a password")
                    description: qsTr("This PC's security chip (TPM) opens the disk by itself. Weaker than a password, or a PIN with the chip.")
                    on: tokens.some(t => t.type === "systemd-tpm2" && !t.pin)
                    switchEnabled: !ProtectPC.busy
                    locked: !on && (!secureBoot || yubikey || signIn.automatic === true || signIn.without_password === true)
                    lockedReason: yubikey ? qsTr("Your YubiKey opens this disk, so it can't be used as well.")
                        : !secureBoot ? qsTr("Turn on Secure Boot first.")
                        : signIn.automatic === true ? qsTr("Turn off automatic sign-in first, under Accounts, Sign-in options.")
                        : qsTr("Give every account on this PC a password first.")
                    onSwitched: on => {
                        if (on) {
                            openDialog.open();
                        } else {
                            ProtectPC.apply("tpm-open-off", {});
                        }
                    }
                }

                UI.SettingRow {
                    id: pinRow

                    readonly property bool pinSet: openRow.tokens.some(t => t.type === "systemd-tpm2" && t.pin)

                    width: parent ? parent.width : implicitWidth
                    minHeight: 54
                    leading: PathIcon {
                        anchors.verticalCenter: parent.verticalCenter
                        name: "pin-pad"
                        size: 19
                        strokeWidth: 1.8
                        color: UI.Style.ink
                    }
                    title: qsTr("Start-up PIN")
                    description: !openRow.secureBoot ? qsTr("Turn on Secure Boot first.")
                        : qsTr("Type a short PIN when this PC starts, instead of your disk password. It only works on this PC.")

                    UI.Button {
                        anchors.verticalCenter: parent.verticalCenter
                        text: pinRow.pinSet ? qsTr("Change PIN") : qsTr("Set PIN")
                        enabled: openRow.secureBoot && !ProtectPC.busy
                        onClicked: pinDialog.open()
                    }
                }
            }
        }

        UI.Dialog {
            id: openDialog

            property string error
            property bool working: false
            readonly property bool hasPin: openRow.tokens.some(t => t.type === "systemd-tpm2" && t.pin)

            severity: "warning"
            keepInHistory: false
            title: qsTr("Open the disk without a password?")
            text: [qsTr("This is weaker than a password or PIN. You won't be asked for anything when the PC starts, so anyone who has it gets as far as the sign-in screen with the disk already unlocked. An advanced hacker may be able to get past that."),
                qsTr("If someone takes only the drive out, your files are still protected. Your disk password and recovery key keep working.")]
                .concat(hasPin ? [qsTr("Your start-up PIN is kept, and works again if you turn this off. Type your disk password below, not the PIN.")] : []).join("\n\n")
            closePolicy: working ? T.Popup.NoAutoClose : T.Popup.CloseOnEscape

            function start() {
                error = "";
                working = true;
                ProtectPC.apply("tpm-open", { unlock: openField.text });
            }

            onOpened: {
                error = "";
                openField.text = "";
                openField.takeFocus();
            }
            onClosed: {
                openField.text = "";
                openRow.settle();
            }

            Connections {
                target: ProtectPC
                function onStepDone(step, result) {
                    if (step === "tpm-open") {
                        openDialog.working = false;
                        openDialog.close();
                        notice.show(qsTr("The disk opens by itself from the next start"), qsTr("If the chip ever refuses, start-up asks for your disk password as before."), false);
                    } else if (step === "tpm-open-off") {
                        openRow.settle();
                        if (result.pin) {
                            notice.show(qsTr("The next start asks for your PIN"), qsTr("Your disk password opens the disk too, if you ever forget the PIN."), false);
                        } else {
                            notice.show(qsTr("The next start asks for your disk password"), qsTr("To use a PIN instead, choose Set PIN under Start-up PIN."), false);
                        }
                    }
                }
                function onStepFailed(step, message) {
                    if (step === "tpm-open") {
                        openDialog.working = false;
                        openDialog.error = message;
                    } else if (step === "tpm-open-off") {
                        openRow.settle();
                        notice.show(qsTr("Nothing was changed"), message, true);
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 10

                ProtectUnlockField {
                    id: openField
                    Layout.fillWidth: true
                    enabled: !openDialog.working
                    onAccepted: {
                        if (text.length > 0) {
                            openDialog.start();
                        }
                    }
                }

                UI.ProgressBar {
                    Layout.fillWidth: true
                    visible: openDialog.working
                    indeterminate: true
                }

                UI.Label {
                    Layout.fillWidth: true
                    visible: text.length > 0
                    text: openDialog.error.length > 0 ? openDialog.error : openDialog.working ? qsTr("Setting up the chip. This can take a few minutes.") : ""
                    size: 12.5
                    wrapMode: Text.Wrap
                    color: openDialog.error.length > 0 ? UI.Style.warning : UI.Style.inkMuted
                }
            }

            buttons: [
                UI.Button {
                    text: qsTr("Open without a password")
                    enabled: openField.text.length > 0 && !openDialog.working
                    busy: openDialog.working
                    onClicked: openDialog.start()
                },
                UI.Button {
                    kind: "primary"
                    text: qsTr("Keep it as it is")
                    enabled: !openDialog.working
                    onClicked: openDialog.close()
                }
            ]
        }

        UI.Dialog {
            id: pinDialog

            property bool working: false
            property string error
            readonly property bool ready: /^[A-Za-z0-9]{6,20}$/.test(newPin.text) && newPin.text === samePin.text && pinUnlock.text.length > 0

            keepInHistory: false
            title: qsTr("Start-up PIN")
            text: [qsTr("6 to 20 digits. Letters are allowed too. This is separate from the PIN you sign in with.")]
                .concat(openRow.on ? [qsTr("The disk stops opening without a password.")] : []).join(" ")
            closePolicy: working ? T.Popup.NoAutoClose : T.Popup.CloseOnEscape

            function forget() {
                for (const field of [newPin, samePin, pinUnlock]) {
                    field.text = "";
                }
            }

            function start() {
                if (!ready || working) {
                    return;
                }
                error = "";
                working = true;
                ProtectPC.apply("tpm-pin", { pin: newPin.text, unlock: pinUnlock.text });
            }

            onOpened: {
                error = "";
                forget();
                newPin.forceActiveFocus();
            }
            onClosed: forget()

            Connections {
                target: ProtectPC
                enabled: pinDialog.working
                function onStepDone(step, result) {
                    if (step === "tpm-pin") {
                        pinDialog.working = false;
                        pinDialog.close();
                        notice.show(qsTr("The next start asks for your PIN"), qsTr("Your disk password opens the disk too, if you ever forget the PIN."), false);
                    }
                }
                function onStepFailed(step, message) {
                    if (step === "tpm-pin") {
                        pinDialog.working = false;
                        pinDialog.error = message;
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 12

                UI.TextField {
                    id: newPin
                    Layout.fillWidth: true
                    revealable: true
                    maximumLength: 20
                    enabled: !pinDialog.working
                    placeholderText: qsTr("New PIN")
                    accessibleName: placeholderText
                }

                UI.TextField {
                    id: samePin
                    Layout.fillWidth: true
                    revealable: true
                    maximumLength: 20
                    enabled: !pinDialog.working
                    placeholderText: qsTr("Type it again")
                    accessibleName: placeholderText
                    error: text.length > 0 && !newPin.text.startsWith(text)
                }

                ProtectUnlockField {
                    id: pinUnlock
                    Layout.fillWidth: true
                    enabled: !pinDialog.working
                    onAccepted: pinDialog.start()
                }

                UI.ProgressBar {
                    Layout.fillWidth: true
                    visible: pinDialog.working
                    indeterminate: true
                }

                UI.Label {
                    Layout.fillWidth: true
                    visible: text.length > 0
                    text: pinDialog.error.length > 0 ? pinDialog.error : pinDialog.working ? qsTr("Setting up the chip. This can take a few minutes.") : ""
                    size: 12.5
                    wrapMode: Text.Wrap
                    color: pinDialog.error.length > 0 ? UI.Style.warning : UI.Style.inkMuted
                }
            }

            buttons: [
                UI.Button {
                    text: qsTr("Cancel")
                    enabled: !pinDialog.working
                    onClicked: pinDialog.close()
                },
                UI.Button {
                    kind: "primary"
                    text: pinRow.pinSet ? qsTr("Change PIN") : qsTr("Set PIN")
                    busy: pinDialog.working
                    enabled: pinDialog.ready && !pinDialog.working
                    onClicked: pinDialog.start()
                }
            ]
        }

        Heading {
            text: qsTr("When this PC is locked")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                // The same switch as Block new USB devices: USBGuard, plus
                // holding back every new device while locked
                // (wildos-usb-lock).
                OptionRow {
                    visible: page.usbShown
                    glyph: "usb-round"
                    title: qsTr("Ignore new USB devices while locked")
                    description: qsTr("A stick or cable plugged into a locked PC does nothing until you sign in.")
                    on: page.usbOn
                    onSwitched: on => Advanced.set("usb_locked", on)
                }

                OptionRow {
                    visible: page.installed.quiet_lock === true
                    glyph: "eye-off-round"
                    title: qsTr("Quiet lock screen")
                    description: qsTr("Notifications show that something arrived, never what it says.")
                    on: page.values.quiet_lock === "on"
                    onSwitched: on => Advanced.set("quiet_lock", on)
                }

                // fingerprint-turn and pam_wildos_fingerprint read it, and the sign-in
                // screen offers no PIN while it is on (WildOS.UI System.pinSignIn).
                OptionRow {
                    id: fingerprintRow
                    glyph: "fingerprint"
                    title: qsTr("Fingerprint and PIN need your password sometimes")
                    description: Users.me.noPassword === true ? qsTr("Your account has no password, so this only protects other people's accounts.")
                        : qsTr("The fingerprint needs the password after a restart and again after this long. The sign-in screen also asks for the password instead of the PIN; the lock screen still takes it.")
                    on: page.values.fingerprint_hours > 0
                    onSwitched: on => Advanced.set("fingerprint_hours", on ? fingerprintBox.currentValue : 0)

                    extra: UI.ComboBox {
                        id: fingerprintBox
                        width: 120
                        enabled: page.ready
                        Accessible.name: qsTr("How long the fingerprint works before the password is needed")
                        model: [
                            { value: 4, text: qsTr("4 hours") },
                            { value: 8, text: qsTr("8 hours") },
                            { value: 12, text: qsTr("12 hours") },
                            { value: 24, text: qsTr("24 hours") },
                            { value: 48, text: qsTr("48 hours") },
                            { value: 72, text: qsTr("72 hours") }
                        ]
                        readonly property int stored: page.values.fingerprint_hours > 0 ? page.values.fingerprint_hours : 48
                        currentIndex: Math.max(0, model.findIndex(o => o.value === stored))
                        onActivated: Advanced.set("fingerprint_hours", currentValue)
                    }
                }

                // wildos-advanced-session, in the person's session.
                OptionRow {
                    glyph: "power-round"
                    title: qsTr("Restart when left locked")
                    description: qsTr("Puts the disk back to fully encrypted.")
                    on: page.values.restart_locked_hours > 0
                    onSwitched: on => Advanced.set("restart_locked_hours", on ? restartBox.currentValue : 0)

                    extra: [
                        UI.ComboBox {
                            id: restartBox
                            width: 150
                            enabled: page.ready
                            Accessible.name: qsTr("Restart after")
                            model: [
                                { value: 4, text: qsTr("After 4 hours") },
                                { value: 8, text: qsTr("After 8 hours") },
                                { value: 12, text: qsTr("After 12 hours") },
                                { value: 18, text: qsTr("After 18 hours") },
                                { value: 24, text: qsTr("After 24 hours") },
                                { value: 48, text: qsTr("After 48 hours") }
                            ]
                            readonly property int stored: page.values.restart_locked_hours > 0 ? page.values.restart_locked_hours : 18
                            currentIndex: Math.max(0, model.findIndex(o => o.value === stored))
                            onActivated: Advanced.set("restart_locked_hours", currentValue)
                        },
                        // What happens when an app is still open with work
                        // in it: the list says it in full, the box in short.
                        UI.ComboBox {
                            width: 160
                            visible: page.values.restart_locked_hours > 0
                            enabled: page.ready
                            Accessible.name: qsTr("When apps are still open")
                            model: [
                                { value: "off", text: qsTr("Wait for open apps to close"), short: qsTr("Wait for apps") },
                                { value: "on", text: qsTr("Close open apps anyway (unsaved work may be lost)"), short: qsTr("Close apps anyway") }
                            ]
                            currentIndex: page.values.restart_locked_force === "on" ? 1 : 0
                            displayText: model[currentIndex].short
                            onActivated: Advanced.set("restart_locked_force", currentValue)
                        }
                    ]
                }

                // The kernel's own limits (the fault_restart hook). Wild OS
                // never restarts by itself unless somebody asks for it here.
                OptionRow {
                    glyph: "shield-round"
                    title: qsTr("Restart at the first fault in the system")
                    description: qsTr("Makes some attacks harder. Unsaved work is lost, and a faulty driver can set it off.")
                    on: page.values.fault_restart === "on"
                    onSwitched: on => Advanced.set("fault_restart", on)
                }
            }
        }

        Heading {
            text: qsTr("Network")
            trailing: UI.LinkButton {
                text: qsTr("Firewall")
                visible: Firewall.available
                onClicked: Navigator.open("firewall")
            }
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                // wildos-radios-idle, which the hook starts and stops.
                OptionRow {
                    glyph: "wifi-off-round"
                    title: qsTr("Wi-Fi and Bluetooth switch themselves off")
                    description: qsTr("When nothing has been connected for 30 minutes.")
                    on: page.values.radios_idle_off === "on"
                    onSwitched: on => Advanced.set("radios_idle_off", on)
                }

                // wildos-network. On is encrypted or not at all; under
                // Maximum protection (dns_strict) also on networks someone
                // set to Automatic. Off leaves each network on its own
                // servers, unencrypted.
                OptionRow {
                    glyph: "globe-lock"
                    title: qsTr("Encrypted DNS")
                    description: page.values.dns !== "off" && page.values.dns_provider === "adguard"
                        ? qsTr("Encrypted, and most ads and trackers are blocked in every app")
                        : qsTr("Your internet provider cannot see which sites you look up.")
                    on: page.values.dns !== "off"
                    onSwitched: on => Advanced.set("dns", on)

                    extra: UI.ComboBox {
                        width: 120
                        enabled: page.ready
                        Accessible.name: qsTr("Encrypted DNS provider")
                        model: [
                            { value: "quad9", text: "Quad9" },
                            { value: "cloudflare", text: "Cloudflare" },
                            { value: "adguard", text: "AdGuard" }
                        ]
                        currentIndex: Math.max(0, model.findIndex(o => o.value === page.values.dns_provider))
                        onActivated: Advanced.set("dns_provider", currentValue)
                    }
                }

                // uBlock Origin through each browser's policy (the ad_block
                // hook). It catches what DNS can't: ads that come from the
                // same address as the page.
                OptionRow {
                    glyph: "hand"
                    title: qsTr("Block ads in web browsers")
                    description: qsTr("Adds uBlock Origin to Firefox, Chrome and Chromium the next time they open. Brave already blocks ads.")
                    on: page.values.ad_block === "on"
                    onSwitched: on => Advanced.set("ad_block", on)
                }

                // The kill switch of Advanced network settings itself.
                OptionRow {
                    glyph: "shield-off"
                    title: qsTr("Block everything unless the VPN is on")
                    description: NetworkSettings.killSwitchState === "blocking" ? qsTr("The VPN dropped, so the internet is blocked until it connects again or you turn this off.")
                        : NetworkSettings.killSwitchState === "mullvad" ? qsTr("The Mullvad app's own kill switch is guarding its connection.")
                        : qsTr("Nothing leaks if the VPN drops. Needs a VPN set up first.")
                    descriptionColor: NetworkSettings.killSwitchState === "blocking" ? UI.Style.warning : UI.Style.inkMuted
                    on: NetworkSettings.killSwitch
                    switchEnabled: NetworkSettings.busy.length === 0 && (page.hasVpn || NetworkSettings.killSwitch)
                    locked: !page.hasVpn && !NetworkSettings.killSwitch
                    lockedReason: qsTr("Add a VPN in Advanced network settings first")
                    onSwitched: on => NetworkSettings.setKillSwitch(on)
                }
            }
        }

        Heading {
            text: qsTr("Your data")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                NoteRow {
                    glyph: "video-round"
                    title: qsTr("Camera and microphone lights")
                    description: qsTr("An icon in the taskbar whenever either is in use, and which app is using it.")
                    note: qsTr("Always on")
                }

                // The clipboard panel (wildos-clipboard) wipes it.
                OptionRow {
                    glyph: "clipboard-x"
                    title: qsTr("Clipboard forgets passwords")
                    description: qsTr("Anything copied from a password box is wiped after 60 seconds.")
                    on: page.values.clipboard_forget === "on"
                    onSwitched: on => Advanced.set("clipboard_forget", on)
                }

                // The Notifications page's switch, which is the person's
                // own: set here at once, and through the store for the
                // protection levels and every other session
                // (wildos-advanced-session).
                OptionRow {
                    glyph: "presentation"
                    title: qsTr("Presenting mode")
                    description: qsTr("Holds notifications back while you share or record the screen.")
                    on: page.presentingOn
                    onSwitched: on => {
                        notifications.inhibitNotificationsWhenScreenSharing = on;
                        notifications.inhibitNotificationsWhenScreensMirrored = on;
                        notifications.save();
                        Advanced.set("presenting", on);
                    }
                }

                OptionRow {
                    visible: page.installed.scrub_files === true
                    glyph: "image-off"
                    title: qsTr("Remove personal details from files")
                    description: qsTr("Location, device and author names. Right-click a file in Files to use it.")
                    on: page.values.scrub_files === "on"
                    onSwitched: on => Advanced.set("scrub_files", on)

                    // Files keeps which details go (wildos-files).
                    extra: UI.LinkButton {
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("Choose what is removed")
                        enabled: page.values.scrub_files === "on"
                        onClicked: UI.System.run("wildos-files", ["--remove-details-choices"])
                    }
                }

                // Files' format window offers encryption only while it is on.
                OptionRow {
                    glyph: "lock-round"
                    title: qsTr("Password-locked USB sticks")
                    description: qsTr("Tick \"Encrypt this drive\" when you format a drive.")
                    on: page.values.usb_encrypt === "on"
                    onSwitched: on => Advanced.set("usb_encrypt", on)
                }
            }
        }

        Heading {
            visible: lendingCard.visible
            text: qsTr("Lending and testing")
        }

        UI.Card {
            id: lendingCard
            Layout.fillWidth: true
            visible: page.installed.guest === true || page.installed.safebox === true

            Column {
                width: parent.width

                OptionRow {
                    visible: page.installed.guest === true
                    glyph: "user-round"
                    title: qsTr("Guest session")
                    description: qsTr("Lend this PC. A clean desktop, wiped when they sign out.")
                    on: page.values.guest === "on"
                    onSwitched: on => Advanced.set("guest", on)
                }

                OptionRow {
                    visible: page.installed.safebox === true
                    glyph: "box"
                    title: qsTr("Safe box")
                    description: qsTr("Open an unknown program or attachment sealed off from your files and the network.")
                    on: page.values.safebox === "on"
                    onSwitched: on => Advanced.set("safebox", on)
                }
            }
        }

        // The duress password (DuressSetup.dc) comes later; its row waits
        // for it rather than offer a Set up that does nothing.
        Heading {
            visible: emergencyCard.visible
            text: qsTr("Emergencies")
        }

        UI.Card {
            id: emergencyCard
            Layout.fillWidth: true
            visible: page.installed.panic_key === true

            Column {
                width: parent.width

                OptionRow {
                    glyph: "siren"
                    title: qsTr("Panic key")
                    description: qsTr("Locks the screen, clears the clipboard and cuts the network in one press.")
                    on: page.values.panic_key === "on"
                    onSwitched: on => Advanced.set("panic_key", on)

                    extra: Rectangle {
                        width: Math.max(150, panicKeys.implicitWidth + 20)
                        height: Math.max(32, panicKeys.implicitHeight + 8)
                        radius: 6
                        color: UI.Style.tone(0.05)
                        border.width: 1
                        border.color: UI.Style.tone(0.10)

                        UI.Label {
                            id: panicKeys
                            anchors.left: parent.left
                            anchors.leftMargin: 10
                            anchors.verticalCenter: parent.verticalCenter
                            text: qsTr("Ctrl + Alt + End")
                            size: 13
                        }
                    }
                }
            }
        }

        GridLayout {
            id: resetRow
            Layout.fillWidth: true
            readonly property bool narrow: page.width < resetButton.implicitWidth + 300 * UI.Style.textScale
            columns: narrow ? 2 : 3
            columnSpacing: 10
            rowSpacing: 10

            PathIcon {
                name: "info-round"
                size: 14
                strokeWidth: 2
                color: UI.Style.inkSubtle
            }

            UI.Label {
                Layout.fillWidth: true
                text: qsTr("Strict and Maximum protection switch some of these on for you. Anything you change here stays as you set it.")
                size: 12.5
                color: UI.Style.inkMuted
                wrapMode: Text.Wrap
            }

            UI.Button {
                id: resetButton
                Layout.column: resetRow.narrow ? 1 : 2
                Layout.row: resetRow.narrow ? 1 : 0
                implicitHeight: 32
                text: qsTr("Reset to defaults")
                enabled: page.ready
                busy: Advanced.busyKey === "reset"
                onClicked: resetDialog.open()
            }
        }
    }

    UI.Dialog {
        id: resetDialog
        title: qsTr("Reset advanced protection?")
        text: qsTr("Everything on this page goes back to how Wild OS comes, and what you changed here is forgotten. Strict and Maximum protection switch their options on again.")
        buttons: [
            UI.Button {
                text: qsTr("Reset")
                kind: "primary"
                onClicked: {
                    resetDialog.close();
                    notice.hide();
                    Advanced.reset();
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: resetDialog.close()
            }
        ]
    }
}
