pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// A label and its value on one line (Disk encryption's facts, the TPM's
// rules), with a hairline under it when `rule` is set.
Item {
    id: fact

    property string label
    property string value
    property bool rule: true
    property real rowHeight: 34

    implicitHeight: Math.max(rowHeight, line.implicitHeight + 8)

    RowLayout {
        id: line
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        spacing: 16

        UI.Label {
            text: fact.label
            size: 13
            color: UI.Style.inkMuted
        }

        UI.Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignRight
            text: fact.value
            size: 13
            wrapMode: Text.Wrap
        }
    }

    Rectangle {
        visible: fact.rule
        anchors.bottom: parent.bottom
        width: parent.width
        height: 1
        color: UI.Style.borderSubtle
    }
}
