pragma Singleton

import QtQuick
import WildOS.Settings

// Opens Protect this PC's guided set-up from Advanced protection. One
// window at a time: a second click brings the open one forward. Closing
// it destroys it, so the PINs and keys its pages held go with it.
QtObject {
    id: setup

    property var setupWindow: null

    function open() {
        if (setupWindow) {
            setupWindow.show();
            setupWindow.raise();
            setupWindow.requestActivate();
            return;
        }
        const component = Qt.createComponent("WildOS.Settings", "ProtectWindow");
        if (component.status !== Component.Ready) {
            console.warn(component.errorString());
            return;
        }
        const win = component.createObject(null);
        win.closing.connect(() => {
            if (setup.setupWindow === win) {
                setup.setupWindow = null;
            }
            win.destroy(1000);
        });
        setupWindow = win;
        win.show();
        win.requestActivate();
    }
}
