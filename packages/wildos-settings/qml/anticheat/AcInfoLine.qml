import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// The small print under the checks (AcNeeds.dc): an info mark and one
// muted sentence.
RowLayout {
    id: line

    property string text

    Layout.fillWidth: true
    spacing: 10

    PathIcon {
        Layout.alignment: Qt.AlignTop
        Layout.topMargin: 2
        name: "info-round"
        size: 14
        strokeWidth: 2
        color: UI.Style.iconMuted
    }

    UI.Label {
        Layout.fillWidth: true
        text: line.text
        size: 12.5
        color: UI.Style.inkMuted
        wrapMode: Text.Wrap
        elide: Text.ElideNone
    }
}
