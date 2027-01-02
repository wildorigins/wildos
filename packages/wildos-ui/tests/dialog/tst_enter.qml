import QtQuick
import QtTest
import WildOS.UI as UI

Item {
    id: root
    width: 800
    height: 600
    property int pressed: 0

    UI.Dialog {
        id: dialog
        UI.TextField { id: first; onAccepted: last.forceActiveFocus() }
        UI.TextField { id: last; onAccepted: go.clicked() }
        UI.TextField { id: plain }
        Item { id: other; focus: true }
        buttons: [
            UI.Button { id: cancel; text: "Cancel"; onClicked: dialog.close() },
            UI.Button { id: go; kind: "primary"; text: "Go"; onClicked: root.pressed++ }
        ]
    }

    TestCase {
        name: "DialogEnter"
        when: windowShown

        function press(item, key) {
            root.pressed = 0;
            dialog.open();
            tryCompare(dialog, "opened", true);
            item.forceActiveFocus();
            keyClick(key);
            return root.pressed;
        }
        function cleanup() {
            dialog.close();
            tryCompare(dialog, "visible", false);
        }

        function test_movesOnWithoutPressing() {
            compare(press(first, Qt.Key_Return), 0);
            verify(last.activeFocus);
        }
        function test_pressesOnce_data() {
            return [{ tag: "Return", key: Qt.Key_Return }, { tag: "Enter", key: Qt.Key_Enter }];
        }
        function test_pressesOnce(data) {
            compare(press(last, data.key), 1);
        }
        function test_fieldWithoutItsOwn() {
            compare(press(plain, Qt.Key_Return), 1);
        }
        function test_afterAFieldWithItsOwn() {
            compare(press(last, Qt.Key_Return), 1);
            other.forceActiveFocus();
            keyClick(Qt.Key_Return);
            compare(root.pressed, 2);
        }
        function test_cancelHasTheKeyboard() {
            compare(press(cancel, Qt.Key_Return), 0);
            tryCompare(dialog, "visible", false);
        }
    }
}
