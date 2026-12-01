import QtQuick
import WildOS.Cooler

// A group of faces to choose from, as tiles that send a face to the cooler
// when clicked. Smaller tiles fit more to a row.
Grid {
    id: grid

    property var faces: []
    property real clock: 0
    property real tileSize: 92

    columns: tileSize < 92 ? (width >= 600 ? 8 : width >= 400 ? 5 : 4)
                           : (width >= 600 ? 6 : width >= 400 ? 4 : 3)
    spacing: 4

    Repeater {
        model: grid.faces

        FaceTile {
            required property var modelData
            width: (grid.width - (grid.columns - 1) * grid.spacing) / grid.columns
            size: grid.tileSize
            text: modelData.name
            faceId: modelData.id
            current: CoolerApp.face === modelData.id
            clock: grid.clock
            onClicked: CoolerApp.face = modelData.id
        }
    }
}
