import QtQuick
import WildOS.Cooler
import WildOS.UI as UI

// The heading over a group of faces on the Screen page, with a short hint
// at the right.
Item {
    id: section

    property string title
    property string hint

    implicitHeight: Math.max(heading.implicitHeight, hintText.implicitHeight) + 4

    Words {
        id: heading
        anchors.bottom: parent.bottom
        text: section.title
        size: 14
        font.weight: UI.Style.weightSemiBold
        Accessible.role: Accessible.Heading
    }

    Words {
        id: hintText
        anchors.right: parent.right
        anchors.baseline: heading.baseline
        width: Math.min(implicitWidth, parent.width - heading.width - 12)
        text: section.hint
        size: 12.5
        color: UI.Style.inkMuted
    }
}
