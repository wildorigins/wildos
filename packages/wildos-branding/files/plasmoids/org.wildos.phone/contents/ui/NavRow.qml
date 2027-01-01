pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI

// The phone's own Back, Home and Recent apps, under its screen.
Item {
    id: nav

    required property var input

    implicitHeight: 36

    Repeater {
        model: [
            { name: "back", icon: "chevron-left", tip: qsTr("Back") },
            { name: "home", icon: "home", tip: qsTr("Home") },
            { name: "recent", icon: "recent-apps", tip: qsTr("Recent apps") }
        ]

        UI.IconButton {
            required property var modelData
            required property int index

            x: nav.width * (1 + 2 * index) / 6 - width / 2
            width: 44
            height: 36
            iconName: modelData.icon
            tip: modelData.tip
            focusPolicy: Qt.NoFocus
            onClicked: nav.input.button(modelData.name)
        }
    }
}
