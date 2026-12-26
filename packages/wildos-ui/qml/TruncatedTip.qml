import QtQuick

// What a Label makes for itself once it is cut short: its whole text in
// a tooltip while the pointer rests on it and the text does not fit.
Item {
    id: tip

    required property Item label

    anchors.fill: parent
    // Out of the way while the text fits. A label is often too narrow for a
    // moment as its page is laid out, and this once stayed behind over the
    // label and took the pointer from the button or row under it.
    visible: label.wantsTip

    HoverHandler {
        id: hover
    }

    // A window too short to hold the tooltip (a panel or the taskbar) has
    // it open in a window of its own.
    Tooltip {
        text: tip.label.tipText
        visible: hover.hovered && tip.label.truncated
        ownWindow: tip.Window.window !== null && tip.Window.height < 120
    }
}
