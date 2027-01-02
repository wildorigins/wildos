import QtQuick
import QtQuick.Window
import QtTest
import WildOS.UI

Item {
    id: root
    width: 700
    height: 600

    property int clicks: 0
    property var picks: []
    property int bound: 1

    Button { id: button; x: 20; y: 20; text: "Press"; onClicked: { ++root.clicks; dialog.open(); } }
    Toggle { id: toggle; x: 20; y: 80 }
    Slider { id: slider; x: 20; y: 130; width: 300; from: 0; to: 100; value: 50 }
    ComboBox {
        id: combo
        x: 380; y: 20; width: 200
        model: [{ value: "One", text: "One" }, { value: "Two", text: "Two" }, { value: "Three", text: "Three" }, { value: "Four", text: "Four" }]
        currentIndex: root.bound
        onActivated: index => root.bound = index
    }
    Menu { id: aboveMenu; above: true; x: 20; y: 400 - height; entries: [{ text: "Sleep" }, { text: "Restart" }, { text: "Shut down" }] }
    ComboBox { id: low; x: 380; y: 555; width: 200; model: [{ value: "One", text: "One" }, { value: "Two", text: "Two" }, { value: "Three", text: "Three" }, { value: "Four", text: "Four" }] }
    Segments {
        id: segments
        x: 20; y: 200
        model: [{ value: "a", text: "First" }, { value: "b", text: "Second" }, { value: "c", text: "Third" }]
        current: "a"
        onPicked: value => { root.picks.push(value); segments.current = value; }
    }
    Loader {
        id: background
        x: 20; y: 260
        active: false
        asynchronous: true
        sourceComponent: Segments {
            model: [{ value: "a", text: "First" }, { value: "b", text: "Second" }]
            current: "b"
        }
    }
    Button {
        id: menuButton
        x: 20; y: 320
        text: "More"
        onClicked: menu.open()
        Menu {
            id: menu
            y: menuButton.height + 4
            entries: [{ text: "Copy" }, { text: "Paste" }]
        }
    }
    Dialog { id: dialog; title: "Question"; Item { width: 200; height: 60 } }

    TestCase {
        name: "Controls"
        when: windowShown

        function init() {
            root.picks = [];
            root.clicks = 0;
            root.bound = 1;
            combo.currentIndex = Qt.binding(() => root.bound);
        }

        function middle(item) { return item.mapToItem(root, item.width / 2, item.height / 2); }

        function test_toggleClick() {
            toggle.checked = false;
            mouseClick(toggle, toggle.width - 21, toggle.height / 2);
            compare(toggle.checked, true);
            mouseClick(toggle, toggle.width - 21, toggle.height / 2);
            compare(toggle.checked, false);
        }
        function test_toggleDrag() {
            toggle.checked = false;
            wait(400);
            const x = toggle.width - 34, y = toggle.height / 2;
            mousePress(toggle, x, y);
            for (let i = 1; i <= 25; ++i) mouseMove(toggle, x + i, y, 4, Qt.LeftButton);
            wait(100);
            mouseRelease(toggle, x + 25, y);
            compare(toggle.checked, true);
        }
        function test_toggleFlick() {
            toggle.checked = false;
            wait(400);
            const x = toggle.width - 34, y = toggle.height / 2;
            mousePress(toggle, x, y);
            for (let i = 1; i <= 6; ++i) mouseMove(toggle, x + i * 2, y, 3, Qt.LeftButton);
            wait(3);
            mouseRelease(toggle, x + 12, y);
            compare(toggle.checked, true);
        }
        function test_toggleKey() {
            toggle.checked = false;
            toggle.forceActiveFocus(Qt.TabFocusReason);
            keyClick(Qt.Key_Space);
            compare(toggle.checked, true);
        }
        function test_slider() {
            slider.value = 50;
            const y = slider.height / 2;
            mousePress(slider, 8 + 0.8 * (slider.availableWidth - 16) + slider.leftPadding, y);
            fuzzyCompare(slider.value, 80, 1.5);
            const bubble = Array.from(slider.children).find(c => c.transformOrigin === Item.Bottom && c.sourceComponent);
            verify(bubble);
            for (let i = 0; i < 8; ++i) {
                mouseMove(slider, 240 - i * 12, y, 5, Qt.LeftButton);
                compare(bubble.rotation, 0, "upright while it slides");
            }
            for (let i = 0; i < 12; ++i) mouseMove(slider, 240 + i * 14, y, 5, Qt.LeftButton);
            compare(slider.value, 100);
            compare(slider.background.transform[0].xScale > 1.01, !Style.reducedMotion);
            compare(bubble.rotation > 1, !Style.reducedMotion, "leans past the end");
            mouseRelease(slider, 394, y);
            compare(slider.value, 100);
            tryVerify(() => Math.abs(slider.background.transform[0].xScale - 1) < 0.0001, 2000);
            slider.forceActiveFocus(Qt.TabFocusReason);
            keyClick(Qt.Key_PageDown);
            compare(slider.value, 90);
        }
        function test_comboClick() {
            mouseClick(combo);
            tryCompare(combo.popup, "opened", true);
            wait(400);
            verify(combo.popup.visible, "stays open after the click");
            const top = combo.popup.contentItem.mapToItem(root, 0, 0).y;
            verify(top >= combo.y + combo.height, "below the box: " + top);
            mouseClick(root, 390 + 40, top + 32 * 2 + 16);
            tryCompare(combo.popup, "visible", false);
            verify(root.bound !== 1);
            compare(combo.currentIndex, root.bound);
            root.bound = 0;
            compare(combo.currentIndex, 0);
        }
        function test_comboSlide() {
            const c = middle(combo);
            mousePress(root, c.x, c.y);
            tryCompare(combo.popup, "opened", true);
            wait(300);
            const top = combo.popup.contentItem.mapToItem(root, 0, 0).y;
            const target = top + combo.popup.contentItem.height - 12;
            for (let i = 0; i <= 10; ++i) mouseMove(root, c.x, c.y + (target - c.y) * i / 10, 8, Qt.LeftButton);
            mouseRelease(root, c.x, target);
            compare(root.bound, 3);
            compare(combo.currentIndex, 3);
            tryCompare(combo.popup, "visible", false);
        }
        function test_comboUp() {
            mouseClick(low);
            tryCompare(low.popup, "opened", true);
            wait(300);
            const bottom = low.popup.contentItem.mapToItem(root, 0, low.popup.contentItem.height).y;
            verify(bottom <= low.y, "above the box: " + bottom);
            keyClick(Qt.Key_Escape);
            tryCompare(low.popup, "visible", false);
        }
        function test_comboKeys() {
            combo.forceActiveFocus(Qt.TabFocusReason);
            keyClick(Qt.Key_Down);
            compare(combo.currentIndex, 2);
            keyClick(Qt.Key_Space);
            tryCompare(combo.popup, "opened", true);
            keyClick(Qt.Key_Down);
            keyClick(Qt.Key_Return);
            compare(combo.currentIndex, 3);
            tryCompare(combo.popup, "visible", false);
        }
        function test_segments() {
            segments.current = "a";
            const third = [segments.width - 25, segments.height / 2];
            mouseClick(segments, third[0], third[1]);
            compare(root.picks, ["c"]);
            root.picks = [];
            mousePress(segments, third[0], third[1]);
            for (let i = 0; i <= 10; ++i) mouseMove(segments, third[0] + (20 - third[0]) * i / 10, third[1], 5, Qt.LeftButton);
            mouseRelease(segments, 20, third[1]);
            compare(root.picks, ["a"]);
        }
        // Made in the background, as the installer's pages are.
        function test_segmentsLoadedInBackground() {
            background.active = true;
            tryVerify(() => background.item !== null);
            wait(50);
            verify(background.item.background.children[0].visible, "the choice is filled");
            verify(background.item.implicitWidth > 60, "as wide as its choices");
        }
        // Its button is still on its way up from the click.
        function test_menuOpensFromButtonAtRest() {
            for (let i = 0; i < 2; ++i) {
                mousePress(menuButton);
                wait(120);
                mouseRelease(menuButton);
                tryCompare(menu, "opened", true);
                wait(50);
                compare(menu.background.mapToItem(root, 0, 0).x, menuButton.x);
                wait(500);
                compare(menu.background.mapToItem(root, 0, 0).x, menuButton.x);
                compare(menu.background.mapToItem(root, 0, 0).y, menuButton.y + menuButton.height + 4);
                menu.close();
                tryCompare(menu, "visible", false, 1000);
            }
        }
        // Start's shutdown menu: over its button, but belonging to all of Start.
        function test_menuAboveOpensUpwards() {
            aboveMenu.open();
            tryCompare(aboveMenu, "opened", true);
            verify(aboveMenu.openedUpwards());
            compare(aboveMenu.y + aboveMenu.height, 400);
            aboveMenu.close();
            tryCompare(aboveMenu, "visible", false, 1000);
        }
        function test_dialog() {
            mouseClick(button);
            compare(root.clicks, 1);
            tryCompare(dialog, "opened", true);
            wait(100);
            dialog.close();
            tryCompare(dialog, "visible", false, 1000);
            mouseClick(button);
            tryCompare(dialog, "opened", true);
            keyClick(Qt.Key_Escape);
            tryCompare(dialog, "visible", false, 1000);
        }
        function test_buttonDoesNotWait() {
            mousePress(button);
            mouseRelease(button);
            compare(root.clicks, 1);
            dialog.close();
            tryCompare(dialog, "visible", false, 1000);
        }
    }
}
