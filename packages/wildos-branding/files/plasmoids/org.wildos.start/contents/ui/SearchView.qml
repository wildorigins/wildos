pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Templates as T
import "code/helpers.js" as Helpers
import WildOS.UI as UI

// Results for the current query: filter chips, a sectioned list with the best
// match first, and a details pane for whatever is selected.
FocusScope {
    id: search

    required property var launcher

    property string filter: "all"
    property var rows: []
    property int selected: -1
    // Whether the selection was moved by hand. Until then it stays on the
    // best match, which changes as more is typed.
    property bool chosen: false
    property bool finished: false
    property string searched: ""
    property int favouritesRevision: 0

    // Nothing to show yet and the search still running. Most searches answer
    // at once, so the "Searching" line waits a moment before it appears.
    readonly property bool pending: rows.length === 0 && (!finished || answers.waiting) && launcher.query.length > 0
    property bool pendingShown: false
    onPendingChanged: {
        if (pending) {
            pendingTimer.restart();
        } else {
            pendingTimer.stop();
            pendingShown = false;
        }
    }

    readonly property var source: launcher.runnerModel.count > 0 ? launcher.runnerModel.modelForRow(0) : null
    readonly property var current: selected >= 0 && selected < rows.length ? rows[selected] : null

    property alias chips: chips
    property alias resultList: list
    // What Tab stops at beside the list, in order.
    readonly property var detailStops: {
        if (answered || nothing) {
            return answerPane.stops;
        }
        if (!current) {
            return [];
        }
        const buttons = [openButton];
        for (let i = 0; i < actionRepeater.count; i++) {
            buttons.push(actionRepeater.itemAt(i));
        }
        return buttons;
    }

    // Answers from Help to a question in everyday words. What was typed stays
    // what it was: an app, a file or a setting of that name comes first, and
    // the answers after it. They arrive a moment later, so where they go is
    // settled then, and stays while a result has been picked by hand: "below"
    // the results, "last" for ones that came after the picking, or "lead".
    property string answersPlace: ""
    readonly property bool answered: current !== null && current.kind === "answer"
    // Neither the search nor Help has anything, and Help is here to be
    // looked through instead.
    readonly property bool nothing: rows.length === 0 && finished && !answers.waiting && answers.level === "none"
        && filter === "all" && launcher.hasHelp && launcher.query.length > 0

    UI.Answers {
        id: answers
        question: Helpers.calculate(search.launcher.query) ? "" : search.launcher.query
        missing: search.launcher.missingPages
        limit: 5
        onAnswered: search.rebuild()
    }

    signal leaveUp()
    // The back arrow before the filters: out of search, to Start's own page.
    signal backRequested()
    signal menuRequested(var entries, Item item, real x, real y)

    readonly property var filters: [
        { key: "all", label: qsTr("All") },
        { key: "apps", label: qsTr("Apps") },
        { key: "files", label: qsTr("Files") },
        { key: "settings", label: qsTr("Settings") },
        { key: "folders", label: qsTr("Folders") },
    ]

    readonly property var sectionTitles: ({
        calc: qsTr("Calculator"),
        apps: qsTr("Apps"),
        files: qsTr("Files and folders"),
        folders: qsTr("Files and folders"),
        settings: qsTr("Settings"),
    })

    readonly property var hiddenActions: ["addToDesktop", "addToPanel", "editApplication", "_kicker_fileItem_properties", "forget", "forgetAll", "_kicker_recentDocument", "_kicker_forgetRecentDocuments", "addToTaskManager"]

    function reset(): void {
        filter = "all";
        selected = -1;
        chosen = false;
        answersPlace = "";
        rows = [];
    }

    function categorize(m: var): string {
        const group = String(m.group ?? "");
        const url = String(m.url ?? "");
        const favoriteId = String(m.favoriteId ?? "");
        if (group === "Applications" || favoriteId.startsWith("applications:")) {
            // With Wild OS Settings installed, KDE's System Settings would be
            // a confusing second "Settings".
            if (launcher.hasWildSettings && Helpers.storageId(favoriteId) === "systemsettings") {
                return "hidden";
            }
            if (launcher.isHidden(favoriteId)) {
                return "hidden";
            }
            return "apps";
        }
        if (group === "System Settings" || group === "Settings") {
            return Helpers.settingsPage(url) ? "settings" : "hidden";
        }
        if (group === "Places" || group === "Folders" || url.endsWith("/")) {
            return "folders";
        }
        return "files";
    }

    function matchesFilter(kind: string): bool {
        switch (filter) {
        case "apps":
            return kind === "apps";
        case "files":
            return kind === "files" || kind === "folders";
        case "settings":
            return kind === "settings";
        case "folders":
            return kind === "folders";
        default:
            return kind !== "hidden";
        }
    }

    function describe(m: var, kind: string): var {
        const url = String(m.url ?? "");
        switch (kind) {
        case "apps": {
            const source = Helpers.appSource(m.favoriteId);
            return {
                title: Helpers.appName(m.favoriteId, m.display),
                subtitle: qsTr("App"),
                detail: source === "windows" ? qsTr("Runs in Windows mode") : qsTr("App"),
                source: source,
            };
        }
        case "folders": {
            const trail = Helpers.folderTrail(url, launcher.homePath);
            return {
                title: m.display ?? "",
                subtitle: trail.length > 0 ? trail : qsTr("Folder"),
                detail: trail.length > 0 ? qsTr("Folder in %1").arg(trail) : qsTr("Folder"),
            };
        }
        default: {
            const trail = Helpers.folderTrail(url, launcher.homePath);
            return {
                title: launcher.showExtensions ? m.display : Helpers.withoutExtension(m.display),
                subtitle: trail.length > 0 ? trail : (m.description ?? ""),
                detail: trail.length > 0 ? qsTr("File in %1").arg(trail) : (m.description ?? qsTr("File")),
            };
        }
        }
    }

    // The pages of Settings for the query. Settings' own search finds them;
    // the KDE modules KRunner found (modules) and helpers.js add pages known
    // by a word in the display language, as keywords there are English.
    // A page leads the results when its name was typed, unless an app
    // (among others) goes by it too.
    function settingsRows(modules: var, others: var): var {
        const query = launcher.query.trim();
        if ((filter !== "all" && filter !== "settings") || query.length < 2 || !launcher.hasWildSettings) {
            return [];
        }
        // KRunner takes a moment. Until it has answered, a page could be the
        // best match for an instant and open in place of the app meant.
        if (filter === "all" && matches.count === 0 && !finished) {
            return [];
        }
        const pages = launcher.settingsPages(query).map(p => Object.assign({ reveal: true }, p));
        const add = (page, title, category, titled) => {
            if (!pages.some(p => p.page === page)) {
                pages.push({ page: page, title: title, place: category, titled: titled, exact: false, slip: false, reveal: false });
            }
        };
        for (const p of Helpers.wildosPageMatches(query)) {
            add(p.page, p.title, p.category, p.named);
        }
        const typed = query.toLowerCase();
        for (const p of modules) {
            add(p.page, p.title, p.category, p.title.toLowerCase().startsWith(typed));
        }
        const appNamed = others.some(o => o.kind === "apps" && (" " + o.title.toLowerCase()).includes(" " + typed));
        // Two letters are in the keywords of half the pages, and a guess at
        // a misspelt word is only worth showing when there is nothing else.
        const right = pages.some(p => !p.slip) || others.length > 0;
        return pages.filter(p => filter === "settings" || ((query.length > 2 || p.titled) && !(p.slip && right)))
            .slice(0, filter === "settings" ? 20 : 6)
            .map(p => {
                const place = p.place.length > 0 ? p.place : qsTr("Settings");
                return { header: false, kind: "settings", src: -1, page: p.page, reveal: p.reveal, title: p.title, subtitle: place, detail: place,
                         icon: "preferences-system", plain: "", titled: p.titled, leads: !appNamed && (p.exact || (p.titled && (query.length > 3 || p.title.toLowerCase().startsWith(typed)))) };
            });
    }

    function answerRows(): var {
        if (filter !== "all" && filter !== "settings") {
            return [];
        }
        return answers.results.filter(a => a.page ? launcher.hasWildSettings : filter === "all").map(a => ({
            header: false, kind: "answer", src: -1, title: a.title, subtitle: a.where && a.where !== a.title ? a.where : qsTr("Help"), detail: a.where !== a.title ? a.where || "" : "",
            icon: a.kind === "page" ? "preferences-system" : "org.wildos.help", plain: "", answer: a
        }));
    }

    // Whether today's first result is what was typed. A long question can
    // also turn up a file with all its words somewhere inside, which a sure
    // answer comes before.
    function wins(entry: var): bool {
        if (entry.kind === "calc") {
            return true;
        }
        if (entry.kind === "settings") {
            return entry.titled || entry.leads;
        }
        if (Helpers.queryWords(launcher.query).length < 3 || Helpers.namedBy(launcher.query, entry.title)) {
            return true;
        }
        // An app can turn up for a word in its description, which says less
        // than an answer that might help. A file with all the words doesn't.
        return answers.level !== "sure" && entry.kind !== "apps";
    }

    // What an answer can do, the main thing first.
    function answerActions(entry: var): var {
        const a = entry.answer;
        const list = [];
        const add = (text, icon, run) => list.push({ text: text, icon: icon, run: () => {
            run();
            search.launcher.close();
        } });
        if (a.show) {
            add(qsTr("Show me"), "eye", () => UI.Help.showMe(a.id));
        }
        const app = a.page ? "" : UI.Help.appName(a.app ?? "");
        if (a.page) {
            add(qsTr("Open %1").arg(launcher.pageTitle(a.page) || a.title), "external", () => launcher.openSettingsPage(a.page));
        } else if (app.length > 0) {
            add(qsTr("Open %1").arg(app), "external", () => UI.Help.openApp(a.app));
        }
        return list;
    }

    function guideOf(entry: var): var {
        const a = entry.answer;
        return a.article ? { text: qsTr("Full guide in Help"), icon: "help", run: () => {
            UI.Help.open(a.article + (a.anchor ? "#" + a.anchor : ""));
            search.launcher.close();
        } } : null;
    }

    function rebuild(): void {
        const items = [];
        const calc = filter === "all" ? Helpers.calculate(launcher.query) : null;
        if (calc) {
            items.push({ header: false, kind: "calc", src: -1, title: calc.value, subtitle: calc.expression, detail: calc.expression + " =", icon: "accessories-calculator", plain: calc.plain });
        }
        const tools = (filter === "all" || filter === "apps" ? Helpers.wildosToolMatches(launcher.query) : [])
            .map(t => ({ header: false, kind: "apps", src: -1, tool: t.tool, title: t.title, subtitle: qsTr("App"), detail: qsTr("App"),
                         source: "", icon: t.icon, plain: "", leads: t.leads }));
        for (const t of tools.filter(t => t.leads)) {
            items.push(t);
        }
        const found = [];
        const modules = [];
        for (let i = 0; i < matches.count; i++) {
            const entry = matches.objectAt(i);
            if (!entry) {
                continue;
            }
            const kind = categorize(entry.model);
            if (!matchesFilter(kind)) {
                continue;
            }
            if (kind === "settings") {
                modules.push(Helpers.settingsPage(entry.model.url));
                continue;
            }
            const text = describe(entry.model, kind);
            // The icon is copied now, not read from the match later: the
            // runner model resets as results arrive, which replaces every
            // match object, and a row still holding the old one would fall
            // back to the generic app icon.
            const icon = entry.model.decoration || (kind === "folders" ? "folder" : "unknown");
            found.push({ header: false, kind: kind, src: i, title: text.title, subtitle: text.subtitle, detail: text.detail, source: text.source ?? "", icon: icon, plain: "",
                         capture: kind === "apps" && Helpers.storageId(entry.model.favoriteId) === "org.wildos.screenshot" });
        }
        const pages = settingsRows(modules, found);
        items.push(...pages.filter(p => p.leads));
        const firstFile = found.findIndex(i => i.kind !== "apps");
        const apps = firstFile < 0 ? found.length : firstFile;
        items.push(...Helpers.namedFirst(launcher.query, found.slice(0, apps)), ...pages.filter(p => p.titled && !p.leads), ...found.slice(apps));
        if ((filter === "all" || filter === "apps") && Helpers.captureLeads(launcher.query)) {
            const at = items.findIndex(i => i.capture);
            const capture = at >= 0 ? items.splice(at, 1)[0]
                : { header: false, kind: "apps", src: -1, tool: "capture", title: qsTr("Capture"), subtitle: qsTr("App"), detail: qsTr("App"),
                    source: "", icon: "wildos-capture", plain: "" };
            items.splice(calc ? 1 : 0, 0, capture);
        }
        for (const t of tools.filter(t => !t.leads)) {
            items.push(t);
        }
        items.push(...pages.filter(p => !p.titled && !p.leads));

        let helped = answerRows();
        if (!chosen) {
            answersPlace = helped.length === 0 ? "" : items.length > 0 && wins(items[0]) ? "below" : "lead";
        } else if (answersPlace === "" && helped.length > 0) {
            answersPlace = "last";
        }
        const lead = answersPlace === "lead";
        if (lead) {
            // A page of Settings that is among the answers is not listed twice.
            helped = answers.level === "sure" ? helped : helped.slice(0, 3);
            for (let i = items.length - 1; i >= 0; i--) {
                if (items[i].kind === "settings" && helped.some(h => h.answer.kind === "page" && h.answer.page === items[i].page)) {
                    items.splice(i, 1);
                }
            }
        } else {
            helped = helped.filter(h => h.answer.kind !== "page" || !items.some(i => i.kind === "settings" && i.page === h.answer.page)).slice(0, 4);
        }

        const out = [];
        if (lead && answers.level === "sure") {
            out.push({ header: true, title: qsTr("Best match"), first: true });
            out.push(Object.assign({ best: true }, helped[0]));
            if (helped.length > 1) {
                out.push({ header: true, title: qsTr("Or did you mean"), first: false }, ...helped.slice(1));
            }
        } else if (lead) {
            out.push({ header: true, title: qsTr("These might help"), first: true }, ...helped);
        }
        if (items.length > 0 || (helped.length > 0 && !lead)) {
            if (!lead && items.length > 0) {
                out.push({ header: true, title: qsTr("Best match"), first: true });
                out.push(Object.assign({ best: true }, items[0]));
            }
            const order = [];
            const groups = {};
            for (let i = lead ? 0 : 1; i < items.length; i++) {
                const key = sectionTitles[items[i].kind];
                if (!groups[key]) {
                    groups[key] = [];
                    order.push(key);
                }
                groups[key].push(Object.assign({ best: false }, items[i]));
            }
            // Settings before files, which can be many.
            const settingsAt = order.indexOf(sectionTitles.settings);
            const filesAt = order.indexOf(sectionTitles.files);
            if (filesAt >= 0 && settingsAt > filesAt) {
                order.splice(filesAt, 0, order.splice(settingsAt, 1)[0]);
            }
            // Help comes before files for the same reason, unless a result
            // was picked before it came, which must not move.
            if (!lead && helped.length > 0) {
                const files = order.indexOf(sectionTitles.files);
                order.splice(answersPlace === "last" || files < 0 ? order.length : files, 0, qsTr("Help"));
                groups[qsTr("Help")] = helped;
            }
            for (const key of order) {
                out.push({ header: true, title: key, first: out.length === 0 });
                for (const item of groups[key]) {
                    out.push(item);
                }
            }
        }

        const previous = current;
        const scrolled = list.contentY;
        rows = out;
        let keep = -1;
        if (previous && chosen) {
            keep = out.findIndex(r => !r.header && r.src === previous.src && r.kind === previous.kind && r.title === previous.title);
        }
        chosen = keep >= 0;
        selected = keep >= 0 ? keep : (out.length > 1 ? 1 : -1);
        // New rows put the list back at its top.
        if (chosen) {
            list.contentY = Math.min(scrolled, Math.max(0, list.contentHeight - list.height));
            list.positionViewAtIndex(selected, ListView.Contain);
        }
    }

    function moveSelection(step: int): void {
        let index = selected;
        do {
            index += step;
        } while (index >= 0 && index < rows.length && rows[index].header);
        if (index >= 0 && index < rows.length) {
            selected = index;
            chosen = true;
            list.positionViewAtIndex(index, ListView.Contain);
            if (index === 1) {
                list.positionViewAtBeginning();
            }
        }
    }

    function modelOf(entry: var): var {
        return entry && entry.src >= 0 ? matches.objectAt(entry.src) : null;
    }

    function open(entry: var): void {
        if (!entry) {
            if (nothing) {
                answerPane.actions[0].run();
            }
            return;
        }
        if (entry.kind === "calc") {
            clipboard.text = entry.plain;
            clipboard.selectAll();
            clipboard.copy();
            launcher.close();
            return;
        }
        if (entry.kind === "answer") {
            const main = answerActions(entry)[0] ?? guideOf(entry);
            if (main) {
                main.run();
            }
            return;
        }
        if (entry.tool) {
            launcher.openTool(entry.tool);
            return;
        }
        if (entry.kind === "settings") {
            if (!launcher.openSettingsPage(entry.reveal ? entry.page + "?" + launcher.query.trim() : entry.page)) {
                launcher.settingsMissing();
            }
            return;
        }
        source.trigger(entry.src, "", null);
        launcher.close();
    }

    // Commands for a result, worded as on Windows: Start, taskbar and Store
    // commands for apps, "Open file location" for files, then a few of the
    // app's own shortcuts if there is room.
    function actionsFor(entry: var, revision: int, limit: int): var {
        const match = modelOf(entry);
        if (!match) {
            return [];
        }
        const m = match.model;
        const actions = m.actionList ? Array.from(m.actionList) : [];
        let result = [];

        if (entry.kind === "apps") {
            result = launcher.appCommands(String(m.favoriteId ?? ""), actions, (actionId, argument) => search.source.trigger(entry.src, actionId, argument), -1)
                .filter(command => !command.separator)
                .map(command => ({ text: command.text, icon: command.icon, run: () => {
                    command.run();
                    search.favouritesRevision++;
                } }));
        }
        // KDE's System Settings lists its own modules as shortcuts, which
        // would put KDE names back into results.
        // Windows mode's are among Start's commands already.
        const ownActions = ["systemsettings", "org.wildos.winmode"].includes(Helpers.storageId(m.favoriteId)) ? [] : actions;
        for (const action of ownActions) {
            if (action.type === "separator" || action.type === "title" || hiddenActions.includes(action.actionId) || !action.text) {
                continue;
            }
            // Installing and removing add-ons is the Store's job, and these
            // raw desktop actions read as clutter next to Open.
            if (/add-?ons?|uninstall/i.test(action.text)) {
                continue;
            }
            result.push({
                text: Helpers.actionLabel(action),
                icon: action.actionId === "openParentFolder" ? "open-folder" : "external",
                run: () => {
                    if (search.source.trigger(entry.src, action.actionId, action.actionArgument)) {
                        search.launcher.close();
                    }
                },
            });
        }
        return result.slice(0, limit);
    }

    function showMenuFor(entry: var, item: Item, x: real, y: real): void {
        if (entry.kind === "answer") {
            search.menuRequested(answerActions(entry).concat(guideOf(entry) ?? []), item, x, y);
            return;
        }
        const open = { text: entry.kind === "calc" ? qsTr("Copy result") : qsTr("Open"), icon: "external", run: () => search.open(entry) };
        search.menuRequested([open].concat(actionsFor(entry, favouritesRevision, 6)), item, x, y);
    }

    // The design shows a handful of clear actions under Open, not an app's
    // whole jump list. Start's own actions come first, so they survive the cut.
    // Windows mode has one more, for the Windows desktop it leads with.
    readonly property int maxActions: {
        const match = current ? modelOf(current) : null;
        const shortcuts = match && Helpers.storageId(match.model.favoriteId) === "org.wildos.winmode"
            ? Array.from(match.model.actionList ?? []).filter(Helpers.isJumpListAction).length : 0;
        return 3 + shortcuts;
    }

    Instantiator {
        id: matches
        model: search.source
        delegate: QtObject {
            required property var model
            required property int index
        }
        onObjectAdded: rebuildTimer.restart()
        onObjectRemoved: rebuildTimer.restart()
    }

    Timer {
        id: pendingTimer
        interval: 300
        onTriggered: search.pendingShown = true
    }

    // Runners report in bursts; batching keeps the list from flickering.
    Timer {
        id: rebuildTimer
        interval: 30
        onTriggered: search.rebuild()
    }

    Connections {
        target: search.launcher
        function onQueryChanged() {
            // A space at either end is no new search to the runners, which
            // then never say they have finished one.
            const words = search.launcher.query.trim();
            if (words !== search.searched) {
                search.searched = words;
                search.finished = false;
            }
            rebuildTimer.restart();
        }
        function onHiddenAppsChanged() {
            rebuildTimer.restart();
        }
    }

    Connections {
        target: search.launcher.runnerModel
        function onQueryFinished() {
            search.finished = true;
            rebuildTimer.restart();
        }
        function onCountChanged() {
            rebuildTimer.restart();
        }
    }

    onFilterChanged: rebuild()

    TextEdit {
        id: clipboard
        visible: false
    }

    // As in Windows' Start: an arrow back out of search, before the
    // filters, so Escape is not the only way back (it closes Start).
    UI.IconButton {
        id: backButton
        width: 30
        height: 30
        radius: 15
        iconName: "back"
        tip: qsTr("Back")
        Accessible.name: qsTr("Back to Start")
        onClicked: search.backRequested()
    }

    Row {
        id: chips
        x: backButton.width + 6
        spacing: 6
        height: 30

        property int focusedChip: 0

        Accessible.role: Accessible.PageTabList

        Keys.onPressed: event => {
            if (event.key === Qt.Key_Left) {
                focusedChip = Math.max(0, focusedChip - 1);
            } else if (event.key === Qt.Key_Right) {
                focusedChip = Math.min(search.filters.length - 1, focusedChip + 1);
            } else if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter || event.key === Qt.Key_Space) {
                search.filter = search.filters[focusedChip].key;
            } else if (event.key === Qt.Key_Down) {
                list.forceActiveFocus(Qt.TabFocusReason);
            } else if (event.key === Qt.Key_Up) {
                search.leaveUp();
            } else {
                return;
            }
            Nav.keyboard = true;
            event.accepted = true;
        }

        onActiveFocusChanged: {
            if (activeFocus) {
                focusedChip = search.filters.findIndex(f => f.key === search.filter);
            }
        }

        Repeater {
            model: search.filters

            delegate: Item {
                id: chip

                required property var modelData
                required property int index
                readonly property bool active: search.filter === modelData.key

                width: label.implicitWidth + 28
                height: 30

                Accessible.role: Accessible.PageTab
                Accessible.name: modelData.label
                Accessible.checked: active

                Rectangle {
                    anchors.fill: parent
                    radius: 15
                    // Fades in on hover and clears at once, so moving along a list
                    // never lights two items. It comes before the colour so it sees
                    // the change in hover first.
                    Behavior on color {
                        enabled: chipMouse.containsMouse
                        ColorAnimation { duration: UI.Style.hoverDuration }
                    }
                    color: chip.active ? UI.Style.accent : chipMouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceTile
                }

                UI.Label {
                    id: label
                    anchors.centerIn: parent
                    size: 12
                    font.weight: chip.active ? UI.Style.weightSemiBold : UI.Style.weightRegular
                    color: chip.active ? UI.Style.textOnAccent : UI.Style.ink
                    text: chip.modelData.label
                }

                MouseArea {
                    id: chipMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    onClicked: search.filter = chip.modelData.key
                }

                UI.FocusRing {
                    targetRadius: 15
                    visible: chips.activeFocus && chips.focusedChip === chip.index && Nav.keyboard
                }
            }
        }
    }

    DragOut {
        id: dragOut
        launcher: search.launcher
    }

    Item {
        id: body
        anchors.top: chips.bottom
        anchors.topMargin: 18
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        ListView {
            id: list
            width: 360
            height: parent.height
            visible: search.rows.length > 0
            clip: true
            spacing: 4
            model: search.rows
            currentIndex: search.selected
            highlightFollowsCurrentItem: false
            keyNavigationEnabled: false
            boundsBehavior: Flickable.StopAtBounds

            T.ScrollBar.vertical: UI.ScrollBar {}

            SmoothWheel {
                view: list
                rowHeight: 50 + list.spacing
            }

            Keys.onPressed: event => {
                switch (event.key) {
                case Qt.Key_Up:
                    if (search.selected <= 1) {
                        search.leaveUp();
                    } else {
                        search.moveSelection(-1);
                    }
                    break;
                case Qt.Key_Down:
                    search.moveSelection(1);
                    break;
                case Qt.Key_Right:
                    if (search.answered) {
                        answerPane.enter();
                    } else {
                        openButton.forceActiveFocus(Qt.TabFocusReason);
                    }
                    break;
                case Qt.Key_Return:
                case Qt.Key_Enter:
                    search.open(search.current);
                    break;
                default:
                    return;
                }
                Nav.keyboard = true;
                event.accepted = true;
            }

            delegate: Item {
                id: entry

                required property var modelData
                required property int index

                readonly property bool isHeader: modelData.header
                readonly property bool isBest: modelData.best === true
                readonly property bool isSelected: search.selected === index

                width: ListView.view.width
                height: isHeader ? (modelData.first ? 18 : 28) : (isBest ? 64 : 50)

                Accessible.role: isHeader ? Accessible.Heading : Accessible.ListItem
                Accessible.name: rowTag.visible ? modelData.title + ", " + rowTag.text
                    : modelData.kind === "answer" ? modelData.title + ", " + modelData.subtitle : modelData.title

                UI.Label {
                    visible: entry.isHeader
                    x: 8
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 2
                    height: 16
                    size: 12
                    font.weight: UI.Style.weightSemiBold
                    color: UI.Style.inkMuted
                    text: entry.modelData.title
                }

                Rectangle {
                    visible: !entry.isHeader
                    anchors.fill: parent
                    radius: Style.radiusItem
                    // Fades in on hover and clears at once, so moving along a list
                    // never lights two items. It comes before the colour so it sees
                    // the change in hover first.
                    Behavior on color {
                        enabled: rowMouse.containsMouse
                        ColorAnimation { duration: UI.Style.hoverDuration }
                    }
                    color: entry.isSelected ? UI.Style.accentSelected : rowMouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear
                }

                // One box per row kind: the best match larger, every other
                // result the same 26 px whatever kind it is.
                AppIcon {
                    id: rowIcon
                    visible: !entry.isHeader
                    x: 12
                    anchors.verticalCenter: parent.verticalCenter
                    width: entry.isBest ? 36 : 26
                    height: width
                    source: entry.modelData.icon ?? ""
                }

                Column {
                    visible: !entry.isHeader
                    anchors.left: parent.left
                    anchors.leftMargin: entry.isBest ? 60 : 50
                    anchors.right: parent.right
                    anchors.rightMargin: 12
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: entry.isBest ? 2 : 1

                    // The name, and after it where the app runs when that
                    // is not here (a Windows app), cut short before the mark.
                    Row {
                        width: parent.width
                        spacing: 6

                        UI.Label {
                            width: Math.min(implicitWidth, parent.width - (rowTag.visible ? rowTag.width + parent.spacing : 0))
                            anchors.verticalCenter: parent.verticalCenter
                            size: entry.isBest ? 14 : 13
                            font.weight: entry.isBest ? UI.Style.weightSemiBold : UI.Style.weightMedium
                            color: entry.isSelected ? UI.Style.inkStrong : UI.Style.ink
                            text: entry.modelData.title
                        }

                        SourceTag {
                            id: rowTag
                            anchors.verticalCenter: parent.verticalCenter
                            source: entry.modelData.source ?? ""
                        }
                    }

                    UI.Label {
                        width: parent.width
                        visible: text.length > 0
                        size: 12
                        color: entry.isBest ? UI.Style.inkStatus : UI.Style.inkMuted
                        text: entry.modelData.subtitle ?? ""
                    }
                }

                MouseArea {
                    id: rowMouse
                    visible: !entry.isHeader
                    anchors.fill: parent
                    hoverEnabled: true
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    property point pressedAt: Qt.point(0, 0)
                    property bool dragged: false
                    onPressed: event => {
                        pressedAt = Qt.point(event.x, event.y);
                        dragged = false;
                        preventStealing = event.source === Qt.MouseEventNotSynthesized;
                    }
                    onPositionChanged: event => {
                        if (dragged || !preventStealing || !(pressedButtons & Qt.LeftButton)
                                || Math.hypot(event.x - pressedAt.x, event.y - pressedAt.y) < Qt.styleHints.startDragDistance) {
                            return;
                        }
                        const match = search.modelOf(entry.modelData);
                        dragged = match !== null && dragOut.start(String(match.model.favoriteId || ""), rowIcon, () => rowMouse.pressed);
                    }
                    onClicked: event => {
                        if (dragged) {
                            return;
                        }
                        // An answer is there to be read: a click shows it in
                        // the pane, and only one already shown opens.
                        const read = entry.modelData.kind === "answer" && !entry.isSelected;
                        search.selected = entry.index;
                        search.chosen = true;
                        if (event.button === Qt.LeftButton && read) {
                            return;
                        }
                        if (event.button === Qt.LeftButton) {
                            search.open(entry.modelData);
                        } else {
                            search.showMenuFor(entry.modelData, entry, event.x, event.y);
                        }
                    }
                }

                UI.FocusRing {
                    anchors.margins: -2
                    radius: Style.radiusItem + 2
                    visible: entry.isSelected && list.activeFocus && Nav.keyboard
                }
            }
        }

        Rectangle {
            id: details
            visible: search.current !== null || search.nothing
            anchors.left: list.right
            anchors.leftMargin: 14
            anchors.right: parent.right
            height: parent.height
            radius: 16
            color: UI.Style.surfaceRaised
            border.width: 1
            border.color: UI.Style.borderSubtle
            clip: true

            AnswerPane {
                id: answerPane
                anchors.fill: parent
                visible: search.answered || search.nothing
                heading: search.answered ? search.current.title : qsTr("Browse Help instead")
                place: search.answered ? search.current.detail : qsTr("Every guide, by subject.")
                steps: search.answered ? search.current.answer.steps ?? "" : ""
                readonly property var doing: search.answered ? search.answerActions(search.current) : []
                readonly property var guide: search.answered ? search.guideOf(search.current) : null
                actions: search.answered ? (doing.length > 0 ? doing : guide ? [guide] : []) : search.nothing ? [{ text: qsTr("Open Help"), run: () => {
                    UI.Help.open();
                    search.launcher.close();
                } }] : []
                link: doing.length > 0 ? guide : null
                onLeaveLeft: list.forceActiveFocus(Qt.BacktabFocusReason)
            }

            Column {
                id: detailsColumn
                visible: search.current !== null && !search.answered
                x: 22
                y: 26
                width: parent.width - 44
                spacing: 6

                AppIcon {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: 72
                    height: 72
                    source: search.current ? search.current.icon : ""
                }

                UI.Label {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(implicitWidth, parent.width)
                    topPadding: 8
                    horizontalAlignment: Text.AlignHCenter
                    size: 17
                    font.weight: UI.Style.weightSemiBold
                    text: search.current ? search.current.title : ""
                }

                UI.Label {
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: Math.min(implicitWidth, parent.width)
                    bottomPadding: 14
                    horizontalAlignment: Text.AlignHCenter
                    size: 12
                    color: UI.Style.inkMuted
                    text: search.current ? search.current.detail : ""
                }

                UI.Button {
                    id: openButton
                    width: parent.width
                    kind: "primary"
                    size: "large"
                    focusPolicy: Qt.NoFocus
                    text: search.current && search.current.kind === "calc" ? qsTr("Copy result") : qsTr("Open")
                    onClicked: search.open(search.current)

                    Keys.onLeftPressed: list.forceActiveFocus(Qt.BacktabFocusReason)
                    Keys.onDownPressed: {
                        if (actionRepeater.count > 0) {
                            actionRepeater.itemAt(0).forceActiveFocus(Qt.TabFocusReason);
                        }
                    }
                }

                Column {
                    id: actionsColumn
                    width: parent.width
                    topPadding: 8
                    spacing: 2

                    // Only whole rows that fit inside the card, so a short window
                    // never pushes actions over the strip below.
                    readonly property int fittingRows: Math.max(0, Math.floor((details.height - 26 - detailsColumn.y - y - topPadding + spacing) / 40))

                    Repeater {
                        id: actionRepeater
                        model: search.actionsFor(search.current, search.favouritesRevision, Math.min(search.maxActions, actionsColumn.fittingRows))

                        delegate: WButton {
                            id: action

                            required property var modelData
                            required property int index

                            width: parent.width
                            height: 38
                            radius: 8
                            accessibleName: modelData.text
                            onClicked: modelData.run()

                            Keys.onUpPressed: {
                                if (index > 0) {
                                    actionRepeater.itemAt(index - 1).forceActiveFocus(Qt.BacktabFocusReason);
                                } else {
                                    openButton.forceActiveFocus(Qt.BacktabFocusReason);
                                }
                            }
                            Keys.onDownPressed: {
                                if (index < actionRepeater.count - 1) {
                                    actionRepeater.itemAt(index + 1).forceActiveFocus(Qt.TabFocusReason);
                                }
                            }
                            Keys.onLeftPressed: list.forceActiveFocus(Qt.BacktabFocusReason)

                            UI.Icon {
                                id: actionIcon
                                x: 10
                                anchors.verticalCenter: parent.verticalCenter
                                name: action.modelData.icon
                                size: 16
                                strokeWidth: 1.8
                                visible: name.length > 0
                            }

                            UI.Label {
                                x: 36
                                width: parent.width - 46
                                anchors.verticalCenter: parent.verticalCenter
                                text: action.modelData.text
                            }
                        }
                    }
                }
            }
        }

        Column {
            x: 8
            width: list.width - 16
            spacing: 4
            visible: search.nothing

            UI.Label {
                width: parent.width
                size: 12
                font.weight: UI.Style.weightSemiBold
                color: UI.Style.inkMuted
                text: qsTr("Nothing matches that")
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }

            UI.Label {
                width: parent.width
                size: 12
                color: UI.Style.inkMuted
                wrapMode: Text.Wrap
                text: qsTr("Try saying it another way, or in fewer words.")
            }
        }

        Row {
            anchors.centerIn: parent
            anchors.verticalCenterOffset: -30
            spacing: 10
            visible: search.pendingShown

            UI.Spinner {
                anchors.verticalCenter: parent.verticalCenter
                size: 14
            }

            UI.Label {
                anchors.verticalCenter: parent.verticalCenter
                size: 13
                color: UI.Style.inkMuted
                text: qsTr("Searching")
            }
        }

        Column {
            anchors.centerIn: parent
            anchors.verticalCenterOffset: -30
            spacing: 6
            visible: search.rows.length === 0 && search.finished && !answers.waiting && !search.nothing && search.launcher.query.length > 0

            UI.Label {
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(implicitWidth, body.width - 40)
                horizontalAlignment: Text.AlignHCenter
                size: 15
                font.weight: UI.Style.weightSemiBold
                text: qsTr("No results for ‘%1’").arg(search.launcher.query)
            }

            UI.Label {
                anchors.horizontalCenter: parent.horizontalCenter
                size: 12
                color: UI.Style.inkMuted
                text: search.filter === "all" ? qsTr("Check the spelling or try a shorter word.") : qsTr("Try All to search everything.")
            }
        }
    }
}
