import QtQuick
import QtTest
import WildOS.UI as UI

// The button a menu drops from opens and closes it, however long it is held
// (#897), and a menu at the pointer still goes at the next press.
Item {
    id: root
    width: 700
    height: 500

    UI.IconButton {
        id: button
        x: 80
        y: 4
        iconName: "chevron-down"
        onClicked: menu.popup(button, 0, button.height + 4)
    }

    UI.IconButton {
        id: low
        x: 80
        y: 460
        iconName: "chevron-down"
        onClicked: menu.popup(low, 0, -menu.height - 6)
    }

    UI.IconButton {
        id: tile
        x: 300
        y: 100
        width: 200
        height: 200
        iconName: "folder"
    }

    UI.Menu {
        id: menu
        entries: [{ text: "First" }, { text: "Second" }]
    }

    TestCase {
        name: "MenuToggle"
        when: windowShown

        function init() {
            menu.close();
            tryCompare(menu, "visible", false);
        }

        function test_button_data() {
            const rows = [];
            for (const hold of [5, 70, 95, 300]) {
                rows.push({ tag: "below " + hold, from: button, hold: hold }, { tag: "above " + hold, from: low, hold: hold });
            }
            return rows;
        }

        function test_button(d) {
            for (let i = 0; i < 4; i++) {
                mousePress(d.from);
                wait(d.hold);
                mouseRelease(d.from);
                wait(400);
                compare(menu.visible, i % 2 === 0, "click " + (i + 1));
            }
        }

        // Clicks that come before the menu has finished opening or closing.
        function test_quick_data() {
            const rows = [];
            for (const pause of [20, 100, 200]) {
                for (const hold of [5, 60, 120]) {
                    rows.push({ tag: "below " + pause + " " + hold, from: button, pause: pause, hold: hold },
                              { tag: "above " + pause + " " + hold, from: low, pause: pause, hold: hold });
                }
            }
            return rows;
        }

        function test_quick(d) {
            mouseClick(d.from);
            wait(d.pause);
            verify(menu.visible, "opens");
            mousePress(d.from);
            wait(d.hold);
            mouseRelease(d.from);
            wait(400);
            verify(!menu.visible, "closes");
            wait(600);
        }

        function test_elsewhere() {
            mouseClick(button);
            tryCompare(menu, "opened", true);
            mousePress(root, 600, 400);
            tryCompare(menu, "visible", false);
            mouseRelease(root, 600, 400);
        }

        function test_atPointer() {
            menu.popup(tile, 60, 60);
            tryCompare(menu, "opened", true);
            mousePress(tile, 20, 180);
            tryCompare(menu, "visible", false);
            mouseRelease(tile, 20, 180);
        }

        function test_leftWithoutClick() {
            mouseClick(button);
            tryCompare(menu, "opened", true);
            mousePress(button);
            mouseMove(root, 600, 400);
            mouseRelease(root, 600, 400);
            wait(300);
            mouseClick(root, 600, 400);
            tryCompare(menu, "visible", false);
        }
    }
}
