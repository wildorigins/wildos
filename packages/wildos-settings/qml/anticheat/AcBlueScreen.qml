import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The MOK Manager's blue screen as it looks at start-up (AcSign3.dc), with
// Enroll MOK picked. Its words are shim's, in English whatever the PC's
// language, so they stay as they are.
Rectangle {
    id: screen

    Layout.preferredWidth: 332
    Layout.preferredHeight: 216
    Layout.alignment: Qt.AlignTop
    radius: 8
    color: "#1a2fb0"
    border.width: 1
    border.color: Qt.rgba(1, 1, 1, 0.16)
    Accessible.role: Accessible.Graphic
    Accessible.name: qsTr("A picture of the blue screen, with Enroll MOK chosen")

    Column {
        anchors.centerIn: parent
        spacing: 22

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "Perform MOK management"
            font.family: "monospace"
            font.pixelSize: UI.Style.px(11.5)
            font.weight: Font.DemiBold
            color: "#ffffff"
        }

        Rectangle {
            anchors.horizontalCenter: parent.horizontalCenter
            width: options.implicitWidth + 8
            height: options.implicitHeight + 8
            color: "transparent"
            border.width: 1
            border.color: Qt.rgba(1, 1, 1, 0.7)

            Column {
                id: options
                anchors.centerIn: parent

                Repeater {
                    model: ["Continue boot", "Enroll MOK", "Enroll key from disk", "Enroll hash from disk"]

                    Rectangle {
                        id: option
                        required property string modelData
                        required property int index
                        width: 156
                        height: optionText.implicitHeight + 6
                        color: index === 1 ? "#ffffff" : "transparent"

                        Text {
                            id: optionText
                            x: 10
                            anchors.verticalCenter: parent.verticalCenter
                            text: option.modelData
                            font.family: "monospace"
                            font.pixelSize: UI.Style.px(11)
                            color: option.index === 1 ? "#1a2fb0" : "#ffffff"
                        }
                    }
                }
            }
        }
    }
}
