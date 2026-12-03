import QtQuick
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// One quick step: a name and the actions it runs, in order, on the
// selected messages (Outlook's Edit quick step).
UI.Dialog {
    id: editor

    signal saved(var step)

    property var step: ({})
    property var actions: []
    property int revision: 0
    readonly property string accountId: step.accountId || (MailEngine.accounts.length > 0 ? MailEngine.accounts[0].id : "")
    readonly property var folders: MailEngine.moveTargets(accountId)
        .filter(f => f.role !== "outbox" && f.role !== "drafts")
        .map(f => ({ value: f.fullName, text: "    ".repeat(Math.max(0, f.depth)) + f.name }))

    readonly property var actionChoices: [
        { value: "move", text: qsTr("Move to folder") },
        { value: "categorise", text: qsTr("Categorise") },
        { value: "read", text: qsTr("Mark as read") },
        { value: "unread", text: qsTr("Mark as unread") },
        { value: "flag", text: qsTr("Flag") },
        { value: "pin", text: qsTr("Pin") },
        { value: "archive", text: qsTr("Archive") },
        { value: "junk", text: qsTr("Move to Junk email") },
        { value: "delete", text: qsTr("Delete") },
        { value: "reply", text: qsTr("Reply") },
        { value: "replyAll", text: qsTr("Reply all") },
        { value: "forward", text: qsTr("Forward") }
    ]

    function edit(s) {
        step = s;
        nameField.text = s.name || "";
        actions = JSON.parse(JSON.stringify(s.actions || [{ type: "move", folder: "" }]));
        open();
        nameField.forceActiveFocus();
    }
    function setAction(i, change) {
        const list = actions.slice();
        list[i] = Object.assign({}, list[i], change);
        actions = list;
    }
    readonly property bool complete: revision >= 0 && nameField.text.trim().length > 0 && actions.length > 0
        && actions.every(a => a.type !== "move" || (a.folder || "").length > 0)
        && actions.every(a => a.type !== "categorise" || (a.category || "").length > 0)

    title: step.id ? qsTr("Edit quick step") : qsTr("New quick step")

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 6
            UI.Label {
                text: qsTr("Name")
                size: 12
                color: UI.Style.inkMuted
            }
            UI.TextField {
                id: nameField
                Layout.fillWidth: true
                placeholderText: qsTr("Done, To manager, Team email")
                onTextEdited: editor.revision++
            }
        }
        ColumnLayout {
            Layout.fillWidth: true
            spacing: 6
            visible: MailEngine.accounts.length > 1
            UI.Label {
                text: qsTr("Account")
                size: 12
                color: UI.Style.inkMuted
            }
            UI.ComboBox {
                Layout.fillWidth: true
                accessibleName: qsTr("Account")
                model: MailEngine.accounts.map(a => ({ value: a.id, text: a.email }))
                currentIndex: MailEngine.accounts.findIndex(a => a.id === editor.accountId)
                onActivated: function (i) {
                    editor.step = Object.assign({}, editor.step, { accountId: MailEngine.accounts[i].id });
                    editor.actions = editor.actions.map(a => a.type === "move" ? Object.assign({}, a, { folder: "" }) : a);
                }
            }
        }
        UI.Label {
            Layout.topMargin: 4
            text: qsTr("Actions, in order")
            size: 13
            font.weight: UI.Style.weightMedium
        }
        Repeater {
            model: editor.actions
            delegate: RowLayout {
                id: actionRow
                required property var modelData
                required property int index
                Layout.fillWidth: true
                spacing: 8
                UI.Label {
                    Layout.preferredWidth: 18
                    text: String(actionRow.index + 1)
                    size: 13
                    color: UI.Style.inkMuted
                    horizontalAlignment: Text.AlignRight
                }
                UI.ComboBox {
                    Layout.preferredWidth: 190
                    accessibleName: qsTr("Action %1").arg(actionRow.index + 1)
                    model: editor.actionChoices
                    currentIndex: editor.actionChoices.findIndex(c => c.value === actionRow.modelData.type)
                    onActivated: function (i) {
                        editor.setAction(actionRow.index, { type: editor.actionChoices[i].value });
                    }
                }
                UI.ComboBox {
                    visible: actionRow.modelData.type === "move"
                    Layout.fillWidth: true
                    accessibleName: qsTr("Folder")
                    model: editor.folders
                    currentIndex: editor.folders.findIndex(f => f.value === actionRow.modelData.folder)
                    onActivated: function (i) {
                        editor.setAction(actionRow.index, { folder: editor.folders[i].value });
                    }
                }
                UI.ComboBox {
                    visible: actionRow.modelData.type === "categorise"
                    Layout.fillWidth: true
                    accessibleName: qsTr("Category")
                    readonly property var names: MailEngine.messages.categories.map(c => ({ value: c.name, text: c.name }))
                    model: names
                    currentIndex: names.findIndex(c => c.value === actionRow.modelData.category)
                    onActivated: function (i) {
                        editor.setAction(actionRow.index, { category: names[i].value });
                    }
                }
                Item {
                    visible: actionRow.modelData.type !== "move" && actionRow.modelData.type !== "categorise"
                    Layout.fillWidth: true
                }
                UI.IconButton {
                    iconName: "close"
                    tip: qsTr("Remove")
                    enabled: editor.actions.length > 1
                    onClicked: editor.actions = editor.actions.filter((a, i) => i !== actionRow.index)
                }
            }
        }
        UI.LinkButton {
            text: qsTr("Add an action")
            onClicked: editor.actions = editor.actions.concat([{ type: "read" }])
        }
    }

    buttons: [
        UI.Button {
            text: qsTr("Cancel")
            onClicked: editor.close()
        },
        UI.Button {
            kind: "primary"
            text: qsTr("Save")
            enabled: editor.complete
            onClicked: {
                editor.saved(Object.assign({}, editor.step, { accountId: editor.accountId, name: nameField.text.trim(), actions: editor.actions }));
                editor.close();
            }
        }
    ]
}
