import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The heading of a list page (Songs, Albums, Artists, Folders, Search):
// a 28px title, a quiet count under it, and the page's own buttons on the
// right.
Item {
    id: heading

    property string title
    property string subtitle
    default property alias actions: actionRow.data

    // The buttons go under the title when they leave it no room.
    readonly property bool stacked: actionRow.naturalWidth > 0 && width - 72 - actionRow.naturalWidth < Math.min(160, titleLabel.implicitWidth)

    implicitHeight: column.implicitHeight + (stacked ? 12 + actionRow.implicitHeight : 0) + 28 + 18

    ColumnLayout {
        id: column
        anchors.left: parent.left
        anchors.right: heading.stacked ? parent.right : actionRow.left
        anchors.top: parent.top
        anchors.leftMargin: 28
        anchors.rightMargin: 16
        anchors.topMargin: 28
        spacing: 4

        UI.Label {
            id: titleLabel
            Layout.fillWidth: true
            text: heading.title
            size: 28
            font.weight: UI.Style.weightBold
            Accessible.role: Accessible.Heading
        }
        UI.Label {
            Layout.fillWidth: true
            visible: text.length > 0
            text: heading.subtitle
            size: 14
            color: UI.Style.inkMuted
        }
    }

    Flow {
        id: actionRow
        readonly property real naturalWidth: {
            let sum = 0;
            for (let i = 0; i < children.length; ++i) {
                sum += children[i].visible && children[i].width > 0 ? children[i].width + spacing : 0;
            }
            return Math.ceil(Math.max(0, sum - spacing));
        }
        width: heading.stacked ? Math.min(naturalWidth, heading.width - 56) : naturalWidth
        x: heading.stacked ? 28 : parent.width - 28 - width
        y: heading.stacked ? column.y + column.height + 12 : column.y + column.height - height
        spacing: 8
    }
}
