import QtQuick
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// Outlook's categories: the Categorise submenu's entries, and the dialogs
// for a new category and for managing them.
Item {
    id: categories

    // The colours a new category can take, the same eight Outlook offers.
    readonly property var palette: ["#2f5fd6", "#3a9d6a", "#c98a12", "#8a5bd6", "#d9534f", "#2a9fb0", "#d66a2f", "#6b7280"]
    property var keys: []

    // A tick on each category every chosen message already carries.
    function entries(keys) {
        const list = MailEngine.messages.categories.map(c => {
            const on = keys.length > 0 && keys.every(k => MailEngine.messages.hasCategory(k, c.name));
            return { text: c.name, checked: on, run: () => MailEngine.setCategory(keys, c.name, !on) };
        });
        if (list.length > 0) {
            list.push({ separator: true });
        }
        list.push({ text: qsTr("New category…"), icon: "plus", run: () => categories.askNew(keys) });
        list.push({ text: qsTr("Manage categories"), run: () => manage.open() });
        return list;
    }

    function askNew(forKeys) {
        keys = forKeys;
        nameField.text = "";
        newDialog.colour = palette[MailEngine.messages.categories.length % palette.length];
        newDialog.open();
        nameField.forceActiveFocus();
    }

    UI.Dialog {
        id: newDialog
        property string colour
        readonly property bool taken: MailEngine.messages.categories.some(c => c.name.toLowerCase() === nameField.text.trim().toLowerCase())
        title: qsTr("New category")
        UI.TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("Name")
            onAccepted: if (createButton.enabled) createButton.clicked()
        }
        UI.Label {
            visible: newDialog.taken
            text: qsTr("There's already a category with this name.")
            size: 12
            color: UI.Style.danger
        }
        RowLayout {
            spacing: 8
            Repeater {
                model: categories.palette
                delegate: UI.Swatch {
                    required property string modelData
                    colour: modelData
                    name: modelData
                    selected: newDialog.colour === modelData
                    onClicked: newDialog.colour = modelData
                }
            }
        }
        buttons: [
            UI.Button {
                text: qsTr("Cancel")
                onClicked: newDialog.close()
            },
            UI.Button {
                id: createButton
                kind: "primary"
                text: qsTr("Create")
                enabled: nameField.text.trim().length > 0 && !newDialog.taken
                onClicked: {
                    const name = nameField.text.trim();
                    MailEngine.messages.addCategory(name, newDialog.colour);
                    if (categories.keys.length > 0) {
                        MailEngine.setCategory(categories.keys, name, true);
                    }
                    newDialog.close();
                }
            }
        ]
    }

    UI.Dialog {
        id: manage
        title: qsTr("Manage categories")
        ColumnLayout {
            Layout.fillWidth: true
            Layout.preferredWidth: 360
            spacing: 2
            UI.Label {
                visible: MailEngine.messages.categories.length === 0
                text: qsTr("No categories yet.")
                color: UI.Style.inkMuted
            }
            Repeater {
                model: MailEngine.messages.categories
                delegate: RowLayout {
                    id: line
                    required property var modelData
                    Layout.fillWidth: true
                    spacing: 10
                    UI.Swatch {
                        colour: line.modelData.colour
                        name: qsTr("Colour of %1").arg(line.modelData.name)
                        size: 18
                        onClicked: {
                            const i = categories.palette.indexOf(String(line.modelData.colour));
                            MailEngine.messages.setCategoryColour(line.modelData.name, categories.palette[(i + 1) % categories.palette.length]);
                        }
                    }
                    UI.Label {
                        Layout.fillWidth: true
                        text: line.modelData.name
                        elide: Text.ElideRight
                    }
                    CommandButton {
                        iconOnly: true
                        iconName: "trash"
                        tip: qsTr("Delete %1").arg(line.modelData.name)
                        onClicked: MailEngine.messages.removeCategory(line.modelData.name)
                    }
                }
            }
            UI.Label {
                Layout.fillWidth: true
                Layout.topMargin: 6
                text: qsTr("Click a colour to change it. Deleting a category takes it off this list; messages keep their label on the server.")
                wrapMode: Text.WordWrap
                size: 12
                color: UI.Style.inkMuted
            }
        }
        // Done closes it, so it stays at the right-hand end, as Close does
        // on Windows.
        primaryLast: true
        buttons: [
            UI.Button {
                text: qsTr("New category…")
                onClicked: {
                    manage.close();
                    categories.askNew([]);
                }
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Done")
                onClicked: manage.close()
            }
        ]
    }
}
