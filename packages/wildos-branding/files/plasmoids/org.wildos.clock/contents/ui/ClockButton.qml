import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI
import org.wildos.shell as WildOS
import "Formats.js" as Formats

// The clock button from the design's taskbar: the time over the date, right
// aligned, in a 44 px tall button with 12 px padding (on a Standard taskbar). After
// them comes one mark, level with the middle of both lines: how many
// notifications came in unseen, or a moon while do not disturb is on, so
// muted notifications are never a surprise. On a rail down the left or right
// edge the time sits over the day and month, centred, with the mark above.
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

    // Floating, it keeps the shared gap from quick settings before it, and a
    // larger bar's wider gap at the pill's end stays off the screen's edge.
    readonly property int lead: WildOS.TaskbarStyle.buttonLead
    readonly property int trail: WildOS.TaskbarStyle.spaced ? Math.max(0, WildOS.TaskbarStyle.pillGap - 8) : 0
    property alias barHighlight: highlight
    property bool barAlone: false

    Layout.minimumWidth: vertical ? 0 : row.implicitWidth + Math.round(24 * s) + lead + trail
    Layout.preferredWidth: vertical ? -1 : Layout.minimumWidth
    Layout.maximumWidth: vertical ? Number.POSITIVE_INFINITY : Layout.minimumWidth
    Layout.minimumHeight: vertical ? Math.max(Math.round(44 * s), row.implicitHeight + Math.round(12 * s)) + lead + trail
        : WildOS.TaskbarStyle.spaced ? WildOS.TaskbarStyle.highlightHeight : Math.round(44 * s)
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
    Item {
        id: cell
        x: button.vertical ? 0 : button.lead
        y: button.vertical ? button.lead : 0
        width: parent.width - (button.vertical ? 0 : button.lead + button.trail)
        height: parent.height - (button.vertical ? button.lead + button.trail : 0)

        WildOS.BarHighlight {
            id: highlight
            alone: button.barAlone
            along: button.vertical ? parent.height : parent.width
            dockedAcross: button.vertical ? Math.min(parent.width, Math.max(Math.round(44 * button.s), row.implicitWidth + Math.round(8 * button.s))) : Math.round(44 * button.s)
            dockedRadius: 12 * button.s
            // Fades in on hover and clears at once, so moving along a list
            // never lights two items. It comes before the colour so it sees
            // the change in hover first.
            Behavior on color {
                enabled: button.containsMouse
                ColorAnimation { duration: UI.Style.hoverDuration }
            }
            color: button.pressed ? UI.BarStyle.surfacePressed : button.clock.expanded ? UI.BarStyle.surfaceSelected : button.containsMouse ? UI.BarStyle.surfaceHover : UI.BarStyle.surfaceHoverClear
        }
    }

    // One row, or one column on a rail. The mark brings its own space, so
    // without one the clock is laid out as if there were no mark at all.
    GridLayout {
        id: row
        anchors.centerIn: cell
        columnSpacing: 0
        rowSpacing: 0

        Item {
            id: mark

            readonly property bool moon: button.clock.doNotDisturb
            readonly property int unread: button.clock.history.unreadNotificationsCount
            readonly property bool wanted: moon || unread > 0
            readonly property real space: button.vertical ? 4 : 8
            // How long it is along the bar, as drawn at Standard. The spring
            // runs in the same units, so changing the taskbar's size never
            // sets it off.
            readonly property real length: moon ? 14 : button.vertical ? 16 : badge.width / button.s
            readonly property real shown: Math.max(0, Math.min(1, room.value / (space + length)))
            // The number and the moon stay as they were while they leave.
            property string text: ""
            property bool showsMoon: false

            function take(): void {
                if (moon) {
                    showsMoon = true;
                } else if (unread > 0) {
                    showsMoon = false;
                    text = unread > 99 ? "99+" : String(unread);
                }
            }
            onMoonChanged: take()
            onUnreadChanged: take()
            Component.onCompleted: take()

            Layout.row: 0
            Layout.column: button.vertical ? 0 : 1
            Layout.alignment: button.vertical ? Qt.AlignHCenter : Qt.AlignVCenter
            // It takes room along the bar only. Across it the mark hangs over
            // its middle, so it can never move the time up or down.
            Layout.preferredWidth: button.vertical ? 0 : Math.round(room.value * button.s)
            Layout.preferredHeight: button.vertical ? Math.round(room.value * button.s) : 0

            UI.Spring {
                id: room
                motion: UI.Style.springRoll
                epsilon: 0.05
                to: mark.wanted ? mark.space + mark.length : 0
            }

            Item {
                id: holder
                x: button.vertical ? -width / 2 : Math.round(mark.space * button.s)
                y: button.vertical ? 0 : -height / 2
                width: mark.showsMoon ? glyph.width : badge.width
                height: mark.showsMoon ? glyph.height : badge.height
                visible: mark.shown > 0
                opacity: mark.shown
                scale: 0.6 + 0.4 * mark.shown

                UI.Glyph {
                    id: glyph
                    visible: mark.showsMoon
                    width: Math.round(14 * button.s)
                    height: width
                    path: "M20 14.5A8.5 8.5 0 0 1 9.5 4 8.5 8.5 0 1 0 20 14.5z"
                    color: UI.BarStyle.inkStatus
                }

                // A circle for one or two digits, a short pill for 99+.
                Rectangle {
                    id: badge
                    visible: !mark.showsMoon
                    height: Math.round(16 * button.s)
                    width: mark.text.length < 3 ? height : Math.max(height, Math.round(count.implicitWidth + 8 * button.s))
                    radius: height / 2
                    color: UI.BarStyle.accent
                    Accessible.ignored: true

                    UI.Label {
                        id: count
                        // Centred on the digits as drawn, measured large for the
                        // fractions: a 1 sits to one side of its own width, and anchors
                        // round to whole pixels, which shows in a circle this small.
                        // A leading 1 is a stem with a thin flag before it, so it looks
                        // centred with its weight in the middle, not its outline: that
                        // is 4% of the text's size in Albert Sans, 7% in Ubuntu.
                        x: parent.width / 2 - (drawn.tightBoundingRect.x + drawn.tightBoundingRect.width / 2) / 16
                            - (mark.text.startsWith("1") ? count.font.pixelSize * 0.055 : 0)
                        y: parent.height / 2 - baselineOffset - (drawn.tightBoundingRect.y + drawn.tightBoundingRect.height / 2) / 16
                        text: mark.text
                        size: (mark.text.length === 1 ? 10 : 9) * button.s
                        font.weight: UI.Style.weightSemiBold
                        color: UI.BarStyle.textOnAccent
                        // The usual text snaps to whole pixels, up to one off
                        // the middle here.
                        renderType: Text.CurveRendering

                        TextMetrics {
                            id: drawn
                            font.family: count.font.family
                            font.weight: count.font.weight
                            font.pixelSize: count.font.pixelSize * 16
                            text: count.text
                        }
                    }
                }
            }
        }

        ColumnLayout {
            Layout.row: button.vertical ? 1 : 0
            Layout.column: 0
            Layout.alignment: button.vertical ? Qt.AlignHCenter : Qt.AlignVCenter
            spacing: 1

            // Right aligned, so with digits of their own widths the whole time
            // stepped sideways as the seconds went by (#770).
            UI.SteadyDigits {
                id: time
                Layout.alignment: button.vertical ? Qt.AlignHCenter : Qt.AlignRight
                text: Formats.time(button.clock.now, WildOS.TaskbarStyle.clockSeconds)
                size: button.vertical ? button.railTimeSize : 13 * button.textScale
                weight: UI.Style.weightMedium
                color: UI.BarStyle.ink
            }

            UI.Label {
                visible: !button.timeOnly
                Layout.alignment: button.vertical ? Qt.AlignHCenter : Qt.AlignRight
                // A long date, or any year, is too wide for a rail.
                text: button.vertical ? Formats.dayMonth(button.clock.now)
                    : WildOS.TaskbarStyle.clockLongDate ? Formats.longDate(button.clock.now) : Formats.shortDate(button.clock.now)
                size: button.vertical ? button.railTimeSize * 0.9 : 12 * button.textScale
                font.features: { "tnum": 1 }
                // The quieter ink is lost on a wallpaper.
                color: UI.BarStyle.bare ? UI.BarStyle.ink : UI.BarStyle.inkStatus
            }
        }
    }
}
