import QtQuick
import WildOS.Cooler
import WildOS.UI as UI

// One of the person's own pictures under Your own: a face tile with a
// button at its corner that takes the picture off the list and out of the
// Cooler folder.
FaceTile {
    id: tile

    signal removeClicked()

    UI.IconButton {
        visible: tile.hovered || tile.current || activeFocus
        x: 4
        y: 4
        width: 24
        height: 24
        iconName: "close"
        iconSize: 12
        tip: qsTr("Remove %1").arg(tile.text)
        Accessible.name: qsTr("Remove %1").arg(tile.text)
        onClicked: tile.removeClicked()
    }
}
