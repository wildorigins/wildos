import QtQuick

// What a Label makes for itself once it is cut short: its whole text in
// a tooltip while the pointer rests on it and the text does not fit.
Item {
    id: tip

    required property Item label

    anchors.fill: parent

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
