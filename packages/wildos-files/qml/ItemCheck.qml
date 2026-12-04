import QtQuick
import WildOS.Files
import WildOS.UI as UI

// Show > Item check boxes, as in File Explorer: a box on the item under the
// pointer and on every selected one. Ticking it adds the item to the
// selection or takes it out, as Ctrl and a click do.
UI.CheckBox {
    id: check

    required property Item owner

    width: 20
    height: 20
    visible: Settings.itemCheckBoxes && !owner.renaming && (owner.selected || owner.hovered || hovered)
    checked: owner.selected
    focusPolicy: Qt.NoFocus
    Accessible.name: qsTr("Select %1").arg(owner.name)

    onToggled: {
        owner.view.keyboardUsed = false;
        owner.view.focusContent();
        owner.view.folder.select(owner.index, Qt.ControlModifier);
        checked = Qt.binding(() => check.owner.selected);
    }
}
