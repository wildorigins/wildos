// The clock's flyout is two windows: Plasma's popup with the calendar, and
// the notifications card above it (org.wildos.clock's ClockFlyout). As on
// Windows 11, the pair slides in from the screen's side edge as one panel
// and slides back out to it when closed. KWin's sliding pop-ups effect would
// move each from its own place, so they arrived as two pieces.
//
// The clock names the two windows (their titles); the grab keeps the other
// pop-up effects off them. Both travel from the same edge at the same pace:
// the right one, or the left when the flyout sits on the left half of the
// screen (a taskbar on the left, Settings > Personalisation > Taskbar).

"use strict";

const titles = ["Wild OS clock calendar", "Wild OS clock notifications"];
const openTime = animationTime(300);
const closeTime = animationTime(200);

function ours(w) {
    return titles.indexOf(w.caption) >= 0;
}

function screenOf(w) {
    return w.screen ? w.screen.geometry : effects.virtualScreenGeometry;
}

// How far along x the window has to move to be just past the screen edge it
// comes from. Both windows of the flyout share their left edge closely
// enough that they cover it at the same speed.
function offscreen(w) {
    const s = screenOf(w);
    if (w.x + w.width / 2 < s.x + s.width / 2) {
        return s.x - (w.x + w.width);
    }
    return s.x + s.width - w.x;
}

effects.windowAdded.connect(w => {
    if (!ours(w)) {
        return;
    }
    effect.grab(w, Effect.WindowAddedGrabRole, true);
    // Scripted effects take only Qt's named curves; OutQuint is the nearest to
    // Wild OS's one ease out, cubic-bezier(.22, 1, .3, 1).
    w.wildosFlyoutSlide = animate({
        window: w,
        duration: openTime,
        animations: [
            { type: Effect.Translation, from: { value1: offscreen(w), value2: 0 }, to: { value1: 0, value2: 0 }, curve: QEasingCurve.OutQuint },
            { type: Effect.Opacity, from: 0.4, to: 1.0, curve: QEasingCurve.OutQuint }
        ]
    });
});

effects.windowClosed.connect(w => {
    if (!ours(w)) {
        return;
    }
    effect.grab(w, Effect.WindowClosedGrabRole, true);
    if (w.wildosFlyoutSlide !== undefined) {
        cancel(w.wildosFlyoutSlide);
    }
    animate({
        window: w,
        duration: closeTime,
        animations: [
            { type: Effect.Translation, from: { value1: 0, value2: 0 }, to: { value1: offscreen(w), value2: 0 }, curve: QEasingCurve.InCubic },
            { type: Effect.Opacity, from: 1.0, to: 0.4, curve: QEasingCurve.InCubic }
        ]
    });
});
