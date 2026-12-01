import QtQuick
import QtQuick.Layouts
import WildOS.Files
import WildOS.UI as UI

// Map network drive, as in File Explorer: a shared folder on another
// computer or a NAS joins This computer and the sidebar, and opens at
// once. Its password is asked for the first time it opens and kept in the
// wallet.
UI.Dialog {
    id: dialog

    property bool tried: false
    readonly property var check: FileOps.checkNetworkDrive(addressBox.text)

    signal mapped(url address)

    title: qsTr("Map network drive")
    text: qsTr("A shared folder on another computer or a NAS, listed with your drives.")

    function show() {
        addressBox.text = "";
        tried = false;
        open();
        addressBox.forceActiveFocus();
    }

    function map() {
        tried = true;
        if (!check.ok) {
            addressBox.forceActiveFocus();
            return;
        }
        const address = FileOps.mapNetworkDrive(addressBox.text);
        close();
        if (address.toString().length > 0) {
            dialog.mapped(address);
        }
    }

    UI.Label {
        Layout.fillWidth: true
        text: qsTr("Folder")
        font.weight: UI.Style.weightMedium
    }

    UI.TextField {
        id: addressBox
        Layout.fillWidth: true
        Accessible.name: qsTr("Folder")
        placeholderText: "\\\\nas\\Media"
        error: dialog.tried && !dialog.check.ok
        Keys.onReturnPressed: dialog.map()
        Keys.onEnterPressed: dialog.map()
    }

    UI.Label {
        Layout.fillWidth: true
        text: dialog.tried && !dialog.check.ok
              ? (dialog.check.message ?? "")
              : dialog.check.ok ? qsTr("It will show as %1").arg(dialog.check.name)
              : qsTr("The computer's name and the shared folder, such as %1").arg("\\\\nas\\Media")
        font.pixelSize: UI.Style.px(12)
        color: dialog.tried && !dialog.check.ok ? UI.Style.danger : UI.Style.inkMuted
        wrapMode: Text.Wrap
        elide: Text.ElideNone
    }

    buttons: [
        UI.Button {
            text: qsTr("Cancel")
            onClicked: dialog.close()
        },
        UI.Button {
            kind: "primary"
            text: qsTr("Map")
            enabled: addressBox.text.trim().length > 0
            onClicked: dialog.map()
        }
    ]
}
