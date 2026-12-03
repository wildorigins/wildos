import QtQuick
import QtQuick.Controls as QQC
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// Outlook's Sweep: everything from one sender in this folder, once or from
// now on. The four choices and their wording are Outlook's; the last three
// become rules, so they keep working as new mail arrives.
UI.Dialog {
    id: sweep

    property string key
    property string folderName
    property var targets: []

    function ask(k) {
        key = k;
        const parts = k.split("\x1f");
        const account = parts[0];
        const here = parts[1];
        const own = MailEngine.moveTargets(account);
        const current = own.find(f => f.fullName === here);
        folderName = current ? current.name : here;
        const list = [{ value: "", text: qsTr("Deleted items") }];
        for (const f of own) {
            if (f.fullName !== here && f.role !== "trash" && f.role !== "outbox") {
                list.push({ value: f.fullName, text: "    ".repeat(Math.max(0, f.depth)) + f.name });
            }
        }
        targets = list;
        target.currentIndex = 0;
        choices.checkedButton = first;
        text = qsTr("Messages from %1").arg(MailEngine.senderNameOf(k));
        open();
        first.forceActiveFocus();
    }

    title: qsTr("Sweep")

    QQC.ButtonGroup {
        id: choices
    }
    ColumnLayout {
        Layout.fillWidth: true
        spacing: 4
        UI.RadioButton {
            id: first
            Layout.fillWidth: true
            readonly property int choice: 0
            QQC.ButtonGroup.group: choices
            text: qsTr("Move all messages from the %1 folder").arg(sweep.folderName)
        }
        UI.RadioButton {
            Layout.fillWidth: true
            readonly property int choice: 1
            QQC.ButtonGroup.group: choices
            text: qsTr("Move all messages from the %1 folder and any future messages").arg(sweep.folderName)
        }
        UI.RadioButton {
            Layout.fillWidth: true
            readonly property int choice: 2
            QQC.ButtonGroup.group: choices
            text: qsTr("Always keep the latest message and move the rest")
        }
        UI.RadioButton {
            Layout.fillWidth: true
            readonly property int choice: 3
            QQC.ButtonGroup.group: choices
            text: qsTr("Always move messages older than 10 days")
        }
    }
    ColumnLayout {
        Layout.fillWidth: true
        Layout.topMargin: 10
        spacing: 6
        UI.Label {
            text: qsTr("Move to")
            size: 12
            color: UI.Style.inkMuted
        }
        UI.ComboBox {
            id: target
            Layout.fillWidth: true
            accessibleName: qsTr("Move to")
            model: sweep.targets
        }
    }

    buttons: [
        UI.Button {
            text: qsTr("Cancel")
            onClicked: sweep.close()
        },
        UI.Button {
            kind: "primary"
            text: qsTr("OK")
            onClicked: {
                MailEngine.sweep(sweep.key, choices.checkedButton ? choices.checkedButton.choice : 0, target.currentValue ?? "");
                sweep.close();
            }
        }
    ]
}
