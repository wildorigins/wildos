import QtQuick
import QtQuick.Templates as T
import WildOS.Files
import WildOS.UI as UI

// A group's header in Details, as in File Explorer: its name, how many
// items it holds and a line to the edge. A click folds the group away or
// opens it again.
T.AbstractButton {
    id: header

    required property string section
    property var folder: null
    readonly property bool folded: !!folder && folder.collapsedGroups.indexOf(section) >= 0
    readonly property int size: folder && folder.count >= 0 && folder.collapsedGroups ? folder.groupSize(section) : 0

    height: Metrics.fit(40, 13)
    hoverEnabled: true
    focusPolicy: Qt.NoFocus
    Accessible.role: Accessible.Button
    Accessible.name: qsTr("%1, %2").arg(section).arg(size)
    onClicked: if (folder) folder.toggleGroup(section)

    background: Item {}

    contentItem: Item {
        Rectangle {
            id: hover
            x: 0
            anchors.verticalCenter: parent.verticalCenter
            width: title.x + title.width + 10
            height: parent.height - 10
            radius: UI.Style.radiusXs
            color: header.hovered ? UI.Style.surfaceHover : "transparent"
        }

        UI.Icon {
            id: chevron
            x: 10
            anchors.verticalCenter: parent.verticalCenter
            name: header.folded ? "chevron-right" : "chevron-down"
            size: 12
            strokeWidth: 2.2
            color: UI.Style.inkMuted
        }

        UI.Label {
            id: title
            anchors.left: chevron.right
            anchors.leftMargin: 8
            anchors.verticalCenter: parent.verticalCenter
            width: Math.min(implicitWidth, parent.width * 0.6)
            text: qsTr("%1 (%2)").arg(header.section).arg(header.size)
            font.weight: UI.Style.weightSemiBold
            color: UI.Style.inkStatus
        }

        Rectangle {
            anchors.left: title.right
            anchors.leftMargin: 12
            anchors.right: parent.right
            anchors.rightMargin: 6
            anchors.verticalCenter: parent.verticalCenter
            height: 1
            color: Metrics.rule
        }
    }
}
