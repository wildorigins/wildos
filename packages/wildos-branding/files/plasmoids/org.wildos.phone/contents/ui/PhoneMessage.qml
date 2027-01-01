pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// What the phone in the drawer says while it has no picture to show.
ColumnLayout {
    id: message

    property string iconName
    property string title
    property string detail
    property string action
    property bool waiting: false
    property bool big: false
    signal triggered

    spacing: big ? 8 : 5

    UI.Icon {
        Layout.alignment: Qt.AlignHCenter
        visible: !message.waiting
        name: message.iconName
        size: 22
        strokeWidth: 1.8
        color: "#ffffff"
    }

    UI.Spinner {
        Layout.alignment: Qt.AlignHCenter
        visible: message.waiting
    }

    UI.Label {
        Layout.fillWidth: true
        Layout.topMargin: 2
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        elide: Text.ElideNone
        text: message.title
        size: message.big ? 15 : 12
        font.weight: UI.Style.weightSemiBold
        color: "#ffffff"
    }

    UI.Label {
        Layout.fillWidth: true
        visible: text.length > 0
        horizontalAlignment: Text.AlignHCenter
        wrapMode: Text.WordWrap
        elide: Text.ElideNone
        text: message.detail
        size: message.big ? 13 : 11
        color: Qt.rgba(1, 1, 1, 0.66)
    }

    UI.Button {
        Layout.alignment: Qt.AlignHCenter
        Layout.topMargin: 6
        Layout.maximumWidth: message.width
        wrapLabel: true
        visible: message.action.length > 0
        kind: "primary"
        size: "small"
        text: message.action
        onClicked: message.triggered()
    }
}
