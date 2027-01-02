/*
    SPDX-FileCopyrightText: 2012-2013 Eike Hein <hein@kde.org>
    SPDX-FileCopyrightText: 2024 Nate Graham <nate@kde.org>
    SPDX-FileCopyrightText: 2026 Wild OS <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later

    Wild OS fork of the Plasma 6.3.6 task manager's Task.qml. One app button
    from the Taskbar artboard (48 px square, 12 px corners, 34 px icon) with
    the four states of the LaunchStates artboard: the icon dips the moment it
    is pressed; a starting app gets a pale line that stretches and a faint
    glow; a running app a short pale line; the app in front an accent line
    and a soft highlight. Nothing bounces and nothing spins.
*/

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Effects
import WildOS.UI as UI

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.kirigami as Kirigami

Item {
    id: task

    required property var model
    required property int index
    required property Item tasksRoot

    readonly property var tasksModel: tasksRoot.tasksModel
    readonly property var backend: tasksRoot.backend

    // A pin whose app was uninstalled: Plasma keeps it, as a blank page
    // that only plays the error sound. It stays in the list, out of sight,
    // so putting the app back from the Store brings its pin back where it
    // was.
    readonly property bool orphaned: model.IsLauncher === true && String(model.AppId || "") === ""

    visible: !orphaned
    // Arriving: a new app's button grows and fades in (main.qml's add
    // transition). Buttons made as the taskbar loads, and an app's button
    // taking over from its starting button or pin, are simply there.
    property bool arriveQuietly: true
    // The icon last shown, for the button's leaving animation once the
    // model has already let go of it.
    property var lastIcon: null
    // Down the rail on the left or right, where the button narrows along
    // its height instead.
    readonly property bool named: tasksRoot.namesShown && !isLauncher
    // The part of the button the icon, its badges and its line belong to.
    readonly property real iconWidth: named ? Style.button : width
    width: Style.vertical ? Style.across : named ? tasksRoot.namedWidth : tasksRoot.buttonWidth
    height: Style.vertical ? tasksRoot.buttonWidth : Style.across

    activeFocusOnTab: !orphaned

    readonly property string launcherKey: String(model.LauncherUrlWithoutIcon || "")
    readonly property string appKey: String(model.AppId || "").replace(/\.desktop$/, "")
    readonly property var launchKeys: [launcherKey, appKey]
    // The desktop id in lower case, as wildos-launchd names its launches.
    readonly property string desktopKey: (appKey || launcherKey.replace(/^.*[\/:]/, "").replace(/\.desktop$/, "")).toLowerCase()

    readonly property bool isWindow: model.IsWindow === true
    readonly property bool isStartup: model.IsStartup === true
    readonly property bool isLauncher: model.IsLauncher === true
    readonly property bool isActive: model.IsActive === true
    readonly property bool demandsAttention: model.IsDemandingAttention === true
        || (smartLauncher !== null && smartLauncher.urgent)

    readonly property bool menuOpen: tasksRoot.menuTask === task
    readonly property bool hovered: hover.hovered
    readonly property bool pressed: leftTap.pressed || middleTap.pressed

    // KDE's animation speed set to instant (AnimationDurationFactor=0) is
    // reduced motion here: the dip, the stretch and the glow stop, while
    // the lines stay.
    readonly property bool reducedMotion: Kirigami.Units.longDuration <= 1

    // Set the moment this button starts its app, until a window turns up,
    // so the starting line shows straight away rather than once Plasma hears
    // of the launch. Also covers apps that never report that they started.
    property bool awaitingWindow: false
    readonly property int childCount: model.ChildCount ?? 0
    property int childCountAtLaunch: 0

    // Still opening as far as wildos-launchd knows, which outlasts KWin's
    // feedback when another window is clicked meanwhile.
    readonly property bool daemonStarting: !isWindow && tasksRoot.daemonStarting[desktopKey] === true

    // The Windows app on its way that this button stands for.
    readonly property var opening: isWindow ? null : tasksRoot.openingByKey[desktopKey] ?? null
    readonly property bool parked: opening !== null && opening.parked
    onParkedChanged: if (parked) arrived.restart()

    // The label shows by itself once the icon has landed.
    Timer {
        id: arrived
        interval: 430
        onTriggered: if (task.parked) nameTip.present(2200)
    }

    readonly property bool starting: isStartup || awaitingWindow || daemonStarting

    function startWaiting(): void {
        if (tasksRoot.startsQuietly(launchKeys)) {
            return;
        }
        childCountAtLaunch = childCount;
        awaitingWindow = true;
        awaitingTimer.restart();
    }

    property int lastChildCount: childCount
    onChildCountChanged: {
        if (awaitingWindow && isWindow && childCount > childCountAtLaunch) {
            awaitingWindow = false;
        }
        if (isWindow && childCount > lastChildCount) {
            tasksRoot.windowOpened([launcherKey, appKey, desktopKey]);
        }
        lastChildCount = childCount;
    }

    Timer {
        id: awaitingTimer
        interval: 10000
        onTriggered: task.awaitingWindow = false
    }

    Connections {
        target: task.tasksRoot
        // Another window of the app has a button of its own.
        function onAppShowedWindow(key: string): void {
            if (task.isWindow && key === task.desktopKey) {
                task.awaitingWindow = false;
            }
        }
        function onLaunchFinished(key: string): void {
            if (key === task.desktopKey) {
                task.awaitingWindow = false;
            }
        }
    }

    Accessible.role: Accessible.Button
    Accessible.name: model.display || ""
    Accessible.description: starting ? qsTr("Starting")
        : isLauncher ? qsTr("Open %1").arg(model.display || "")
        : model.IsGroupParent ? qsTr("%n windows", "", model.ChildCount)
        : isActive ? qsTr("In front") : qsTr("Running")
    Accessible.onPressAction: activate(0)

    function modelIndex(): var {
        return tasksModel.makeModelIndex(index);
    }

    // Left click, as on Windows: open a pinned app, bring a window forward,
    // or put the one in front away. Several windows take turns.
    function activate(modifiers: int): void {
        if (opening !== null) {
            // It is on its way already: a click brings it back up from
            // here, and never opens it twice.
            tasksRoot.raiseOpening(desktopKey);
            return;
        }
        const index = modelIndex();
        if (modifiers & Qt.ShiftModifier) {
            newInstance();
            return;
        }
        if (isLauncher) {
            tasksRoot.noteLaunch(launchKeys);
            startWaiting();
            tasksModel.requestActivate(index);
            return;
        }
        if (model.IsGroupParent) {
            const children = [];
            let lastUsed = null;
            let highestStacking = -1;
            for (let i = 0; i < tasksModel.rowCount(index); ++i) {
                const child = tasksModel.makeModelIndex(task.index, i);
                children.push(child);
                const stacking = tasksModel.data(child, tasksRoot.atm.StackingOrder);
                if (stacking > highestStacking) {
                    highestStacking = stacking;
                    lastUsed = child;
                }
            }
            const activeAt = children.findIndex(child => tasksModel.data(child, tasksRoot.atm.IsActive));
            if (activeAt < 0) {
                tasksModel.requestActivate(lastUsed);
            } else {
                tasksModel.requestActivate(children[(activeAt + 1) % children.length]);
            }
            return;
        }
        if (model.IsMinimized) {
            tasksModel.requestToggleMinimized(index);
            tasksModel.requestActivate(index);
        } else if (isActive && Plasmoid.configuration.minimizeActiveTaskOnClick) {
            tasksModel.requestToggleMinimized(index);
        } else {
            tasksModel.requestActivate(index);
        }
    }

    function newInstance(): void {
        if (isLauncher) {
            activate(0);
            return;
        }
        if (model.CanLaunchNewInstance === false) {
            tasksModel.requestActivate(modelIndex());
            return;
        }
        tasksRoot.noteLaunch(launchKeys);
        startWaiting();
        tasksModel.requestNewInstance(modelIndex());
    }

    // Unread counts and progress that apps publish for their launcher.
    property QtObject smartLauncher: null

    Component.onCompleted: {
        arriveQuietly = !tasksRoot.loaded || tasksRoot.launchedRecently(launchKeys);
        if (!isStartup) {
            const component = Qt.createComponent("org.kde.plasma.private.taskmanager", "SmartLauncherItem");
            if (component.status === Component.Ready) {
                smartLauncher = component.createObject(task);
                smartLauncher.launcherUrl = Qt.binding(() => task.model.LauncherUrlWithoutIcon);
            }
            component.destroy();
        }

        // Plasma can rebuild a pinned button while its app starts; the new
        // one keeps showing that the app is on its way.
        if (tasksRoot.loaded && isLauncher && tasksRoot.launchedRecently(launchKeys)) {
            startWaiting();
        }

        if (isWindow) {
            tasksRoot.windowOpened([launcherKey, appKey, desktopKey]);
            publishGeometry.start();
            updateAudioStreams();
        }
    }

    onIsWindowChanged: {
        if (isWindow) {
            awaitingWindow = false;
            tasksRoot.windowOpened([launcherKey, appKey, desktopKey]);
            publishGeometry.start();
            updateAudioStreams();
        }
    }

    onXChanged: publishGeometry.restart()
    onWidthChanged: publishGeometry.restart()
    onYChanged: if (Style.vertical) publishGeometry.restart()
    onHeightChanged: if (Style.vertical) publishGeometry.restart()

    Timer {
        id: publishGeometry
        interval: 250
        onTriggered: {
            if (task.isWindow) {
                task.tasksModel.requestPublishDelegateGeometry(task.modelIndex(), task.backend.globalRect(Style.spaced ? shape : task), task);
            }
        }
    }

    // What windows open out of and minimise into.
    readonly property Item shape: fill

    // The press dip from the LaunchStates keyframes, run on the press itself
    // so it never waits on the app or the model: down to 0.86 and back to
    // full size, 100 ms in all.
    onPressedChanged: {
        if (pressed) {
            nameTip.hideImmediately();
            tasksRoot.mutePreview(task);
            if (!reducedMotion) {
                dip.restart();
            }
        }
    }

    onHoveredChanged: tasksRoot.taskHovered(task, hovered)

    SequentialAnimation {
        id: dip
        NumberAnimation { target: icon; property: "scale"; to: Style.dipScale; duration: Style.dipDown; easing: UI.Style.easeOut }
        NumberAnimation { target: icon; property: "scale"; to: 1; duration: Style.dipUp; easing: UI.Style.easeOut }
    }

    Highlight {
        id: fill
        alone: task.tasksRoot.barAlone
        color: task.pressed ? Style.pressed
             : task.hovered || task.menuOpen || task.dropTarget ? (task.isActive ? Style.focusedHover : Style.hover)
             : task.demandsAttention ? Style.attention
             : task.isActive ? Style.focused
             : UI.BarStyle.surfaceHoverClear
        Behavior on color {
            ColorAnimation { duration: Style.hoverDuration }
        }
    }

    // The starting glow: a faint fill behind the icon that comes and goes
    // in step with the line's stretch.
    Highlight {
        id: glow
        alone: task.tasksRoot.barAlone
        color: Style.startingGlow
        opacity: 0
        visible: task.starting && !task.reducedMotion

        SequentialAnimation on opacity {
            running: glow.visible
            loops: Animation.Infinite
            NumberAnimation { from: 0; to: 1; duration: Style.startingCycle / 2; easing.type: Easing.InOutSine }
            NumberAnimation { from: 1; to: 0; duration: Style.startingCycle / 2; easing.type: Easing.InOutSine }
        }
    }

    // Above the button once the app is slower to open than usual.
    Loader {
        active: task.starting && task.visible && task.tasksRoot.loaded
        sourceComponent: StartingCard {
            button: task
            tasksRoot: task.tasksRoot
            desktopId: task.desktopKey
            appName: task.model.display || ""
            appIcon: task.model.decoration
        }
    }

    readonly property bool dropTarget: tasksRoot.dropHovered === task

    // A sheet of its own for the icon, so a badge's gap can be cut out of it
    // while the icon moves underneath.
    Item {
        id: plate
        width: task.iconWidth
        height: parent.height

        TaskIcon {
            id: icon
            button: plate
            source: task.model.decoration
            onSourceChanged: if (source) task.lastIcon = source
        }
    }

    WText {
        visible: task.named
        x: plate.width - Math.round(3 * Style.s)
        width: Math.max(0, task.width - x - Style.insetAlong - Math.round(8 * Style.s))
        height: parent.height
        text: task.windowName
    }

    // The window's title without the app's name at its end: the icon says
    // that, and it would take the room of what tells the windows apart.
    readonly property string windowName: {
        const title = String(model.display || "");
        const app = String(model.AppName || "");
        if (app.length === 0 || title.length <= app.length || !title.toLowerCase().endsWith(app.toLowerCase())) {
            return title;
        }
        const left = title.slice(0, -app.length);
        return /\s[\u2014\u2013-]\s*$/.test(left) ? left.replace(/\s+[\u2014\u2013-]\s*$/, "") || title : title;
    }

    // Badges hang on the middle of the icon's box, which is the same for
    // every app whatever shape its artwork is, and land on whole screen
    // pixels as the icon does. A narrow button on a full bar, and the line
    // under or beside the icon, push them inwards.
    component BadgeSpot: QtObject {
        required property real size
        required property real dx
        required property real dy
        // A longer count grows to the right from where a circle would start.
        required property real length
        readonly property real over: 1.5 * Style.s
        readonly property real right: Style.vertical && !Style.leftEdge
            ? Math.min(plate.width + over, plate.width - Style.markBottom - Style.markHeight - 1) : plate.width + over
        readonly property real bottom: Style.vertical
            ? task.height + over : task.height - Style.markBottom - Style.markHeight - 1
        // Beside a rail's line, or hanging off the button as far as above it.
        readonly property real left: Style.vertical && Style.leftEdge ? Style.markBottom + Style.markHeight + 1 : -over
        readonly property real x: snap(Math.max(left, Math.min(icon.x + icon.box / 2 + dx * Style.s - size / 2, right - length)), icon.origin.x)
        readonly property real y: snap(Math.max(-over, Math.min(icon.y + icon.box / 2 + dy * Style.s - size / 2, bottom - size)), icon.origin.y)

        // A half goes down: the box is an odd number of pixels, so its
        // middle is half a pixel past the button's.
        function snap(value: real, origin: real): real {
            return Math.ceil((origin + value) * icon.dpr - 0.51) / icon.dpr - origin;
        }
    }

    // The icon with a gap cut out around each badge, so the bar or the
    // highlight shows through whatever its colour. Taken from exactly the
    // icon's box, pixel for pixel, so nothing in it is softened. Drawing
    // without a graphics driver has no effects, and the icon stays whole.
    readonly property bool notched: (countBadge.visible || audioBadge.visible) && GraphicsInfo.api !== GraphicsInfo.Software

    component Notch: Rectangle {
        required property Item badge
        readonly property real gap: 1.5 * Style.s
        visible: badge.visible
        x: badge.x - icon.x - gap
        y: badge.y - icon.y - gap
        width: badge.width + 2 * gap
        height: badge.height + 2 * gap
        radius: height / 2
        antialiasing: true
    }

    // Made when a badge turns up: switched on later instead, the cut never
    // takes.
    Loader {
        x: icon.x
        y: icon.y
        width: icon.box
        height: icon.box
        active: task.notched
        sourceComponent: Item {
            readonly property size pixels: Qt.size(Math.round(icon.box * icon.dpr), Math.round(icon.box * icon.dpr))

            ShaderEffectSource {
                id: iconSheet
                anchors.fill: parent
                visible: false
                sourceItem: plate
                hideSource: true
                sourceRect: Qt.rect(icon.x, icon.y, icon.box, icon.box)
                textureSize: parent.pixels
            }

            Item {
                id: notches
                anchors.fill: parent
                visible: false
                layer.enabled: true
                layer.textureSize: parent.pixels

                Notch { badge: countBadge }
                Notch { badge: audioBadge }
            }

            MultiEffect {
                anchors.fill: parent
                source: iconSheet
                autoPaddingEnabled: false
                maskEnabled: true
                maskInverted: true
                maskSource: notches
                maskThresholdMin: 0.5
                maskSpreadAtMin: 1.0
            }
        }
    }

    // The line under the icon. Starting: a pale accent, stretching from 6 to
    // 22 px and back. Running: 6 px of the ink at 70%. In front: 18 px in the
    // accent. Progress that an app reports (a download, a copy) fills a
    // wider track in its place. On a rail on the left or right the line
    // stands upright on the screen edge side of the icon, so its length
    // runs down the button.
    readonly property real restingMarkWidth: starting ? Style.markWidth
        : isActive ? Style.markFocusedWidth : Style.markWidth

    Rectangle {
        id: mark
        visible: (task.isWindow || task.starting) && !progress.visible
        property real length: task.restingMarkWidth
        // Placed by x and y, not anchors: anchors switched over while the
        // bar moves between the bottom and a rail can hold on to both sides
        // and stretch the line across the button.
        x: !Style.vertical ? Math.round((plate.width - width) / 2)
            : Style.leftEdge ? Style.markBottom : parent.width - width - Style.markBottom
        y: Style.vertical ? Math.round((parent.height - height) / 2) : parent.height - height - Style.markBottom
        height: Style.vertical ? length : Style.markHeight
        radius: 2
        width: Style.vertical ? Style.markHeight : length
        color: task.starting ? Style.startingMark
             : task.demandsAttention ? Style.warning
             : task.isActive ? Style.accent : Style.mark
        Behavior on length {
            enabled: !stretch.running && !task.reducedMotion
            NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
        }
        Behavior on color {
            enabled: !task.reducedMotion
            ColorAnimation { duration: Style.hoverDuration }
        }
    }

    // The fill keyframes: widest and brightest 60% of the way through.
    SequentialAnimation {
        id: stretch
        running: task.starting && task.visible && !task.reducedMotion
        loops: Animation.Infinite
        onRunningChanged: {
            if (!running) {
                mark.opacity = 1;
                mark.length = Qt.binding(() => task.restingMarkWidth);
            }
        }
        ParallelAnimation {
            NumberAnimation { target: mark; property: "length"; from: Style.markWidth; to: Style.startingWidth; duration: Style.startingCycle * 0.6; easing.type: Easing.InOutSine }
            NumberAnimation { target: mark; property: "opacity"; from: 0.5; to: 1; duration: Style.startingCycle * 0.6; easing.type: Easing.InOutSine }
        }
        ParallelAnimation {
            NumberAnimation { target: mark; property: "length"; from: Style.startingWidth; to: Style.markWidth; duration: Style.startingCycle * 0.4; easing.type: Easing.InOutSine }
            NumberAnimation { target: mark; property: "opacity"; from: 1; to: 0.5; duration: Style.startingCycle * 0.4; easing.type: Easing.InOutSine }
        }
    }


    Item {
        id: progress
        visible: task.isWindow && task.smartLauncher !== null && task.smartLauncher.progressVisible
        // Upright on a rail, in the mark's place, filling from the top.
        // Placed by x and y, not anchors: anchors switched over while the
        // bar moves between the bottom and a rail can hold on to both sides
        // and stretch the line across the button.
        x: !Style.vertical ? Math.round((plate.width - width) / 2)
            : Style.leftEdge ? Style.markBottom : parent.width - width - Style.markBottom
        y: Style.vertical ? Math.round((parent.height - height) / 2) : parent.height - height - Style.markBottom
        width: Style.vertical ? Style.markHeight : Math.round(24 * Style.s)
        height: Style.vertical ? Math.round(24 * Style.s) : Style.markHeight

        readonly property real fraction: Math.max(0, Math.min(100, task.smartLauncher ? task.smartLauncher.progress : 0)) / 100

        Rectangle {
            anchors.fill: parent
            radius: 2
            color: Style.progressTrack
        }
        Rectangle {
            width: Style.vertical ? parent.width : parent.width * progress.fraction
            height: Style.vertical ? parent.height * progress.fraction : parent.height
            radius: 2
            color: Style.accent
        }
    }

    // An app's unread count, at the top right of its icon.
    Rectangle {
        id: countBadge
        visible: task.smartLauncher !== null && task.smartLauncher.countVisible && task.smartLauncher.count > 0
        readonly property int digits: countText.text.length
        // The sizes grow with the text when Settings makes that larger.
        readonly property real grow: Math.max(1, Style.textScale) * Style.s
        x: countSpot.x
        y: countSpot.y
        height: Math.round(16 * grow)
        width: digits > 2 ? Math.round(23 * grow) : digits > 1 ? Math.max(height, Math.round(17 * grow)) : height
        radius: height / 2
        color: Style.accent

        BadgeSpot {
            id: countSpot
            size: countBadge.height
            length: countBadge.width
            dx: 12
            dy: -11
        }

        Text {
            id: countText
            // Centred on the digits as drawn, measured large for the
            // fractions: a 1 sits to one side of its own width, and anchors
            // round to whole pixels, which shows in a circle this small.
            x: parent.width / 2 - (countDrawn.tightBoundingRect.x + countDrawn.tightBoundingRect.width / 2) / 16
            y: parent.height / 2 - baselineOffset - (countDrawn.tightBoundingRect.y + countDrawn.tightBoundingRect.height / 2) / 16
            text: !task.smartLauncher ? "" : task.smartLauncher.count > 99 ? "99+" : String(task.smartLauncher.count)
            color: Style.textOnAccent
            font.family: Style.fontFamily
            // 99+ is drawn at 9.5 px, which only a size in points can say.
            readonly property real size: (countBadge.digits > 2 ? 9.5 : 10) * Style.s * Style.textScale
            font.letterSpacing: Style.tracking(size) - (countBadge.digits > 2 ? 0.3 * Style.s : 0)
            font.pointSize: size * 72 / (Screen.logicalPixelDensity * 25.4)
            font.weight: UI.Style.weightSemiBold

            TextMetrics {
                id: countDrawn
                font.family: countText.font.family
                font.weight: countText.font.weight
                font.pointSize: countText.font.pointSize * 16
                text: countText.text
            }
        }
    }

    // Sound: a speaker at the top left of the icon of an app playing sound,
    // crossed out when it is muted. Clicking it mutes or unmutes the app. It
    // is out of the way of a click meant for the icon, which lands on the
    // middle or lower down, and of the count in the other top corner.
    property var audioStreams: []
    readonly property bool hasAudioStream: audioStreams.length > 0
    readonly property bool playingAudio: hasAudioStream && audioStreams.some(stream => !stream.corked)
    readonly property bool muted: hasAudioStream && audioStreams.every(stream => stream.muted)

    function updateAudioStreams(): void {
        const pa = tasksRoot.pulseAudio;
        if (!pa || !isWindow) {
            audioStreams = [];
            return;
        }
        // Apps behind a portal are matched by app id first, then by process,
        // then by name for apps that never matched a process.
        let streams = pa.streamsForAppId(appKey);
        if (!streams.length) {
            streams = pa.streamsForPid(model.AppPid);
            if (streams.length) {
                pa.registerPidMatch(model.AppName);
            } else if (!pa.hasPidMatch(model.AppName)) {
                streams = pa.streamsForAppName(model.AppName);
            }
        }
        // A browser's web apps share its process and so its streams; each
        // button gets only the streams its own windows play.
        processAudio = streams.length > 0;
        const mine = processAudio ? tasksRoot.ownsAudio(index, streams) : null;
        sharedAudio = mine !== null;
        audioStreams = mine ?? streams;
    }

    // Windows of the same process opening and closing, window titles and
    // media titles change who plays without the streams changing, so a
    // button whose process has sound looks again.
    property bool processAudio: false
    property bool sharedAudio: false
    readonly property int audioRevision: tasksRoot.modelRevision
    onAudioRevisionChanged: if (processAudio) audioRecheck.restart()
    Timer {
        id: audioRecheck
        interval: 300
        onTriggered: task.updateAudioStreams()
    }
    Timer {
        interval: 2000
        repeat: true
        running: task.sharedAudio
        onTriggered: task.updateAudioStreams()
    }

    function toggleMuted(): void {
        if (muted) {
            audioStreams.forEach(stream => stream.unmute());
        } else {
            audioStreams.forEach(stream => stream.mute());
        }
    }

    Connections {
        target: task.tasksRoot.pulseAudio
        ignoreUnknownSignals: true
        function onStreamsChanged(): void {
            task.updateAudioStreams();
        }
    }

    readonly property int pid: model.AppPid ?? 0
    onPidChanged: updateAudioStreams()

    Rectangle {
        id: audioBadge
        visible: task.playingAudio || task.muted
        // A count of 99+ on a button narrowed by a full bar reaches across
        // to this corner, and then the speaker waits just under it.
        readonly property bool crowded: countBadge.visible && countSpot.x < audioSpot.x + width + 1
        x: audioSpot.x
        y: crowded ? Math.min(countBadge.y + countBadge.height + 1, audioSpot.bottom - height) : audioSpot.y
        width: Math.round(16 * Style.s)
        height: width
        radius: width / 2
        color: audioMouse.containsMouse ? Style.badgeHover : Style.badge
        border.width: 1
        border.color: Style.badgeBorder
        z: 2

        Accessible.role: Accessible.Button
        Accessible.name: task.muted ? qsTr("Unmute %1").arg(task.model.display || "") : qsTr("Mute %1").arg(task.model.display || "")
        Accessible.onPressAction: task.toggleMuted()

        BadgeSpot {
            id: audioSpot
            size: audioBadge.width
            length: audioBadge.width
            dx: -12
            dy: -11
        }

        Glyph {
            anchors.centerIn: parent
            width: Math.round(11 * Style.s)
            height: width
            strokeWidth: 2.4
            path: task.muted ? "M4 9.5h4l5-4v13l-5-4H4zM16 9.5l5 5M21 9.5l-5 5"
                             : "M4 9.5h4l5-4v13l-5-4H4zM16.5 9a4.5 4.5 0 0 1 0 6"
        }

        MouseArea {
            id: audioMouse
            anchors.fill: parent
            anchors.margins: -Math.ceil(3 * Style.s)
            hoverEnabled: true
            onPressed: audioTip.hideImmediately()
            onClicked: task.toggleMuted()

            TaskbarTip {
                id: audioTip
                text: audioBadge.Accessible.name
            }
        }
    }

    // A running app shows its windows when pointed at; one that is not
    // running, or still starting, has nothing to show but its name, as on
    // Windows. Under the speaker badge, which has a label of its own.
    TaskbarTip {
        id: nameTip
        z: 1
        text: !task.isWindow && !task.menuOpen && task.tasksRoot.dragSource === null
            ? task.parked && task.opening.line ? task.opening.line : task.model.display || "" : ""
    }

    FocusRing {
        visible: task.activeFocus && Nav.keyboard
    }

    HoverHandler {
        id: hover
    }

    TapHandler {
        id: leftTap
        acceptedButtons: Qt.LeftButton
        gesturePolicy: TapHandler.ReleaseWithinBounds
        onTapped: (eventPoint, button) => task.activate(point.modifiers)
        // Holding a finger on an app opens its menu, as on a Windows tablet.
        onLongPressed: task.tasksRoot.showMenu(task, false)
    }

    TapHandler {
        id: middleTap
        acceptedButtons: Qt.MiddleButton
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
        gesturePolicy: TapHandler.ReleaseWithinBounds
        onTapped: task.newInstance()
    }

    // Windows opens the jump list when the right button comes up.
    TapHandler {
        acceptedButtons: Qt.RightButton
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
        gesturePolicy: TapHandler.ReleaseWithinBounds
        onTapped: task.tasksRoot.showMenu(task, false)
    }

    DragHandler {
        id: dragHandler
        target: null
        grabPermissions: PointerHandler.CanTakeOverFromHandlersOfDifferentType

        // Stops the panel taking the drag as a widget being dropped on it.
        function setInhibitDnd(value: bool): void {
            let item = task;
            while (item.parent) {
                item = item.parent;
                if (item.appletRequestsInhibitDnD !== undefined) {
                    item.appletRequestsInhibitDnD = value;
                }
            }
        }

        onActiveChanged: {
            const helper = task.tasksRoot.dragHelper;
            if (active) {
                icon.grabToImage(result => {
                    // grabToImage is asynchronous; the drag may be over already.
                    if (!dragHandler.active) {
                        return;
                    }
                    setInhibitDnd(true);
                    task.tasksRoot.dragSource = task;
                    helper.Drag.imageSource = result.url;
                    const mime = {
                        "text/x-orgkdeplasmataskmanager_taskurl": task.backend.tryDecodeApplicationsUrl(task.model.LauncherUrlWithoutIcon).toString()
                    };
                    // Pinned apps that are not running carry no window data.
                    if (task.model.MimeType && task.model.MimeData) {
                        mime[task.model.MimeType] = task.model.MimeData;
                        mime["application/x-orgkdeplasmataskmanager_taskbuttonitem"] = task.model.MimeData;
                    }
                    helper.Drag.mimeData = mime;
                    helper.Drag.active = dragHandler.active;
                });
            } else {
                setInhibitDnd(false);
                helper.Drag.active = false;
                helper.Drag.imageSource = "";
            }
        }
    }

    // The preview never has the keyboard itself, so while the keyboard is
    // in it the keys come here and are passed on.
    onActiveFocusChanged: {
        if (!activeFocus && tasksRoot.previewHasKeyboard(task)) {
            tasksRoot.hidePreview();
        }
    }

    // The arrows on a rail on the left or right: up and down move along it
    // (with Ctrl+Shift, the app moves), and the arrow pointing away from
    // the screen edge opens the preview, which opens on that side. False
    // for any other key, which the bar's own handling takes.
    function railKey(event: var): bool {
        const intoPreview = Style.leftEdge ? Qt.Key_Right : Qt.Key_Left;
        if (event.key === intoPreview) {
            if (isWindow) {
                Nav.keyboard = true;
                tasksRoot.keyboardPreview(task);
                event.accepted = true;
            } else {
                event.accepted = false;
            }
            return true;
        }
        if (event.key === Qt.Key_Left || event.key === Qt.Key_Right) {
            event.accepted = false;
            return true;
        }
        if (event.key === Qt.Key_Up || event.key === Qt.Key_Down) {
            Nav.keyboard = true;
            const step = event.key === Qt.Key_Up ? -1 : 1;
            if ((event.modifiers & Qt.ControlModifier) && (event.modifiers & Qt.ShiftModifier)) {
                tasksModel.move(index, index + step);
                tasksModel.syncLaunchers();
            } else {
                nextItemInFocusChain(step > 0)?.forceActiveFocus(Qt.TabFocusReason);
            }
            event.accepted = true;
            return true;
        }
        return false;
    }

    Keys.onPressed: event => {
        if (tasksRoot.previewKey(task, event.key)) {
            Nav.keyboard = true;
            event.accepted = true;
            return;
        }
        if (Style.vertical && railKey(event)) {
            return;
        }
        switch (event.key) {
        case Qt.Key_Up:
            if (isWindow) {
                Nav.keyboard = true;
                tasksRoot.keyboardPreview(task);
                event.accepted = true;
            } else {
                event.accepted = false;
            }
            break;
        case Qt.Key_Return:
        case Qt.Key_Enter:
        case Qt.Key_Space:
            Nav.keyboard = true;
            activate(event.modifiers);
            event.accepted = true;
            break;
        case Qt.Key_Menu:
            Nav.keyboard = true;
            tasksRoot.showMenu(task, true);
            event.accepted = true;
            break;
        case Qt.Key_Left:
        case Qt.Key_Right: {
            Nav.keyboard = true;
            const step = event.key === Qt.Key_Left ? -1 : 1;
            if ((event.modifiers & Qt.ControlModifier) && (event.modifiers & Qt.ShiftModifier)) {
                tasksModel.move(index, index + step);
                tasksModel.syncLaunchers();
            } else {
                nextItemInFocusChain(step > 0)?.forceActiveFocus(Qt.TabFocusReason);
            }
            event.accepted = true;
            break;
        }
        case Qt.Key_Tab:
        case Qt.Key_Backtab:
            Nav.keyboard = true;
            event.accepted = false;
            break;
        default:
            event.accepted = false;
        }
    }
}
