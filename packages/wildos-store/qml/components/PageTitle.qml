import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// A page's 32px bold title, an optional line under it, and anything given
// (a button, filter pills) at the right, level with the bottom of the text.
Item {
    id: header

    property string title
    property real titleSize: 32
    property int titleWeight: UI.Style.weightBold
    property string subtitle
    property real subtitleSize: 15
    property color subtitleColor: Metrics.inkSecondary
    default property alias actions: actionRow.data
    // Pills too wide to sit beside the title go under it instead.
    readonly property bool stacked: actionRow.naturalWidth > 0 && textColumn.titleWidth + actionRow.naturalWidth + 32 > width

    Layout.fillWidth: true
    implicitHeight: stacked ? textColumn.implicitHeight + 16 + actionRow.implicitHeight : Math.max(textColumn.implicitHeight, actionRow.implicitHeight)

    Column {
        id: textColumn
        readonly property real titleWidth: Math.max(titleLabel.implicitWidth, subtitleLabel.visible ? subtitleLabel.implicitWidth : 0)
        width: header.stacked || actionRow.naturalWidth === 0 ? parent.width : Math.min(titleWidth, parent.width - actionRow.naturalWidth - 32)
        spacing: 4

        UI.Label {
            id: titleLabel
            width: parent.width
            text: header.title
            size: header.titleSize
            font.weight: header.titleWeight
            font.letterSpacing: -0.02 * header.titleSize
            Accessible.role: Accessible.Heading
        }

        UI.Label {
            id: subtitleLabel
            visible: header.subtitle.length > 0
            width: parent.width
            text: header.subtitle
            size: header.subtitleSize
            color: header.subtitleColor
            wrapMode: Text.Wrap
            elide: Text.ElideNone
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
        width: header.stacked ? Math.min(naturalWidth, header.width) : naturalWidth
        x: header.stacked ? 0 : header.width - width
        y: header.stacked ? textColumn.implicitHeight + 16 : textColumn.implicitHeight - height
        spacing: 8
    }
}
