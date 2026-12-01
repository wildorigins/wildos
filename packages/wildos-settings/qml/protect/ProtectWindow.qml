pragma ComponentBehavior: Bound

import QtCore as Core
import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// Protect this PC, the guided set-up (ProtectThisPC canvas, P01 to P14):
// a 248px rail of ten steps on the left and one page at a time on the
// right. The window keeps what the person chose (level, plan switches,
// how it goes cold); each page keeps its own PINs and keys and loses
// them when it is left, since pages are loaded one at a time.
//
// Every change happens through wildos-protectd, one step per confirmed
// page, so stopping part way leaves only the steps already confirmed.
UI.AppWindow {
    id: win

    readonly property var pc: ProtectPC.state
    readonly property bool encrypted: pc.disk !== undefined && pc.disk.encrypted === true
    readonly property bool secureBootOn: pc.secure_boot !== undefined && pc.secure_boot.enabled === true
    readonly property bool canHibernate: pc.power !== undefined && pc.power.hibernate === true

    property string choice: "everyday"
    // [{ step, done, blocked, on }], from wildos-protectd's Plan.
    property var planRows: []
    property string planChoice: ""
    property int coldMinutes: 180
    property string coldMode: "keep-apps"
    property bool lockdownOn: true
    // step -> "done", "skipped" or "failed", for what this run did.
    property var results: ({})
    property bool backupKeyAdded: false
    property bool newRecoveryKey: false
    property string page: "needs"
    property bool authorising: false
    property string authoriseError: ""

    readonly property var levelNames: ({
        "home": qsTr("Just a home PC"),
        "everyday": qsTr("Everyday"),
        "move": qsTr("On the move"),
        "peak": qsTr("Peak protection")
    })
    readonly property var railSteps: [qsTr("Your needs"), qsTr("Check this PC"), qsTr("Your plan"), qsTr("Secure Boot"), qsTr("Disk encryption"),
        qsTr("Start-up unlock"), qsTr("Recovery"), qsTr("Lockdown"), qsTr("Sleep turns cold"), qsTr("Finish")]
    readonly property var pageRail: ({
        "needs": 1, "check": 2, "plan": 3, "home": 3, "secureboot": 4, "encryption": 5, "unlock": 6, "yubikey": 6, "tpm": 6,
        "recovery": 7, "lockdown": 8, "sleep": 9, "applying": 10, "done": 10
    })
    readonly property var flow: makeFlow(choice, planRows)

    width: 1200
    height: 820
    minimumWidth: 1040
    minimumHeight: 700
    stateKey: "protect-setup"
    title: qsTr("Protect this PC")
    deep: true
    transparency: System.transparency

    function has(step) {
        return planRows.some(r => r.step === step && r.on);
    }

    function row(step) {
        return planRows.find(r => r.step === step) || null;
    }

    function setOn(step, on) {
        planRows = planRows.map(r => r.step === step ? Object.assign({}, r, { on: on }) : r);
    }

    function mark(step, result) {
        const copy = Object.assign({}, results);
        copy[step] = result;
        results = copy;
    }

    function makeFlow(level, rows) {
        if (level === "home") {
            return ["needs", "check", "home"];
        }
        const on = s => rows.some(r => r.step === s && r.on);
        const out = ["needs", "check", "plan"];
        if (on("secure-boot")) out.push("secureboot");
        out.push("encryption");
        // Start-up unlock stays even with both its methods switched off
        // there, so the person can switch one back on.
        if (rows.some(r => r.step === "yubikey" || r.step === "tpm-pin")) out.push("unlock");
        if (on("yubikey")) out.push("yubikey");
        if (on("tpm-pin")) out.push("tpm");
        if (on("recovery")) out.push("recovery");
        if (on("lockdown")) out.push("lockdown");
        if (on("sleep-cold")) out.push("sleep");
        out.push("applying", "done");
        return out;
    }

    function go(id) {
        page = id;
    }

    function next() {
        const i = flow.indexOf(page);
        if (i >= 0 && i + 1 < flow.length) {
            page = flow[i + 1];
        }
    }

    function back() {
        const i = flow.indexOf(page);
        if (i > 0) {
            page = flow[i - 1];
        }
    }

    function skip(step) {
        mark(step, "skipped");
        next();
    }

    function railDone(n) {
        const here = pageRail[page] || 1;
        return page === "done" ? true : n < here;
    }

    function inFlow(n) {
        return flow.some(p => pageRail[p] === n);
    }

    // The start-up unlock as the person will meet it, for sentences such as
    // "Waking asks for ...".
    // Read from the disk itself, not the plan: a skipped YubiKey step must
    // not leave "asks for your YubiKey" on the screen.
    function unlockPhrase() {
        const tokens = (ProtectPC.state.disk && ProtectPC.state.disk.tokens) || [];
        if (tokens.some(t => t.type === "systemd-fido2")) {
            return qsTr("your YubiKey and PIN");
        }
        if (tokens.some(t => t.type === "systemd-tpm2" && t.pin)) {
            return qsTr("your start-up PIN");
        }
        return qsTr("your disk password");
    }

    function minutesText(m) {
        if (m === 60) return qsTr("1 hour");
        if (m === 180) return qsTr("3 hours");
        return qsTr("%1 minutes").arg(m);
    }

    // aes-xts-plain64 with a 512-bit key is AES-256: XTS splits the key in
    // two, one half for the data and one for the tweak.
    function cipherName() {
        const disk = pc.disk || {};
        const cipher = String(disk.cipher || "");
        const bits = disk.key_bits || 0;
        if (cipher.startsWith("aes")) {
            const size = cipher.indexOf("xts") >= 0 ? bits / 2 : bits;
            return size > 0 ? "AES-" + size : "AES";
        }
        return cipher.length > 0 ? cipher.toUpperCase() : qsTr("Unknown");
    }

    // How the password is turned into the key, from the installer's slot.
    function kdfName() {
        const slots = (pc.disk || {}).keyslots || [];
        const kdf = slots.length > 0 ? String(slots[0].pbkdf || "") : "";
        if (kdf === "argon2id") return "Argon2id";
        if (kdf === "argon2i") return "Argon2i";
        if (kdf === "pbkdf2") return "PBKDF2";
        return kdf;
    }

    function hasToken(type) {
        return ((pc.disk || {}).tokens || []).some(t => t.type === type);
    }

    function start() {
        authoriseError = "";
        authorising = true;
        ProtectPC.authorise();
    }

    Connections {
        target: ProtectPC

        function onPlanReady(plan) {
            if (plan.choice === undefined || plan.choice !== win.choice) {
                return;
            }
            win.planChoice = plan.choice;
            win.planRows = (plan.steps || []).map(s => ({ step: s.step, done: s.done === true, blocked: s.blocked || "", on: !s.blocked }));
            if (plan.sleep_cold_minutes) {
                win.coldMinutes = plan.sleep_cold_minutes;
            }
        }

        function onAuthorised(ok) {
            if (!win.authorising) {
                return;
            }
            win.authorising = false;
            if (ok) {
                resume.choice = "";
                win.next();
            } else {
                win.authoriseError = qsTr("The administrator password wasn't given, so nothing was changed.");
            }
        }
    }

    onChoiceChanged: {
        planRows = [];
        planChoice = "";
        if (choice !== "home") {
            ProtectPC.plan(choice);
        }
    }

    // Secure Boot can only be switched on from the firmware screen, which
    // means a restart. The level chosen is kept so opening the set-up again
    // carries on from Your plan.
    Core.Settings {
        id: resume
        location: Core.StandardPaths.writableLocation(Core.StandardPaths.ConfigLocation) + "/wildos-protect-setup.conf"
        property string choice: ""
    }

    Component.onCompleted: {
        ProtectPC.refresh();
        if (resume.choice.length > 0 && levelNames[resume.choice] !== undefined) {
            choice = resume.choice;
            page = "plan";
        }
        ProtectPC.plan(choice);
    }

    function rememberForRestart() {
        resume.choice = choice;
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 1
        spacing: 0

        UI.TitleBar {
            Layout.fillWidth: true
            frame: win.frame
            title: win.title
            buttons.showMaximise: false
        }

        Rectangle {
            Layout.fillWidth: true
            implicitHeight: 1
            color: UI.Style.borderSubtle
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            ProtectRail {
                Layout.preferredWidth: 248
                Layout.fillHeight: true
                wizard: win
            }

            Loader {
                id: pageLoader
                Layout.fillWidth: true
                Layout.fillHeight: true
                sourceComponent: {
                    switch (win.page) {
                    case "check": return checkPage;
                    case "plan": return planPage;
                    case "home": return homePage;
                    case "secureboot": return secureBootPage;
                    case "encryption": return encryptionPage;
                    case "unlock": return unlockPage;
                    case "yubikey": return yubiKeyPage;
                    case "tpm": return tpmPage;
                    case "recovery": return recoveryPage;
                    case "lockdown": return lockdownPage;
                    case "sleep": return sleepPage;
                    case "applying": return applyingPage;
                    case "done": return donePage;
                    default: return needsPage;
                    }
                }
            }
        }
    }

    Component { id: needsPage; ProtectNeedsPage { wizard: win } }
    Component { id: checkPage; ProtectCheckPage { wizard: win } }
    Component { id: planPage; ProtectPlanPage { wizard: win } }
    Component { id: homePage; ProtectHomePage { wizard: win } }
    Component { id: secureBootPage; ProtectSecureBootPage { wizard: win } }
    Component { id: encryptionPage; ProtectEncryptionPage { wizard: win } }
    Component { id: unlockPage; ProtectUnlockPage { wizard: win } }
    Component { id: yubiKeyPage; ProtectYubiKeyPage { wizard: win } }
    Component { id: tpmPage; ProtectTpmPage { wizard: win } }
    Component { id: recoveryPage; ProtectRecoveryPage { wizard: win } }
    Component { id: lockdownPage; ProtectLockdownPage { wizard: win } }
    Component { id: sleepPage; ProtectSleepPage { wizard: win } }
    Component { id: applyingPage; ProtectApplyingPage { wizard: win } }
    Component { id: donePage; ProtectDonePage { wizard: win } }
}
