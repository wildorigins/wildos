pragma ComponentBehavior: Bound

import QtQuick
import QtCore
import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.private.kicker as Kicker
import org.kde.plasma.private.sessions as Sessions
import org.kde.coreaddons as KCoreAddons
import org.wildos.shell as WildOS
import WildOS.UI as UI
import "code/helpers.js" as Helpers

PlasmoidItem {
    id: start

    property string query: ""

    // Set before opening to start at All apps rather than the pinned apps.
    property bool openAtAllApps: false

    // Set before opening when Search is asked for: Start opens with the caret
    // in its search box.
    property bool openAtSearch: false
    // Emitted when a Search button or Win+S asks for the search box while
    // Start is already open, so it takes the keyboard again.
    signal searchRequested()

    // KWin's hot corners and touchpad gestures ask for the app list through
    // plasmashell. Each screen's taskbar may have a Start; only the one on
    // the screen they name answers.
    Connections {
        target: WildOS.ShellRequests
        function onAllAppsRequested(x: int, y: int): void {
            const screen = Plasmoid.containment ? Plasmoid.containment.screenGeometry : null;
            if (!screen || x < screen.x || y < screen.y || x >= screen.x + screen.width || y >= screen.y + screen.height) {
                return;
            }
            if (start.expanded) {
                start.expanded = false;
            } else {
                start.openAtAllApps = true;
                start.expanded = true;
            }
        }
    }

    // Set by the Start button: an item in the panel whose centre is the centre
    // of the screen, or the button's own with the taskbar aligned left or on
    // the left or right edge. The popup is anchored to it.
    property Item popupAnchor: null

    // Settings aligns the taskbar left by switching off the spacer before
    // Start (the last spacer on the bar is fixed either way, so it has to be
    // that one).
    function taskbarLeftAligned(): bool {
        const applets = Plasmoid.containment ? Plasmoid.containment.applets : [];
        let spacer = null;
        for (let i = 0; i < applets.length; i++) {
            if (applets[i].pluginName === "org.kde.plasma.panelspacer") {
                spacer = applets[i];
            } else if (applets[i].pluginName === "org.wildos.start") {
                break;
            }
        }
        return spacer !== null && spacer.configuration !== undefined && spacer.configuration.expanding === false;
    }

    readonly property string homeUrl: StandardPaths.writableLocation(StandardPaths.HomeLocation).toString()
    readonly property string homePath: homeUrl.replace(/^file:\/\//, "")

    readonly property Kicker.RootModel rootModel: Kicker.RootModel {
        id: kickerRoot

        autoPopulate: false
        appletInterface: start

        appNameFormat: 0
        flat: true
        sorted: true
        showSeparators: false
        showTopLevelItems: false
        showAllApps: true
        showAllAppsCategorized: false
        showRecentApps: false
        showRecentDocs: false
        showPowerSession: false
        showFavoritesPlaceholder: false

        onRefreshed: start.appsModel = kickerRoot.modelForRow(0)

        Component.onCompleted: {
            kickerRoot.favoritesModel.initForClient("org.wildos.start.favorites.instance-" + Plasmoid.id);
            // The default pins are copied once. After that the activity
            // manager owns them, so unpinning a default sticks.
            const defaults = Array.from(Plasmoid.configuration.favorites);
            const notYet = [];
            if (!Plasmoid.configuration.favoritesPortedToKAstats) {
                if (kickerRoot.favoritesModel.count < 1) {
                    kickerRoot.favoritesModel.portOldFavorites(defaults);
                }
                Plasmoid.configuration.favoritesPortedToKAstats = true;
            } else {
                // Defaults added since this account's pins were made are
                // pinned once. Accounts from before the list was kept had
                // every pin in Helpers.pinsBeforeOffice.
                let offered = Array.from(Plasmoid.configuration.pinsOffered);
                if (offered.length === 0) {
                    offered = Helpers.pinsBeforeOffice;
                }
                for (const id of defaults) {
                    const before = Helpers.takesOverPin[id];
                    if (before && !offered.includes(id)) {
                        if (UI.System.taskbarLauncher("applications:" + before) !== "applications:" + id) {
                            notYet.push(id);
                            continue;
                        }
                        start.replaceInFolders(before, id);
                        const pins = start.pinIds();
                        const place = Math.max(pins.indexOf(before), pins.indexOf("applications:" + before));
                        if (place >= 0) {
                            kickerRoot.favoritesModel.removeFavorite(pins[place]);
                            if (!kickerRoot.favoritesModel.isFavorite(id)) {
                                kickerRoot.favoritesModel.addFavorite(id, place);
                            }
                        }
                        continue;
                    }
                    if (!offered.includes(id) && !Helpers.newAccountPins.includes(id) && !kickerRoot.favoritesModel.isFavorite(id)) {
                        const old = Helpers.replacesPin[id];
                        const pins = start.pinIds();
                        let place = old ? pins.indexOf(old) : -1;
                        if (old && place < 0) {
                            place = pins.indexOf("applications:" + old);
                        }
                        if (place >= 0) {
                            kickerRoot.favoritesModel.removeFavorite(old);
                            kickerRoot.favoritesModel.addFavorite(id, place);
                        } else {
                            kickerRoot.favoritesModel.addFavorite(id);
                        }
                    }
                }
            }
            Plasmoid.configuration.pinsOffered = defaults.filter(id => !notYet.includes(id));
            kickerRoot.refresh();
        }
    }

    // A swap waits until its new app is in the list: a launcher Flatpak has
    // only just put in place reaches the app list a moment later.
    function applyPinSwaps(): void {
        const swaps = Array.from(Plasmoid.configuration.pinSwaps ?? []);
        if (swaps.length === 0) {
            return;
        }
        const favourites = kickerRoot.favoritesModel;
        const waiting = [];
        for (const swap of swaps) {
            const parts = swap.split("=");
            const from = parts[0] ?? "";
            const to = parts[1] ?? "";
            if (from.length === 0 || to.length === 0 || favourites.isFavorite(to)) {
                continue;
            }
            // The pins load a moment after Start; until then the swap waits.
            if (start.pinIndex.count === 0) {
                waiting.push(swap);
                continue;
            }
            const place = favouriteIndex(from);
            if (place < 0) {
                continue;
            }
            if (appRow(to) < 0) {
                waiting.push(swap);
                continue;
            }
            favourites.removeFavorite(start.pinIds()[place]);
            favourites.addFavorite(to, place);
        }
        if (waiting.length !== swaps.length) {
            Plasmoid.configuration.pinSwaps = waiting;
        }
    }

    readonly property var pinSwaps: Plasmoid.configuration.pinSwaps
    onPinSwapsChanged: Qt.callLater(applyPinSwaps)

    // The app last pinned from Start's menus, until the pinned grid has
    // brought its row into view.
    property string justPinned: ""

    // Folders of pinned apps, made by dropping one app on another as on
    // Windows 11. Each is { id, name, apps }; the apps stay pinned, so the
    // rest of Wild OS still sees them as pinned to Start.
    property var pinFolders: {
        try {
            const list = JSON.parse(Plasmoid.configuration.pinFolders || "[]");
            return Array.isArray(list) ? list.filter(f => f && Array.isArray(f.apps)) : [];
        } catch (e) {
            return [];
        }
    }

    // A folder left with one app is no folder any more, as on Windows.
    function setPinFolders(list: var): void {
        const kept = list.filter(f => f.apps.length > 1);
        const text = JSON.stringify(kept);
        if (text !== Plasmoid.configuration.pinFolders) {
            Plasmoid.configuration.pinFolders = text;
        }
    }

    // The app at `to` has taken over from the one at `from`.
    function replaceInFolders(from: string, to: string): void {
        const old = [from, "applications:" + from];
        setPinFolders(pinFolders.map(f => Object.assign({}, f, { apps: f.apps.map(id => old.includes(id) ? to : id).filter((id, i, all) => all.indexOf(id) === i) })));
    }

    // Apps chosen with Hide from Start, by launcher name. All apps still has
    // them, under Hidden at its end, so any can come back.
    readonly property var hiddenApps: Array.from(Plasmoid.configuration.hiddenApps ?? [])

    function isHidden(favoriteId: string): bool {
        return hiddenApps.includes(Helpers.storageId(favoriteId));
    }

    function setHidden(favoriteId: string, hide: bool): void {
        const id = Helpers.storageId(favoriteId);
        const others = hiddenApps.filter(app => app !== id);
        if (hide && rootModel.favoritesModel.isFavorite(favoriteId)) {
            rootModel.favoritesModel.removeFavorite(favoriteId);
        }
        Plasmoid.configuration.hiddenApps = hide ? others.concat(id) : others;
    }

    // Row 0 of the root model is the flat, sorted list of every app because
    // categories and the favourites placeholder are switched off above.
    property var appsModel: null

    // Search uses only runners that read this computer: installed apps,
    // System Settings pages, the Baloo file index, recent documents and
    // places. Web shortcuts, the calculator (which can download exchange
    // rates) and every other runner are left out on purpose.
    readonly property Kicker.RunnerModel runnerModel: Kicker.RunnerModel {
        appletInterface: start
        favoritesModel: start.rootModel.favoritesModel
        mergeResults: true
        runners: ["krunner_services", "krunner_systemsettings", "baloosearch", "krunner_recentdocuments", "krunner_placesrunner"]
        query: start.query
        onRequestUpdateQuery: newQuery => start.query = newQuery
    }

    // The search of Settings itself, which knows every page. It comes with
    // Settings and is loaded at the first search; without it, search has
    // the pages in helpers.js.
    property var pageSearch: null
    property bool pageSearchTried: false
    function settingsPages(text: string): var {
        if (!pageSearchTried) {
            pageSearchTried = true;
            const component = Qt.createComponent("file:///usr/share/wildos/settings/PageSearch.qml");
            if (component.status === Component.Ready) {
                pageSearch = component.createObject(start);
            } else {
                console.warn(component.errorString());
            }
        }
        return pageSearch ? pageSearch.find(text) : [];
    }
    readonly property var missingPages: pageSearch ? pageSearch.missing : ["windowsapp"]
    // Settings from before answers has no titles to give.
    function pageTitle(page: string): string {
        return pageSearch && pageSearch.title ? pageSearch.title(page) : "";
    }

    readonly property Kicker.RecentUsageModel recentModel: Kicker.RecentUsageModel {
        shownItems: Kicker.RecentUsageModel.OnlyDocs
        favoritesModel: start.rootModel.favoritesModel
    }

    // What Start shows of it: files that are still there, opened without
    // KDE's blocking error box.
    readonly property WildOS.ExistingFiles recentFiles: WildOS.ExistingFiles {
        sourceModel: start.recentModel
    }

    readonly property Sessions.SessionManagement session: Sessions.SessionManagement {}

    readonly property KCoreAddons.KUser user: KCoreAddons.KUser {}

    readonly property Instantiator appIndex: Instantiator {
        model: start.appsModel
        delegate: QtObject {
            required property var model
            readonly property string favoriteId: model.favoriteId ?? ""
            readonly property string url: String(model.url ?? "")
        }
        onObjectAdded: start.appsRevision++
        onObjectRemoved: start.appsRevision++
    }

    // Each pin's id, row by row. The favourites model's own list of ids
    // (favorites) comes back empty in this Plasma, so a pin's place is read
    // from its rows instead.
    readonly property Instantiator pinIndex: Instantiator {
        model: start.rootModel.favoritesModel
        delegate: QtObject {
            required property var model
            readonly property string favoriteId: model.favoriteId ?? ""
        }
        onObjectAdded: {
            if (start.pinSwaps.length > 0) {
                Qt.callLater(start.applyPinSwaps);
            }
        }
    }
    function pinIds(): var {
        const ids = [];
        for (let i = 0; i < start.pinIndex.count; i++) {
            const entry = start.pinIndex.objectAt(i);
            ids.push(entry ? entry.favoriteId : "");
        }
        return ids;
    }

    // Bumped whenever the installed apps change, so bindings that ask "is
    // this app installed" re-evaluate.
    property int appsRevision: 0
    onAppsRevisionChanged: {
        if (pinSwaps.length > 0) {
            Qt.callLater(applyPinSwaps);
        }
    }
    readonly property bool hasWildSettings: appsRevision >= 0 && appRow("org.wildos.settings.desktop") >= 0
    readonly property bool hasHelp: appsRevision >= 0 && appRow("org.wildos.help.desktop") >= 0
    readonly property bool hasStore: appsRevision >= 0 && (appRow("org.wildos.store.desktop") >= 0 || appRow("org.kde.discover.desktop") >= 0)

    readonly property WildOS.CommandSource executable: WildOS.CommandSource {
        onNewData: sourceName => disconnectSource(sourceName)
    }

    // An installed update waiting for the PC to start again: the power
    // menus then say Update and shut down and Update and restart, as
    // Windows' do (#286). Asked as Start opens or the pointer comes to its
    // button, and every few minutes for Win+X.
    property bool updateWaiting: false
    readonly property string updatePower: "/usr/libexec/wildos/update-power"

    readonly property WildOS.CommandSource updateCheck: WildOS.CommandSource {
        onNewData: (sourceName, data) => {
            if (data["exit code"] === 0) {
                start.updateWaiting = String(data.stdout).trim() === "yes";
            }
            disconnectSource(sourceName);
        }
    }

    function checkUpdateWaiting(): void {
        if (updateCheck.connectedSources.length === 0) {
            updateCheck.connectSource(updatePower + " waiting");
        }
    }

    Timer {
        interval: 300000
        running: true
        repeat: true
        triggeredOnStart: true
        onTriggered: start.checkUpdateWaiting()
    }

    onExpandedChanged: if (expanded) {
        checkUpdateWaiting();
        readFileNames();
    }

    // File name extensions, as chosen in Files' View menu or at first
    // start. Read each time Start opens, never written here.
    property bool showExtensions: false
    readonly property Settings filesView: Settings {
        location: StandardPaths.writableLocation(StandardPaths.GenericConfigLocation) + "/wildosfilesrc"
        category: "View"
    }

    function readFileNames(): void {
        filesView.sync();
        showExtensions = String(filesView.value("ShowExtensions", false)) === "true";
    }

    // Ganger may first ask about unfinished jobs (before-leaving). It then
    // does the action itself. Whatever goes wrong with asking, the action
    // goes ahead within a second.
    property var leaving: null

    readonly property WildOS.CommandSource beforeLeaving: WildOS.CommandSource {
        onNewData: (sourceName, data) => {
            disconnectSource(sourceName);
            start.leave(data["exit code"] === 0);
        }
    }

    Timer {
        id: leavingLimit
        interval: 1000
        onTriggered: start.leave(false)
    }

    function askThenLeave(action: string, update: bool, go: var): void {
        if (leaving) {
            return;
        }
        leaving = go;
        leavingLimit.start();
        beforeLeaving.connectSource("/usr/libexec/wildos/before-leaving " + action + (update ? " update" : ""));
    }

    function leave(asking: bool): void {
        const go = leaving;
        if (!go) {
            return;
        }
        leaving = null;
        leavingLimit.stop();
        beforeLeaving.connectedSources = [];
        if (asking) {
            start.close();
        } else {
            go();
        }
    }

    // Plain Shut down and Restart stay Plasma's; with an update waiting the
    // helper also tells an update prepared for start-up which to do.
    function shutDown(): void {
        const update = updateWaiting;
        askThenLeave("shutdown", update, () => {
            if (update) {
                executable.connectSource(updatePower + " shutdown");
            } else {
                session.requestShutdown(Sessions.SessionManagement.ConfirmationMode.Skip);
            }
        });
    }

    function restart(): void {
        const update = updateWaiting;
        askThenLeave("restart", update, () => {
            if (update) {
                executable.connectSource(updatePower + " restart");
            } else {
                session.requestReboot(Sessions.SessionManagement.ConfirmationMode.Skip);
            }
        });
    }

    function sleep(): void {
        askThenLeave("sleep", false, () => session.suspend());
    }

    function close(): void {
        start.expanded = false;
    }

    // Win+S (KWin's org.wildos.windowkeys) and the Search buttons open
    // Start's search box with the caret in it, ready to type in.
    function openSearch(): void {
        if (start.expanded) {
            start.searchRequested();
        } else {
            start.openAtSearch = true;
            start.expanded = true;
        }
    }

    function appRow(desktopId: string): int {
        for (let i = 0; i < start.appIndex.count; i++) {
            const entry = start.appIndex.objectAt(i);
            if (entry && entry.favoriteId === desktopId) {
                return i;
            }
        }
        return -1;
    }

    // Launches an installed app by desktop file id through Kicker, so it is
    // started the same way as from the app list, with usage stats recorded.
    function launchApp(desktopId: string, fallbackUrl: string): void {
        const row = appRow(desktopId);
        if (row >= 0) {
            start.appsModel.trigger(row, "", null);
        } else if (fallbackUrl.length > 0) {
            Qt.openUrlExternally(fallbackUrl);
        }
        start.close();
    }

    // The Run box (Win+R) lives in wildos-session; its program hands the
    // request to it and ends.
    function openRun(): void {
        executable.connectSource("wildos-rundialog");
        start.close();
    }

    function openSettings(): void {
        if (hasWildSettings) {
            launchApp("org.wildos.settings.desktop", "");
        } else {
            settingsMissing();
        }
    }

    // Settings ships with Wild OS; if it has gone, say so rather than open
    // KDE's own settings, which Wild OS never shows.
    function settingsMissing(): void {
        executable.connectSource("notify-send -a 'Wild OS' -i preferences-system " + Helpers.shellQuote(qsTr("Settings is missing"))
            + " " + Helpers.shellQuote(qsTr("Reinstall it from the Store to change this.")));
        start.close();
    }

    // Opens a page of the Wild OS Settings app. Kicker cannot pass arguments,
    // so Settings is started with --page by the shell's launcher, which asks
    // KWin for an activation token first. With Settings already open the
    // token goes along to the open window, which then comes to the front;
    // started through kstart it had none and stayed behind (#351). Returns
    // false when the app is missing so callers can say so.
    function openSettingsPage(page: string): bool {
        const row = appRow("org.wildos.settings.desktop");
        if (row < 0) {
            return false;
        }
        if (page.length === 0) {
            start.appsModel.trigger(row, "", null);
        } else {
            WildOS.AppLauncher.start(start.fullRepresentationItem ?? start, "org.wildos.settings", ["wildos-settings", "--page", page]);
        }
        start.close();
        return true;
    }

    // A tool from Helpers.wildosTools. Start goes first, so that the app
    // that was in front is there again to be pasted into.
    function openTool(tool: string): void {
        start.close();
        if (tool === "clipboard") {
            executable.connectSource("wildos-clipboard --from-start");
        } else if (tool === "capture") {
            executable.connectSource("wildos-screenshot");
        }
    }

    function openAccountSettings(): void {
        if (!openSettingsPage("accounts")) {
            settingsMissing();
        }
    }

    function canUninstall(favoriteId: string): bool {
        if (favoriteId.length === 0 || Helpers.isCoreApp(favoriteId)) {
            return false;
        }
        return isHomeApp(favoriteId) || isWindowsApp(favoriteId) || Helpers.isOwnApp(favoriteId) || hasStore;
    }

    // A Windows app in Windows mode: Windows uninstalls it, through
    // Settings > Installed apps.
    function isWindowsApp(favoriteId: string): bool {
        return Helpers.storageId(favoriteId).indexOf("wildos-winmode-") === 0;
    }

    // An app that installed itself in the home folder (its own install
    // script, an AppImage). The Store has never heard of it, so Settings
    // removes it. Windows mode's launchers live there too; isWindowsApp
    // covers them.
    function isHomeApp(favoriteId: string): bool {
        const row = appRow(favoriteId);
        if (row < 0) {
            return false;
        }
        const url = String(start.appIndex.objectAt(row).url);
        return url.indexOf("/.local/share/applications/") >= 0 && Helpers.storageId(favoriteId).indexOf("wildos-") !== 0;
    }

    // Removing software is the Store's job, as on Windows, so Uninstall
    // opens the app's page there; Wild OS's own apps and apps in the home
    // folder or in Windows mode open their Uninstall in Settings > Installed
    // apps.
    function uninstallApp(favoriteId: string): void {
        if (isHomeApp(favoriteId) || isWindowsApp(favoriteId) || Helpers.isOwnApp(favoriteId)) {
            if (!openSettingsPage("uninstall:" + Helpers.storageId(favoriteId))) {
                settingsMissing();
            }
        } else {
            Qt.openUrlExternally("appstream://" + Helpers.storageId(favoriteId));
        }
        start.close();
    }

    // Store apps from Flathub run in a sandbox whose permissions Settings
    // shows; their launchers come from Flatpak's exports.
    function isSandboxed(favoriteId: string): bool {
        const row = appRow(favoriteId);
        return row >= 0 && start.appIndex.objectAt(row).url.indexOf("/flatpak/exports/") >= 0;
    }

    function favouriteIndex(favoriteId: string): int {
        const pins = pinIds();
        const found = pins.indexOf(favoriteId);
        return found >= 0 ? found : pins.indexOf("applications:" + favoriteId);
    }

    // The Windows set of app commands (MenusShell.dc "Start, app"): pin to
    // the taskbar, add to the desktop (Windows does that by dragging the app
    // out of Start, which people look for in the menu), pin or unpin from Start, move a pinned app to the front,
    // then its permissions and uninstall through the Store, last and red.
    // pinnedIndex is the app's place among the pins when the menu was
    // opened on a pinned tile.
    // trigger(actionId, argument) runs one of the app's Kicker actions.
    // The Wild OS taskbar (org.wildos.tasks) is not one of the task managers
    // Plasma's app models know, so Start pins apps through the taskbar's
    // settings, which it watches.
    function taskbarApplet(): var {
        const applets = Plasmoid.containment ? Plasmoid.containment.applets : [];
        for (let i = 0; i < applets.length; i++) {
            if (applets[i].pluginName === "org.wildos.tasks") {
                return applets[i];
            }
        }
        return null;
    }

    function appCommands(favoriteId: string, actionList: var, trigger: var, pinnedIndex: int): var {
        const favourites = start.rootModel.favoritesModel;
        const commands = [];
        // Windows mode's own entry leads with the whole Windows desktop,
        // which it only has once Windows is set up.
        if (Helpers.storageId(favoriteId) === "org.wildos.winmode") {
            for (const action of Array.from(actionList ?? []).filter(Helpers.isJumpListAction)) {
                commands.push({ text: action.text, icon: "menu-windows-mode", run: () => {
                    trigger(action.actionId, action.actionArgument);
                    start.close();
                } });
            }
        }
        const taskbar = favoriteId.endsWith(".desktop") ? taskbarApplet() : null;
        if (taskbar) {
            const url = UI.System.taskbarLauncher(Helpers.taskbarUrl(favoriteId), false);
            const launchers = Array.from(taskbar.configuration.launchers);
            if (url.length > 0 && launchers.indexOf(url) >= 0) {
                commands.push({ text: qsTr("Unpin from taskbar"), icon: "menu-unpin", run: () => taskbar.configuration.launchers = launchers.filter(l => l !== url) });
            } else if (url.length > 0) {
                commands.push({ text: qsTr("Pin to taskbar"), icon: "menu-pin", run: () => taskbar.configuration.launchers = launchers.concat(UI.System.taskbarLauncher(url)) });
            }
        }
        if (favoriteId.endsWith(".desktop")) {
            commands.push({ text: qsTr("Add to desktop"), icon: "desktop", run: () => UI.System.addToDesktop(favoriteId) });
        }
        const hidden = isHidden(favoriteId);
        if (favoriteId.length > 0 && !hidden) {
            if (favourites.isFavorite(favoriteId)) {
                commands.push({ text: qsTr("Unpin from Start"), icon: "menu-unpin", run: () => favourites.removeFavorite(favoriteId) });
                const place = pinnedIndex >= 0 ? pinnedIndex : favouriteIndex(favoriteId);
                if (place > 0) {
                    commands.push({ text: qsTr("Move to front"), icon: "menu-front", run: () => favourites.moveRow(place, 0) });
                }
            } else {
                commands.push({ text: qsTr("Pin to Start"), icon: "menu-pin", run: () => {
                    start.justPinned = Helpers.storageId(favoriteId);
                    favourites.addFavorite(favoriteId);
                } });
            }
        }
        if (favoriteId.endsWith(".desktop")) {
            commands.push({ text: hidden ? qsTr("Show in Start") : qsTr("Hide from Start"), icon: hidden ? "eye" : "eye-off",
                run: () => start.setHidden(favoriteId, !hidden) });
        }
        // On a PC with two graphics cards, as Windows offers per app. A
        // Windows app draws inside Windows mode, which has no card to pick.
        if (favoriteId.endsWith(".desktop") && favoriteId.indexOf("wildos-winapp-") < 0
                && UI.System.twoGraphicsCards() && UI.System.canChooseGraphics(favoriteId)) {
            const dedicated = UI.System.dedicatedGraphics(favoriteId);
            commands.push({ text: qsTr("Dedicated graphics card"), checked: dedicated,
                run: () => UI.System.setDedicatedGraphics(favoriteId, !dedicated) });
        }
        const last = [];
        const program = favoriteId.indexOf("wildos-winapp-") < 0 ? UI.System.programFile(favoriteId) : "";
        if (program.length > 0) {
            last.push({ text: qsTr("Open file location"), icon: "open-folder", run: () => {
                UI.System.showInFolder(program);
                start.close();
            } });
        }
        if (hasWildSettings && isSandboxed(favoriteId)) {
            last.push({ text: qsTr("App permissions"), icon: "shield", run: () => start.openSettingsPage("apppermissions") });
        }
        if (canUninstall(favoriteId)) {
            last.push({ text: qsTr("Uninstall"), icon: "menu-uninstall", danger: true, run: () => start.uninstallApp(favoriteId) });
        }
        if (commands.length > 0 && last.length > 0) {
            commands.push({ separator: true });
        }
        return commands.concat(last);
    }

    Plasmoid.icon: Plasmoid.configuration.icon
    // On the floating bar it fills its pill's height, so a click above or
    // below the highlight counts too.
    Plasmoid.constraintHints: WildOS.TaskbarStyle.spaced ? Plasmoid.CanFillArea : Plasmoid.NoHint
    toolTipMainText: qsTr("Start")
    toolTipSubText: ""

    preferredRepresentation: compactRepresentation
    // Start is built when the taskbar loads instead of on the first click,
    // which made that first open stutter while it compiled the menu and read
    // every icon. It resets itself each time it opens (StartMenu's
    // onExpandedChanged), so building it early changes nothing else. Save
    // memory trades that first open for the memory a built menu holds.
    preloadFullRepresentation: !WildOS.TaskbarStyle.saveMemory
    compactRepresentation: StartButton {
        launcher: start
    }
    fullRepresentation: StartMenu {
        launcher: start
    }

    Component.onCompleted: {
        if (Plasmoid.hasOwnProperty("activationTogglesExpanded")) {
            Plasmoid.activationTogglesExpanded = true;
        }
    }
}
