import QtQuick
import QtQuick.Layouts

// A dialog's buttons at their own widths, or one under the other across the
// whole dialog when the words of a longer language don't fit side by side in
// `room`.
GridLayout {
    id: buttons

    required property real room
    readonly property var shown: Array.from(children).filter(b => b.visible && b.implicitWidth > 0)
    readonly property real naturalWidth: shown.reduce((sum, b) => sum + b.implicitWidth, 0) + columnSpacing * Math.max(0, shown.length - 1)
    readonly property bool stacked: Math.floor(naturalWidth) > room
    property var fitted: []

    columns: stacked ? 1 : -1
    columnSpacing: 8
    rowSpacing: 8
    // A nested layout fills by default, which would leave a lone button at
    // the left.
    Layout.fillWidth: stacked
    Layout.alignment: Qt.AlignRight | Qt.AlignVCenter

    function fit() {
        for (const b of Array.from(children)) {
            if (b.wrapLabel !== undefined && !fitted.includes(b)) {
                fitted.push(b);
                b.Layout.fillWidth = Qt.binding(() => buttons.stacked);
                b.wrapLabel = Qt.binding(() => buttons.stacked);
            }
        }
    }
    onChildrenChanged: Qt.callLater(fit)
    Component.onCompleted: fit()
}
