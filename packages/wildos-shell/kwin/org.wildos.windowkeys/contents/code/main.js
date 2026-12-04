// Windows key shortcuts as Windows 11 has them, where KWin has no action
// or does something else with the keys:
//
//   Win+Up         maximise; a window snapped to a half goes to the top
//                  quarter, one in a bottom quarter back to the half
//   Win+Down       restore a maximised window; a snapped half goes to the
//                  bottom quarter, a top quarter back to the half; anything
//                  else is minimised
//   Win+Home       minimise every window but the one in use, and again to
//                  bring them back
//   Win+M          minimise every window; Win+Shift+M brings them back
//   Win+X          the Start button's menu
//   Win+A          quick settings
//   Win+Alt+D      the clock's calendar and notifications
//
// KWin's quick tile top and bottom give up Win+Up and Win+Down (branding's
// kglobalshortcutsrc, and window-keys for accounts made before this).

"use strict";

// A snapped window may sit a few pixels off its share of the screen
// (rounding, an app that sizes in steps of a character).
const slack = 12;

function inUse() {
    const w = workspace.activeWindow;
    return w && w.normalWindow && !w.desktopWindow && !w.dock ? w : null;
}

// Which half or quarter of its screen a window fills: { side: "Left" or
// "Right", row: "" for the full height, "Top" or "Bottom" }, or null when
// it is not snapped to one.
function snapped(w) {
    const area = workspace.clientArea(KWin.MaximizeArea, w);
    const g = w.frameGeometry;
    const near = (a, b) => Math.abs(a - b) <= slack;
    const half = near(g.width, area.width / 2);
    const left = half && near(g.x, area.x);
    const right = half && near(g.x + g.width, area.x + area.width);
    if (!left && !right) {
        return null;
    }
    let row = null;
    if (near(g.y, area.y) && near(g.height, area.height)) {
        row = "";
    } else if (near(g.y, area.y) && near(g.height, area.height / 2)) {
        row = "Top";
    } else if (near(g.y + g.height, area.y + area.height) && near(g.height, area.height / 2)) {
        row = "Bottom";
    }
    return row === null ? null : { side: left ? "Left" : "Right", row: row };
}

function up() {
    const w = inUse();
    if (!w || w.maximizeMode === 3 || w.fullScreen) {
        return;
    }
    const at = snapped(w);
    if (at && at.row === "") {
        workspace["slotWindowQuickTileTop" + at.side]();
    } else if (at && at.row === "Bottom") {
        workspace["slotWindowQuickTile" + at.side]();
    } else if (w.maximizable) {
        w.setMaximize(true, true);
    }
}

function down() {
    const w = inUse();
    if (!w || w.fullScreen) {
        return;
    }
    if (w.maximizeMode !== 0) {
        w.setMaximize(false, false);
        return;
    }
    const at = snapped(w);
    if (at && at.row === "") {
        workspace["slotWindowQuickTileBottom" + at.side]();
    } else if (at && at.row === "Top") {
        workspace["slotWindowQuickTile" + at.side]();
    } else if (w.minimizable) {
        w.minimized = true;
    }
}

// The windows a "minimise everything" touches: those on the taskbar on
// the desktop being shown, on every screen, as on Windows.
function onTaskbar(w) {
    return w.normalWindow && w.minimizable && !w.skipTaskbar
        && (w.onAllDesktops || w.desktops.indexOf(workspace.currentDesktop) !== -1);
}

// Brought back bottom first, so they stack as they did.
function bringBack(windows) {
    windows.filter(w => w && w.minimized)
        .sort((a, b) => a.stackingOrder - b.stackingOrder)
        .forEach(w => { w.minimized = false; });
}

// Win+Home, which Windows calls Aero Shake.
let shaken = null;

function minimiseOthers() {
    const keep = inUse();
    if (shaken && shaken.keep === keep && shaken.windows.some(w => w && w.minimized)) {
        bringBack(shaken.windows);
        shaken = null;
        if (keep) {
            workspace.activeWindow = keep;
        }
        return;
    }
    if (!keep) {
        return;
    }
    // Its own dialogs stay with it.
    const others = workspace.windowList().filter(w => w !== keep && onTaskbar(w) && !w.minimized && w.transientFor !== keep);
    others.forEach(w => { w.minimized = true; });
    shaken = others.length > 0 ? { keep: keep, windows: others } : null;
}

let allMinimised = [];

function minimiseAll() {
    const windows = workspace.windowList().filter(w => onTaskbar(w) && !w.minimized);
    windows.forEach(w => { w.minimized = true; });
    // A second Win+M finds nothing new, and Win+Shift+M still brings back
    // the first lot.
    if (windows.length > 0) {
        allMinimised = windows;
    }
    shaken = null;
}

function restoreMinimised() {
    bringBack(allMinimised);
    allMinimised = [];
}

// The Start button, quick settings and the clock are in plasmashell; the
// taskbar on the screen in use answers, or the main screen's when that one
// has none (org.wildos.shell's ShellRequests).
function askShell(what) {
    const screen = workspace.activeScreen;
    callDBus("org.kde.plasmashell", "/org/wildos/Shell", "org.wildos.Shell", "Open", what, screen ? screen.name : "");
}

registerShortcut("Wild OS maximise", "Maximise the window, or snap it up", "Meta+Up", up);
registerShortcut("Wild OS restore or minimise", "Restore or minimise the window, or snap it down", "Meta+Down", down);
registerShortcut("Wild OS minimise others", "Minimise every window but the one in use", "Meta+Home", minimiseOthers);
registerShortcut("Wild OS minimise all", "Minimise every window", "Meta+M", minimiseAll);
registerShortcut("Wild OS restore minimised", "Bring back the minimised windows", "Meta+Shift+M", restoreMinimised);
registerShortcut("Wild OS start menu", "Open the Start button's menu", "Meta+X", () => askShell("startmenu"));
registerShortcut("Wild OS quick settings", "Open quick settings", "Meta+A", () => askShell("quicksettings"));
registerShortcut("Wild OS calendar", "Open the calendar and notifications", "Meta+Alt+D", () => askShell("calendar"));
