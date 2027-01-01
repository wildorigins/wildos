import QtQuick
import WildOS.UI as UI
import org.wildos.shell as WildOS

// One of the tray's own buttons on the taskbar (the arrow, safely remove,
// keep awake): a 16 px line icon in a 32 px cell, drawn and centred exactly
// as the app icons beside it are, so they share a centre line and a hover
// shape whatever height the panel gives the row.
MouseArea {
    id: button

    property string tip
    property string accessibleName: tip
    property string iconName
    property string glyph
    property bool checked: false
    // The only button in its pill, which then lights up whole.
    property bool alone: false
    readonly property bool showFocus: activeFocus && Nav.keyboard
    // The taskbar's size: 1 at Standard, the cell and icon in proportion.
    readonly property real s: WildOS.TaskbarStyle.scale

    signal activated()

    hoverEnabled: true
    activeFocusOnTab: true
    Accessible.role: Accessible.Button
    Accessible.name: accessibleName
    Accessible.onPressAction: activated()

    Keys.onReturnPressed: activated()
    Keys.onEnterPressed: activated()
    Keys.onSpacePressed: activated()

    onPressed: label.hideImmediately()
    onClicked: activated()

    // On a rail the cell runs along the bar, so the hover shape turns with
    // it: as wide as the app icons' and 2 px short of the cell along the
    // bar, the same gap the icons keep.
    WildOS.BarHighlight {
        id: highlight
        alone: button.alone
        along: WildOS.TaskbarStyle.trayHighlight
        dockedAlong: Math.round(30 * button.s)
        dockedAcross: Math.round(40 * button.s)
        dockedRadius: UI.Style.radiusSm * button.s
        color: button.pressed ? UI.BarStyle.surfacePressed
            : button.checked ? UI.BarStyle.surfaceSelected
            : button.containsMouse ? UI.BarStyle.surfaceHover : UI.BarStyle.surfaceHoverClear
        Behavior on color {
            ColorAnimation { duration: UI.Style.hoverDuration }
        }

        UI.FocusRing {
            visible: button.showFocus
            targetRadius: highlight.spaced ? highlight.radius : UI.Style.radiusSm
        }
    }

    UI.Icon {
        visible: button.iconName.length > 0
        anchors.centerIn: parent
        name: button.iconName
        size: Math.round(16 * button.s)
        strokeWidth: 2
        color: UI.BarStyle.iconInk
    }

    UI.Glyph {
        visible: button.glyph.length > 0
        anchors.centerIn: parent
        width: Math.round(16 * button.s)
        height: Math.round(16 * button.s)
        path: button.glyph
        color: UI.BarStyle.iconInk
    }

    // Not over the popup the button has just opened.
    TaskbarTip {
        id: label
        text: button.checked ? "" : button.tip
    }
}
