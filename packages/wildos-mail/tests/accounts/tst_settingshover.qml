import QtQuick
import QtTest
import WildOS.Mail
import WildOS.UI as UI

// The sections of Mail's settings stay lit with the pointer on their names,
// and a label that fits leaves the pointer to what is under it.
TestCase {
    id: test
    name: "settingshover"
    when: windowShown
    width: 1000
    height: 700
    visible: true

    SettingsPage {
        id: page
        anchors.fill: parent
    }

    MouseArea {
        id: area
        x: 700
        y: 640
        width: 200
        height: 40
        hoverEnabled: true
    }
    UI.Label {
        id: label
        x: 710
        y: 650
        width: 20
        text: "Fits once wide"
    }

    function names(item, out) {
        if (item.truncated !== undefined && item.text !== undefined && page.shownSections.some(s => s.name === item.text) && item.parent.parent.modelData !== undefined) {
            out.push(item);
        }
        for (const c of item.children) {
            names(c, out);
        }
        return out;
    }

    function test_sections() {
        const all = names(page, []);
        compare(all.length, page.shownSections.length);
        let dark = [];
        for (const name of all) {
            const row = name.parent.parent;
            if (row.modelData.id === page.section) {
                continue;
            }
            mouseMove(name, 9, name.height / 2);
            mouseMove(name, 10, name.height / 2);
            wait(30);
            if (Qt.colorEqual(row.color, "transparent")) {
                dark.push(name.text);
            }
        }
        compare(dark.join(", "), "");
    }
    function test_labelThatFits() {
        verify(label.truncated);
        label.width = 180;
        tryCompare(label, "truncated", false);
        mouseMove(area, 100, 38);
        mouseMove(label, 60, 8);
        mouseMove(label, 61, 8);
        tryCompare(area, "containsMouse", true, 500);
    }
}
