import QtQuick
import QtQuick.Effects
import QtQuick.Templates as T
import WildOS.UI as UI

// The panel the new message's own pop-ups sit on (suggested recipients,
// emoji): the same glass, edge, corners and shadow as Mail's menus
// (UI.Menu), so they read as one set. Opens at once, without the menus'
// fade, since it follows typing.
T.Popup {
    id: popup

    // Templates leave sizing to the style: the content and its padding.
    implicitWidth: implicitContentWidth + leftPadding + rightPadding
    implicitHeight: implicitContentHeight + topPadding + bottomPadding
    padding: 6
    margins: 6
    closePolicy: T.Popup.CloseOnEscape | T.Popup.CloseOnPressOutsideParent

    background: Rectangle {
        radius: UI.Style.radiusMd
        color: UI.Style.glassContextMenu
        border.width: 1
        border.color: UI.Style.borderContextMenu
        layer.enabled: true
        layer.effect: MultiEffect {
            shadowEnabled: true
            shadowColor: UI.Style.shadowContextMenu
            shadowVerticalOffset: 20
            shadowBlur: 1.0
            blurMax: 50
        }
    }
}
