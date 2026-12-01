pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// A 58px row of Check this PC and Your plan: an icon (bare, or on an
// accent tile with `tiled`), the title over a muted line, and whatever the
// row ends with (a state, a time and a switch).
Rectangle {
    id: row

    property string iconName
    property bool tiled: false
    property string title
    property string subtitle
    default property alias trailing: ends.data

    implicitHeight: Math.max(58, words.implicitHeight + 18)
    radius: 8
    color: UI.Style.surfaceRaised
    border.width: 1
    border.color: UI.Style.borderSubtle

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 18
        anchors.rightMargin: 18
        spacing: 16

        ProtectTile {
            visible: row.tiled
            tileSize: 32
            iconSize: 16
            iconName: row.iconName
        }

        PathIcon {
            visible: !row.tiled
            name: row.iconName
            size: 18
            color: UI.Style.iconMuted
        }

        ColumnLayout {
            id: words
            Layout.fillWidth: true
            spacing: 0

            UI.Label {
                Layout.fillWidth: true
                text: row.title
                size: 14
            }

            UI.Label {
                visible: row.subtitle.length > 0
                Layout.fillWidth: true
                text: row.subtitle
                size: 12
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }

        RowLayout {
            id: ends
            spacing: 16
        }
    }
}
