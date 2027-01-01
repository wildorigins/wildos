import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI
import org.wildos.shell as WildOS

// The tray button: the layout's glyph with the tray icons' 32 by 40 hover,
// set as the phone icon is (PhoneButton.qml), since both sit just before
// Wi-Fi, sound and battery (quick settings). The button is as long as its
// hover, so the hover never reaches over quick settings: with the glyph
// moved one 30 px step from Wi-Fi, its hover covered the pill's rounded
// end whenever both were lit.
MouseArea {
    id: button

    required property var arrange

    property bool wasExpanded: false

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
    visible: arrange.wanted

    hoverEnabled: true
    Accessible.role: Accessible.Button
    Accessible.name: qsTr("Arrange windows, %1").arg(arrange.titles[arrange.layout] || "")

    // Remembering the state at press time stops a click that closes the
    // flyout (it loses focus first) from opening it again straight away.
    onPressed: wasExpanded = arrange.expanded
    onClicked: arrange.expanded = !wasExpanded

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
        color: button.pressed ? UI.BarStyle.surfacePressed : button.arrange.expanded ? UI.BarStyle.surfaceSelected
            : button.containsMouse ? UI.BarStyle.surfaceHover : UI.BarStyle.surfaceHoverClear
    }

    UI.Icon {
        anchors.centerIn: parent
        name: "arrange-" + button.arrange.layout
        size: Math.round(18 * button.s)
        color: UI.BarStyle.iconInk
    }
}
