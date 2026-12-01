// Puts the phone icon on a taskbar made before it existed, just before the
// camera and microphone lights (or the security chip where there are none).
// It takes no room until a phone is linked. New accounts get it from the
// Wild OS layout; a taskbar that has it already is left alone.
// taskbar-items runs this once per account, on a running shell.
panels().forEach(function (p) {
    if (p.widgets("org.wildos.phone").length > 0) {
        return;
    }
    var after = p.widgets("org.wildos.lights");
    if (after.length === 0) {
        after = p.widgets("org.wildos.protected");
    }
    if (after.length === 0) {
        return;
    }
    var locked = p.locked;
    p.locked = false;
    // A widget dropped on the left half of another goes just before it
    // (taskbar-updates.js explains the drop position and the size).
    var g = after[0].geometry;
    var item = p.addWidget("org.wildos.phone", g.x + g.width * 0.25, g.y + g.height / 2, 27, g.height);
    if (item) {
        item.currentConfigGroup = [];
        item.writeConfig("immutability", 2);
        item.locked = true;
    }
    p.locked = locked;
});
