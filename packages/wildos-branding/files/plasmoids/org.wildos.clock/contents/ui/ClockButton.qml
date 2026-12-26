import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI
import org.wildos.shell as WildOS
import "Formats.js" as Formats

// The clock button from the design's taskbar: the time over the date, right
// aligned, in a 44 px tall button with 12 px padding (on a Standard taskbar). A small moon shows when
// do not disturb is on, so muted notifications are never a surprise. On a
// rail down the left or right edge the time sits over the day and month,
// centred, with the moon above them. Unread notifications show as a count
// in the moon's place.
MouseArea {
    id: button

    required property var clock

    property bool wasExpanded: false
    // The taskbar's size: 1 at Standard, the button in proportion. The
    // text grows and shrinks only a little (the size design's 11 px plus 3%
    // of the bar's height), so it stays easy to read on a Small taskbar,
    // where there is room for one line: the time alone, with the date in the
    // tooltip.
    readonly property real s: WildOS.TaskbarStyle.scale
    readonly property real textScale: (11 + 0.03 * WildOS.TaskbarStyle.height) / (11 + 0.03 * 52)
    readonly property bool timeOnly: WildOS.TaskbarStyle.small
    // A rail is only as wide as the bar is tall, so its text follows the
    // size more closely, to fit across the Small and Standard rails: the
    // rail design's 8.5 px plus 5% of the width for the time, the date a
    // tenth smaller.
    readonly property bool vertical: WildOS.TaskbarStyle.vertical
    readonly property real railTimeSize: 8.5 + 0.05 * WildOS.TaskbarStyle.height

    Layout.minimumWidth: vertical ? 0 : row.implicitWidth + Math.round(24 * s)
    Layout.preferredWidth: vertical ? -1 : Layout.minimumWidth
    Layout.maximumWidth: vertical ? Number.POSITIVE_INFINITY : Layout.minimumWidth
    Layout.minimumHeight: vertical ? Math.max(Math.round(44 * s), row.implicitHeight + Math.round(12 * s)) : Math.round(44 * s)
    Layout.preferredHeight: vertical ? Layout.minimumHeight : -1
    Layout.maximumHeight: vertical ? Layout.minimumHeight : Number.POSITIVE_INFINITY

    hoverEnabled: true
    acceptedButtons: Qt.LeftButton | Qt.RightButton
    Accessible.role: Accessible.Button
    Accessible.name: qsTr("Date, time and notifications")
    Accessible.description: clock.toolTipMainText + ", " + time.text
        + (clock.toolTipSubText.length > 0 ? ". " + clock.toolTipSubText.replace(/\n/g, ". ") : "")

    // Remembering the state at press time stops a click that closes the popup
    // (it loses focus first) from opening it again straight away.
    onPressed: mouse => {
        if (mouse.button === Qt.LeftButton) {
            wasExpanded = clock.expanded;
        }
    }
    onClicked: mouse => {
        if (mouse.button === Qt.RightButton) {
            openMenu(mouse.x, mouse.y);
        } else {
            clock.expanded = !wasExpanded;
        }
    }

    // A right click gives what Windows' clock does: where to set the date
    // and time, and where to choose what may notify.
    function openMenu(px: real, py: real): void {
        menu.entries = [
            { text: qsTr("Adjust date and time"), icon: "clock", run: () => clock.openSettings("datetime") },
            { text: qsTr("Notification settings"), icon: "bell", run: () => clock.openSettings("notifications") }
        ];
        if (vertical) {
            // Beside the rail, level with the click and kept on the screen.
            const place = WildOS.TaskbarStyle.popupPosition(button, menu.implicitWidth, menu.implicitHeight, px, py);
            menu.x = Math.round(place.x);
            menu.y = Math.round(place.y);
        } else {
            const scene = button.mapToItem(null, 0, 0);
            // The clock sits at the end of the taskbar, so the menu never
            // reaches past the button's right edge.
            menu.x = Math.round(Math.min(px - menu.implicitWidth / 2, button.width - menu.implicitWidth));
            menu.y = Math.round(-scene.y - 12 - menu.implicitHeight);
        }
        menu.open();
    }

    UI.Menu {
        id: menu
        popupType: T.Popup.Window
        minimumWidth: 220
    }

    // On a rail the hover shape is about 44 px wide, wider only when the
    // time needs it, and as tall as the button.
    Rectangle {
        anchors.centerIn: parent
        width: button.vertical ? Math.min(parent.width, Math.max(Math.round(44 * button.s), row.implicitWidth + Math.round(8 * button.s))) : parent.width
        height: button.vertical ? parent.height : Math.round(44 * button.s)
        radius: 12 * button.s
        // Fades in on hover and clears at once, so moving along a list
        // never lights two items. It comes before the colour so it sees
        // the change in hover first.
        Behavior on color {
            enabled: button.containsMouse
            ColorAnimation { duration: UI.Style.hoverDuration }
        }
        color: button.pressed ? UI.Style.surfacePressed : button.clock.expanded ? UI.Style.surfaceSelected : button.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear
    }

    // A grid of one row, or of one column on a rail. Left to right with no
    // column limit it lays out exactly as a row does.
    GridLayout {
        id: row
        anchors.centerIn: parent
        flow: button.vertical ? GridLayout.TopToBottom : GridLayout.LeftToRight
        columnSpacing: Math.round(8 * button.s)
        rowSpacing: Math.round(4 * button.s)

        UI.Glyph {
            visible: button.clock.doNotDisturb
            Layout.alignment: button.vertical ? Qt.AlignHCenter : 0
            Layout.preferredWidth: Math.round(14 * button.s)
            Layout.preferredHeight: Math.round(14 * button.s)
            path: "M20 14.5A8.5 8.5 0 0 1 9.5 4 8.5 8.5 0 1 0 20 14.5z"
            color: UI.Style.inkStatus
        }

        // How many notifications came in unseen, as Windows' badge by the
        // clock. Do not disturb shows the moon in its place, as Windows
        // shows its own icon then. It takes the moon's slot, so the clock
        // only ever grows by one small mark.
        Rectangle {
            readonly property int unread: button.clock.history.unreadNotificationsCount
            visible: unread > 0 && !button.clock.doNotDisturb
            Layout.alignment: button.vertical ? Qt.AlignHCenter : 0
            Layout.preferredHeight: Math.round(16 * button.s)
            // A circle for one digit, a short pill for more.
            Layout.preferredWidth: Math.max(Layout.preferredHeight, count.implicitWidth + Math.round(8 * button.s))
            radius: height / 2
            color: UI.Style.accent
            Accessible.ignored: true

            UI.Label {
                id: count
                // Centred on the digits as drawn, measured large for the
                // fractions: a 1 sits to one side of its own width, and anchors
                // round to whole pixels, which shows in a circle this small.
                x: parent.width / 2 - (drawn.tightBoundingRect.x + drawn.tightBoundingRect.width / 2) / 16
                y: parent.height / 2 - baselineOffset - (drawn.tightBoundingRect.y + drawn.tightBoundingRect.height / 2) / 16
                text: parent.unread > 99 ? "99+" : String(parent.unread)
                size: 10 * button.textScale
                font.weight: UI.Style.weightSemiBold
                color: UI.Style.textOnAccent

                TextMetrics {
                    id: drawn
                    font.family: count.font.family
                    font.weight: count.font.weight
                    font.pixelSize: count.font.pixelSize * 16
                    text: count.text
                }
            }
        }

        ColumnLayout {
            Layout.alignment: button.vertical ? Qt.AlignHCenter : 0
            spacing: 1

            UI.Label {
                id: time
                Layout.alignment: button.vertical ? Qt.AlignHCenter : Qt.AlignRight
                text: Formats.time(button.clock.now, WildOS.TaskbarStyle.clockSeconds)
                size: button.vertical ? button.railTimeSize : 13 * button.textScale
                font.weight: UI.Style.weightMedium
                font.features: { "tnum": 1 }
            }

            UI.Label {
                visible: !button.timeOnly
                Layout.alignment: button.vertical ? Qt.AlignHCenter : Qt.AlignRight
                // A long date, or any year, is too wide for a rail.
                text: button.vertical ? Formats.dayMonth(button.clock.now)
                    : WildOS.TaskbarStyle.clockLongDate ? Formats.longDate(button.clock.now) : Formats.shortDate(button.clock.now)
                size: button.vertical ? button.railTimeSize * 0.9 : 12 * button.textScale
                font.features: { "tnum": 1 }
                color: UI.Style.inkStatus
            }
        }
    }
}
