import QtQuick
import WildOS.UI as UI
import org.wildos.edgewidgets

// Where a dragged widget will land (the model's `.ph`): a card-wide slot 54
// high in a side stack, 70 wide in a strip.
Rectangle {
    property bool vertical: true

    width: vertical ? EdgeMetrics.stackWidth - 2 * EdgeMetrics.padding : 70
    height: vertical ? 54 : EdgeMetrics.stripHeight - 2 * EdgeMetrics.padding
    radius: 12
    color: Qt.alpha(UI.Style.accent, 0.14)

    DashedOutline {
        anchors.fill: parent
        radius: 12
        strokeWidth: 2
        color: UI.Style.accent
    }
}
