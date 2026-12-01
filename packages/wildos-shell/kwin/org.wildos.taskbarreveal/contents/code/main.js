// Tells plasmashell when an auto-hiding taskbar slides in or out, so the
// notification banners at the bottom of the screen rise above it while it
// shows and drop back to the edge when it hides. Plasma's panel doesn't say
// whether it is hidden; KWin hides it, so only KWin knows.
//
// Calls org.wildos.Shell.TaskbarHidden(x, y, hidden) on plasmashell, with a
// point in the middle of the taskbar, so only that screen's banners move.

// The same test as the underglow: a dock along the full width of the bottom
// edge of its screen.
function isTaskbar(w) {
    if (!w || w.deleted || !w.dock || !w.output) {
        return false;
    }
    const g = w.frameGeometry;
    const s = w.output.geometry;
    return g.x <= s.x + 1 && g.x + g.width >= s.x + s.width - 1
        && Math.abs(g.y + g.height - (s.y + s.height)) <= 1
        && g.height * 4 < g.width;
}

function report(w) {
    if (!isTaskbar(w)) {
        return;
    }
    const g = w.frameGeometry;
    callDBus("org.kde.plasmashell", "/org/wildos/Shell", "org.wildos.Shell", "TaskbarHidden",
             Math.round(g.x + g.width / 2), Math.round(g.y + g.height / 2), w.hidden);
}

function watch(w) {
    if (!w.dock) {
        return;
    }
    w.hiddenChanged.connect(() => report(w));
    w.frameGeometryChanged.connect(() => report(w));
    report(w);
}

workspace.windowAdded.connect(watch);
for (const w of workspace.stackingOrder) {
    watch(w);
}
