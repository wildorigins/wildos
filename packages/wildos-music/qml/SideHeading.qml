import QtQuick
import WildOS.UI as UI

// "Library" and "Playlists" over their rows: 12px semibold, subtle. In
// the folded column a short rule stands in for the words.
UI.Label {
    id: heading

    property bool compact: false

    leftPadding: 14
    rightPadding: 14
    topPadding: 14
    bottomPadding: 6
    size: 12
    font.weight: UI.Style.weightSemiBold
    Accessible.role: Accessible.Heading
    color: compact ? "transparent" : UI.Style.inkSubtle

    Rectangle {
        visible: heading.compact
        x: 16
        y: heading.topPadding + 4
        width: heading.width - 32
        height: 1
        color: UI.Style.divider
    }
}
