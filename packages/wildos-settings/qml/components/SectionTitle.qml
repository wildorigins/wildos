import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

UI.Label {
    size: 15
    font.weight: UI.Style.weightSemiBold
    wrapMode: Text.Wrap
    elide: Text.ElideNone
    Layout.fillWidth: true
    Accessible.role: Accessible.Heading
}
