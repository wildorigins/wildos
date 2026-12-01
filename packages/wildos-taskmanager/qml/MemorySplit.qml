import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// What the memory is made of, as Windows' memory composition bar shows
// it: one bar across, each part in a deeper or paler shade of the memory
// colour, and under it each part's name and size. Hovering a part says
// what it is.
ColumnLayout {
    id: split

    property var parts: []
    property color colour

    spacing: 8

    UI.Label {
        Layout.fillWidth: true
        text: qsTr("What the memory is made of")
        size: 11
        color: UI.Style.inkAlpha(0.7, 0.64)
    }

    Rectangle {
        id: bar
        Layout.fillWidth: true
        Layout.preferredHeight: 22
        radius: 5
        color: "transparent"
        border.width: 1
        border.color: Colours.alpha(split.colour, 0.55)
        clip: true

        Row {
            anchors.fill: parent
            anchors.margins: 1

            Repeater {
                model: split.parts

                Rectangle {
                    required property var modelData
                    width: Math.max(0, (bar.width - 2) * modelData.share)
                    height: parent.height
                    color: Colours.alpha(split.colour, modelData.shade)

                    MouseArea {
                        id: hover
                        anchors.fill: parent
                        hoverEnabled: true
                    }

                    UI.Tooltip {
                        visible: hover.containsMouse
                        text: qsTr("%1, %2. %3").arg(modelData.label).arg(modelData.value).arg(modelData.about)
                    }
                }
            }
        }
    }

    Flow {
        Layout.fillWidth: true
        spacing: 18

        Repeater {
            model: split.parts

            Row {
                required property var modelData
                spacing: 6

                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 10
                    height: 10
                    radius: 3
                    color: Colours.alpha(split.colour, modelData.shade)
                    border.width: modelData.shade < 0.2 ? 1 : 0
                    border.color: Colours.alpha(split.colour, 0.55)
                }

                UI.Label {
                    text: qsTr("%1 %2").arg(modelData.label).arg(modelData.value)
                    size: 12
                    font.features: { "tnum": 1 }
                    Accessible.description: modelData.about
                }
            }
        }
    }
}
