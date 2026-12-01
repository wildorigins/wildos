import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The model's `h4`: a 13px line icon and the widget's name in 11.5px
// muted text, with room on the right for a reading (Processor's
// temperature). Anything put inside goes on the right.
RowLayout {
    id: heading

    property string text
    property string iconName
    property color color: UI.Style.inkMuted
    default property alias trailing: end.data

    spacing: 6

    UI.Icon {
        visible: heading.iconName.length > 0
        name: heading.iconName
        size: 13
        color: heading.color
    }

    UI.Label {
        Layout.fillWidth: true
        text: heading.text
        size: 11.5
        color: heading.color
        font.weight: UI.Style.weightMedium
    }

    Row {
        id: end
        spacing: 8
    }
}
