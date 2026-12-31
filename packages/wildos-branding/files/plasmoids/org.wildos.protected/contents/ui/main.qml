pragma ComponentBehavior: Bound

import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import WildOS.UI as UI
import org.wildos.shell as WildOS

// The shield on the taskbar and its drawer: whether anything needs doing,
// then the few things people care about. Everything shown comes from
// /usr/libexec/wildos/security-status and usb-devices, and it says that
// nothing needs attention, never that the computer is safe.
PlasmoidItem {
    id: security

    readonly property string libexec: "/usr/libexec/wildos/"
    // Articles in Help.
    readonly property var helpArticles: ({
        "encryption": "install/encryption-and-recovery-key",
        "app-protection": "security/app-permissions",
        "usb-protection": "security/usb-devices",
        "secure-boot": "security/protect-this-pc#secure-boot",
    })

    // key -> value, as printed by security-status.
    property var status: ({})
    readonly property bool checked: Object.keys(status).length > 0
    property real lastChecked: 0
    property real now: Date.now()

    // USB devices USBGuard is holding back: {port, kind, name}.
    property var blockedDevices: []
    // Keyed by port and name, so the same device plugged in again is new.
    property var dismissed: ({})
    property var notified: ({})
    // port -> true while allowing; port -> message when that failed.
    property var busy: ({})
    property var errors: ({})
    property string notifiedUpdatesSince: ""
    // A new warning has to be seen twice in a row before it is shown, so a
    // service a few seconds late at login never flashes "Action needed".
    property bool warningSeenOnce: false

    readonly property var pendingDevices: blockedDevices.filter(d => !dismissed[deviceKey(d)])
    readonly property var areas: buildAreas(status, pendingDevices.length)
    readonly property var warnings: areas.filter(a => a.tone === "warn")
    // Everything with nothing to decide, for the list of rows.
    readonly property var settled: areas.filter(a => a.tone !== "warn" && a.tone !== "note")
    readonly property int ignoredCount: areas.filter(a => a.ignored).length
    // Until the list of updates has been refreshed, nobody can say whether a
    // security update is waiting, so the computer is not called protected.
    // A new install has no list until its first check.
    readonly property bool updatesUnchecked: checked && status.updates === "unknown"
    readonly property bool updatesNeverChecked: updatesUnchecked && number(status.updates_checked) === 0
    // "checking", "unchecked", "protected" or "attention". Not "state": Item
    // has one.
    readonly property string level: !checked ? "checking" : warnings.length > 0 ? "attention"
        : updatesUnchecked ? "unchecked" : "protected"
    readonly property string chipText: level === "attention" ? qsTr("Action needed")
        : level === "checking" ? qsTr("Checking")
        : level === "unchecked" ? qsTr("Check updates") : qsTr("Nothing needs your attention")
    readonly property string uncheckedTitle: updatesNeverChecked ? qsTr("Updates not checked yet") : qsTr("Updates not checked lately")

    function number(value: var): int {
        const n = parseInt(value, 10);
        return isNaN(n) ? 0 : n;
    }

    function deviceKey(d: var): string {
        return d.port + "|" + d.name;
    }

    // one is the whole phrase for 1, many has %1 for the count.
    function plural(n: int, one: string, many: string): string {
        return n === 1 ? one : many.arg(n);
    }

    // Each area: its icon and title, the one or two words its row shows, the
    // whole sentence (the row's tooltip, the headline of its card and the
    // shield's tooltip), why it matters, how loud it is, the button label if
    // there is something to do, and what that or a click on the row does.
    function buildAreas(s: var, pending: int): var {
        const list = [];
        const on = qsTr("On", "a protection");
        const off = qsTr("Off", "a protection");
        const row = (id, icon, title, word, text, tone, run) =>
            list.push({ id: id, icon: icon, title: title, word: word, status: text, why: "", tone: tone,
                        action: "", run: run, ignorable: false, ignored: false });
        const problem = (id, icon, title, word, text, why, action, run) =>
            list.push({ id: id, icon: icon, title: title, word: word, status: text, why: why, tone: "warn",
                        action: action, run: run, ignorable: false, ignored: false });

        // Only a row while it is off, switched off in Settings or failed to
        // load, and never one that can be ignored: the shield stays amber
        // until the firewall is back.
        if (s.firewall === "off") {
            problem("firewall", "firewall", qsTr("Firewall"), off, qsTr("Firewall is off"),
                qsTr("Other computers can reach apps on this PC."), qsTr("Turn on"), "settings:firewall");
        }

        if (s.encryption === "on") {
            row("encryption", "lock", qsTr("Disk encryption"), on, qsTr("Your files are encrypted"), "ok", "privacy");
        } else if (s.encryption === "off") {
            problem("encryption", "lock", qsTr("Disk encryption"), off, qsTr("This disk isn't encrypted"),
                qsTr("Anyone who takes this PC could read your files."), qsTr("Learn more"), "help:encryption");
        } else {
            row("encryption", "lock", qsTr("Disk encryption"), qsTr("After installing"),
                qsTr("You can turn this on when you install"), "quiet", "help:encryption");
        }

        const securityUpdates = number(s.updates_security);
        if (s.updates === "waiting") {
            problem("updates", "refresh", qsTr("Security updates"), "",
                plural(securityUpdates, qsTr("1 security update is ready"), qsTr("%1 security updates are ready")),
                securityUpdates === 1 ? qsTr("Install it now to stay protected.") : qsTr("Install them now to stay protected."),
                qsTr("Install now"), "updates");
        } else if (s.updates === "current") {
            row("updates", "refresh", qsTr("Security updates"), qsTr("Up to date"),
                number(s.updates_other) > 0 ? qsTr("No security updates waiting") : qsTr("You're up to date"),
                "ok", "updates");
        } else if (s.updates === "na") {
            row("updates", "refresh", qsTr("Security updates"), qsTr("After installing"),
                qsTr("Updates start once Wild OS is installed"), "quiet", "privacy");
        } else {
            const checkedAt = number(s.updates_checked);
            const days = checkedAt > 0 ? Math.floor((now / 1000 - checkedAt) / 86400) : 0;
            row("updates", "refresh", qsTr("Security updates"), qsTr("Not checked"),
                days >= 1 ? plural(days, qsTr("Not checked for 1 day"), qsTr("Not checked for %1 days")) : qsTr("Not checked yet"),
                "unsure", "updates");
        }

        if (s.apps === "off") {
            problem("apps", "box", qsTr("App protection"), off, qsTr("Apps aren't being contained"),
                qsTr("An app could reach files and settings that aren't its own."), qsTr("Learn how"), "help:app-protection");
        } else {
            row("apps", "box", qsTr("App protection"), on, qsTr("Apps are limited in what they can reach"), "ok", "privacy");
        }

        // Off is a choice made in Settings, so it is never a warning. Rules
        // that don't load are: the check is on and finds nothing.
        if (s.malware === "broken") {
            problem("malware", "document", qsTr("Malware check"), off, qsTr("The rules did not load"),
                qsTr("Known malware won't be recognised until they do."), qsTr("Check updates"), "updates");
        } else if (s.malware === "off") {
            row("malware", "document", qsTr("Malware check"), off, qsTr("Programs from outside the Store aren't checked"),
                "quiet", "settings:malwarecheck");
        } else if (s.malware === "on") {
            const matches = number(s.malware_today);
            row("malware", "document", qsTr("Malware check"),
                matches > 0 ? plural(matches, qsTr("1 match today"), qsTr("%1 matches today")) : on,
                qsTr("Programs from outside the Store are checked"),
                matches > 0 ? "quiet" : "ok", "settings:malwarecheck");
        }

        if (s.devices === "off") {
            problem("devices", "plug", qsTr("Device protection"), off, qsTr("New USB devices aren't checked"),
                qsTr("A device you plug in works straight away."), qsTr("Learn how"), "help:usb-protection");
        } else if (pending > 0) {
            row("devices", "plug", qsTr("Device protection"), "",
                plural(pending, qsTr("1 USB device is blocked"), qsTr("%1 USB devices are blocked")), "note", "page:usb");
        } else {
            row("devices", "plug", qsTr("Device protection"), on, qsTr("New USB devices need your OK"), "ok", "privacy");
        }

        if (s.network === "off") {
            row("network", "globe", qsTr("Network protection"), qsTr("Some apps open"),
                qsTr("Other computers can reach some apps"), "quiet", "privacy");
        } else {
            row("network", "globe", qsTr("Network protection"), on, qsTr("Other computers can't connect to this one"), "ok", "privacy");
        }

        // A choice made in Settings, so it is listed but never a warning.
        if (s.compat32 === "on") {
            row("compat32", "chip", qsTr("32-bit apps"), on, qsTr("On, for Steam and older apps"), "quiet", "privacy");
        }

        // Only worth a row when it could be on and is not; on a BIOS machine
        // there is nothing anyone can do about it.
        if (s.secureboot === "off") {
            problem("secureboot", "chip", qsTr("Startup protection"), off, qsTr("Secure Boot is off"),
                qsTr("Changed software could run before Wild OS starts."), qsTr("How to turn it on"), "help:secure-boot");
        }

        // A warning the person chose to ignore stays listed but quiet, and
        // its row opens a page with the way back; one they could ignore gets
        // an Ignore button. Security updates are never in either set.
        const chosen = String(s.ignored || "").split(",").filter(k => k.length > 0);
        const ignorable = ["encryption", "apps", "devices", "secureboot"];
        for (const area of list) {
            if (area.tone !== "warn" || !ignorable.includes(area.id)) {
                continue;
            }
            if (chosen.includes(area.id)) {
                area.tone = "quiet";
                area.word = qsTr("Ignored");
                area.ignored = true;
            } else {
                area.ignorable = true;
            }
        }
        return list;
    }

    function checkedText(): string {
        const minutes = Math.floor((now - lastChecked) / 60000);
        if (minutes < 1) {
            return qsTr("Checked just now");
        }
        if (minutes < 60) {
            return qsTr("Checked %1 min ago").arg(minutes);
        }
        return qsTr("Checked at %1").arg(Qt.locale(UI.RegionFormat.time).toString(new Date(lastChecked), UI.TimeFormat.shortFormat));
    }

    WildOS.CommandSource {
        id: checker
        readonly property string command: security.libexec + "security-status"
        // Each refresh is its own source (a numbered comment), as with run():
        // the engine hands a source it already has its last output, so the
        // same command reconnected could report the state from before an
        // Ignore.
        property string current: command
        connectedSources: [current]
        // Most of this rarely changes, but a minute keeps the chip honest
        // after a service stops or updates arrive.
        interval: 60000
        onNewData: (source, data) => security.receiveStatus(data.stdout)
    }

    function receiveStatus(stdout: string): void {
        const next = {};
        for (const line of String(stdout).trim().split("\n")) {
            const at = line.indexOf("=");
            if (at > 0) {
                next[line.slice(0, at)] = line.slice(at + 1);
            }
        }
        if (Object.keys(next).length === 0) {
            return;
        }
        const before = checked ? buildAreas(status, 0).filter(a => a.tone === "warn").length : 0;
        const after = buildAreas(next, 0).filter(a => a.tone === "warn").length;
        if (after > before && !warningSeenOnce) {
            warningSeenOnce = true;
            recheck.restart();
            return;
        }
        warningSeenOnce = false;
        status = next;
        lastChecked = Date.now();
        now = lastChecked;
        maybeNotifyUpdates();
    }

    property int checkCount: 0

    function refreshStatus(): void {
        checker.disconnectSource(checker.current);
        checkCount = (checkCount + 1) % 20;
        checker.current = checker.command + " #" + checkCount;
        checker.connectSource(checker.current);
    }

    // The status is read again just after an Ignore or Show again, once the
    // command has written the list.
    Timer {
        id: ignoreRefresh
        interval: 400
        onTriggered: security.refreshStatus()
    }

    Timer {
        id: recheck
        interval: 10000
        onTriggered: security.refreshStatus()
    }

    // The list once at start and after every change; "watch" sits waiting for
    // udev to report a USB device, so a blocked one shows up within a second
    // or two without polling.
    WildOS.CommandSource {
        id: usb
        readonly property string listCommand: security.libexec + "usb-devices list"
        // Told which blocked ports are known, so a device blocked while no
        // watch was running is reported at once.
        readonly property string watchCommand: security.libexec + "usb-devices watch"
        connectedSources: [listCommand, watchCommand]
        onNewData: (source, data) => {
            security.receiveDevices(data.stdout);
            disconnectSource(source);
            if (source.startsWith(watchCommand)) {
                Qt.callLater(() => usb.connectSource((watchCommand + " " + security.blockedDevices.map(d => d.port).join(",")).trim()));
            }
        }
    }

    function refreshDevices(): void {
        usb.disconnectSource(usb.listCommand);
        usb.connectSource(usb.listCommand);
    }

    function validPort(port: string): bool {
        return /^[0-9]+-[0-9]+(\.[0-9]+)*$/.test(port);
    }

    function receiveDevices(stdout: string): void {
        const list = [];
        for (const line of String(stdout).split("\n")) {
            const parts = line.split("\t");
            if (parts.length >= 3 && validPort(parts[0])) {
                list.push({ port: parts[0], kind: parts[1], name: parts[2] });
            }
        }
        const present = {};
        const ports = {};
        const nextNotified = {};
        const nextDismissed = {};
        for (const d of list) {
            const key = deviceKey(d);
            present[key] = true;
            ports[d.port] = true;
            nextNotified[key] = true;
            if (dismissed[key]) {
                nextDismissed[key] = true;
            }
            if (!notified[key] && !dismissed[key]) {
                run(libexec + "security-notify usb " + d.port);
            }
        }
        // Forgetting unplugged devices means plugging one in again is asked
        // about again, as a fresh event.
        notified = nextNotified;
        dismissed = nextDismissed;
        busy = onlyPorts(busy, p => ports[p] === true);
        errors = onlyPorts(errors, p => ports[p] === true);
        blockedDevices = list;
    }

    function maybeNotifyUpdates(): void {
        const since = number(status.updates_since);
        if (status.updates !== "waiting" || since === 0 || String(since) === notifiedUpdatesSince) {
            return;
        }
        if (Date.now() / 1000 - since > 86400) {
            notifiedUpdatesSince = String(since);
            run(libexec + "security-notify updates " + number(status.updates_security));
        }
    }

    // One-off commands. Their answers (a notification button, the result of
    // allowing a device) come back here by the command that was run.
    WildOS.CommandSource {
        id: shell
        onNewData: (source, data) => {
            disconnectSource(source);
            security.commandFinished(source, String(data.stdout).trim());
        }
    }

    // The numbered comment keeps every run its own source: the engine will not
    // start a command again while one with the same text is still waiting,
    // such as a notification for a device that has since been plugged back in.
    property int runCount: 0

    function run(command: string): void {
        runCount += 1;
        shell.connectSource(command + " #" + runCount);
    }

    function commandFinished(command: string, answer: string): void {
        const match = command.match(/ ([0-9]+-[0-9.]+) #/);
        const port = match ? match[1] : "";
        if (command.indexOf("security-notify usb ") >= 0) {
            if (answer === "allow") {
                allowDevice(port);
            } else if (answer === "keep") {
                keepBlocked(port);
            } else if (answer === "default") {
                showDevices();
            }
        } else if (command.indexOf("security-notify updates ") >= 0) {
            if (answer === "install") {
                openUpdates();
            }
        } else if (command.indexOf("usb-devices allow ") >= 0) {
            busy = onlyPorts(busy, p => p !== port);
            if (answer === "denied") {
                setError(port, qsTr("Only an administrator can allow USB devices."));
            } else if (answer === "failed") {
                setError(port, qsTr("This device couldn't be allowed. Unplug it and try again."));
            }
            refreshDevices();
            refreshStatus();
        }
    }

    function onlyPorts(map: var, keep: var): var {
        const next = {};
        for (const p in map) {
            if (keep(p)) {
                next[p] = map[p];
            }
        }
        return next;
    }

    function setError(port: string, message: string): void {
        const next = Object.assign({}, errors);
        next[port] = message;
        errors = next;
    }

    function allowDevice(port: string): void {
        if (!validPort(port) || busy[port]) {
            return;
        }
        const nextBusy = Object.assign({}, busy);
        nextBusy[port] = true;
        busy = nextBusy;
        errors = onlyPorts(errors, p => p !== port);
        run(libexec + "usb-devices allow " + port);
    }

    // Clicking the notification opens the flyout on its blocked devices: the
    // summary has a single one, several have a page.
    // The flyout is made the first time it opens, so it looks at
    // devicesNext then rather than waiting for a signal.
    property bool devicesNext: false
    signal devicesRequested()

    function showDevices(): void {
        if (pendingDevices.length === 0) {
            return;
        }
        if (expanded) {
            devicesRequested();
        } else {
            devicesNext = true;
            expanded = true;
        }
    }

    function keepBlocked(port: string): void {
        const next = Object.assign({}, dismissed);
        for (const d of blockedDevices) {
            if (d.port === port) {
                next[deviceKey(d)] = true;
            }
        }
        dismissed = next;
    }

    // Settings ships with Wild OS, but if it has gone the click still says
    // something rather than doing nothing. Started through the shell's
    // launcher, which brings an activation token, so an open Settings comes
    // to the front on the page instead of changing page behind (#351).
    function openSettings(page: string): void {
        const quoted = text => "'" + text.replace(/'/g, "'\\''") + "'";
        WildOS.AppLauncher.start(security.fullRepresentationItem ?? security, "org.wildos.settings", ["sh", "-c",
            'if command -v wildos-settings >/dev/null; then exec wildos-settings --page "$1"; fi; '
            + "notify-send -a 'Wild OS' -i preferences-system " + quoted(qsTr("Settings is missing")) + " "
            + quoted(qsTr("Reinstall it from the Store to change this.")),
            "sh", page]);
        expanded = false;
    }

    function openPrivacy(): void {
        openSettings("privacy");
    }

    // Security updates are system updates, which Settings installs; the
    // Store only handles apps.
    function openUpdates(): void {
        openSettings("update");
    }

    function act(what: string): void {
        if (what === "privacy") {
            openPrivacy();
        } else if (what === "updates") {
            openUpdates();
        } else if (what.indexOf("settings:") === 0) {
            openSettings(what.slice(9));
        } else if (what.indexOf("ignore:") === 0 || what.indexOf("unignore:") === 0) {
            const at = what.indexOf(":");
            const key = what.slice(at + 1);
            if (["encryption", "apps", "devices", "secureboot"].includes(key)) {
                run(libexec + "security-status " + what.slice(0, at) + " " + key);
                ignoreRefresh.restart();
            }
        } else if (what.indexOf("help:") === 0) {
            UI.Help.open(helpArticles[what.slice(5)] || "");
            expanded = false;
        }
    }

    onExpandedChanged: () => {
        if (security.expanded) {
            now = Date.now();
            refreshStatus();
            refreshDevices();
        }
    }

    Timer {
        running: security.expanded
        interval: 30000
        repeat: true
        onTriggered: security.now = Date.now()
    }

    Plasmoid.backgroundHints: PlasmaCore.Types.NoBackground
    // On the floating bar it fills its pill's height, so a click above or
    // below the highlight counts too.
    Plasmoid.constraintHints: WildOS.TaskbarStyle.spaced ? Plasmoid.CanFillArea : Plasmoid.NoHint
    Plasmoid.icon: "security-high"
    Plasmoid.title: qsTr("Security")
    // Never "needs attention": Plasma keeps a hidden taskbar on screen for as
    // long as anything on it says that, and a warning here can last for days.
    // Settings > Personalisation > Taskbar can hide the shield, but a
    // warning still brings it back: something that needs doing is never
    // tucked away. Undefined on a taskbar older than that switch, which
    // counts as shown. The panel only hides a Hidden widget as it loads,
    // so the button also takes no room while hidden (Chip).
    readonly property bool hiddenByChoice: WildOS.TaskbarStyle.securityIcon === false && level !== "attention"
    Plasmoid.status: level === "attention" ? PlasmaCore.Types.ActiveStatus
        : hiddenByChoice ? PlasmaCore.Types.HiddenStatus : PlasmaCore.Types.PassiveStatus
    toolTipMainText: level === "attention" ? qsTr("Action needed") : level === "checking" ? qsTr("Checking your protection")
        : level === "unchecked" ? uncheckedTitle : qsTr("Nothing needs your attention")
    toolTipSubText: level === "attention" ? warnings.map(a => a.status).join("\n") : qsTr("Click for details")

    preferredRepresentation: compactRepresentation
    compactRepresentation: Chip {
        security: security
    }
    fullRepresentation: Flyout {
        security: security
    }

    Component.onCompleted: {
        if (Plasmoid.hasOwnProperty("activationTogglesExpanded")) {
            Plasmoid.activationTogglesExpanded = true;
        }
    }
}
