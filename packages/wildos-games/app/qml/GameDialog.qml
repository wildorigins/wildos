import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// What one Steam game runs with. Nothing is changed until Save.
UI.Dialog {
    id: dialog

    property string appId
    property string name
    readonly property var now: GameOptions.current
    readonly property bool ready: now.supported === true
    signal message(string text)

    function show(game) {
        appId = game.appId;
        name = game.title;
        GameOptions.read(appId);
        open();
    }

    title: name
    size: "large"
    keepInHistory: false
    text: GameOptions.busy || ready ? "" : qsTr("Steam's settings for this game couldn't be read. Open Steam once and sign in, then try again.")
    onOpened: cancelButton.forceActiveFocus()

    // A choice the PC no longer has still shows, or saving would lose it.
    function choices(first, list, chosen) {
        const rows = [{ value: "", text: first }].concat((list ?? []).map(o => ({ value: o.id, text: o.name })));
        if (chosen && !rows.some(o => o.value === chosen)) {
            rows.push({ value: chosen, text: chosen });
        }
        return rows;
    }

    Connections {
        target: GameOptions
        enabled: dialog.opened
        function onCurrentChanged() {
            proton.model = dialog.choices(qsTr("Steam decides"), dialog.now.tools, dialog.now.tool);
            proton.currentIndex = Math.max(0, proton.model.findIndex(o => o.value === dialog.now.tool));
            card.model = dialog.choices(qsTr("Automatic"), dialog.now.cards, dialog.now.card);
            card.currentIndex = Math.max(0, card.model.findIndex(o => o.value === dialog.now.card));
            options.text = dialog.now.options ?? "";
        }
        function onSaved() {
            dialog.close();
            dialog.message(qsTr("Saved"));
        }
        function onFailed() {
            dialog.message(qsTr("The game's settings couldn't be saved"));
        }
    }

    component Field: ColumnLayout {
        property alias label: heading.text
        property alias note: words.text
        default property alias control: slot.data
        Layout.fillWidth: true
        spacing: 6

        UI.Label {
            id: heading
        }
        Item {
            id: slot
            Layout.fillWidth: true
            implicitHeight: children[0]?.implicitHeight ?? 0
        }
        UI.Label {
            id: words
            Layout.fillWidth: true
            visible: text.length > 0
            wrapMode: Text.Wrap
            color: UI.Style.inkMuted
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        visible: dialog.ready
        enabled: !GameOptions.busy
        spacing: 18

        Field {
            label: qsTr("Proton version")
            note: qsTr("Proton runs Windows games. If a game doesn't start or runs badly, try another version.")

            UI.ComboBox {
                id: proton
                width: parent.width
                accessibleName: qsTr("Proton version")
            }
        }

        Field {
            label: qsTr("Launch options")
            note: qsTr("The same as in Steam. %command% stands for the game.")

            UI.TextField {
                id: options
                width: parent.width
                accessibleName: qsTr("Launch options")
                escapeClears: false
            }
        }

        Field {
            visible: (dialog.now.cards ?? []).length > 1
            label: qsTr("Graphics card")

            UI.ComboBox {
                id: card
                width: parent.width
                accessibleName: qsTr("Graphics card")
            }
        }

        UI.Label {
            Layout.fillWidth: true
            visible: dialog.now.steamRunning === true
            wrapMode: Text.Wrap
            color: UI.Style.inkMuted
            text: qsTr("Steam is open, so a change counts once you've closed it.")
        }
    }

    buttons: [
        UI.Button {
            id: cancelButton
            text: dialog.ready ? qsTr("Cancel") : qsTr("Close")
            onClicked: dialog.close()
        },
        UI.Button {
            visible: dialog.ready
            enabled: !GameOptions.busy
            kind: "primary"
            text: qsTr("Save")
            onClicked: GameOptions.save(dialog.appId, proton.currentValue ?? "", options.text.trim(), card.currentValue ?? "")
        }
    ]
}
