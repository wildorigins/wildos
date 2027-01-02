import QtQuick
import QtQuick.Templates as T
import QtTest
import WildOS.UI as UI

// A menu in a window of its own asks Wayland for its own x and y, and a
// second opening for the new ones (#976).
Item {
    id: root
    width: 700
    height: 500

    Item {
        id: part
        x: 40
        y: 30
        width: 600
        height: 400
    }

    UI.Menu {
        id: menu
        popupType: T.Popup.Window
        entries: [{ text: "First" }, { text: "Second" }]
    }

    TestCase {
        name: "MenuWindow"
        when: windowShown

        function test_place_data() {
            return [{ tag: "first", x: 120, y: 75 }, { tag: "again", x: 300, y: 210 }, { tag: "above", x: 10, y: -20 }];
        }
        function test_place(data) {
            menu.popup(part, data.x, data.y);
            tryCompare(menu, "opened", true);
            const window = menu.background.Window.window;
            verify(window !== root.Window.window, "opens in its own window");
            compare(menu.place.at.x, part.x + data.x);
            compare(menu.place.at.y, part.y + data.y);
            menu.close();
            tryCompare(menu, "visible", false);
        }
    }
}
