import QtQuick
import QtQuick.Templates as T

// The design's drop-down (Personalisation.dc "Centred", Settings.dc "Ask
// me first"): a 34px button with Button's fill and edge, radius 8, the
// choice in 14px and a 12px chevron. From wildos-settings DropDown, rebuilt
// on T.ComboBox so it gains what that one lacked: arrow keys and type to
// choose on the closed control, keyboard focus inside the list, and a list
// that opens upwards when the window has no room below (it used to be cut
// off at the window edge). The list uses the Menu glass and rows; the
// current choice has the Settings accent bar. It opens just below the box,
// or above, and never over it. The panel itself grows out of the box's
// edge, so its corners and shadow are whole the entire way, and can be
// closed or opened again halfway. With a mouse, pressing the box, sliding
// to a choice and letting go picks it in one move.
//
// Give it `model: [{ value, text }]` (textRole "text", valueRole "value"
// are the defaults), read `currentValue`, and set the choice from the
// backend with `currentIndex: model.findIndex(o => o.value === backend.value)`.
// Not indexOfValue(): a binding doesn't see the list it searches, so it ran
// once before the list was loaded and left the box blank. An entry with
// `divider: true` has a hairline above it in the list, to group choices; it
// stays an ordinary choice for the keyboard.
//
// `accessibleName` says what the drop-down chooses ("Theme"); a screen
// reader then hears that and the current choice, not the choice alone. A
// drop-down on the right of a ListRow takes the row's title by itself.
T.ComboBox {
    id: control

    property string accessibleName
    property bool previewHover: false
    property bool previewFocus: false
    // "field" is the drop-down inside a form (FirstRegion.dc "Display
    // language"): 42px, the sunken field fill with the 0.16 edge and 14px
    // text, like a large TextField beside it.
    property string look: "button"
    readonly property bool field: look === "field"

    readonly property bool lit: (hovered || previewHover) && enabled
    readonly property real widest: {
        let w = 0;
        const n = delegateModel ? delegateModel.count : 0;
        for (let i = 0; i < n; ++i) {
            w = Math.max(w, metrics.advanceWidth(textAt(i)));
        }
        return w;
    }

    textRole: "text"
    valueRole: "value"
    implicitWidth: Math.max(120, Math.ceil(widest) + leftPadding + rightPadding)
    implicitHeight: Math.max(field ? Style.fieldHeightLarge : 34, implicitContentHeight + 14)
    leftPadding: 12
    rightPadding: 12 + 12 + 10
    focusPolicy: Qt.StrongFocus
    hoverEnabled: true
    opacity: enabled ? 1 : Style.disabledOpacity
    Accessible.name: accessibleName.length > 0 ? qsTr("%1, %2").arg(accessibleName).arg(displayText) : displayText
    // pages often set their own Accessible.name, which hides the choice
    // above; the description keeps it readable to screen readers and Nora
    Accessible.description: displayText

    // Letting go of Enter chooses from the open list and closes it. When the
    // press went somewhere else (a search box above, which then opened the
    // list), its release came here and the list was gone at once.
    property bool enterPressedHere: false
    Keys.onPressed: event => {
        if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
            enterPressedHere = true;
        }
        event.accepted = false;
    }
    Keys.onReleased: event => {
        if (event.key !== Qt.Key_Return && event.key !== Qt.Key_Enter) {
            event.accepted = false;
            return;
        }
        event.accepted = !enterPressedHere;
        if (!event.isAutoRepeat) {
            enterPressedHere = false;
        }
    }

    FontMetrics {
        id: metrics
        font.family: Style.fontFamily
        font.letterSpacing: Style.tracking(Style.fontBody)
        font.pixelSize: Style.fontBody
        font.weight: Style.weightSemiBold
    }

    background: Rectangle {
        radius: Style.radiusSm
        color: control.field ? Style.surfaceSunken
             : control.down || control.popup.visible ? Style.surfaceControlPressed : control.lit ? Style.surfaceHover : Style.surfaceControl
        border.width: control.field ? 1 : 0
        border.color: control.popup.visible ? Style.accentBorderStrong : Style.borderControl
        Behavior on color {
            ColorAnimation { duration: Style.hoverDuration }
        }

        ControlEdge {
            visible: !control.field
            radius: parent.radius
        }

        FocusRing {
            visible: control.visualFocus || control.previewFocus
            targetRadius: Style.radiusSm
        }
    }

    // The new choice rolls into the box, up or down as it lies in the list.
    property int shownIndex: currentIndex
    onDisplayTextChanged: {
        const down = currentIndex > shownIndex;
        shownIndex = currentIndex;
        if (popup.visible || activeFocus) {
            words.roll(down ? 1 : -1);
        } else {
            words.settle();
        }
    }
    Component.onCompleted: words.settle()

    contentItem: Item {
        id: words
        property string leaving
        property string text
        property int way: 1

        function settle(): void {
            text = control.displayText;
            turn.jump(1);
        }
        function roll(direction: int): void {
            leaving = text;
            way = direction;
            text = control.displayText;
            if (Style.reducedMotion || leaving === text) {
                turn.jump(1);
                return;
            }
            turn.jump(0);
            turn.to = 1;
        }

        implicitWidth: choice.implicitWidth
        implicitHeight: choice.implicitHeight
        clip: turn.running

        Spring {
            id: turn
            motion: Style.springRoll
            to: 1
        }

        Label {
            visible: turn.running
            width: parent.width
            height: parent.height
            y: -turn.value * 20 * words.way
            opacity: Style.clamp01(1 - turn.value * 1.6)
            verticalAlignment: Text.AlignVCenter
            text: words.leaving
            size: 14
            color: choice.color
            Accessible.ignored: true
        }
        Label {
            id: choice
            width: parent.width
            height: parent.height
            y: (1 - turn.value) * 20 * words.way
            opacity: turn.running ? Style.clamp01(turn.value * 1.6 - 0.6) : 1
            verticalAlignment: Text.AlignVCenter
            text: words.text
            size: 14
            color: control.field ? Style.inkField : control.down ? Style.inkPressed : Style.ink
        }
    }

    indicator: Icon {
        id: arrow
        x: control.width - width - 12
        y: (control.height - height) / 2
        name: "chevron-down"
        size: 12
        strokeWidth: 2.2
        transform: Scale {
            origin.y: arrow.height / 2
            yScale: 1 - 2 * flip.value
        }
        Spring {
            id: flip
            motion: Style.springArrow
            to: list.wanted ? 1 : 0
        }
    }

    PointerTrack {
        id: finger
        // This press opened the list, and may go on to choose from it.
        property bool opened: false
        // Settings' pages scroll under a drag, which would end it.
        keepMouse: true

        onStarted: (x, y, touch) => {
            // A touch may be the start of a scroll, so it opens on a tap.
            opened = !touch && !list.visible;
            if (opened) {
                list.open();
            }
        }
        onMoved: (dx, dy, x, y) => {
            if (opened && dragging) {
                list.pointed = list.rowAt(x, y);
            }
        }
        onEnded: (vx, vy, cancelled) => {
            const row = list.pointed;
            list.pointed = -1;
            if (!opened) {
                return;
            }
            opened = false;
            if (cancelled) {
                return;
            }
            // The box would take this as the click that closes the list.
            keepRelease();
            if (dragging && row >= 0) {
                view.itemAtIndex(row)?.click();
            }
        }
    }

    delegate: T.ItemDelegate {
        id: option

        required property int index
        required property var model
        readonly property bool current: control.currentIndex === index
        readonly property bool divider: Array.isArray(control.model) && (control.model[index]?.divider ?? false)

        width: ListView.view ? ListView.view.width : implicitWidth
        implicitHeight: Math.max(Style.menuItemHeight, implicitContentHeight + 12) + topInset
        topInset: divider ? 9 : 0
        topPadding: topInset
        highlighted: view.currentIndex === index
        // The rows come in one after another as the panel reaches them.
        readonly property int place: list.upwards ? view.lastShown - index : index - view.firstShown
        opacity: list.grown.value >= 1 ? 1 : Style.clamp01(list.grown.value * 2.4 - Math.max(0, place) * Math.min(0.22, 1.4 / Math.max(1, view.lastShown - view.firstShown)))
        hoverEnabled: true
        padding: 0
        text: model[control.textRole] ?? ""
        Accessible.role: Accessible.ListItem
        Accessible.name: text
        Accessible.selected: current

        // As MenuSeparator draws it, in the gap above the row.
        Rectangle {
            visible: option.divider
            x: 8
            y: 4
            width: option.width - 16
            height: 1
            color: Style.tone(0.10)
        }

        background: Rectangle {
            radius: Style.radiusSm
            color: option.current && !option.highlighted ? Style.surfaceSelected : "transparent"

            Rectangle {
                visible: option.current
                x: 0
                anchors.verticalCenter: parent.verticalCenter
                width: 3
                height: 16
                radius: 2
                color: Style.accent
            }
        }

        contentItem: Label {
            leftPadding: 14
            text: option.text
            font.weight: option.current ? Style.weightSemiBold : Style.weightRegular
        }
    }

    popup: T.Popup {
        id: list

        property bool upwards: false
        // Open, or on its way there.
        property bool wanted: false
        // The row under a pointer that is still pressing the box.
        property int pointed: -1
        // The part of the list shown so far.
        readonly property alias grown: growth
        readonly property real shown: {
            const least = Math.min(control.height, height);
            return least + (height - least) * Style.clamp01(growth.value);
        }
        readonly property real shownTop: upwards ? height - shown : 0
        readonly property real shownBottom: upwards ? height : shown
        readonly property real gap: 4

        function rowAt(x: real, y: real): int {
            const p = view.mapFromItem(control, x, y);
            return p.x < 0 || p.x > view.width || p.y < 0 || p.y > view.height ? -1 : view.indexAt(p.x, p.y + view.contentY);
        }

        Spring {
            id: growth
            motion: list.wanted ? Style.springOpen : Style.springClose
            to: list.wanted ? 1 : 0
        }

        // Positions are not bindable, so the room above and below is
        // measured each time the list opens. Long lists, such as the hours
        // of the day, open at the choice, and take only the room there is.
        property real room: 332
        onAboutToShow: {
            const top = control.mapToItem(null, 0, 0).y;
            const below = control.Window.height - top - control.height - gap - margins;
            const above = top - gap - margins;
            // The first time, the rows are not laid out yet and contentHeight
            // knows only one of them (#821).
            const rows = Math.max(view.contentHeight, view.count * (Style.menuItemHeight + view.spacing) - view.spacing);
            const full = Math.min(rows + topPadding + bottomPadding, 332);
            upwards = below < full && above > below;
            room = Math.max(Style.menuItemHeight + topPadding + bottomPadding, Math.min(332, upwards ? above : below));
            view.positionViewAtIndex(Math.max(0, control.currentIndex), ListView.Center);
        }

        y: upwards ? -height - gap : control.height + gap
        x: control.width - width
        width: Math.max(control.width, Math.min(Math.ceil(control.widest) + 14 + 24 + 12, control.Window.width - 2 * margins))
        implicitHeight: Math.min(contentItem.implicitHeight + topPadding + bottomPadding, room)
        padding: 6
        margins: 6
        opacity: Style.reducedMotion ? 1 : Style.clamp01(growth.value * 3.2)

        onOpened: view.positionViewAtIndex(Math.max(0, control.currentIndex), ListView.Center)
        onClosed: {
            wanted = false;
            growth.jump(0);
        }

        // Clipped to the shown part while the list opens; the rows stay
        // still and are uncovered.
        contentItem: Item {
            implicitHeight: view.implicitHeight
            implicitWidth: view.implicitWidth

            Item {
                y: Math.max(0, list.shownTop - list.topPadding)
                width: parent.width
                height: Math.max(0, Math.min(parent.height, list.shownBottom - list.topPadding) - y)
                clip: true

                ListView {
                    id: view
                    readonly property int firstShown: Math.max(0, indexAt(1, contentY + 1))
                    readonly property int lastShown: {
                        const last = indexAt(1, contentY + height - 2);
                        return last < 0 ? count - 1 : last;
                    }
                    y: -parent.y
                    width: parent.width
                    height: list.availableHeight
                    implicitHeight: contentHeight
                    model: control.delegateModel
                    currentIndex: list.pointed >= 0 ? list.pointed : control.highlightedIndex
                    clip: true
                    spacing: 2
                    boundsBehavior: Flickable.StopAtBounds
                    T.ScrollBar.vertical: ScrollBar {}

                    // The highlight slides from row to row.
                    highlightFollowsCurrentItem: false
                    highlight: Rectangle {
                        readonly property Item row: view.currentItem
                        width: view.width
                        y: glide.value
                        height: row ? row.height - row.topInset : 0
                        radius: Style.radiusSm
                        color: row && row.down ? Style.surfaceControlPressed : Style.surfaceHover
                        transform: Scale {
                            origin.x: view.width / 2
                            origin.y: Style.menuItemHeight / 2
                            xScale: 1 - (1 - squash.value) * 0.25
                            yScale: squash.value
                        }

                        Spring {
                            id: glide
                            motion: Style.springGlide
                            epsilon: 0.05
                            animated: list.opened
                            to: row ? row.y + row.topInset : 0
                        }
                        Spring {
                            id: squash
                            motion: to < 1 ? Style.springSqueeze : Style.springSqueezeAway
                            to: row && row.down && !Style.reducedMotion ? 0.93 : 1
                        }
                    }
                }
            }
        }

        background: Item {
            BoxShadow {
                y: list.shownTop + (Style.reducedMotion ? 0 : (list.upwards ? 1 : -1) * (1 - Style.clamp01(growth.value)) * 6)
                width: parent.width
                height: list.shown
                radius: Math.min(Style.radiusLg, height / 2)
                surfaceColor: Style.glassMenu
                borderWidth: 1
                borderColor: Style.borderMenu
                color: Style.shadowPopup
                verticalOffset: Style.shadowPopupOffset
                blur: 1.0
                blurMax: Style.shadowPopupBlur
                ambientColor: Style.shadowAmbient
            }
        }

        // The spring does the moving; these say when, and keep the list
        // there until it has gone.
        enter: Transition {
            ScriptAction { script: list.wanted = true }
        }
        exit: Transition {
            SequentialAnimation {
                ScriptAction { script: list.wanted = false }
                PauseAnimation { duration: Style.settleTime(Style.springClose) }
            }
        }
    }
}
