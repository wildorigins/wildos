pragma ComponentBehavior: Bound

import QtQuick
import WildOS.Settings
import WildOS.UI as UI

// The rounded icon tile the set-up's boards use beside headings and rows:
// the icon in a colour, on that colour at 14%.
Rectangle {
    id: tile

    property string iconName
    property real tileSize: 36
    property real iconSize: 18
    property color tint: UI.Style.accent

    implicitWidth: tileSize
    implicitHeight: tileSize
    radius: 10
    color: Qt.alpha(tint, 0.14)

    PathIcon {
        anchors.centerIn: parent
        name: tile.iconName
        size: tile.iconSize
        color: tile.tint
    }
}
