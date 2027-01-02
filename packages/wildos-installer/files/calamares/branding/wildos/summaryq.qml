/* Ready to install: the disk as it will be, then what is about to happen in
 * five rows, each with a way back to the step that decides it. The
 * partition module stores the plan in global storage (wildosPlan, from
 * wildos-disk-page.patch); the encryption page stores wildosEncrypt; Your
 * setup's answers are Installer.setup (setup.qml).
 * Nothing touches the disk until Install in the footer.
 */
import io.calamares.core 1.0
import io.calamares.ui 1.0
import WildOS.Installer
import WildOS.UI as UI

import QtQuick
import QtQuick.Layouts

WPage {
    id: page

    property var plan: ({})
    property bool encrypted: true
    property string keyboardName: ""
    readonly property string mode: plan.mode || ""
    readonly property string other: plan.other || ""
    readonly property bool windows: other === "Windows"
    // The model name; the partition module says "This disk" when the system
    // only knows a device name, in words of its own.
    readonly property bool unnamed: (plan.disk || "") === "" || plan.disk === qsTranslate("QObject", "This disk")
    readonly property string diskText: unnamed ? gb(plan.diskSize || 0)
        //: The name of a disk and its size.
        : qsTr("%1, %2").arg(plan.disk).arg(gb(plan.diskSize || 0))

    // The step indexes in settings.conf, for the Change links.
    readonly property int languageStep: 0
    readonly property int setupStep: 4
    readonly property int diskStep: 5

    title: qsTr("Ready to install")
    subtitle: qsTr("This is the last step before anything on your disk changes.")

    function gb(bytes) {
        //: A size. GB as people write it: Go in French, for instance.
        return qsTr("%1 GB").arg(Math.round(bytes / 1e9));
    }

    function onActivate() {
        plan = Global.value("wildosPlan") || {};
        encrypted = Global.value("wildosEncrypt") !== false;
        var kb = Installer.keyboard;
        if (kb) {
            var l = kb.keyboardLayoutsModel, v = kb.keyboardVariantsModel;
            var name = l.data(l.index(l.currentIndex, 0), Qt.DisplayRole) || "";
            var variant = v.currentIndex >= 0 ? v.data(v.index(v.currentIndex, 0), 256) : "";
            keyboardName = Language.layoutName(variant ? v.data(v.index(v.currentIndex, 0), Qt.DisplayRole) : name);
        }
    }

    // Calamares' summary step does not call onActivate() on its page, so the
    // page refreshes itself when it becomes the current step.
    Connections {
        target: ViewManager
        function onCurrentStepChanged() {
            if (ViewManager.currentStepIndex === page.diskStep + 2)
                page.onActivate();
        }
    }

    function goBackTo(step) {
        if (step === setupStep)
            Installer.setupPage = "ask";
        ViewManager.jumpTo(step);
    }

    // Your setup, as on the design's Ready to install: what it comes with,
    // how it runs, and what is finished after the first sign-in.
    readonly property var answers: Installer.setup || {}
    readonly property bool windowsWanted: !!answers.wm && Installer.setupPages.indexOf("win") >= 0
    readonly property var later: {
        var a = answers, out = [];
        if (a.br && a.br !== "Brave")
            out.push(a.br);
        if (a.gm && a.steam)
            out.push("Steam");
        if (a.gm && a.heroic)
            out.push("Heroic");
        if (a.gm && a.ac)
            out.push(qsTr("Anti-cheat"));
        if (windowsWanted && a.wmWhen === "now")
            out.push(qsTr("Windows programs"));
        return out;
    }
    readonly property string comesWith: {
        const a = answers, browser = a.br || "Brave";
        const kept = Object.values(a.pick || {}).filter(on => on).length;
        const apps = a.apps === "none" || a.apps === "pick" && kept === 0 ? qsTr("%1, without the office apps").arg(browser)
            : a.apps === "pick" && kept < 5 ? qsTr("%1 and %2 of the 5 office apps").arg(browser).arg(kept)
            : qsTr("%1 and all the office apps").arg(browser);
        //: %1 is what is installed, such as "Brave and all the office apps". "full experience" is how Wild OS runs.
        return a.feel === "light" ? qsTr("%1, light on memory").arg(apps) : qsTr("%1, full experience").arg(apps);
    }
    readonly property string where: {
        const place = mode === "alongside"
            ? windows ? qsTr("Beside Windows, which shrinks to %1").arg(gb(plan.otherSize || 0))
                      : qsTr("Beside the other system, which shrinks to %1").arg(gb(plan.otherSize || 0))
            //: %1 is the name of a partition, such as "Data".
            : mode === "replace" ? qsTr("In place of %1").arg(erased[0] || "")
            : mode === "erase" ? windows ? qsTr("In place of Windows") : qsTr("The whole disk")
            : qsTr("The partitions you set up");
        //: %1 is where Wild OS goes, such as "In place of Windows".
        return encrypted ? qsTr("%1, encrypted").arg(place) : qsTr("%1, not encrypted").arg(place);
    }
    readonly property var erased: plan.erase || []

    WDiskBar {
        visible: page.mode === "alongside" || page.mode === "erase"
        otherName: page.windows ? "Windows" : qsTr("Other system")
        otherSize: page.gb(page.plan.otherSize || 0)
        otherShare: page.mode === "alongside"
            ? (page.plan.otherSize || 0) / Math.max(1, (page.plan.otherSize || 0) + (page.plan.wildosSize || 0)) : 0
        wildosSize: page.gb(page.plan.wildosSize || 0)
    }

    component Line: UI.ListRow {
        id: line
        property string label
        property int step

        wrapTitle: true
        minHeight: 52
        // Its words, not its row, take the room a long answer needs.
        wrapBelow: 0
        Accessible.name: label + ", " + title
        leading: UI.Label {
            width: 140
            text: line.label
            color: UI.Style.inkMuted
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }

        UI.LinkButton {
            //: A link beside a row of the summary, back to where it was chosen.
            text: qsTr("Change")
            size: 14
            Accessible.description: line.label
            onClicked: page.goBackTo(line.step)
        }
    }

    WCard {
        Line {
            //: The row that says which disk Wild OS goes on.
            label: qsTr("Where")
            title: page.where
            // Which disk, for a PC that has more than one.
            description: page.diskText
            step: page.diskStep
        }
        Line {
            //: A row of the summary. Its answer is "Nothing", or the names of partitions.
            label: qsTr("Will erase")
            title: page.mode === "erase" ? qsTr("Everything on this disk")
                : page.mode !== "alongside" && page.erased.length ? page.erased.join(", ") : qsTr("Nothing")
            description: page.mode === "erase" && page.other !== ""
                ? page.windows ? qsTr("Including Windows and all its files and programs.")
                               : qsTr("Including the other system and all its files.")
                // Names can repeat on a disk; this is the one the cards showed.
                : page.mode === "replace" ? qsTr("%1, %2").arg(page.plan.eraseNode).arg(page.gb(page.plan.eraseSize)) : ""
            step: page.diskStep
        }
        Line {
            label: qsTr("Language")
            //: The language, then the name of a keyboard layout.
            title: qsTr("%1, %2 keyboard").arg(Language.current.name || "").arg(page.keyboardName)
            step: page.languageStep
        }
        Line {
            label: qsTr("Comes with")
            title: page.comesWith
            step: page.setupStep
        }
        Line {
            label: qsTr("After you sign in")
            title: page.later.length ? qsTr("%1, set up in the background").arg(page.later.join(", ")) : qsTr("Nothing more to set up")
            step: page.setupStep
        }
    }

    UI.Note {
        Layout.fillWidth: true
        text: qsTr("Takes about 10 minutes. Keep the PC plugged in.")
    }

    Item { Layout.fillHeight: true }
}
