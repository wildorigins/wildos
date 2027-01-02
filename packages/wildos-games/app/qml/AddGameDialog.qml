import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI

// A game no launcher knows about. One installed from the Store or with Flatpak is picked from
// a list; for any other its program is picked, then what to call it.
// Both can be changed afterwards, as after an installer has run.
UI.Dialog {
    id: dialog

    property var draft: ({})
    signal added(string name)
    signal changed()
    // The installed games to pick from, empty once a program is being picked instead.
    property var installed: []
    readonly property bool listing: installed.length > 0
    readonly property bool editing: !!draft.id
    // Where a Windows game that was an installer put what it installed.
    readonly property string driveC: editing ? ManualLibrary.driveC(draft.id) : ""

    function start() {
        draft = {};
        problem.text = "";
        installed = ManualLibrary.installedGames();
        listing ? open() : pick("");
    }

    function edit(id: string) {
        draft = ManualLibrary.get(id);
        if (!draft.id) {
            return;
        }
        installed = [];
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
    text: listing ? qsTr("These games are installed on this PC. For any other game, choose its program.")
        : qsTr("Windows games run with Wild OS Proton. The game's own files stay where they are.")
    onOpened: {
        if (listing) {
            rows.itemAt(0)?.forceActiveFocus();
            return;
        }
        name.forceActiveFocus();
        name.selectAll();
    }

    function addInstalled(game: var) {
        if (ManualLibrary.saveEntry(game).length > 0) {
            close();
            added(game.title);
        } else {
            problem.text = Say.engine(ManualLibrary.lastError);
        }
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
            dialog.installed = [];
            dialog.draft = chosen;
            name.text = chosen.title ?? "";
            dialog.open();
        }
    }

    Flickable {
        id: scroll
        visible: dialog.listing
        Layout.fillWidth: true
        Layout.preferredHeight: Math.min(list.height, Math.max(168, Math.min(408, (dialog.parent?.height ?? 700) - 300)))
        contentWidth: width
        contentHeight: list.height
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        T.ScrollBar.vertical: UI.ScrollBar {}

        Column {
            id: list
            width: scroll.width

            Repeater {
                id: rows
                model: dialog.installed

                UI.ListRow {
                    required property var modelData
                    required property int index
                    width: list.width
                    themeIcon: modelData.icon || "applications-games"
                    title: modelData.title
                    interactive: true
                    onClicked: dialog.addInstalled(modelData)
                    Keys.onUpPressed: event => event.accepted = step(-1)
                    Keys.onDownPressed: event => event.accepted = step(1)
                    // A row reached with Tab, an arrow or a controller comes into view.
                    onActiveFocusChanged: {
                        if (activeFocus) {
                            scroll.contentY = Math.max(0, Math.min(y, Math.max(scroll.contentY, y + height - scroll.height)));
                        }
                    }

                    function step(by: int): bool {
                        const next = rows.itemAt(index + by);
                        next?.forceActiveFocus(Qt.TabFocusReason);
                        return !!next;
                    }
                }
            }
        }
    }

    ColumnLayout {
        visible: !dialog.listing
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
    }

    UI.Label {
        id: problem
        Layout.fillWidth: true
        visible: text.length > 0
        size: 13
        color: UI.Style.danger
        wrapMode: Text.Wrap
    }

    buttons: [
        UI.Button {
            text: qsTr("Cancel")
            onClicked: dialog.close()
        },
        UI.Button {
            visible: dialog.listing
            text: qsTr("Choose a program")
            onClicked: {
                dialog.close();
                dialog.pick("");
            }
        },
        UI.Button {
            id: addButton
            visible: !dialog.listing
            kind: "primary"
            text: dialog.editing ? qsTr("Save") : qsTr("Add")
            enabled: name.text.trim().length > 0 && !!dialog.draft.executable
            onClicked: dialog.add()
        }
    ]
}
