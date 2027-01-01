import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI
import org.wildos.shell as WildOS

// The taskbar's phone icon: the outline phone in white, dimmed while the
// phone is out of reach. The same 32 by 40 hover as the tray's icons.
//
// It sits just before Wi-Fi, sound and battery (quick settings), in a
// button as long as its hover. Moved one 30 px step from Wi-Fi, its hover
// covered the rounded end of quick settings whenever both were lit.
MouseArea {
    id: button

    required property var phone

    property bool wasExpanded: false

    // The taskbar's size: 1 at Standard, the button in proportion.
    readonly property real s: WildOS.TaskbarStyle.scale
    readonly property bool vertical: WildOS.TaskbarStyle.vertical
    // Floating, a cell of the tray's, less the room the panel leaves.
    readonly property int box: WildOS.TaskbarStyle.spaced ? WildOS.TaskbarStyle.trayCell - WildOS.TaskbarStyle.widgetSpacing : Math.round(32 * s)
    readonly property int tall: WildOS.TaskbarStyle.spaced ? WildOS.TaskbarStyle.highlightHeight : Math.round(44 * s)
    property alias barHighlight: highlight
    property bool barAlone: false

    Layout.minimumWidth: visible ? (vertical ? 0 : box) : 0
    Layout.preferredWidth: vertical ? -1 : Layout.minimumWidth
    Layout.maximumWidth: vertical ? Number.POSITIVE_INFINITY : Layout.minimumWidth
    Layout.minimumHeight: visible ? (vertical ? box : tall) : 0
    Layout.preferredHeight: vertical ? Layout.minimumHeight : -1
    Layout.maximumHeight: vertical ? Layout.minimumHeight : Number.POSITIVE_INFINITY
    visible: phone.shown

    hoverEnabled: true
    Accessible.role: Accessible.Button
    Accessible.name: phone.summary

    onPressed: wasExpanded = phone.expanded
    onClicked: phone.expanded = !wasExpanded

    WildOS.BarHighlight {
        id: highlight
        alone: button.barAlone
        along: WildOS.TaskbarStyle.trayHighlight
        dockedAlong: Math.round(32 * button.s)
        dockedAcross: Math.round(40 * button.s)
        dockedRadius: 8
        Behavior on color {
            enabled: button.containsMouse
            ColorAnimation { duration: UI.Style.hoverDuration }
        }
        color: button.pressed ? UI.BarStyle.surfacePressed : button.phone.expanded ? UI.BarStyle.surfaceSelected : button.containsMouse ? UI.BarStyle.surfaceHover : UI.BarStyle.surfaceHoverClear
    }

    UI.Icon {
        anchors.centerIn: parent
        name: "phone"
        size: 17 * button.s
        strokeWidth: 1.9
        color: UI.BarStyle.dark ? "#ffffff" : UI.BarStyle.iconInk
        opacity: button.phone.link.reachable ? 1 : 0.55
    }
}
