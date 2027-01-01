// A window that snaps glides from where it was to its new place, as on
// Windows: the snap layouts (org.wildos.snap), Windows key + arrows, a
// window dropped on a screen edge and a window sent to another screen.
// KWin moves a window there in one step.
//
// Any change of place or size that the person is not making by dragging
// counts, except maximising and full screen (KWin's maximise effect draws
// those) and small changes, which are an app adjusting its own window.
//
// On the scrolling strip a swap that also slides the view is told apart by
// the tiling plugin: the columns change places on the strip while the camera
// catches up with them. Summing a strip (world) translation and a camera
// translation, with the camera a little slower, makes the active window
// nudge towards the move and settle back in its new frame while the next
// window enters from the edge and the previous one leaves on the far side.

"use strict";

// Read again when KDE's animation speed changes; 0 with reduced motion.
let duration = 0;
let stripWorldTime = 0;
let stripCameraTime = 0;

function loadConfig() {
    duration = animationTime(250);
    stripWorldTime = animationTime(440);
    stripCameraTime = animationTime(500);
}
// Smaller than this in every direction is an app adjusting itself.
const least = 48;
// A maximise or full screen change and the geometry change it brings arrive
// together; changes this soon after one are left to the maximise effect.
const settle = 400;
// EffectWindow data role shared with the tiling plugin (above the roles
// KWin reserves for itself).
const stripRole = 1001;

// Snapped windows beside an edge being dragged follow the pointer (the tiling
// plugin and KWin's own tiles), and the last step of one can land just after
// the button is let go.
let dragged = 0;

function edgeDragged() {
    return Date.now() - dragged < settle || effects.stackingOrder.some(w => w.resize);
}

function glides(w) {
    return w.normalWindow && w.visible && !w.minimized && !w.fullScreen && !w.move && !w.resize;
}

function stopGlide(w) {
    const ids = w.wildosGlide;
    delete w.wildosGlide;
    delete w.wildosGlideEnd;
    if (ids !== undefined) {
        cancel(ids);
    }
}

function beginGlide(w, animations, total) {
    stopGlide(w);
    w.wildosGlideEnd = Date.now() + total;
    w.wildosGlide = animate({
        window: w,
        duration: total,
        animations: animations
    });
}

function number(value) {
    const n = Number(value);
    return isFinite(n) ? n : null;
}

// The tiling plugin's note for a strip swap: old and new places and how much
// of the move is the camera sliding along the strip.
function stripData(data) {
    if (!data || typeof data !== "object" || data.pending === true) {
        return null;
    }
    const values = {
        oldX: number(data.oldX),
        oldY: number(data.oldY),
        oldW: number(data.oldW),
        oldH: number(data.oldH),
        newX: number(data.newX),
        newY: number(data.newY),
        newW: number(data.newW),
        newH: number(data.newH),
        camX: number(data.camX),
        camY: number(data.camY)
    };
    const keys = ["oldX", "oldY", "oldW", "oldH", "newX", "newY", "newW", "newH", "camX", "camY"];
    for (let i = 0; i < keys.length; ++i) {
        if (values[keys[i]] === null) {
            return null;
        }
    }
    return values;
}

function onWindowData(w, role) {
    if (role !== stripRole || !w || w.deleted) {
        return;
    }
    const marker = w.data(stripRole);
    const data = stripData(marker);
    if (!data) {
        return;
    }
    // Take the note away before animating, so it cannot be used twice.
    w.setData(stripRole, null);
    // At the start of the glide the window is shown at its old place, so the
    // two translations add up to old - new. The world part ends with the
    // column's new place on the strip; the camera part carries the view the
    // rest of the way, but starts and runs slower.
    const totalX = data.oldX - data.newX - (data.newW / 2 - data.oldW / 2);
    const totalY = data.oldY - data.newY - (data.newH / 2 - data.oldH / 2);
    const worldX = totalX - data.camX;
    const worldY = totalY - data.camY;
    const worldTime = stripWorldTime;
    const cameraTime = stripCameraTime;
    const totalTime = Math.max(worldTime, cameraTime);
    if (totalTime <= 0) {
        return;
    }
    const animations = [];
    if (Math.abs(data.oldW - data.newW) >= 0.5 || Math.abs(data.oldH - data.newH) >= 0.5) {
        animations.push({
            type: Effect.Size,
            from: { value1: data.oldW, value2: data.oldH },
            to: { value1: data.newW, value2: data.newH },
            duration: totalTime,
            curve: QEasingCurve.OutCubic
        });
    }
    if (Math.abs(worldX) >= 0.5 || Math.abs(worldY) >= 0.5) {
        animations.push({
            type: Effect.Translation,
            from: { value1: worldX, value2: worldY },
            to: { value1: 0, value2: 0 },
            duration: Math.max(1, worldTime),
            curve: QEasingCurve.OutCubic
        });
    }
    if (Math.abs(data.camX) >= 0.5 || Math.abs(data.camY) >= 0.5) {
        animations.push({
            type: Effect.Translation,
            from: { value1: data.camX, value2: data.camY },
            to: { value1: 0, value2: 0 },
            duration: Math.max(1, cameraTime),
            curve: QEasingCurve.OutCubic
        });
    }
    if (animations.length === 0) {
        return;
    }
    // The geometry changes of this relayout may arrive just after the note;
    // keep the ordinary glide from taking over while this one runs.
    w.wildosStripQuiet = Date.now() + totalTime + 120;
    beginGlide(w, animations, totalTime);
}

function manage(w) {
    w.windowMaximizedStateAboutToChange.connect(win => { win.wildosGlideQuiet = Date.now(); });
    w.windowMaximizedStateChanged.connect(win => { win.wildosGlideQuiet = Date.now(); });
    w.windowFullScreenChanged.connect(win => { win.wildosGlideQuiet = Date.now(); });
    w.windowFrameGeometryChanged.connect(onGeometry);
    w.windowFinishUserMovedResized.connect(win => {
        if (win.wildosResizing) {
            dragged = Date.now();
        }
        win.wildosResizing = false;
    });
    w.windowStartUserMovedResized.connect(win => { win.wildosResizing = win.resize; });
}

function onGeometry(w, old) {
    if (!glides(w) || (w.wildosGlideQuiet && Date.now() - w.wildosGlideQuiet < settle)) {
        return;
    }
    const marker = w.data(stripRole);
    if (marker && typeof marker === "object" && marker.pending === true) {
        return;
    }
    if (w.wildosStripQuiet && Date.now() < w.wildosStripQuiet) {
        return;
    }
    const now = w.geometry;
    const moved = Math.abs(now.x - old.x) >= least || Math.abs(now.y - old.y) >= least;
    const resized = Math.abs(now.width - old.width) >= least || Math.abs(now.height - old.height) >= least;
    if ((!moved && !resized) || edgeDragged()) {
        return;
    }
    // A second snap during a glide starts again from KWin's last place.
    const from = old;
    // Scripted effects take only Qt's named curves; OutQuint is the nearest to
    // Wild OS's one ease out, cubic-bezier(.22, 1, .3, 1).
    beginGlide(w, [{
        type: Effect.Size,
        from: { value1: from.width, value2: from.height },
        to: { value1: now.width, value2: now.height },
        curve: QEasingCurve.OutQuint
    }, {
        type: Effect.Translation,
        from: {
            value1: from.x - now.x - (now.width / 2 - from.width / 2),
            value2: from.y - now.y - (now.height / 2 - from.height / 2)
        },
        to: { value1: 0, value2: 0 },
        curve: QEasingCurve.OutQuint
    }], duration);
}

effect.animationEnded.connect(w => {
    if (w.wildosGlide !== undefined && Date.now() + 20 >= (w.wildosGlideEnd || 0)) {
        delete w.wildosGlide;
        delete w.wildosGlideEnd;
    }
});
// A window that has just opened is often still being placed and sized by
// its app; that is not a snap.
effects.windowAdded.connect(w => {
    manage(w);
    w.wildosGlideQuiet = Date.now() + 400;
});
effects.windowDataChanged.connect(onWindowData);
for (const w of effects.stackingOrder) {
    manage(w);
}

effect.configChanged.connect(loadConfig);
loadConfig();
