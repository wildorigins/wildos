// The clock's flyout is two windows: Plasma's popup with the calendar, and
// the notifications card above it (org.wildos.clock's ClockFlyout). KWin's
// sliding pop-ups effect slid each from its own place, so they arrived as
// two pieces. Here both come the same distance at the same pace and fade in,
// so the column moves as one panel, as Windows' does, and both drop away
// together when it closes.
//
// The clock names the two windows (their titles); the grab keeps sliding
// pop-ups off them. They come from the taskbar's side, which can be any edge
// of the screen (Settings > Personalisation > Taskbar), so the direction is
// read from the panel nearest the window.

"use strict";

const titles = ["Wild OS clock calendar", "Wild OS clock notifications"];
const openTime = animationTime(250);
const closeTime = animationTime(160);
const rise = 48;

function ours(w) {
    return titles.indexOf(w.caption) >= 0;
}

// Towards the bar, one step in x or y: the side of the window the nearest
// panel lies on. Upright panels are on the left or right.
function towardsBar(w) {
    let bar = null;
    let nearest = Infinity;
    for (const d of effects.stackingOrder) {
        if (!d.dock) {
            continue;
        }
        const dx = Math.max(0, d.x - (w.x + w.width), w.x - (d.x + d.width));
        const dy = Math.max(0, d.y - (w.y + w.height), w.y - (d.y + d.height));
        if (dx + dy < nearest) {
            nearest = dx + dy;
            bar = d;
        }
    }
    if (!bar) {
        return { x: 0, y: 1 };
    }
    if (bar.height > bar.width) {
        return { x: bar.x + bar.width / 2 < w.x + w.width / 2 ? -1 : 1, y: 0 };
    }
    return { x: 0, y: bar.y + bar.height / 2 > w.y + w.height / 2 ? 1 : -1 };
}

effects.windowAdded.connect(w => {
    if (!ours(w)) {
        return;
    }
    effect.grab(w, Effect.WindowAddedGrabRole, true);
    const to = towardsBar(w);
    // Scripted effects take only Qt's named curves; OutQuint is the nearest to
    // Wild OS's one ease out, cubic-bezier(.22, 1, .3, 1).
    w.wildosFlyoutSlide = animate({
        window: w,
        duration: openTime,
        animations: [
            { type: Effect.Translation, from: { value1: to.x * rise, value2: to.y * rise }, to: { value1: 0, value2: 0 }, curve: QEasingCurve.OutQuint },
            { type: Effect.Opacity, from: 0.0, to: 1.0, curve: QEasingCurve.OutQuint }
        ]
    });
});

effects.windowClosed.connect(w => {
    if (!ours(w)) {
        return;
    }
    effect.grab(w, Effect.WindowClosedGrabRole, true);
    const to = towardsBar(w);
    if (w.wildosFlyoutSlide !== undefined) {
        cancel(w.wildosFlyoutSlide);
    }
    animate({
        window: w,
        duration: closeTime,
        animations: [
            { type: Effect.Translation, from: { value1: 0, value2: 0 }, to: { value1: to.x * rise / 2, value2: to.y * rise / 2 }, curve: QEasingCurve.InCubic },
            { type: Effect.Opacity, from: 1.0, to: 0.0, curve: QEasingCurve.InCubic }
        ]
    });
});
