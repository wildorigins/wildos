import QtQuick
import QtQuick.Templates as T
import WildOS.UI as UI

T.AbstractButton {
    id: row

    property string name
    property string detail
    property string time
    property bool group: false
    property bool adding: false
    property string service
    property string photo
    // Somebody there is writing, which detail says.
    property bool busy: false
    property bool pinned: false
    property bool muted: false
    property int unread: 0
    property bool current: false
    // What a search looked for, picked out in the name or the detail.
    property string nameWords
    property string words

    signal menuWanted(real x, real y)

    implicitHeight: Math.max(66, lines.implicitHeight + 20)
    leftPadding: 10
    rightPadding: 10
    hoverEnabled: true
    focusPolicy: Qt.StrongFocus
    Accessible.name: name + (time.length > 0 ? ", " + time : "") + (unread > 0 ? ", " + qsTr("%n unread", "", unread) : "")
    Accessible.description: detail
    Keys.onReturnPressed: clicked()
    Keys.onEnterPressed: clicked()
    Keys.onMenuPressed: menuWanted(width / 2, height / 2)

    background: Rectangle {
        radius: 10
        color: row.current ? UI.Style.surfaceSelected : row.down ? UI.Style.surfaceSubtlePressed : row.hovered ? UI.Style.surfaceSubtleHover : UI.Style.surfaceSubtleHoverClear
        Behavior on color { ColorAnimation { duration: UI.Style.rowHoverDuration } }
        UI.FocusRing {
            // A list hands its rows the focus for the arrow keys without saying why.
            visible: row.visualFocus || (row.activeFocus && row.focusReason === Qt.OtherFocusReason)
            anchors.margins: 1
            targetRadius: 6
        }
    }

    // Holding a finger on it opens its menu too.
    onPressAndHold: row.menuWanted(pressX, pressY)
    TapHandler {
        acceptedButtons: Qt.RightButton
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
        onTapped: point => row.menuWanted(point.position.x, point.position.y)
    }

    contentItem: Item {
        Face {
            id: face
            anchors.verticalCenter: parent.verticalCenter
            name: row.name
            group: row.group
            adding: row.adding
            service: row.service
            photo: row.photo
        }

        Column {
            id: lines
            anchors.verticalCenter: parent.verticalCenter
            anchors.left: face.right
            anchors.leftMargin: 12
            anchors.right: parent.right

            Item {
                width: parent.width
                height: title.implicitHeight
                Marked {
                    id: title
                    width: parent.width - (when.width > 0 ? when.width + 8 : 0)
                    text: row.name
                    words: row.nameWords
                    label.font.weight: row.unread > 0 ? UI.Style.weightBold : UI.Style.weightMedium
                }
                UI.Label {
                    id: when
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    text: row.time
                    size: 12
                    color: Look.sub
                    tipWhenTruncated: false
                }
            }

            Item {
                width: parent.width
                height: line.implicitHeight
                visible: row.detail.length > 0
                Marked {
                    id: line
                    width: parent.width - (marks.width > 0 ? marks.width + 8 : 0)
                    text: row.detail
                    words: row.words
                    label.size: 13
                    label.color: row.busy ? UI.Style.accentText : row.unread > 0 ? UI.Style.ink : Look.sub
                    label.tipWhenTruncated: false
                }
                Row {
                    id: marks
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 8
                    UI.Icon {
                        visible: row.pinned
                        anchors.verticalCenter: parent.verticalCenter
                        name: "pin"
                        size: 13
                        strokeWidth: 1.7
                        color: Look.sub
                    }
                    UI.Icon {
                        visible: row.muted
                        anchors.verticalCenter: parent.verticalCenter
                        name: "bell-off"
                        size: 13
                        strokeWidth: 1.7
                        color: Look.sub
                    }
                    Badge {
                        count: row.unread
                    }
                }
            }
        }
    }
}
