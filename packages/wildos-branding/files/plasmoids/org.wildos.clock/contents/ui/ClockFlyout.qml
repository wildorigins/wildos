pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import org.kde.ksvg as KSvg
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasmoid
import WildOS.UI as UI

// The clock's flyout: the design's two glass cards, notifications above the
// calendar. Plasma's popup frame is the calendar card. The notifications card
// is a second glass window placed 12 px above it, which never takes keyboard
// focus, so clicking it cannot make the popup think it was left and close.
// Keyboard focus for both cards is therefore kept here, in the popup.
FocusScope {
    id: flyout

    // Asks wildos-ui for the smooth mouse wheel the apps have.
    readonly property bool wildosSmoothWheel: true

    required property var clock

    KSvg.FrameSvgItem {
        id: frame
        imagePath: "dialogs/background"
        visible: false
    }

    readonly property real edgeLeft: frame.margins.left
    readonly property real edgeRight: frame.margins.right
    readonly property real edgeTop: frame.margins.top
    readonly property real edgeBottom: frame.margins.bottom

    // The design pads the calendar 16 px at the top and 18 px at the sides and
    // foot, inside the 1px border; the 44 px header buttons add 6 px above.
    readonly property real calendarGlassHeight: 2 * Metrics.glassBorder + 16 - 6 + calendar.implicitHeight + 18
    readonly property real contentWidth: Metrics.cardWidth - edgeLeft - edgeRight
    readonly property real contentHeight: calendarGlassHeight - edgeTop - edgeBottom

    Layout.minimumWidth: contentWidth
    Layout.preferredWidth: contentWidth
    Layout.maximumWidth: contentWidth
    Layout.minimumHeight: contentHeight
    Layout.preferredHeight: contentHeight
    Layout.maximumHeight: contentHeight
    UI.NoPopupResize {}

    focus: true

    CalendarCard {
        id: calendar
        x: Metrics.glassBorder + 18 - flyout.edgeLeft
        y: Metrics.glassBorder + 16 - 6 - flyout.edgeTop
        width: Metrics.cardWidth - 2 * (Metrics.glassBorder + 18)
        today: flyout.clock.now
        open: flyout.clock.expanded
    }

    HoverHandler {
        onPointChanged: Nav.keyboard = false
    }

    function stops(): var {
        return notifications.stops().concat(calendar.stops());
    }

    function moveFocus(step: int): void {
        const list = stops();
        if (list.length === 0) {
            return;
        }
        let index = list.indexOf(Nav.current);
        index = index < 0 ? (step > 0 ? 0 : list.length - 1) : (index + step + list.length) % list.length;
        Nav.current = list[index];
        Nav.keyboard = true;
        notifications.reveal(Nav.current);
    }

    Keys.onPressed: event => {
        if (notifications.menuKey(event.key)) {
            event.accepted = true;
            return;
        }
        // The Menu key, on a notification or one of its buttons.
        if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && (event.modifiers & Qt.ShiftModifier))) {
            let target = Nav.keyboard ? Nav.current : null;
            while (target && !target.requestMenu) {
                target = target.parent;
            }
            if (target) {
                target.requestMenu();
            }
            event.accepted = true;
            return;
        }
        // On the calendar's grid the arrows move from day to day; Tab leaves.
        if (Nav.current === calendar.cells && calendar.handleKey(event.key)) {
            Nav.keyboard = true;
            event.accepted = true;
            return;
        }
        switch (event.key) {
        case Qt.Key_Tab:
        case Qt.Key_Down:
            moveFocus(1);
            break;
        case Qt.Key_Backtab:
        case Qt.Key_Up:
            moveFocus(-1);
            break;
        case Qt.Key_Return:
        case Qt.Key_Enter:
        case Qt.Key_Space:
            if (Nav.current) {
                Nav.current.activate();
            }
            break;
        case Qt.Key_PageUp:
            calendar.step(-1);
            break;
        case Qt.Key_PageDown:
            calendar.step(1);
            break;
        case Qt.Key_Home:
            calendar.goToToday();
            break;
        case Qt.Key_Escape:
            // First back from the months or years to the month.
            if (calendar.mode !== "days") {
                calendar.mode = "days";
            } else {
                flyout.clock.expanded = false;
            }
            break;
        default:
            return;
        }
        event.accepted = true;
    }

    // A button that disappears (a dismissed notification) must not keep the
    // keyboard's place.
    Connections {
        target: flyout.clock.history
        function onCountChanged() {
            if (Nav.current && flyout.stops().indexOf(Nav.current) < 0) {
                Nav.current = null;
            }
        }
    }

    Connections {
        target: flyout.clock
        function onExpandedChanged() {
            if (flyout.clock.expanded) {
                Nav.keyboard = false;
                Nav.current = null;
                calendar.goToToday();
                notifications.now = Date.now();
                flyout.forceActiveFocus();
                Qt.callLater(flyout.placeCard);
            }
        }
    }

    // The popup window Plasma made for this flyout; the notifications card
    // follows it.
    readonly property var popup: flyout.Window.window
    // wildos-shell's flyoutslide effect finds the two windows by these
    // names and slides them in from the screen's side as one panel. Not
    // shown anywhere. Plasma's own pop-up slide (up from the taskbar) would
    // run on the calendar as well and send it in diagonally, so it is off.
    onPopupChanged: {
        if (popup) {
            popup.title = "Wild OS clock calendar";
            if (popup.animated !== undefined) {
                popup.animated = false;
            }
        }
    }
    readonly property bool popupShown: clock.expanded && popup !== null && popup.visible

    // The card is put in place before it is shown, so it doesn't jump while
    // it slides in.
    property bool cardShown: false
    onPopupShownChanged: {
        if (popupShown) {
            placeCard();
        }
        cardShown = popupShown;
    }

    function placeCard(fit = false): void {
        if (!popup) {
            return;
        }
        // The card sits on the side of the calendar away from the taskbar and
        // may reach that screen edge, less the design's 16 px. With the
        // taskbar at the top, Plasma hangs the calendar from it, so the card
        // goes underneath. The taskbar's own edge decides: guessing from
        // where the calendar sits put the card under it on short screens
        // (1366 by 768), off the bottom. Beside a rail on the left or right
        // Plasma stands the calendar at the screen's foot, level with the
        // clock, so the card goes above it as it does for a bottom bar.
        const screenTop = flyout.Screen.virtualY;
        const screenBottom = screenTop + flyout.Screen.height;
        const room = barAtTop ? screenBottom - 16 - (popup.y + popup.height + Metrics.cardGap)
                              : popup.y - Metrics.cardGap - (screenTop + 16);
        notifications.maxHeight = Math.max(160, room - 2 * (Metrics.glassBorder + 16));
        const shown = Math.ceil(flyout.shownHeight);
        // Every resize costs the window three frames, so a card that changes
        // height a little at a time crawls. While it does, the window stays
        // as it is, or goes straight to all the room there is, and the glass
        // moves inside it. Once it has settled the window fits it again.
        const fits = !card.visible || fit;
        const height = fits ? shown : shown > card.height ? Math.max(shown, Math.floor(room)) : card.height;
        const x = popup.x + Math.round((popup.width - card.width) / 2);
        const y = barAtTop ? popup.y + popup.height + Metrics.cardGap : popup.y - Metrics.cardGap - height;
        if (!card.visible) {
            cardBody.height = height;
            card.x = x;
            card.y = y;
            return;
        }
        if (!fits) {
            settle.restart();
        }
        if (x !== card.x || y !== card.y || height !== card.height) {
            // Size and place in one request, so the window's new size and its
            // new place reach KWin with the same frame. Resizing first and
            // moving once the resize came back showed a frame at the new size
            // in the old place.
            if (height !== card.height) {
                pointer.parkedAt = pointer.point.scenePosition;
                notifications.pointerLeft = true;
            }
            card.setGeometry(x, y, card.width, height);
        }
    }

    // The glass's whole height. The list eases itself from one size to the
    // next (a notification closing up, Clear all, the empty state).
    readonly property real cardHeight: notifications.implicitHeight + notifications.between + 2 * (Metrics.glassBorder + 16)
    // On its way it stops at every pixel of the screen. A unit is not a whole
    // number of them at 125% or 165%, so moving by units went one pixel, then
    // two, which shows once it slows down (#909).
    readonly property real dpr: Screen.devicePixelRatio > 0 ? Screen.devicePixelRatio : 1
    readonly property real shownHeight: notifications.easing ? Math.round(cardHeight * dpr) / dpr : Math.round(cardHeight)
    readonly property bool barAtTop: Plasmoid.location === PlasmaCore.Types.TopEdge
    onShownHeightChanged: placeCard()

    Connections {
        target: flyout.popup
        function onXChanged() { flyout.placeCard(); }
        function onYChanged() { flyout.placeCard(); }
        function onWidthChanged() { flyout.placeCard(); }
        function onHeightChanged() { flyout.placeCard(); }
    }

    PlasmaCore.Dialog {
        id: card

        // A notification-type window is placed where it is told and is never
        // given keyboard focus, on both X11 and Wayland.
        type: PlasmaCore.Dialog.Notification
        title: "Wild OS clock notifications"
        flags: Qt.WindowStaysOnTopHint | Qt.WindowDoesNotAcceptFocus
        location: PlasmaCore.Types.Floating
        hideOnWindowDeactivate: false
        // The glass is drawn here, as it doesn't always fill the window.
        backgroundHints: PlasmaCore.Dialog.NoBackground
        // The card belongs to the popup: the taskbar closes a pop-up on a
        // press in any window that is not the pop-up's own or one of its
        // children, and a press on this card would otherwise close the
        // flyout before the click arrived.
        transientParent: flyout.popup
        visible: flyout.cardShown
        onVisibleChanged: {
            if (visible) {
                settle.restart();
            }
        }

        property Timer settle: Timer {
            id: settle
            interval: 120
            onTriggered: {
                if (notifications.easing) {
                    restart();
                } else {
                    flyout.placeCard(true);
                }
            }
        }
        property UI.WindowFrame glassFrame: UI.WindowFrame {
            window: card
            radius: Metrics.frameRadius
            // The shadow Plasma draws round the calendar below
            // (desktoptheme-dialogs.py), so the pair reads as one (#980).
            shadowColor: UI.Style.contrast ? "transparent" : Qt.rgba(10 / 255, 12 / 255, 16 / 255, 0.6)
            shadowOffset: 0
            shadowSoftness: 16
            insetTop: flyout.barAtTop ? 0 : Math.max(0, Math.round(card.height - flyout.shownHeight))
            insetBottom: flyout.barAtTop ? Math.max(0, Math.round(card.height - flyout.shownHeight)) : 0
        }

        // Its height is set by placeCard while the card is hidden and by
        // the window's size while it is shown: a change here would have
        // Plasma resize the window from its top corner without moving it.
        mainItem: Item {
            id: cardBody
            // The design pads the card 16 px inside its 1px border.
            readonly property real pad: Metrics.glassBorder + 16
            width: Metrics.cardWidth
            Component.onCompleted: height = flyout.shownHeight

            HoverHandler {
                id: pointer
                property point parkedAt
                onPointChanged: {
                    Nav.keyboard = false;
                    if (point.scenePosition !== parkedAt) {
                        notifications.pointerLeft = false;
                    }
                }
            }

            Rectangle {
                id: glass
                width: parent.width
                height: flyout.shownHeight
                // On the side of the calendar, whatever the window's size.
                y: flyout.barAtTop ? 0 : card.height - height
                radius: Metrics.frameRadius
                color: UI.Style.glassPanel

                // Over the glass rather than in place of its edge, as
                // Plasma draws the calendar's below.
                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: "transparent"
                    border.width: Metrics.glassBorder
                    border.color: UI.Style.borderGlass
                }

                NotificationsCard {
                    id: notifications
                    x: cardBody.pad
                    y: cardBody.pad
                    width: Metrics.cardWidth - 2 * cardBody.pad
                    clock: flyout.clock
                }
            }

            // "2 min" ago labels move on while the card is open.
            Timer {
                interval: 30000
                repeat: true
                running: card.visible
                onTriggered: notifications.now = Date.now()
            }
        }
    }
}
