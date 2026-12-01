import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// A picture of a firmware settings screen (AcSecureBoot.dc, AcIommu.dc,
// AcTpm.dc), so the words in the steps have something to be found in: the
// usual tabs, the tab to open lit, a few rows with the one to change
// highlighted, and the Save and exit key. Firmware is in English on most
// PCs, so the picture is too. Its colours are the firmware's, the same in
// light and dark.
Rectangle {
    id: picture

    property string tab: "Security"
    // [{ name, value }]
    property var rows: []
    property int highlight: 1

    readonly property string mono: "monospace"

    Layout.preferredWidth: 300
    Layout.alignment: Qt.AlignTop
    implicitHeight: column.implicitHeight + 2
    radius: 8
    color: "#15171c"
    border.width: 1
    border.color: Qt.rgba(1, 1, 1, 0.14)
    Accessible.role: Accessible.Graphic
    Accessible.name: qsTr("A picture of a firmware settings screen")

    // Inside the 1 px edge, so the edge shows all the way round.
    Column {
        id: column
        x: 1
        y: 1
        width: parent.width - 2

        Rectangle {
            width: parent.width
            height: tabs.implicitHeight + 8
            color: "#262a33"
            radius: 7

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: 7
                color: parent.color
            }

            Row {
                id: tabs
                x: 6
                anchors.verticalCenter: parent.verticalCenter

                Repeater {
                    model: ["Main", "Advanced", "Boot", "Security", "Exit"]

                    Rectangle {
                        id: tabCell
                        required property string modelData
                        width: tabLabel.implicitWidth + 18
                        height: tabLabel.implicitHeight + 6
                        color: modelData === picture.tab ? "#d8dbe2" : "transparent"

                        Text {
                            id: tabLabel
                            anchors.centerIn: parent
                            text: tabCell.modelData
                            font.family: picture.mono
                            font.pixelSize: UI.Style.px(11.5)
                            color: tabCell.modelData === picture.tab ? "#14161b" : "#c9cdd6"
                        }
                    }
                }
            }
        }

        Column {
            width: parent.width
            topPadding: 10
            bottomPadding: 14
            leftPadding: 6
            rightPadding: 6
            spacing: 2

            Repeater {
                model: picture.rows

                Rectangle {
                    id: rowCell
                    required property var modelData
                    required property int index
                    readonly property bool lit: index === picture.highlight
                    width: parent.width - 12
                    height: rowName.implicitHeight + 6
                    color: lit ? "#2f5fd0" : "transparent"

                    Text {
                        id: rowName
                        x: 8
                        anchors.verticalCenter: parent.verticalCenter
                        text: rowCell.modelData.name
                        font.family: picture.mono
                        font.pixelSize: UI.Style.px(11.5)
                        color: rowCell.lit ? "#ffffff" : "#c9cdd6"
                    }

                    Text {
                        anchors.right: parent.right
                        anchors.rightMargin: 8
                        anchors.verticalCenter: parent.verticalCenter
                        text: rowCell.modelData.value
                        font.family: picture.mono
                        font.pixelSize: UI.Style.px(11.5)
                        color: rowCell.lit ? "#ffffff" : "#c9cdd6"
                    }
                }
            }
        }

        // Rounded at the bottom like the frame (a clip is square).
        Rectangle {
            width: parent.width
            height: footer.implicitHeight + 10
            color: "#1c1f26"
            radius: 7

            Rectangle {
                width: parent.width
                height: 7
                color: parent.color
            }

            Text {
                id: footer
                x: 12
                anchors.verticalCenter: parent.verticalCenter
                text: "F10 Save and exit"
                font.family: picture.mono
                font.pixelSize: UI.Style.px(11.5)
                color: "#8b919e"
            }
        }
    }
}
