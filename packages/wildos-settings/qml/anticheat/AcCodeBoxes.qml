import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The one-time code in eight boxes, two groups of four (AcSign2.dc), large
// enough to copy from across a room or photograph.
RowLayout {
    id: boxes

    property string code

    spacing: 8
    Accessible.role: Accessible.StaticText
    Accessible.name: code.split("").join(" ")

    Repeater {
        model: boxes.code.split("")

        Rectangle {
            id: box
            required property string modelData
            required property int index
            Layout.preferredWidth: 46
            Layout.preferredHeight: 60
            Layout.leftMargin: index === 4 ? 14 : 0
            radius: 8
            color: UI.Style.dark ? Qt.rgba(1, 1, 1, 0.08) : Qt.rgba(0, 0, 0, 0.056)
            border.width: 1
            border.color: UI.Style.dark ? Qt.rgba(1, 1, 1, 0.12) : Qt.rgba(0, 0, 0, 0.094)

            Text {
                anchors.centerIn: parent
                text: box.modelData
                font.family: "monospace"
                font.pixelSize: UI.Style.px(30)
                font.weight: Font.Medium
                color: UI.Style.ink
            }
        }
    }
}
