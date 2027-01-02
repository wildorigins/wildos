import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.PDF
import WildOS.UI as UI

// How a book looks: the size of its text, the lettering, the space between
// the lines, one page or two, and the paper.
T.Popup {
    id: panel

    // Two pages don't fit, whatever is chosen.
    property bool onePageOnly: false

    width: 300
    height: Math.min(implicitHeight, parent.Window.height - 2 * margins)
    margins: 8
    implicitHeight: column.implicitHeight + 32
    padding: 16
    closePolicy: T.Popup.CloseOnEscape | T.Popup.CloseOnPressOutsideParent
    focus: true

    background: Item {
        UI.BoxShadow {
            anchors.fill: parent
            radius: UI.Style.radiusMd
        }
        Rectangle {
            anchors.fill: parent
            radius: UI.Style.radiusMd
            color: UI.Style.glassMenu
            border.width: 1
            border.color: UI.Style.borderMenu
        }
    }

    component Heading: UI.Label {
        Layout.fillWidth: true
        size: 12.5
        color: UI.Style.inkMuted
        font.weight: UI.Style.weightMedium
        horizontalAlignment: Text.AlignLeft
    }

    contentItem: Flickable {
        contentHeight: column.implicitHeight
        boundsBehavior: Flickable.StopAtBounds
        clip: contentHeight > height
        T.ScrollBar.vertical: UI.ScrollBar {}

        ColumnLayout {
            id: column
            width: parent.width
            spacing: 7

            Heading { text: qsTr("Text size") }
            RowLayout {
                Layout.fillWidth: true
                Layout.bottomMargin: 8
                spacing: 8
                Repeater {
                    model: [{ by: -1, size: 13, name: qsTr("Smaller text") }, { by: 1, size: 20, name: qsTr("Bigger text") }]
                    delegate: UI.Button {
                        id: step
                        required property var modelData
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        implicitHeight: 36
                        contentItem: UI.Label {
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            text: "A"
                            size: step.modelData.size
                        }
                        Accessible.name: modelData.name
                        enabled: modelData.by < 0 ? Book.textSize > Book.smallestText : Book.textSize < Book.largestText
                        onClicked: Book.textSize += modelData.by * (Book.textSize >= 24 ? 2 : 1)
                    }
                }
            }
            Heading { text: qsTr("Lettering") }
            UI.Segments {
                Layout.fillWidth: true
                Layout.bottomMargin: 8
                even: true
                accessibleName: qsTr("Lettering")
                model: [{ value: "book", text: qsTr("Book", "Lettering as in a printed book") }, { value: "plain", text: qsTr("Plain") }, { value: "clear", text: qsTr("Clear", "Lettering that is easier to make out") }]
                current: Book.lettering
                onPicked: value => Book.lettering = value
            }
            Heading { text: qsTr("Line spacing") }
            UI.Segments {
                Layout.fillWidth: true
                Layout.bottomMargin: 8
                even: true
                accessibleName: qsTr("Line spacing")
                model: [{ value: 1.4, text: qsTr("Close", "Lines close together") }, { value: 1.6, text: qsTr("Normal") }, { value: 1.9, text: qsTr("Wide") }]
                current: Book.spacing
                onPicked: value => Book.spacing = value
            }
            Heading {
                text: qsTr("Pages")
                visible: !panel.onePageOnly
            }
            UI.Segments {
                Layout.fillWidth: true
                Layout.bottomMargin: 8
                visible: !panel.onePageOnly
                even: true
                accessibleName: qsTr("Pages")
                model: [{ value: 1, text: qsTr("One") }, { value: 2, text: qsTr("Two") }]
                current: Book.columns
                onPicked: value => Book.columns = value
            }
            Heading { text: qsTr("Paper") }
            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Repeater {
                    model: [
                        { value: "white", text: qsTr("White"), paper: "#fbfaf8", ink: "#22211f" },
                        { value: "warm", text: qsTr("Warm"), paper: "#f3e9d6", ink: "#3b3022" },
                        { value: "dark", text: qsTr("Dark"), paper: "#15171d", ink: "#d9dbe1" }
                    ]
                    delegate: T.AbstractButton {
                        id: sheet
                        required property var modelData
                        readonly property bool on: Book.paper === modelData.value
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        implicitHeight: 46
                        hoverEnabled: true
                        focusPolicy: Qt.StrongFocus
                        text: modelData.text
                        Accessible.role: Accessible.RadioButton
                        Accessible.checked: on
                        onClicked: Book.paper = modelData.value
                        background: Rectangle {
                            radius: UI.Style.radiusSm
                            color: sheet.modelData.paper
                            border.width: 1
                            border.color: UI.Style.borderControl
                            Rectangle {
                                visible: sheet.on || sheet.visualFocus
                                anchors.fill: parent
                                anchors.margins: -3
                                radius: parent.radius + 3
                                color: "transparent"
                                border.width: 2
                                border.color: sheet.on ? UI.Style.accent : UI.Style.focusOuter
                            }
                        }
                        contentItem: UI.Label {
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            text: sheet.text
                            size: 13
                            color: sheet.modelData.ink
                        }
                    }
                }
            }
        }
    }
}
