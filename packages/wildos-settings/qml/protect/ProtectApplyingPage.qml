pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// P12 Putting it all in place: one row per step of the plan that ran.
// The steps that needed the person (Secure Boot, the YubiKey, the PIN,
// the recovery key) were done on their own pages; Lockdown and cold sleep
// are set here. Then the PC goes cold once, so the person sees exactly
// what waking after the cut-off asks for before relying on it.
ProtectPage {
    id: page

    readonly property var order: ["secure-boot", "yubikey", "tpm-pin", "recovery", "lockdown", "sleep-cold"]
    // step -> "waiting", "working", "done" or "failed", for the steps run here.
    property var running: ({})
    property var queue: []
    property bool finished: false
    property bool testing: false
    property bool tested: false
    property string message
    property string error

    readonly property bool runsLockdown: wizard.has("lockdown") && wizard.lockdownOn
    readonly property bool runsSleep: wizard.has("sleep-cold") && wizard.coldMinutes > 0
    readonly property bool canTest: finished && (runsSleep || (runsLockdown && wizard.coldMode !== "none"))
        && running["lockdown"] !== "failed" && running["sleep-cold"] !== "failed"
    readonly property var rows: makeRows(wizard.planRows, wizard.results, running, testing, tested, canTest)

    eyebrow: qsTr("Finishing up")
    heading: qsTr("Putting it all in place")
    intro: qsTr("You can keep working while this runs. Nothing is lost if the power goes off part way: each change only takes effect once it's been checked.")
    showBack: false
    skipStep: canTest && !testing ? "cold-test" : ""
    primaryText: canTest ? qsTr("Sleep cold and test") : qsTr("Continue")
    primaryIcon: canTest ? "moon" : ""
    primaryEnabled: finished && !testing
    primaryBusy: !finished || testing
    footerNote: error.length > 0 ? error : !finished || testing ? message : ""
    footerNoteWarning: error.length > 0

    onPrimaryClicked: {
        if (!canTest || tested) {
            wizard.next();
            return;
        }
        error = "";
        testing = true;
        ProtectPC.apply("cold-test", { mode: runsSleep ? "sleep" : "lockdown" });
    }

    Component.onCompleted: {
        const q = [];
        const marks = {};
        if (runsLockdown) {
            q.push("lockdown");
            marks["lockdown"] = "waiting";
        }
        if (runsSleep) {
            q.push("sleep-cold");
            marks["sleep-cold"] = "waiting";
        }
        running = marks;
        queue = q;
        runNext();
    }

    function setRunning(step, value) {
        const copy = Object.assign({}, running);
        copy[step] = value;
        running = copy;
    }

    function runNext() {
        if (queue.length === 0) {
            finished = true;
            return;
        }
        const step = queue[0];
        queue = queue.slice(1);
        setRunning(step, "working");
        if (step === "lockdown") {
            ProtectPC.apply("lockdown", { cold: wizard.coldMode, power_button: "off" });
        } else {
            ProtectPC.apply("sleep-cold", { minutes: String(wizard.coldMinutes) });
        }
    }

    Connections {
        target: ProtectPC

        function onStepProgress(step, fraction, text) {
            page.message = text;
        }
        function onStepDone(step, result) {
            if (step === "cold-test") {
                page.testing = false;
                page.tested = true;
                page.wizard.next();
                return;
            }
            if (page.running[step] !== "working") {
                return;
            }
            page.setRunning(step, "done");
            page.wizard.mark(step, "done");
            page.runNext();
        }
        function onStepFailed(step, text) {
            if (step === "cold-test") {
                page.testing = false;
                page.error = text;
                return;
            }
            if (page.running[step] !== "working") {
                return;
            }
            page.setRunning(step, "failed");
            page.wizard.mark(step, "failed");
            page.error = text;
            page.runNext();
        }
    }

    function label(step) {
        switch (step) {
        case "secure-boot": return qsTr("Secure Boot on");
        case "yubikey": return qsTr("YubiKey linked to the disk");
        case "backup": return qsTr("Backup YubiKey linked");
        case "tpm-pin": return qsTr("TPM plus PIN sealed to Secure Boot");
        case "recovery": return wizard.newRecoveryKey ? qsTr("New recovery key made and checked") : qsTr("Recovery key checked");
        case "lockdown": return wizard.hasToken("wildos-lockdown") ? qsTr("Lockdown and lockdown password") : qsTr("Lockdown");
        case "sleep-cold": return qsTr("Sleep turns cold after %1").arg(wizard.minutesText(wizard.coldMinutes));
        }
        return step;
    }

    function makeRows(planRows, results, run, isTesting, isTested, testable) {
        const out = [];
        for (const step of order) {
            const r = planRows.find(p => p.step === step);
            if (!r || !r.on) {
                continue;
            }
            let kind = "off", status = qsTr("Skipped"), working = false;
            const here = run[step];
            if (here === "working") {
                kind = "todo"; status = qsTr("Setting up"); working = true;
            } else if (here === "waiting") {
                kind = "off"; status = qsTr("Waiting");
            } else if (here === "failed" || results[step] === "failed") {
                kind = "problem"; status = qsTr("Didn't work");
            } else if (here === "done" && step === "sleep-cold" && isTesting) {
                kind = "todo"; status = qsTr("Testing cold sleep"); working = true;
            } else if (here === "done" && step === "sleep-cold" && !isTested && testable) {
                kind = "todo"; status = qsTr("Test next");
            } else if (results[step] === "done" || here === "done" || (r.done && results[step] !== "skipped")) {
                kind = "ready"; status = qsTr("Done");
            }
            out.push({ step: step, kind: kind, status: status, working: working });
            if (step === "yubikey" && wizard.backupKeyAdded) {
                out.push({ step: "backup", kind: "ready", status: qsTr("Done"), working: false });
            }
        }
        return out;
    }

    Rectangle {
        Layout.fillWidth: true
        implicitHeight: 8
        radius: 3
        color: UI.Style.tone(0.08)
        clip: true

        Rectangle {
            width: parent.width * (page.rows.length > 0 ? page.rows.filter(r => !r.working && r.status !== qsTr("Waiting")).length / page.rows.length : 1)
            height: parent.height
            radius: 3
            color: UI.Style.accent

            Behavior on width {
                NumberAnimation { duration: UI.Style.quickDuration * 3 }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 0

        Repeater {
            model: page.rows

            Item {
                id: line

                required property var modelData

                Layout.fillWidth: true
                implicitHeight: 46

                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 16
                    anchors.rightMargin: 16
                    spacing: 14

                    UI.Label {
                        Layout.fillWidth: true
                        text: page.label(line.modelData.step)
                        size: 14
                        color: line.modelData.kind === "off" ? UI.Style.inkMuted : UI.Style.ink
                    }

                    ProtectStatus {
                        kind: line.modelData.kind
                        text: line.modelData.status
                        working: line.modelData.working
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

    ProtectCard {
        visible: page.canTest && !page.tested
        Layout.fillWidth: true

        RowLayout {
            width: parent.width
            spacing: 14

            ProtectTile {
                iconName: "moon"
            }

            UI.Label {
                Layout.fillWidth: true
                text: qsTr("The PC will go cold once to check everything works: it wipes the key from memory and sleeps. Wake it, and it asks for %1. That's exactly what waking after the cut-off looks like from now on.").arg(page.wizard.unlockPhrase())
                size: 13
                lineHeight: 1.4
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }
    }
}
