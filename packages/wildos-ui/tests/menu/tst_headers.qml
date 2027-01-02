import QtQuick
import QtTest
import WildOS.UI

// Headings are drawn wherever they are: first, last, and after a separator.
Item {
    id: root
    width: 500
    height: 500

    Menu {
        id: menu
        entries: [
            { header: "Pinned" }, { text: "One" }, { separator: true },
            { header: "Recent" }, { text: "Two" }
        ]
    }

    Menu {
        id: declared
        MenuHeader { text: "Microphone" }
        MenuItem { text: "Built in" }
    }

    TestCase {
        name: "MenuHeaders"
        when: windowShown

        function test_shown_data() {
            return [{ tag: "entries", menu: menu, rows: 5, first: "Pinned" }, { tag: "declared", menu: declared, rows: 2, first: "Microphone" }];
        }
        function test_shown(data) {
            data.menu.popup(root, 20, 20);
            tryCompare(data.menu, "opened", true);
            compare(data.menu.count, data.rows);
            compare(data.menu.itemAt(0).text, data.first);
            for (let i = 0; i < data.rows; ++i) {
                verify(data.menu.itemAt(i).visible, "row " + i);
                verify(data.menu.itemAt(i).height > 0, "row " + i);
            }
            data.menu.close();
            tryCompare(data.menu, "visible", false);
        }
    }
}
