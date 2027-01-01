import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts
import WildOS.UI as UI

// A game no launcher knows about: its program is picked, then what to call it.
UI.Dialog {
    id: dialog

    property var draft: ({})
    signal added(string name)

    function start() {
        picker.open();
    }

    title: qsTr("Add a game")
    text: qsTr("Windows games run with Wild OS Proton. The game's own files stay where they are.")
    onOpened: {
        name.forceActiveFocus();
        name.selectAll();
    }

    function add() {
        const entry = Object.assign({}, draft, { title: name.text.trim() });
        if (ManualLibrary.saveEntry(entry).length > 0) {
            close();
            added(entry.title);
        } else {
            problem.text = Say.engine(ManualLibrary.lastError);
        }
    }

    FileDialog {
        id: picker
        title: qsTr("Choose the game's program")
        nameFilters: [qsTr("Games") + " (*.exe *.EXE *.x86_64 *.sh *.AppImage *.desktop)", qsTr("All files") + " (*)"]
        onAccepted: {
            dialog.draft = ManualLibrary.draftFromFile(selectedFile);
            problem.text = Say.engine(ManualLibrary.lastError);
            name.text = dialog.draft.title ?? "";
            dialog.open();
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 8

        UI.Label {
            text: qsTr("Name")
            size: 13
        }
        UI.TextField {
            id: name
            Layout.fillWidth: true
            maximumLength: 120
            Accessible.name: qsTr("Name")
            onAccepted: if (addButton.enabled) dialog.add()
        }
        UI.Label {
            Layout.fillWidth: true
            text: dialog.draft.executable ?? ""
            size: 12
            color: UI.Style.inkMuted
            elide: Text.ElideMiddle
        }
        UI.Label {
            id: problem
            Layout.fillWidth: true
            visible: text.length > 0
            size: 13
            color: UI.Style.danger
            wrapMode: Text.Wrap
        }
    }

    buttons: [
        UI.Button {
            text: qsTr("Cancel")
            onClicked: dialog.close()
        },
        UI.Button {
            id: addButton
            kind: "primary"
            text: qsTr("Add")
            enabled: name.text.trim().length > 0 && !!dialog.draft.executable
            onClicked: dialog.add()
        }
    ]
}
