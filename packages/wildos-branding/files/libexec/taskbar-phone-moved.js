// Moves the phone icon from beside the security chip to beside Wi-Fi, sound
// and battery. taskbar-items puts taskbar-phone-place.js in front of this.
panels().forEach(function (p) {
    if (p.widgets("org.wildos.phone").length > 0) {
        placePhone(p);
    }
});
