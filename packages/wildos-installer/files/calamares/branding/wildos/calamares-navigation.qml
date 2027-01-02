/* Wild OS installer footer: a note on the left, the step's buttons on the
 * right. Leaving is in the sidebar ("Close the installer").
 *
 * Step indexes follow the sequence in settings.conf, as in the sidebar.
 * Your setup's screens are one Calamares step, so Continue and Back move
 * between them before leaving it (Installer.setupPages).
 */
import io.calamares.ui 1.0
import io.calamares.core 1.0
import WildOS.Installer
import WildOS.UI as UI

import QtQuick
import QtQuick.Layouts

Item {
    id: footer
    // Calamares takes the panel's height from here (see setDimension()).
    height: 76

    readonly property int current: ViewManager.currentStepIndex
    readonly property int keyboardStep: 0
    readonly property int licenceStep: 1
    readonly property int checksStep: 2
    readonly property int setupStep: 4
    readonly property int diskStep: 5
    readonly property int encryptionStep: 6
    readonly property int summaryStep: 7
    readonly property int installStep: 8
    readonly property bool installing: current === installStep
    readonly property bool atEnd: current > installStep

    Binding {
        target: Installer
        property: "exitQuickly"
        value: footer.current < footer.installStep
    }
    readonly property bool failed: Installer.finished ? Installer.finished.failed : false
    // The recovery key has to be saved or written down before leaving.
    property bool keyNeeded: false
    readonly property bool canLeave: !keyNeeded || Installer.keySaved
    onCurrentChanged: {
        keyNeeded = !!Global.value("wildosRecoveryAdded");
    }

    function goNext() {
        if (current === setupStep) {
            var pages = Installer.setupPages, i = pages.indexOf(Installer.setupPage);
            if (i >= 0 && i < pages.length - 1) {
                Installer.setupPage = pages[i + 1];
                return;
            }
        }
        // Here from Change on the overview, and nothing on the way back to it
        // depends on this page. The disk and its password do.
        if (current < diskStep && ViewManager.canReturnTo(summaryStep)) {
            ViewManager.jumpTo(summaryStep);
            return;
        }
        if (current === checksStep)
            Installer.setupPage = "ask";
        ViewManager.next();
    }
    function goBack() {
        if (current === setupStep) {
            var pages = Installer.setupPages, i = pages.indexOf(Installer.setupPage);
            if (i > 0) {
                Installer.setupPage = pages[i - 1];
                return;
            }
        }
        // Back from Where to install lands on the last Your setup screen.
        if (current === diskStep) {
            var all = Installer.setupPages;
            Installer.setupPage = all[all.length - 1];
        }
        ViewManager.back();
    }
    // An answer changed on the first screen can take away the screen that
    // was showing; never leave a screen that is no longer in the list.
    Connections {
        target: Installer
        function onSetupChanged() {
            if (Installer.setupPages.indexOf(Installer.setupPage) < 0)
                Installer.setupPage = "ask";
        }
    }

    // Nothing may change on the disk when the install can't finish.
    readonly property bool damagedStick: Installer.checks.some(c => c.id === "medium")

    // Whether Continue is allowed on this page.
    readonly property bool ready: ViewManager.nextEnabled
        && (current !== licenceStep || Installer.licenceAccepted)
        && (current !== encryptionStep || Installer.encryptionReady)
        && (current !== checksStep || (!Installer.checking && !damagedStick))
        && (current !== setupStep || Installer.setupPage !== "win" || !Installer.setupBlocked)

    readonly property string note: {
        switch (current) {
        case keyboardStep:
        case licenceStep:
            return qsTr("Nothing on this PC has changed yet.");
        case checksStep:
            if (damagedStick)
                return qsTr("Make a new USB stick to carry on.");
            return Installer.alongsideBlocked !== "" ? qsTr("You can still replace Windows without changing these.") : "";
        case setupStep:
            switch (Installer.setupPage) {
            case "win":
                return Installer.setupBlocked ? qsTr("Accept Microsoft's terms to set Windows up straight after install.")
                                              : qsTr("Later, this is in Settings under Windows apps.");
            case "game":
                return qsTr("Later, this is in Settings under Gaming.");
            case "apps":
                return qsTr("Later, these are in the Store.");
            }
            return "";
        case diskStep:
            return qsTr("Nothing changes on your disk until the last step.");
        case encryptionStep:
            return qsTr("You create your account after the restart.");
        case summaryStep:
            return qsTr("Nothing has changed yet.");
        case installStep:
            return qsTr("You can leave it running and come back.");
        }
        if (atEnd && !failed && !canLeave)
            return qsTr("Save the key or write it down to carry on.");
        return "";
    }

    Rectangle {
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        height: 1
        color: UI.Style.borderSubtle
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 40
        anchors.rightMargin: 40
        spacing: 10

        UI.Label {
            Layout.fillWidth: true
            text: footer.note
            size: 13
            // More lines where one is not enough; the footer has the height.
            wrapMode: Text.Wrap
            maximumLineCount: 3
            color: UI.Style.inkMuted
        }

        WButton {
            //: On a button, while the computer is being checked.
            text: Installer.checking ? qsTr("Checking") : qsTr("Check again")
            visible: footer.current === footer.checksStep
            enabled: !Installer.checking
            onClicked: Installer.runChecks()
        }

        WButton {
            text: qsTr("Back")
            visible: ViewManager.backAndNextVisible && footer.current > footer.keyboardStep && footer.current < footer.installStep
            // Calamares' welcome step (This PC) always refuses Back, because
            // it expects to be first.
            enabled: ViewManager.backEnabled || footer.current === footer.checksStep
            onClicked: footer.goBack()
        }

        WButton {
            primary: true
            text: ViewManager.nextIcon === "run-install" ? qsTr("Install") : qsTr("Continue")
            visible: ViewManager.backAndNextVisible && footer.current < footer.installStep
            enabled: footer.ready
            onClicked: footer.goNext()
        }

        // Greyed out while installing so people can see what comes next.
        WButton {
            primary: true
            text: qsTr("Restart now")
            visible: footer.installing
            enabled: false
        }

        WButton {
            primary: true
            text: qsTr("Restart now")
            visible: footer.atEnd && !footer.failed
            enabled: Installer.finished !== null && footer.canLeave
            onClicked: Installer.finished.doRestart(true)
        }

        WButton {
            text: qsTr("Start over")
            visible: footer.atEnd && footer.failed
            onClicked: Installer.startOver()
        }

        WButton {
            primary: true
            text: qsTr("Close the installer")
            visible: footer.atEnd && footer.failed
            onClicked: {
                Installer.finished.restartNowWanted = false;
                ViewManager.quit();
            }
        }
    }
}
