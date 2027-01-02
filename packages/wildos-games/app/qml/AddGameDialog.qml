import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts
import WildOS.UI as UI

// A game no launcher knows about: its program is picked, then what to call it.
// Both can be changed afterwards, as after an installer has run.
UI.Dialog {
    id: dialog

    property var draft: ({})
    signal added(string name)
    signal changed()
    readonly property bool editing: !!draft.id
    // Where a Windows game that was an installer put what it installed.
    readonly property string driveC: editing ? ManualLibrary.driveC(draft.id) : ""

    function start() {
        draft = {};
        pick("");
    }

    function edit(id: string) {
        draft = ManualLibrary.get(id);
        if (!draft.id) {
            return;
        }
        problem.text = "";
        name.text = draft.title;
        open();
    }

    function pick(folder: string) {
        if (folder.length > 0) {
            picker.currentFolder = "file://" + encodeURI(folder).replace(/#/g, "%23").replace(/\?/g, "%3F");
        }
        picker.open();
    }

    title: editing ? qsTr("Change name or program") : qsTr("Add a game")
    text: qsTr("Windows games run with Wild OS Proton. The game's own files stay where they are.")
    onOpened: {
        name.forceActiveFocus();
        name.selectAll();
    }

    function add() {
        const entry = Object.assign({}, draft, { title: name.text.trim() });
        if (ManualLibrary.saveEntry(entry).length > 0) {
            const wasThere = editing;
            close();
            wasThere ? changed() : added(entry.title);
        } else {
            problem.text = Say.engine(ManualLibrary.lastError);
        }
    }

    FileDialog {
        id: picker
        title: qsTr("Choose the game's program")
        nameFilters: [qsTr("Games") + " (*.exe *.EXE *.x86_64 *.sh *.AppImage *.desktop)", qsTr("All files") + " (*)"]
        onAccepted: {
            const chosen = ManualLibrary.draftFromFile(selectedFile);
            problem.text = Say.engine(ManualLibrary.lastError);
            if (dialog.editing) {
                // The same game, so it keeps its name, its saves and the time played.
                if (chosen.executable) {
                    dialog.draft = Object.assign({}, dialog.draft, { executable: chosen.executable, arguments: chosen.arguments, directory: chosen.directory });
                }
                return;
            }
            dialog.draft = chosen;
            name.text = chosen.title ?? "";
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
        RowLayout {
            visible: dialog.editing
            spacing: 8

            UI.Button {
                text: qsTr("Choose another program")
                onClicked: dialog.pick(dialog.draft.directory ?? "")
            }
            UI.Button {
                visible: dialog.driveC.length > 0
                text: qsTr("Look on its C: drive")
                onClicked: dialog.pick(dialog.driveC)
            }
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
            text: dialog.editing ? qsTr("Save") : qsTr("Add")
            enabled: name.text.trim().length > 0 && !!dialog.draft.executable
            onClicked: dialog.add()
        }
    ]
}
