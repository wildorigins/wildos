/*
    SPDX-FileCopyrightText: 2012-2016 Eike Hein <hein@kde.org>
    SPDX-FileCopyrightText: 2026 Wild OS <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later

    Wild OS fork of the Plasma 6.3.6 task manager (org.kde.plasma.taskmanager).
    The task models and backend are Plasma's own C++ (org.kde.taskmanager and
    org.kde.plasma.private.taskmanager); the buttons, launch feedback, the
    right-click menu and the window previews are redrawn to the Wild OS
    Taskbar design, and the options Wild OS never shows (text labels,
    stripes, tooltips, activities) are gone.
*/

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.private.mpris as Mpris

import org.kde.taskmanager as TaskManager
import org.kde.plasma.private.taskmanager as TaskManagerApplet
import org.wildos.shell as WildOS

import "AudioOwners.js" as AudioOwners

PlasmoidItem {
    id: tasks

    readonly property bool shouldShrinkToZero: tasksModel.count === 0 && orphanLaunches.length === 0

    // The task being dragged to a new place, if any.
    property Item dragSource: null
    property Item menuTask: null
    readonly property Item dropHovered: dropArea.hoveredItem
    readonly property var atm: TaskManager.AbstractTasksModel

    // "Move to" another desktop, as Windows 11's Task View offers it, on
    // both of the taskbar's right-click menus whenever there is more than
    // one desktop. `find` gives the window (or the app's button) again when
    // the choice is made, as windows come and go while a menu is up.
    function moveToEntries(index: var, find: var): var {
        if (index === null || virtualDesktopInfo.numberOfDesktops < 2
                || tasksModel.data(index, atm.IsVirtualDesktopsChangeable) === false) {
            return [];
        }
        const on = (tasksModel.data(index, atm.VirtualDesktops) || []).map(String);
        const everywhere = tasksModel.data(index, atm.IsOnAllVirtualDesktops) === true;
        const ids = virtualDesktopInfo.desktopIds;
        const names = virtualDesktopInfo.desktopNames;
        const move = id => () => {
            const at = find();
            if (at !== null) {
                tasksModel.requestVirtualDesktops(at, [id]);
            }
        };
        const submenu = ids.map((id, i) => ({
            text: names[i] || qsTr("Desktop %1").arg(i + 1),
            enabled: everywhere || !(on.length === 1 && on[0] === String(id)),
            run: move(id)
        }));
        submenu.push({ separator: true }, { text: qsTr("New desktop"), icon: "plus", run: () => {
            const at = find();
            if (at !== null) {
                tasksModel.requestNewVirtualDesktop(at);
            }
        } });
        return [{ text: qsTr("Move to"), icon: "desktops", submenu: submenu }];
    }
    property alias taskRow: taskRow

    // Apps that were just started, by launcher URL and app id, with the time.
    // Plasma can rebuild a pinned button while its app starts, and the new
    // button uses this to keep showing the starting line.
    property var launches: ({})
    // Buttons made while the plasmoid first loads are not launches.
    property bool loaded: false

    preferredRepresentation: fullRepresentation

    Plasmoid.backgroundHints: PlasmaCore.Types.NoBackground
    Plasmoid.constraintHints: Plasmoid.CanFillArea

    // Pins whose app was uninstalled stay in the model but are not drawn
    // (Task.qml); they take no room, so they are not counted.
    property int modelRevision: 0
    readonly property int buttonCount: shownButtons.all + orphanLaunches.length
    readonly property var shownButtons: {
        modelRevision;
        let shown = 0;
        let running = 0;
        for (let i = 0; i < tasksModel.count; ++i) {
            const index = tasksModel.makeModelIndex(i);
            if (tasksModel.data(index, atm.IsLauncher) !== true) {
                shown++;
                running++;
            } else if (String(tasksModel.data(index, atm.AppId) || "") !== "") {
                shown++;
            }
        }
        return { all: shown, running: running };
    }

    Connections {
        target: tasksModel
        function onDataChanged(): void { tasks.modelRevision++; }
        function onRowsInserted(): void { tasks.modelRevision++; }
        function onRowsRemoved(): void { tasks.modelRevision++; }
        function onModelReset(): void { tasks.modelRevision++; }
    }

    function rowWidth(button: int): int {
        return buttonCount * button + Math.max(0, buttonCount - 1) * Style.gap;
    }

    // The buttons are 48 px wide while they fit. When more apps are open
    // than the taskbar has room for, the panel gives this widget less than
    // it asks for, down to the narrow row, and every button narrows by the
    // same amount to fit what it was given. A few pixels short is the panel
    // sharing out the spacers beside it, not a full bar, and the gap after
    // the last button has room for them (#912). On a rail on the left or right
    // the buttons run down it, so this is their height and the room is the
    // widget's height.
    readonly property int buttonWidth: {
        const room = (Style.vertical ? height : width) - Style.lead;
        if (buttonCount === 0 || room <= 0 || room >= rowWidth(Style.button) - Math.max(2, Style.gap)) {
            return Style.button;
        }
        const fit = Math.floor((room - (buttonCount - 1) * Style.gap) / buttonCount);
        return Math.max(Style.buttonNarrow, Math.min(Style.button, fit));
    }

    // With a button for every window, its name can stand beside the icon, as
    // on Windows. Pins keep to their icon, and a rail has no room for names.
    // On a full bar the names shorten first and then go, before any button
    // narrows.
    readonly property int namedButtons: WildOS.TaskbarStyle.windowNames && !Style.vertical ? shownButtons.running : 0
    readonly property real barNames: namedButtons * (Style.named - Style.button)
    readonly property int namedWidth: {
        const room = width - Style.lead;
        if (namedButtons === 0 || room <= 0) {
            return buttonWidth;
        }
        if (room >= rowWidth(Style.button) + barNames - Math.max(2, Style.gap)) {
            return Style.named;
        }
        const fit = Style.button + Math.floor((room - rowWidth(Style.button)) / namedButtons);
        return fit >= Style.namedNarrow ? Math.min(Style.named, fit) : buttonWidth;
    }
    readonly property bool namesShown: namedWidth > buttonWidth

    // For the panel, which ends the pill a set gap from the outer buttons and
    // says when the only one has the pill to itself.
    readonly property real barBefore: Style.lead
    readonly property real barAfter: (Style.vertical ? height - taskRow.height : width - taskRow.width) - Style.lead
    readonly property int barButtons: buttonCount
    property bool barAlone: false

    // A rail's panel lays widgets out top to bottom, so the column asks for
    // its height the way the row asks for its width, and fills the rail's
    // width as the row fills the bar's height.
    Layout.fillWidth: Style.vertical
    Layout.fillHeight: !Style.vertical
    Layout.minimumWidth: Style.vertical ? Style.across : shouldShrinkToZero ? 1 : Style.lead + rowWidth(Style.buttonNarrow)
    Layout.preferredWidth: Style.vertical ? -1 : shouldShrinkToZero ? 1 : Style.lead + rowWidth(Style.button) + barNames
    Layout.maximumWidth: Style.vertical ? Infinity : Layout.preferredWidth
    Layout.minimumHeight: Style.vertical ? (shouldShrinkToZero ? 1 : Style.lead + rowWidth(Style.buttonNarrow)) : Style.across
    Layout.preferredHeight: Style.vertical ? (shouldShrinkToZero ? 1 : Style.lead + rowWidth(Style.button)) : -1
    Layout.maximumHeight: Style.vertical ? Layout.preferredHeight : Infinity

    function noteLaunch(keys: var): void {
        const now = Date.now();
        const next = Object.assign({}, launches);
        keys.forEach(key => {
            if (key) {
                next[key] = now;
            }
        });
        launches = next;
        launchExpiry.restart();
        if (startsQuietly(keys)) {
            return;
        }
        keys.forEach(key => {
            if (key) {
                launchBegan(key);
            }
        });
    }

    function launchedRecently(keys: var): bool {
        const now = Date.now();
        return keys.some(key => key && launches[key] !== undefined && now - launches[key] < 15000);
    }

    // A window of the app turned up, so its start is over. Without this, a
    // pin that Plasma brings back when that window closes would take the
    // recent launch for one still on its way and pulse.
    function windowOpened(keys: var): void {
        const ids = keys.filter(key => key);
        ids.forEach(key => appShowedWindow(key));
        launchSucceeded(ids.map(key => desktopIdOf(key)));
        if (ids.some(key => launches[key] !== undefined)) {
            const next = Object.assign({}, launches);
            ids.forEach(key => delete next[key]);
            launches = next;
        }
        if (ids.some(key => daemonIds[key] === true && settled[key] !== true)) {
            const next = Object.assign({}, settled);
            ids.forEach(key => {
                if (daemonIds[key] === true) {
                    next[key] = true;
                }
            });
            settled = next;
        }
    }

    // What wildos-launchd is still opening, by lower-case desktop id. KWin's
    // launch feedback (Plasma's IsStartup) stops the moment another window
    // is activated, while the daemon keeps waiting for the app's window. The watcher lives in
    // wildos-shell's plugin; without it the taskbar runs on KWin alone.
    readonly property QtObject launchWatcher: {
        const component = Qt.createComponent("org.wildos.shell", "LaunchWatcher");
        if (component.status !== Component.Ready) {
            return null;
        }
        const watcher = component.createObject(tasks);
        component.destroy();
        return watcher;
    }
    readonly property var allDaemonLaunches: launchWatcher ? launchWatcher.launches : []
    readonly property var daemonIds: {
        const ids = {};
        allDaemonLaunches.forEach(launch => ids[launch.desktopId] = true);
        return ids;
    }
    // Launches the daemon still lists although the app has shown a window
    // since, under an id it did not recognise. They never count as starting.
    property var settled: ({})

    // The daemon ended a launch it was following: the window is there, under
    // whatever button it went to, or the app gave up. The button's own wait
    // ends with it.
    signal launchFinished(key: string)
    signal appShowedWindow(key: string)
    property var followed: ({})
    onAllDaemonLaunchesChanged: {
        const listed = {};
        const now = {};
        allDaemonLaunches.forEach(launch => {
            listed[launch.desktopId] = true;
            if (launch.confirmed) {
                now[launch.desktopId] = true;
            }
        });
        const ended = Object.keys(followed).filter(key => listed[key] !== true);
        followed = now;
        if (ended.length > 0) {
            // The daemon gives up on a window after 20 seconds; a launch it
            // ended sooner found one, which may be a splash screen no
            // button stands for.
            const now = Date.now();
            launchSucceeded(ended.filter(key => launchStarts[key] !== undefined && now - launchStarts[key] < 19500));
            launchEnded(ended);
            const next = Object.assign({}, launches);
            Object.keys(next).forEach(key => {
                if (ended.indexOf(desktopIdOf(key)) >= 0) {
                    delete next[key];
                }
            });
            launches = next;
            ended.forEach(key => launchFinished(key));
        }
    }

    // A launcher URL or app id as a lower-case desktop id, as the daemon
    // names its launches.
    function desktopIdOf(key: string): string {
        return String(key).replace(/^.*[\/:]/, "").replace(/\.desktop$/, "").toLowerCase();
    }

    onDaemonIdsChanged: {
        const next = {};
        let dropped = false;
        Object.keys(settled).forEach(key => {
            if (daemonIds[key] === true) {
                next[key] = true;
            } else {
                dropped = true;
            }
        });
        if (dropped) {
            settled = next;
        }
    }
    readonly property var daemonLaunches: allDaemonLaunches.filter(launch => settled[launch.desktopId] !== true)
    readonly property var daemonStarting: {
        const ids = {};
        daemonLaunches.forEach(launch => ids[launch.desktopId] = true);
        openings.forEach(opening => ids[opening.desktopId] = true);
        return ids;
    }

    // The Windows apps on their way, which KWin shows in the middle of the
    // screen or, once sent there, waits with on the taskbar.
    readonly property QtObject openingWatcher: {
        const component = Qt.createComponent("org.wildos.shell", "OpeningWatcher");
        if (component.status !== Component.Ready) {
            return null;
        }
        const watcher = component.createObject(tasks);
        component.destroy();
        return watcher;
    }
    readonly property var openings: openingWatcher ? openingWatcher.openings : []
    // By desktop id; of two starts of one app, the one that waits here.
    readonly property var openingByKey: {
        const byKey = {};
        openings.forEach(opening => {
            if (byKey[opening.desktopId] === undefined || opening.parked) {
                byKey[opening.desktopId] = opening;
            }
        });
        return byKey;
    }
    onOpeningsChanged: reportOpenings()

    function raiseOpening(key: string): void {
        const opening = openingByKey[key];
        if (opening && opening.parked) {
            openingWatcher.raise(opening.launch);
        }
    }

    // Tells KWin where each one's button is, once the row has settled. A
    // button that stands for the app's open windows is not where it waits.
    function reportOpenings(): void {
        if (openings.length > 0) {
            openingPlaces.restart();
        }
    }

    Timer {
        id: openingPlaces
        interval: 60
        onTriggered: {
            const buttons = {};
            for (let i = 0; i < taskRepeater.count; ++i) {
                const task = taskRepeater.itemAt(i) as Task;
                if (task && task.visible && !task.isWindow) {
                    buttons[task.desktopKey] = task;
                }
            }
            for (let i = 0; i < orphanRepeater.count; ++i) {
                const task = orphanRepeater.itemAt(i) as StartingTask;
                if (task) {
                    buttons[task.desktopKey] = task;
                }
            }
            tasks.openings.forEach(opening => {
                const button = buttons[opening.desktopId];
                if (button) {
                    tasks.openingWatcher.button(opening.launch, tasks.backend.globalRect(button));
                }
            });
        }
    }

    // Launches no button stands for any more; they get a starting button of
    // their own at the end of the row (or column).
    readonly property var orphanLaunches: {
        const shown = {};
        for (let i = 0; i < taskRepeater.count; ++i) {
            const task = taskRepeater.itemAt(i) as Task;
            if (task) {
                shown[task.desktopKey] = task.isWindow ? "window" : "button";
            }
        }
        const found = daemonLaunches.filter(launch => !shown[launch.desktopId]);
        openings.forEach(opening => {
            // One that waits here while the app has another window open gets
            // a button of its own to wait on.
            const button = shown[opening.desktopId];
            if ((!button || (button === "window" && opening.parked)) && !found.some(launch => launch.desktopId === opening.desktopId)) {
                found.push({ desktopId: opening.desktopId, name: opening.name, icon: opening.icon });
            }
        });
        // The same list again would make every button anew, in the middle
        // of its animation.
        const same = found.length === orphanCache.list.length
            && found.every((launch, i) => launch.desktopId === orphanCache.list[i].desktopId);
        if (!same) {
            orphanCache.list = found;
        }
        return orphanCache.list;
    }
    readonly property var orphanCache: ({ list: [] })

    // When each launch still on its way began, by lower-case desktop id,
    // for the Starting card's wait and for learning how long each app
    // takes to show a window (LaunchTimes in org.wildos.shell).
    property var launchStarts: ({})
    // When a window of each app last appeared. A button that Plasma marks
    // as starting a moment after its window is up is not a new launch.
    property var lastOpened: ({})
    readonly property int longestLaunch: 65000

    // Capture and others that say they have no start to show get no line,
    // glow or card for one.
    function startsQuietly(keys: var): bool {
        return launchWatcher !== null && keys.some(key => key && launchWatcher.startsQuietly(key));
    }

    // Returns when the launch began, noting it if it is new.
    function launchBegan(key: string): double {
        const id = desktopIdOf(key);
        const now = Date.now();
        if (id.length === 0 || startsQuietly([key])) {
            return now;
        }
        if (launchStarts[id] !== undefined && now - launchStarts[id] < longestLaunch) {
            return launchStarts[id];
        }
        if (lastOpened[id] !== undefined && now - lastOpened[id] < 3000) {
            return now;
        }
        const next = {};
        Object.keys(launchStarts).forEach(other => {
            if (now - launchStarts[other] < longestLaunch) {
                next[other] = launchStarts[other];
            }
        });
        next[id] = now;
        launchStarts = next;
        return now;
    }

    function launchSucceeded(ids: var): void {
        const now = Date.now();
        ids.forEach(id => {
            lastOpened[id] = now;
            if (launchStarts[id] !== undefined && WildOS.LaunchTimes) {
                WildOS.LaunchTimes.record(id, now - launchStarts[id]);
            }
        });
        launchEnded(ids);
    }

    function launchEnded(ids: var): void {
        if (!ids.some(id => launchStarts[id] !== undefined)) {
            return;
        }
        const next = Object.assign({}, launchStarts);
        ids.forEach(id => delete next[id]);
        launchStarts = next;
    }

    function startingDelay(id: string): int {
        return WildOS.LaunchTimes ? WildOS.LaunchTimes.delayFor(id) : 4000;
    }

    // One card per app, however many of its buttons are starting at once
    // (a pin and Plasma's own starting button, for a moment).
    property var cardOwners: ({})
    function claimCard(id: string, owner: QtObject): bool {
        if (cardOwners[id] && cardOwners[id] !== owner) {
            return false;
        }
        cardOwners[id] = owner;
        return true;
    }
    function releaseCard(id: string, owner: QtObject): void {
        if (cardOwners[id] === owner) {
            delete cardOwners[id];
        }
    }

    Timer {
        id: launchExpiry
        interval: 15500
        onTriggered: tasks.launches = ({})
    }

    onDragSourceChanged: {
        if (dragSource === null) {
            tasksModel.syncLaunchers();
        } else {
            hidePreview();
        }
    }

    // Window previews: they open after a short rest on a running app, follow
    // the pointer from app to app while up, and close a moment after it has
    // left both the buttons and the preview, so crossing the gap between
    // them does not close it.
    WindowPreview {
        id: windowPreview
        tasksRoot: tasks

        onHoveredChanged: {
            if (hovered) {
                previewCloseTimer.stop();
            } else {
                previewCloseTimer.restart();
            }
        }
    }

    property Item previewPending: null
    // A button just clicked keeps its preview away until the pointer leaves
    // it, as on Windows.
    property Item previewMuted: null

    function taskHovered(task: Item, hovered: bool): void {
        if (!hovered) {
            if (previewMuted === task) {
                previewMuted = null;
            }
            if (previewPending === task) {
                previewPending = null;
                previewOpenTimer.stop();
            }
            previewCloseTimer.restart();
            return;
        }
        const wanted = (task as Task).isWindow && previewMuted !== task && menuTask === null && dragSource === null;
        if (!wanted) {
            previewOpenTimer.stop();
            previewCloseTimer.restart();
            return;
        }
        previewCloseTimer.stop();
        if (windowPreview.visible) {
            windowPreview.task = task;
            return;
        }
        previewPending = task;
        previewOpenTimer.restart();
    }

    function hidePreview(): void {
        previewOpenTimer.stop();
        previewCloseTimer.stop();
        previewPending = null;
        windowPreview.shown = false;
        windowPreview.currentIndex = -1;
    }

    // The up arrow on a running app's button opens its preview for the
    // keyboard, on the window nearest the button: the first picture, or
    // the last title of a list. On a rail it is the arrow pointing away
    // from the screen edge, and the preview starts at its first window.
    function keyboardPreview(task: Item): void {
        if (!(task as Task).isWindow || menuTask !== null || dragSource !== null) {
            return;
        }
        previewOpenTimer.stop();
        previewCloseTimer.stop();
        previewPending = null;
        windowPreview.task = task;
        windowPreview.shown = true;
        windowPreview.currentIndex = windowPreview.listMode && !Style.vertical ? windowPreview.windowCount - 1 : 0;
    }

    function previewHasKeyboard(task: Item): bool {
        return windowPreview.visible && windowPreview.task === task && windowPreview.currentIndex >= 0;
    }

    function previewKey(task: Item, key: int): bool {
        return previewHasKeyboard(task) && windowPreview.keyPressed(key);
    }

    function mutePreview(task: Item): void {
        previewMuted = task;
        hidePreview();
    }

    Timer {
        id: previewOpenTimer
        interval: 400
        onTriggered: {
            const task = tasks.previewPending as Task;
            tasks.previewPending = null;
            if (task && task.hovered && task.isWindow) {
                windowPreview.task = task;
                windowPreview.shown = true;
            }
        }
    }

    Timer {
        id: previewCloseTimer
        interval: 300
        onTriggered: {
            // A preview the keyboard opened stays until the keyboard
            // leaves it, wherever the pointer happens to be.
            const task = windowPreview.task as Task;
            if (!windowPreview.hovered && !(task && task.hovered) && windowPreview.currentIndex < 0) {
                tasks.hidePreview();
            }
        }
    }

    readonly property TaskManager.TasksModel tasksModel: TaskManager.TasksModel {
        id: tasksModel

        virtualDesktop: virtualDesktopInfo.currentDesktop
        screenGeometry: Plasmoid.containment.screenGeometry
        activity: activityInfo.currentActivity

        filterByVirtualDesktop: Plasmoid.configuration.showOnlyCurrentDesktop
        filterByScreen: false
        filterByActivity: true

        // As the stock icons-only task manager: a pinned app's button turns
        // into its window's button in the same place, and windows of one app
        // share a button, unless Settings gives each window its own.
        hideActivatedLaunchers: true
        sortMode: TaskManager.TasksModel.SortManual
        launchInPlace: true
        separateLaunchers: true
        groupMode: WildOS.TaskbarStyle.separateWindows ? TaskManager.TasksModel.GroupDisabled : TaskManager.TasksModel.GroupApplications
        groupInline: false
        groupingWindowTasksThreshold: -1

        onLauncherListChanged: {
            Plasmoid.configuration.launchers = launcherList;
            Pins.share(launcherList);
        }
        onGroupingAppIdBlacklistChanged: {
            Plasmoid.configuration.groupingAppIdBlacklist = groupingAppIdBlacklist;
        }
        onGroupingLauncherUrlBlacklistChanged: {
            Plasmoid.configuration.groupingLauncherUrlBlacklist = groupingLauncherUrlBlacklist;
        }

        Component.onCompleted: {
            launcherList = Pins.launchers ?? tasks.mendLaunchers(Plasmoid.configuration.launchers);
            groupingAppIdBlacklist = Plasmoid.configuration.groupingAppIdBlacklist;
            groupingLauncherUrlBlacklist = Plasmoid.configuration.groupingLauncherUrlBlacklist;

            // Only hook up the view once the churn above is done.
            taskRepeater.model = tasksModel;
            Qt.callLater(() => tasks.loaded = true);
        }
    }

    readonly property TaskManagerApplet.Backend backend: TaskManagerApplet.Backend {
        id: backend
        // Only the window previews ask for it: pointing at one shows that
        // window full size and fades the others.
        highlightWindows: true

        onAddLauncher: url => tasks.addLauncher(url)
    }

    TaskManager.VirtualDesktopInfo {
        id: virtualDesktopInfo
    }

    TaskManager.ActivityInfo {
        id: activityInfo
    }

    readonly property Mpris.Mpris2Model mpris2Source: Mpris.Mpris2Model {}

    // Per-app sound streams, for the speaker on apps playing sound. Loaded
    // on its own so a system without the sound plugin still gets a taskbar.
    readonly property QtObject pulseAudio: pulseAudioLoader.item
    Loader {
        id: pulseAudioLoader
        active: Plasmoid.configuration.indicateAudioStreams
        Component.onCompleted: setSource("PulseAudio.qml", { backend: tasks.backend })
    }

    function windowTitles(at: int): var {
        const index = tasksModel.makeModelIndex(at);
        if (tasksModel.data(index, atm.IsGroupParent) !== true) {
            return [String(tasksModel.data(index, Qt.DisplayRole) || "")];
        }
        const titles = [];
        for (let i = 0; i < tasksModel.rowCount(index); ++i) {
            titles.push(String(tasksModel.data(tasksModel.makeModelIndex(at, i), Qt.DisplayRole) || ""));
        }
        return titles;
    }

    function windowIds(at: int): var {
        return Array.from(tasksModel.data(tasksModel.makeModelIndex(at), atm.WinIdList) ?? [], String);
    }

    // Each stream remembers the window that was active when it started:
    // with a browser and its web apps in one process, that is how the
    // speaker finds the window playing.
    Connections {
        target: tasks.pulseAudio
        ignoreUnknownSignals: true
        function onStreamStarted(stream: var): void {
            const ids = tasksModel.data(tasksModel.activeTask, atm.WinIdList) ?? [];
            if (ids.length > 0) {
                stream.startedIn = stream.startedIn.concat([String(ids[0])]).slice(-8);
            }
        }
    }

    // Of `streams`, the ones that belong to the button at row `at`, when
    // other buttons share its process (a browser and its web apps); null
    // when no other button does.
    function ownsAudio(at: int, streams: var): var {
        const pid = tasksModel.data(tasksModel.makeModelIndex(at), atm.AppPid) ?? 0;
        if (pid <= 0 || streams.length === 0) {
            return null;
        }
        const buttons = [];
        const media = [];
        for (let i = 0; i < tasksModel.count; ++i) {
            const index = tasksModel.makeModelIndex(i);
            if (tasksModel.data(index, atm.IsWindow) !== true || (tasksModel.data(index, atm.AppPid) ?? 0) !== pid) {
                continue;
            }
            buttons.push({
                id: i,
                appId: String(tasksModel.data(index, atm.AppId) || ""),
                titles: windowTitles(i),
                windows: windowIds(i),
            });
            const player = mpris2Source.playerForLauncherUrl(tasksModel.data(index, atm.LauncherUrlWithoutIcon), pid);
            if (player && player.track) {
                media.push(player.track);
            }
        }
        if (buttons.length <= 1) {
            return null;
        }
        const owners = AudioOwners.owners(buttons, streams.map(stream => ({ name: stream.name, startedIn: stream.startedIn })), media);
        return streams.filter((stream, i) => owners[i].indexOf(at) >= 0);
    }

    Connections {
        target: Pins

        function onLaunchersChanged(): void {
            if (JSON.stringify(Pins.launchers) !== JSON.stringify(tasksModel.launcherList)) {
                tasksModel.launcherList = Pins.launchers;
            }
        }
    }

    Connections {
        target: Plasmoid.configuration

        function onLaunchersChanged(): void {
            tasksModel.launcherList = tasks.mendLaunchers(Plasmoid.configuration.launchers);
        }
        function onGroupingAppIdBlacklistChanged(): void {
            tasksModel.groupingAppIdBlacklist = Plasmoid.configuration.groupingAppIdBlacklist;
        }
        function onGroupingLauncherUrlBlacklistChanged(): void {
            tasksModel.groupingLauncherUrlBlacklist = Plasmoid.configuration.groupingLauncherUrlBlacklist;
        }
    }

    // Window geometry for the wildos_springs effect, which flies a window
    // into its taskbar button and out of it again.
    function publishIconGeometries(): void {
        publishButtons();
        for (let i = 0; i < taskRepeater.count; ++i) {
            const task = taskRepeater.itemAt(i) as Task;
            if (task && !task.model.IsLauncher && !task.model.IsStartup) {
                tasksModel.requestPublishDelegateGeometry(tasksModel.makeModelIndex(task.index),
                    backend.globalRect(Style.spaced ? task.shape : task), task);
            }
        }
    }

    // An app that opens has no window on the taskbar yet, so the effect is
    // told beforehand where each button is and where a new one would go.
    function publishButtons(): void {
        const places = {};
        let last = null;
        for (let i = 0; i < taskRepeater.count; ++i) {
            const task = taskRepeater.itemAt(i) as Task;
            if (!task || !task.visible) {
                continue;
            }
            last = backend.globalRect(task);
            if (task.desktopKey && !places[task.desktopKey]) {
                places[task.desktopKey] = last;
            }
        }
        if (last) {
            places[""] = Style.vertical ? Qt.rect(last.x, last.y + last.height + Style.gap, last.width, last.height)
                : Qt.rect(last.x + last.width + Style.gap, last.y, last.width, last.height);
        }
        WildOS.Springs.setButtons(Screen.name, places);
    }

    Timer {
        id: iconGeometryTimer
        interval: 500
        onTriggered: tasks.publishIconGeometries()
    }

    Connections {
        target: Plasmoid
        function onLocationChanged(): void {
            iconGeometryTimer.restart();
        }
    }

    Connections {
        target: Plasmoid.containment
        function onScreenGeometryChanged(): void {
            iconGeometryTimer.restart();
        }
    }

    // Carries the drag image and data while a button is dragged.
    Item {
        id: dragHelper

        Drag.dragType: Drag.Automatic
        Drag.supportedActions: Qt.CopyAction | Qt.MoveAction | Qt.LinkAction
        Drag.onDragFinished: dropAction => {
            tasks.dragSource = null;
        }
    }
    property alias dragHelper: dragHelper

    DropArea {
        id: dropArea
        anchors.fill: parent

        property Item hoveredItem: null

        onEntered: event => {
            if (event.formats.indexOf("text/x-plasmoidservicename") >= 0) {
                event.accepted = false;
            }
        }

        onPositionChanged: event => {
            const point = mapToItem(taskRow, event.x, event.y);
            // Only the position along the bar counts, so the drop works
            // across the bar's whole thickness.
            const above = (Style.vertical
                ? taskRow.childAt(Math.min(Math.max(point.x, 1), taskRow.width - 1), point.y)
                : taskRow.childAt(point.x, Math.min(Math.max(point.y, 1), taskRow.height - 1))) as Task;
            if (!above) {
                hoveredItem = null;
                activationTimer.stop();
                return;
            }
            if (tasks.dragSource) {
                if (tasks.dragSource !== above && tasks.dragSource.index !== above.index) {
                    tasksModel.move(tasks.dragSource.index, above.index);
                }
            } else if (hoveredItem !== above) {
                // Dragging a file over an app brings its window forward, so the
                // file can be dropped into it, as on Windows.
                hoveredItem = above;
                activationTimer.restart();
            }
        }

        onExited: {
            hoveredItem = null;
            activationTimer.stop();
        }

        onDropped: event => {
            if (event.formats.indexOf("application/x-orgkdeplasmataskmanager_taskbuttonitem") >= 0
                    || event.formats.indexOf("text/x-plasmoidservicename") >= 0) {
                event.accepted = false;
                return;
            }
            if (!event.hasUrls) {
                return;
            }
            const urls = event.urls;
            // Apps dropped on the taskbar are pinned; files dropped on an app
            // open in it.
            if (urls.every(url => backend.isApplication(url))) {
                urls.forEach(url => tasks.addLauncher(url));
                return;
            }
            if (hoveredItem) {
                tasksModel.requestOpenUrls((hoveredItem as Task).modelIndex(), urls);
            }
        }

        Timer {
            id: activationTimer
            interval: 250
            onTriggered: {
                const task = dropArea.hoveredItem as Task;
                if (task && !task.model.IsLauncher && !task.model.IsStartup) {
                    tasksModel.requestActivate(task.modelIndex());
                }
            }
        }
    }

    HoverHandler {
        onPointChanged: Nav.keyboard = false
    }

    // A row along the bar, or a column down a rail on the left or right.
    Grid {
        id: taskRow
        x: Style.vertical ? Math.round((parent.width - width) / 2) : Style.lead
        y: Style.vertical ? Style.lead : Math.round((parent.height - height) / 2)
        rows: Style.vertical ? -1 : 1
        columns: Style.vertical ? 1 : -1
        height: Style.vertical ? implicitHeight : Style.across
        width: Style.vertical ? Style.across : implicitWidth
        spacing: Style.gap

        move: Transition {
            NumberAnimation {
                properties: Style.vertical ? "y" : "x"
                duration: UI.Style.motionNormal
                easing: UI.Style.easeOut
            }
        }

        // A new app's button grows from the middle and fades in while the
        // others make room, as on Windows.
        add: Transition {
            NumberAnimation {
                property: "opacity"
                from: (ViewTransition.item as Task)?.arriveQuietly ?? true ? 1 : 0
                to: 1
                duration: UI.Style.motionNormal
                easing: UI.Style.easeOut
            }
            NumberAnimation {
                property: "scale"
                from: (ViewTransition.item as Task)?.arriveQuietly ?? true ? 1 : 0.5
                to: 1
                duration: UI.Style.motionNormal
                easing: UI.Style.easeOut
            }
        }

        onWidthChanged: iconGeometryTimer.restart()
        onHeightChanged: if (Style.vertical) iconGeometryTimer.restart()

        Repeater {
            id: taskRepeater

            delegate: Task {
                tasksRoot: tasks
            }

            // A closed app's button shrinks and fades where it was while
            // the others close the gap. The button itself is already gone,
            // so a copy of its icon does it.
            onItemRemoved: (index, item) => {
                const task = item as Task;
                if (!tasks.loaded || !task || !task.visible || !task.lastIcon) {
                    return;
                }
                const at = task.mapToItem(taskRow.parent, 0, 0);
                const copy = leavingIcon.createObject(taskRow.parent, {
                    x: at.x,
                    y: at.y,
                    width: task.iconWidth,
                    height: task.height,
                    source: task.lastIcon
                });
                copy.gone.connect(() => copy.destroy());
                copy.leave();
            }
        }

        Repeater {
            id: orphanRepeater
            model: tasks.orphanLaunches

            delegate: StartingTask {
                tasksRoot: tasks
            }
        }
    }

    Component {
        id: leavingIcon

        Item {
            id: leaving
            property var source
            // Not "left": every Item has that already, as an anchor.
            signal gone()

            // Started by whoever waits for gone: with animations off it is
            // over at once.
            function leave(): void {
                fade.start();
            }

            // Only a picture: the button of the app's window is under it when
            // a pin makes way for that, and gets every click.
            enabled: false

            TaskIcon {
                button: leaving
                source: leaving.source
            }

            ParallelAnimation {
                id: fade
                NumberAnimation { target: leaving; property: "scale"; to: 0.5; duration: UI.Style.motionFast; easing.type: UI.Style.easeExit }
                NumberAnimation { target: leaving; property: "opacity"; to: 0; duration: UI.Style.motionFast; easing.type: UI.Style.easeExit }
                onFinished: {
                    leaving.visible = false;
                    leaving.gone();
                }
            }
        }
    }

    readonly property bool supportsLaunchers: true

    // Start's Pin to taskbar once wrote "applications:applications:<app>"
    // for apps picked from search or the pinned grid, which Plasma cannot
    // resolve: a blank button that only plays the error sound. Pins of
    // desktop shortcuts also used to keep the shortcut's file: URL, which
    // broke when the shortcut was deleted. They are turned into stable
    // applications: pins (or dropped when the shortcut is gone) where they
    // are read, and the mended list is saved back.
    function mendLaunchers(launchers: var): var {
        const mended = [];
        Array.from(launchers ?? []).forEach(launcher => {
            let url = String(launcher).replace(/^(applications:)+/, "applications:");
            if (url.startsWith("file:") || url.startsWith("/")) {
                url = UI.System.taskbarLauncher(url);
                if (!url) {
                    return;
                }
            } else if (url.startsWith("applications:")) {
                // One of Wild OS's own may have taken over from this app.
                url = UI.System.taskbarLauncher(url);
            }
            if (!mended.includes(url)) {
                mended.push(url);
            }
        });
        return mended;
    }

    function hasLauncher(url: url): bool {
        return tasksModel.launcherPosition(url) !== -1;
    }

    function addLauncher(url: url): void {
        if (Plasmoid.immutability !== PlasmaCore.Types.SystemImmutable) {
            const launcher = UI.System.taskbarLauncher(String(url));
            if (launcher.length > 0) {
                tasksModel.requestAddLauncher(launcher);
            }
        }
    }

    function removeLauncher(url: url): void {
        if (Plasmoid.immutability !== PlasmaCore.Types.SystemImmutable) {
            tasksModel.requestRemoveLauncher(url);
        }
    }

    // Called by the shell for Meta+1 to Meta+9.
    function activateTaskAtIndex(index: var): void {
        if (typeof index !== "number" || index < 0) {
            return;
        }
        const apps = [];
        for (let i = 0; i < taskRepeater.count; ++i) {
            const task = taskRepeater.itemAt(i) as Task;
            // Pins of uninstalled apps stay in the model but are hidden
            // (Task.qml); Meta+1..9 count only the buttons that are shown.
            if (!task || !task.visible) {
                continue;
            }
            // The number is the app's, however many buttons its windows have.
            const app = WildOS.TaskbarStyle.separateWindows && task.desktopKey
                ? apps.find(other => other[0].desktopKey === task.desktopKey) : undefined;
            if (app) {
                app.push(task);
            } else {
                apps.push([task]);
            }
        }
        const windows = apps[index];
        if (!windows) {
            return;
        }
        // Several windows take turns, from the one used last.
        const front = windows.findIndex(task => task.isActive);
        if (windows.length === 1) {
            windows[0].activate(0);
        } else if (front >= 0) {
            windows[(front + 1) % windows.length].activate(0);
        } else {
            windows.reduce((last, task) => (task.model.StackingOrder ?? -1) > (last.model.StackingOrder ?? -1) ? task : last).activate(0);
        }
    }

    readonly property Component menuComponent: Qt.createComponent("TaskMenu.qml")

    function showMenu(task: Item, fromKeyboard: bool): void {
        if (menuComponent.status !== Component.Ready) {
            console.warn("Wild OS taskbar menu:", menuComponent.errorString());
            return;
        }
        const menu = menuComponent.createObject(task, {
            task: task,
            tasksRoot: tasks,
            keyboard: fromKeyboard
        });
        hidePreview();
        menuTask = task;
        menu.closed.connect(() => {
            if (tasks.menuTask === task) {
                tasks.menuTask = null;
            }
        });
        menu.show();
    }

    readonly property Component windowMenuComponent: Qt.createComponent("WindowMenu.qml")

    function showWindowMenu(task: Item, winId: string, title: string, icon: var, fromKeyboard: bool): void {
        if (windowMenuComponent.status !== Component.Ready) {
            console.warn("Wild OS taskbar window menu:", windowMenuComponent.errorString());
            return;
        }
        const menu = windowMenuComponent.createObject(task, {
            task: task,
            tasksRoot: tasks,
            winId: winId,
            windowTitle: title,
            windowIcon: icon,
            keyboard: fromKeyboard
        });
        hidePreview();
        if (!menu.show()) {
            menu.destroy();
            return;
        }
        menuTask = task;
        menu.closed.connect(() => {
            if (tasks.menuTask === task) {
                tasks.menuTask = null;
            }
        });
    }
}
