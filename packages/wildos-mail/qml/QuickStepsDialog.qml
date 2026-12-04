import QtQuick
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// Manage quick steps, as Outlook has it: the steps in the order the
// Quick steps menu shows them, each opened in its editor.
UI.Dialog {
    id: manage
    // Its rows need more than the standard dialog's width.
    size: "large"

    property var steps: []
    signal changed(var steps)

    function describe(step) {
        const names = {
            move: qsTr("Move"), read: qsTr("Mark as read"), unread: qsTr("Mark as unread"), flag: qsTr("Flag"),
            pin: qsTr("Pin"), archive: qsTr("Archive"), junk: qsTr("Junk email"), delete: qsTr("Delete"),
            reply: qsTr("Reply"), replyAll: qsTr("Reply all"), forward: qsTr("Forward")
        };
        return (step.actions || []).map(a => {
            if (a.type !== "move") {
                return names[a.type] || a.type;
            }
            const folder = MailEngine.moveTargets(step.accountId || "").find(f => f.fullName === a.folder);
            return folder ? qsTr("Move to %1").arg(folder.name) : qsTr("Move, asking where");
        }).join(", ");
    }
    function move(i, by) {
        const list = steps.slice();
        const j = i + by;
        if (j < 0 || j >= list.length) {
            return;
        }
        [list[i], list[j]] = [list[j], list[i]];
        changed(list);
    }

    title: qsTr("Manage quick steps")

    UI.Label {
        visible: manage.steps.length === 0
        Layout.fillWidth: true
        text: qsTr("No quick steps. A quick step runs several actions on the selected messages in one click.")
        size: 13
        color: UI.Style.inkMuted
        wrapMode: Text.WordWrap
    }
    UI.Card {
        visible: manage.steps.length > 0
        Layout.fillWidth: true
        Layout.preferredWidth: 460

        ColumnLayout {
            width: parent.width
            spacing: 0
            Repeater {
                model: manage.steps
                delegate: Rectangle {
                    id: line
                    required property var modelData
                    required property int index
                    Layout.fillWidth: true
                    implicitHeight: 52
                    color: lineHover.hovered ? UI.Style.surfaceHover : "transparent"

                    HoverHandler {
                        id: lineHover
                    }
                    Rectangle {
                        visible: line.index > 0
                        anchors.top: parent.top
                        width: parent.width
                        height: 1
                        color: UI.Style.borderSubtle
                    }
                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 16
                        anchors.rightMargin: 8
                        spacing: 4
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 1
                            UI.Label {
                                Layout.fillWidth: true
                                text: line.modelData.name
                                size: 13
                                elide: Text.ElideRight
                            }
                            UI.Label {
                                Layout.fillWidth: true
                                text: manage.describe(line.modelData)
                                size: 12
                                color: UI.Style.inkMuted
                                elide: Text.ElideRight
                            }
                        }
                        UI.IconButton {
                            iconName: "chevron-up"
                            tip: qsTr("Move up")
                            enabled: line.index > 0
                            onClicked: manage.move(line.index, -1)
                        }
                        UI.IconButton {
                            iconName: "chevron-down"
                            tip: qsTr("Move down")
                            enabled: line.index < manage.steps.length - 1
                            onClicked: manage.move(line.index, 1)
                        }
                        UI.IconButton {
                            iconName: "pencil"
                            tip: qsTr("Edit %1").arg(line.modelData.name)
                            onClicked: stepEditor.edit(line.modelData)
                        }
                        UI.IconButton {
                            iconName: "delete"
                            tip: qsTr("Delete %1").arg(line.modelData.name)
                            onClicked: manage.changed(manage.steps.filter((s, i) => i !== line.index))
                        }
                    }
                }
            }
        }
    }

    QuickStepEditor {
        id: stepEditor
        onSaved: function (step) {
            const list = manage.steps.slice();
            const at = list.findIndex(s => s.id === step.id);
            if (at >= 0) {
                list[at] = step;
            } else {
                list.push(Object.assign({}, step, { id: String(Date.now()) }));
            }
            manage.changed(list);
        }
    }

    // Done closes it, so it stays at the right-hand end, as Close does
    // on Windows.
    primaryLast: true
    buttons: [
        UI.Button {
            text: qsTr("New quick step")
            iconName: "plus"
            onClicked: stepEditor.edit({})
        },
        UI.Button {
            kind: "primary"
            text: qsTr("Done")
            onClicked: manage.close()
        }
    ]
}
