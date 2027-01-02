import QtQuick
import Qt.labs.folderlistmodel

import org.kde.coreaddons as KCoreAddons
import org.kde.plasma.plasma5support as P5Support
import org.kde.plasma.private.sessions
import WildOS.UI as UI

import "timer.js" as AutoTriggerTimer

// Wild OS power and sign-out screen, shown by ksmserver-logout-greeter on every
// screen. The signals, the context properties it reads (sdtype, maysd,
// canLogout, spdMethods, softwareUpdatePending, rebootToFirmwareSetup,
// rebootToBootLoaderMenu, screenGeometry) and the 30 second countdown follow
// Breeze's Logout.qml; only the look is Wild OS, drawn from the power menu in
// PowerMenu.dc.html at full-screen size.
Item {
    id: root

    width: screenGeometry.width
    height: screenGeometry.height

    signal logoutRequested()
    signal haltRequested()
    signal haltUpdateRequested()
    signal suspendRequested(int spdMethod)
    signal rebootRequested()
    signal rebootRequested2(int opt)
    signal rebootUpdateRequested()
    signal cancelRequested()
    signal lockScreenRequested()
    signal cancelSoftwareUpdateRequested()

    // The greeter reads this to choose between darkening and lightening the
    // blurred desktop behind the window, so it must stay a dark colour.
    property alias backgroundColor: scrim.color

    function sleepRequested(): void {
        root.suspendRequested(2);
    }

    function hibernateRequested(): void {
        root.suspendRequested(4);
    }

    property real timeout: 30
    property real remainingTime: root.timeout

    readonly property bool showAllOptions: sdtype === ShutdownType.ShutdownTypeDefault
    readonly property bool isReboot: sdtype === ShutdownType.ShutdownTypeReboot
    readonly property bool isHalt: sdtype === ShutdownType.ShutdownTypeHalt
    readonly property bool isLogout: !showAllOptions && !isReboot && !isHalt
    // Prepared by PackageKit to install at start-up, which takes signals of
    // its own.
    readonly property bool updatesPrepared: typeof softwareUpdatePending !== "undefined" && softwareUpdatePending
    // Or downloaded by Settings, to install on the way down (updates-at-restart).
    readonly property bool updatesPending: updatesPrepared || (waitingUpdates.status === FolderListModel.Ready && waitingUpdates.count > 0)

    // What happens when the countdown runs out: the action the screen was
    // opened for.
    function runCurrentAction(): void {
        if (root.isReboot) {
            root.updatesPrepared ? root.rebootUpdateRequested() : root.rebootRequested();
        } else if (root.isHalt) {
            root.updatesPrepared ? root.haltUpdateRequested() : root.haltRequested();
        } else {
            root.logoutRequested();
        }
    }

    readonly property string countdownText: {
        const n = Math.max(0, Math.ceil(root.remainingTime));
        if (root.isReboot) {
            if (root.updatesPending)
                return n === 1 ? qsTr("Installing updates and restarting in 1 second") : qsTr("Installing updates and restarting in %1 seconds").arg(n);
            return n === 1 ? qsTr("Restarting in 1 second") : qsTr("Restarting in %1 seconds").arg(n);
        }
        if (root.isHalt) {
            if (root.updatesPending)
                return n === 1 ? qsTr("Installing updates and shutting down in 1 second") : qsTr("Installing updates and shutting down in %1 seconds").arg(n);
            return n === 1 ? qsTr("Shutting down in 1 second") : qsTr("Shutting down in %1 seconds").arg(n);
        }
        return n === 1 ? qsTr("Signing out in 1 second") : qsTr("Signing out in %1 seconds").arg(n);
    }

    // Keyboard focus starts on the primary choice so Enter confirms it. If
    // that choice is unavailable here, the first one that is shown takes it.
    Component.onCompleted: Qt.callLater(() => {
        const primary = choices.buttons.find(b => b.visible && b.primary);
        const fallback = choices.buttons.find(b => b.visible);
        (primary ?? fallback ?? cancelButton).forceActiveFocus();
    })

    onRemainingTimeChanged: {
        if (remainingTime <= 0) {
            runCurrentAction();
        }
    }

    KCoreAddons.KUser {
        id: kuser
    }

    SessionsModel {
        id: sessionsModel
        includeUnusedSessions: false
    }

    SessionManagement {
        id: sessionManagement
    }

    // The power menu's sign-out screen offers Task Manager too, when it is
    // installed (Ctrl+Alt+Del has its own screen, wildos-system-dialogs). A
    // folder model filtered to the one desktop file is how QML can tell.
    FolderListModel {
        id: taskManagerEntry
        folder: "file:///usr/share/applications"
        nameFilters: ["org.wildos.taskmanager.desktop"]
        showDirs: false
    }

    FolderListModel {
        id: waitingUpdates
        folder: "file:///var/lib/wildos"
        nameFilters: ["updates-at-restart.json"]
        showDirs: false
    }

    // The update is told to stay out of this one first, as it would install
    // once everyone is signed out.
    property var skipping: null

    P5Support.DataSource {
        id: skipUpdates
        engine: "executable"
        onNewData: source => {
            disconnectSource(source);
            root.skipped();
        }
    }

    Timer {
        id: skippingLimit
        interval: 3000
        onTriggered: root.skipped()
    }

    function withoutUpdating(go: var): void {
        if (root.skipping) {
            return;
        }
        root.skipping = go;
        skippingLimit.start();
        skipUpdates.connectSource("systemctl --no-ask-password restart wildos-updates-skip.service");
    }

    function skipped(): void {
        const go = root.skipping;
        root.skipping = null;
        skippingLimit.stop();
        if (go) {
            go();
        }
    }

    // kstart starts it as an app, with launch feedback and the taskbar's
    // starting line, rather than as a bare command.
    P5Support.DataSource {
        id: runner
        engine: "executable"
        onNewData: source => disconnectSource(source)
    }

    // Ganger may first ask about unfinished jobs (before-leaving), once this
    // screen has gone, and then does the action itself. Whatever goes wrong
    // with asking, the action goes ahead within a second. The countdown never
    // asks: nobody may be there to answer.
    property var leaving: null

    P5Support.DataSource {
        id: beforeLeaving
        engine: "executable"
        onNewData: (source, data) => {
            disconnectSource(source);
            root.leave(data["exit code"] === 0);
        }
    }

    Timer {
        id: leavingLimit
        interval: 1000
        onTriggered: root.leave(false)
    }

    function askThenLeave(action: string, update: bool, go: var): void {
        if (root.leaving) {
            return;
        }
        root.leaving = go;
        leavingLimit.start();
        beforeLeaving.connectSource("/usr/libexec/wildos/before-leaving " + action + (update ? " update" : ""));
    }

    function leave(asking: bool): void {
        const go = root.leaving;
        if (!go) {
            return;
        }
        root.leaving = null;
        leavingLimit.stop();
        if (asking) {
            root.cancelRequested();
        } else {
            go();
        }
    }

    function openTaskManager(): void {
        runner.connectSource("kstart --application org.wildos.taskmanager");
        root.cancelRequested();
    }

    Timer {
        id: countDownTimer
        running: !root.showAllOptions
        repeat: true
        interval: 1000
        onTriggered: root.remainingTime--
        Component.onCompleted: {
            AutoTriggerTimer.addCancelAutoTriggerCallback(function () {
                countDownTimer.running = false;
            });
        }
    }

    Shortcut {
        sequence: "Escape"
        onActivated: root.cancelRequested()
    }

    Rectangle {
        id: scrim
        anchors.fill: parent
        // The page ground at partial strength. The greeter reads its
        // lightness to darken or lighten the blurred desktop behind, so in
        // light mode the screen turns pale and the dark ink reads.
        color: Qt.rgba(UI.Style.ground.r, UI.Style.ground.g, UI.Style.ground.b, UI.Style.dark ? 0.30 : 0.45)
        opacity: 0
        Component.onCompleted: opacity = 1

        Behavior on opacity {
            NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.cancelRequested()
    }

    Column {
        id: content

        anchors.centerIn: parent
        anchors.verticalCenterOffset: -24
        spacing: 0
        opacity: 0
        scale: UI.Style.scaleEnter

        // A screen too small even for the tighter boxes.
        readonly property real fit: Math.min(1, (root.width - 48) / Math.max(1, choices.width), (root.height - 48) / Math.max(1, height))
        transform: Scale {
            origin.x: content.width / 2
            origin.y: content.height / 2
            xScale: content.fit
            yScale: content.fit
        }

        // Fade and grow end together, as every Wild OS dialog arrives.
        ParallelAnimation {
            running: true
            NumberAnimation { target: content; property: "opacity"; to: 1; duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
            NumberAnimation { target: content; property: "scale"; to: 1; duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }

        UI.Avatar {
            anchors.horizontalCenter: parent.horizontalCenter
            size: 88
            ring: true
            shadow: true
            source: kuser.faceIconUrl
        }

        Item { width: 1; height: 18 }

        UI.Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: kuser.fullName.length > 0 ? kuser.fullName : kuser.loginName
            size: 18
            font.weight: UI.Style.weightSemiBold
        }

        Item { width: 1; height: 8 }

        // Kept in the layout when hidden so nothing jumps as it fades out.
        UI.Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: root.countdownText
            color: UI.Style.inkMuted
            size: 14
            opacity: countDownTimer.running ? 1 : 0
            visible: !root.showAllOptions

            Behavior on opacity {
                NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
            }
        }

        Item { width: 1; height: 32 }

        Row {
            id: choices

            anchors.horizontalCenter: parent.horizontalCenter
            spacing: compact ? 8 : 12

            // Eight boxes are wider than a 1024 pixel screen, and long words
            // make them wider still.
            readonly property var offered: buttons.filter(b => b.visible)
            readonly property bool compact: offered.reduce((sum, b) => sum + b.fullWidth + 12, 12) > root.width - 48
            readonly property real tallest: Math.max(...offered.map(b => b.implicitHeight))

            readonly property var buttons: [lockButton, switchUserButton, signOutButton, taskManagerButton, sleepButton, hibernateButton, restartButton, shutDownButton]

            function step(from: Item, delta: int): void {
                const shown = buttons.filter(b => b.visible);
                const i = shown.indexOf(from);
                if (i < 0 || shown.length === 0) {
                    return;
                }
                shown[(i + delta + shown.length) % shown.length].forceActiveFocus(delta < 0 ? Qt.BacktabFocusReason : Qt.TabFocusReason);
            }

            Choice {
                id: lockButton
                text: qsTr("Lock")
                iconName: "lock"
                visible: sessionManagement.canLock
                onClicked: root.lockScreenRequested()
                onNavigate: step => choices.step(lockButton, step)
            }

            Choice {
                id: switchUserButton
                text: qsTr("Switch user")
                iconName: "switch-user"
                visible: sessionManagement.canSwitchUser
                onClicked: {
                    sessionManagement.switchUser();
                    root.cancelRequested();
                }
                onNavigate: step => choices.step(switchUserButton, step)
            }

            Choice {
                id: signOutButton
                text: qsTr("Sign out")
                iconName: "sign-out"
                visible: canLogout
                primary: root.isLogout
                focus: root.isLogout
                onClicked: root.logoutRequested()
                onNavigate: step => choices.step(signOutButton, step)
            }

            Choice {
                id: taskManagerButton
                text: qsTr("Task Manager")
                iconName: "task-manager"
                visible: taskManagerEntry.status === FolderListModel.Ready && taskManagerEntry.count > 0
                onClicked: root.openTaskManager()
                onNavigate: step => choices.step(taskManagerButton, step)
            }

            // Separates leaving the session from the power choices, as the
            // divider does in Start's power menu.
            Item {
                width: choices.compact ? 4 : 12
                height: choices.tallest
                visible: (lockButton.visible || switchUserButton.visible || signOutButton.visible || taskManagerButton.visible)
                         && (sleepButton.visible || hibernateButton.visible || restartButton.visible || shutDownButton.visible)

                Rectangle {
                    anchors.centerIn: parent
                    width: 1
                    height: 64
                    color: UI.Style.borderMenu
                }
            }

            Choice {
                id: sleepButton
                text: qsTr("Sleep")
                iconName: "moon"
                visible: spdMethods.SuspendState
                onClicked: root.askThenLeave("sleep", false, () => root.sleepRequested())
                onNavigate: step => choices.step(sleepButton, step)
            }

            Choice {
                id: hibernateButton
                text: qsTr("Hibernate")
                iconName: "hibernate"
                visible: spdMethods.HibernateState
                onClicked: root.hibernateRequested()
                onNavigate: step => choices.step(hibernateButton, step)
            }

            Choice {
                id: restartButton
                text: root.updatesPending ? qsTr("Update and restart") : qsTr("Restart")
                iconName: "restart"
                visible: maysd
                primary: root.isReboot
                focus: root.isReboot
                onClicked: root.askThenLeave("restart", root.updatesPending, () => root.updatesPrepared ? root.rebootUpdateRequested() : root.rebootRequested())
                onNavigate: step => choices.step(restartButton, step)
            }

            Choice {
                id: shutDownButton
                text: root.updatesPending ? qsTr("Update and shut down") : qsTr("Shut down")
                iconName: "power"
                visible: maysd
                primary: root.isHalt || root.showAllOptions
                focus: root.isHalt || root.showAllOptions
                onClicked: root.askThenLeave("shutdown", root.updatesPending, () => root.updatesPrepared ? root.haltUpdateRequested() : root.haltRequested())
                onNavigate: step => choices.step(shutDownButton, step)
            }
        }

        Item { width: 1; height: notes.visible ? 20 : 0 }

        Column {
            id: notes

            anchors.horizontalCenter: parent.horizontalCenter
            width: Math.max(choices.width, 420)
            spacing: 6
            visible: otherUsers.visible || firmwareNote.visible || bootMenuNote.visible

            Note {
                id: otherUsers
                visible: sessionsModel.count > 1 && (!root.isLogout || root.showAllOptions)
                text: sessionsModel.count === 2
                      ? qsTr("Someone else is signed in. If you shut down or restart, they could lose unsaved work.")
                      : qsTr("%1 other people are signed in. If you shut down or restart, they could lose unsaved work.").arg(sessionsModel.count - 1)
            }

            Note {
                id: firmwareNote
                visible: rebootToFirmwareSetup
                text: qsTr("Your computer will open its firmware settings when it restarts.")
            }

            Note {
                id: bootMenuNote
                visible: rebootToBootLoaderMenu
                text: qsTr("Your computer will show the boot menu when it restarts.")
            }
        }

        Item { width: 1; height: 28 }

        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 8

            SecondaryButton {
                text: qsTr("Restart without updating")
                visible: root.updatesPending && maysd
                onClicked: root.withoutUpdating(() => root.askThenLeave("restart", false, () => root.rebootRequested()))
            }

            SecondaryButton {
                text: qsTr("Shut down without updating")
                visible: root.updatesPending && maysd
                onClicked: root.withoutUpdating(() => root.askThenLeave("shutdown", false, () => root.haltRequested()))
            }

            SecondaryButton {
                id: cancelButton
                text: qsTr("Cancel")
                onClicked: root.cancelRequested()
            }
        }
    }

    component Choice: PowerButton {
        compact: choices.compact
        height: choices.tallest
    }

    component Note: UI.Label {
        width: parent.width
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        color: UI.Style.inkMuted
        size: 12
    }

    // Typing on any of these stops the countdown, as on the big choices.
    component SecondaryButton: UI.Button {
        Rectangle {
            z: -2
            anchors.fill: parent
            radius: UI.Style.radiusSm
            color: UI.Style.contrast ? UI.Style.ground : UI.Style.dark ? Qt.tint(UI.Style.ground, UI.Style.surfaceTrack) : "#ffffff"
            border.width: 1
            border.color: UI.Style.dark ? UI.Style.borderOnWallpaperField : UI.Style.borderControl
        }

        Keys.onPressed: event => {
            AutoTriggerTimer.cancelAutoTrigger();
            if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                clicked();
                event.accepted = true;
            }
        }
    }
}
