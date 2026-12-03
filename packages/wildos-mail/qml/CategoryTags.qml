import QtQuick
import WildOS.UI as UI

// A message's categories as small coloured tags, in the list and over the
// open message.
Flow {
    id: tags

    // [{name, colour}]
    property var model: []
    property real textSize: 12

    spacing: 6
    visible: !!model && model.length > 0

    Repeater {
        model: tags.model
        delegate: Rectangle {
            required property var modelData
            readonly property color tint: modelData.colour
            implicitWidth: label.implicitWidth + 14
            implicitHeight: label.implicitHeight + 2
            radius: 4
            color: Qt.rgba(tint.r, tint.g, tint.b, UI.Style.dark ? 0.24 : 0.14)

            UI.Label {
                id: label
                anchors.centerIn: parent
                text: parent.modelData.name
                size: tags.textSize
                color: UI.Style.dark ? Qt.lighter(parent.tint, 1.45) : Qt.darker(parent.tint, 1.45)
            }
        }
    }
}
