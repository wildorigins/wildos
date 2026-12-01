// Puts the phone icon on a taskbar made before it existed, just before the
// camera and microphone lights (or the security chip where there are none).
// It takes no room until a phone is linked. New accounts get it from the
// Wild OS layout; a taskbar that has it already is left alone.
// taskbar-items runs this once per account, on a running shell.
panels().forEach(function (p) {
    if (p.widgets("org.wildos.phone").length > 0) {
        return;
    }
    // The lights take no room while nothing records; a drop on a widget
    // with no width lands at the start of the taskbar.
    var after = p.widgets("org.wildos.lights");
    if (after.length === 0 || after[0].geometry.width < 1) {
        after = p.widgets("org.wildos.protected");
    }
    if (after.length === 0) {
        return;
    }
    var locked = p.locked;
    p.locked = false;
    // A widget dropped at the very left of another goes just before it; a
    // quarter of the way in put it after the shield on a real taskbar
    // (taskbar-updates.js explains the size).
    var g = after[0].geometry;
    var item = p.addWidget("org.wildos.phone", g.x + 1, g.y + g.height / 2, 27, g.height);
    if (item) {
        item.currentConfigGroup = [];
        item.writeConfig("immutability", 2);
        item.locked = true;
    }
    p.locked = locked;
});
