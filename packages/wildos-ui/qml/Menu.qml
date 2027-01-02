import QtQuick
import QtQuick.Effects
import QtQuick.Templates as T

// Wild OS menus: right-click menus everywhere, drop-down menus off command
// bar buttons, the power and account menus. Drawn as the right-click menu
// artboards draw every one of them (MenusShell.dc, MenusApps.dc): radius
// 12, rgba(23,25,29,0.86), a 0.12 edge and Fluent's pop-up shadow, 6px of
// padding, 34px rows with 7px corners (icon column at 10, label at 38,
// shortcuts and submenus on the right). Opens as Windows 11's do: a short
// fade while it slides 8px down from just under what opened it, or up when
// there was no room below and it opens upwards.
//
// Declare MenuItem / MenuSeparator / MenuHeader / Menu children, or hand
// it `entries`, the array wildos-files already builds:
//   { text, icon, themeIcon, iconSource, shortcut, run, checked, radio,
//     enabled, danger, bold, accessKey, submenu: [entries], submenuWidth }
//   or { separator: true } or { header: "Recent" }
// `themeIcon` may list fallbacks, "x-office-spreadsheet,text-x-generic";
// `iconSource` takes a QIcon or URL from a model.
//
// A menu that belongs to a small window (the taskbar, a title bar) sets
// `popupType: Popup.Window` to open in a window of its own; its submenus
// follow.
// Keyboard (arrows, Enter, Escape, Left and Right for submenus), cascading
// and accessibility come from QtQuick.Templates.
T.Menu {
    id: control

    // Qt 6.12 hides separators at the top of a menu or next to each other,
    // and our headings are separators (MenuHeader), so the heading over the
    // first rows was gone. Older Qt has no such setting.
    Component.onCompleted: {
        if ("separatorsCollapsible" in control) {
            control["separatorsCollapsible"] = false;
        }
    }

    property var entries: []
    property real minimumWidth: 200
    property real maximumWidth: 380
    // Ticks and dots in their own column left of the icons (Files).
    property bool markColumn: false
    // Icon-only actions in a row above the list, as the Windows 11 file
    // menu draws Cut, Copy, Rename, Share and Delete (DialogFileMenu.dc):
    // [{ icon, tip, run, enabled }].
    property var quickActions: []
    // Underlines each row's access key (`accessKey`, the letter that runs
    // it). The letters work either way; Windows shows them when the menu
    // was opened from the keyboard.
    property bool showAccessKeys: false
    property var built: []
    // The panel, for the one surface whose artboard draws its menu
    // differently (the desktop, DesktopIcons.dc: r12, rgba(23,25,29,0.82)
    // with a 40px backdrop blur, 0.12 edge). Submenus inherit all of it.
    property real panelRadius: Style.radiusMd
    property color panelColor: Style.glassContextMenu
    property color panelBorder: Style.borderContextMenu
    // Off where shader effects cannot be drawn: KWin's own windows, which
    // the window menu opens in, render MultiEffect as nothing at all.
    property bool shadow: true
    // A menu in a window of its own is exactly as big as that window, so its
    // shadow has no room and only the corners filled in, square (#639).
    readonly property bool shadowDrawn: shadow && popupType !== T.Popup.Window
    // An item in the same window to show blurred through the glass, for a
    // menu over something the compositor's blur cannot reach because it is
    // in the menu's own window (the desktop's wallpaper and icons).
    property Item backdrop: null
    property rect backdropRect: Qt.rect(0, 0, 0, 0)

    // Submenus keep to the row they open from, which Qt places well.
    readonly property PopupPlace place: PopupPlace {
        popup: control
        item: control.background
        active: control.popupType === T.Popup.Window && control.opener === null
        onPlacing: PressOrigin.settle()
    }

    function updateBackdrop() {
        if (backdrop && background) {
            backdropRect = background.mapToItem(backdrop, 0, 0, background.width, background.height);
        }
    }


    // A menu drawn inside its window never sees a click on another window
    // or the desktop, so it closes when its window stops being the active
    // one, as menus on Windows do. Menus in a window of their own are
    // closed by the compositor.
    Connections {
        target: control.popupType === T.Popup.Item && control.parent ? control.parent.Window.window : null
        function onActiveChanged() {
            if (control.visible && !control.parent.Window.window.active) {
                control.dismiss();
            }
        }
    }
    onXChanged: {
        lineUp();
        updateBackdrop();
    }
    onYChanged: {
        lineUp();
        updateBackdrop();
    }
    onWidthChanged: updateBackdrop()
    onHeightChanged: updateBackdrop()

    // While rows are swapped or the menu goes away, asking for a row can reach
    // one already half gone and take the whole app down, so the last width
    // stands until they are all in.
    property bool rebuilding: false
    property real settledWidth: 0
    // The width it has, and no longer worked out: a menu on its way out reads
    // its own properties as unset, so rebuilding would stop nothing.
    Component.onDestruction: widest = widest

    property real widest: {
        if (rebuilding) {
            return settledWidth;
        }
        let w = 0;
        for (let i = 0; i < count; ++i) {
            const item = itemAt(i);
            if (item) {
                w = Math.max(w, item.implicitWidth);
            }
        }
        return w;
    }

    // Rounded up: a menu window is a whole number of pixels wide, and
    // rounding down left the longest row half a pixel short, which cut it
    // off with an ellipsis.
    implicitWidth: wholePixels(Math.ceil(Math.max(minimumWidth, Math.min(maximumWidth, widest + leftPadding + rightPadding))))
    // A long menu takes the room its window has before it scrolls, so its last
    // rows, where Delete tends to be, aren't out of sight for nothing.
    readonly property real roomiest: popupType === T.Popup.Item && parent?.Window.window ? Math.max(640, parent.Window.window.height - 16) : 640
    implicitHeight: wholePixels(Math.min(contentItem.implicitHeight + topPadding + bottomPadding, roomiest))
    padding: Math.round(6 * pixelRatio) / pixelRatio
    margins: 6
    overlap: 6
    delegate: MenuItem {
        markColumn: control.markColumn
    }

    // A submenu goes once the pointer has been off it and off the row it came
    // from for a moment, long enough for a slip past the edge to be put right.
    // One opened from the keyboard or by touch was never pointed at, so it
    // stays until it is closed.
    readonly property T.MenuItem opener: parent instanceof T.MenuItem && parent.subMenu === control ? parent : null
    property bool submenuPointed: false
    readonly property bool pointed: overRows.hovered || overPanel.hovered || submenuPointed || (opener?.hovered ?? false)
    property bool wasPointed: false
    // The window a submenu opens in takes the pointer from the row under it,
    // though it hasn't moved (#900). The pointer counts as still there
    // until it is seen somewhere else.
    property bool lostToWindow: false
    property point appearedAt
    function moved(): bool {
        const at = PressOrigin.pointer();
        return Math.hypot(at.x - appearedAt.x, at.y - appearedAt.y) > 8;
    }
    readonly property Timer appearing: Timer {
        interval: 250
    }
    readonly property Timer seeing: Timer {
        interval: 100
        repeat: true
        running: control.visible && control.lostToWindow
        onTriggered: control.lostToWindow = !control.moved()
    }
    onPointedChanged: {
        lostToWindow = !pointed && appearing.running && !moved();
        wasPointed = wasPointed || pointed;
        tellOpener();
    }
    onVisibleChanged: {
        lostToWindow = false;
        if (visible) {
            appearedAt = PressOrigin.pointer();
            appearing.restart();
        }
        wasPointed = visible && pointed;
        tellOpener();
    }
    function tellOpener(): void {
        if (opener?.menu?.submenuPointed !== undefined) {
            opener.menu.submenuPointed = visible && pointed;
        }
    }
    readonly property Timer leaving: Timer {
        interval: 400
        running: control.visible && control.opener !== null && control.wasPointed && !control.pointed && !control.lostToWindow
        onTriggered: control.close()
    }

    // What a row does can change the rows, as archiving a message does. The row
    // clicked has to last until the menu has closed itself, so the new ones
    // wait for that.
    property bool running: false
    property bool stale: false

    onEntriesChanged: {
        if (running) {
            stale = true;
        } else if (!Style.started && !visible) {
            waiting = true;
        } else {
            build();
        }
    }

    // While its app is still opening a menu leaves its rows until the window
    // has been drawn: a big window has dozens of menus, and none of them can
    // be asked for before it is there.
    property bool waiting: false
    function buildWaiting() {
        if (waiting) {
            waiting = false;
            build();
        }
    }
    onAboutToShow: {
        buildWaiting();
        leavingNow = false;
        pressedOpen = false;
        noteButton();
        PressOrigin.settle();
        PressOrigin.pointer();
    }
    Connections {
        target: control.waiting ? Style : null
        function onStartedChanged() {
            control.buildWaiting();
        }
    }

    function run(action: var): void {
        running = true;
        try {
            action();
        } finally {
            // The action may have taken the menu away with it.
            if (control) {
                control.running = false;
                if (control.stale) {
                    control.stale = false;
                    Qt.callLater(control.build);
                }
            }
        }
    }

    function build() {
        waiting = false;
        settledWidth = widest;
        rebuilding = true;
        for (const old of built) {
            if (old.isMenu) {
                control.removeMenu(old.object);
            } else {
                control.removeItem(old.object);
            }
        }
        const made = [];
        for (const entry of entries) {
            if (entry.separator) {
                const sep = separatorComponent.createObject(null);
                control.addItem(sep);
                made.push({ object: sep, isMenu: false });
            } else if (entry.header !== undefined) {
                const head = headerComponent.createObject(null, { text: entry.header });
                control.addItem(head);
                made.push({ object: head, isMenu: false });
            } else if (entry.submenu) {
                const sub = Qt.createComponent(Qt.resolvedUrl("Menu.qml")).createObject(null, {
                    title: entry.text ?? "",
                    popupType: control.popupType,
                    markColumn: control.markColumn,
                    minimumWidth: entry.submenuWidth ?? control.minimumWidth,
                    showAccessKeys: control.showAccessKeys,
                    panelRadius: control.panelRadius,
                    panelColor: control.panelColor,
                    panelBorder: control.panelBorder,
                    shadow: control.shadow,
                    backdrop: control.backdrop,
                    overlap: control.overlap,
                    topMargin: control.topMargin,
                    bottomMargin: control.bottomMargin,
                    leftMargin: control.leftMargin,
                    rightMargin: control.rightMargin,
                    entries: entry.submenu,
                    enabled: entry.enabled !== false
                });
                control.addMenu(sub);
                // The row that opens the submenu is made by the delegate,
                // which knows nothing of the entry's icon.
                const opener = control.itemAt(control.count - 1);
                if (opener && entry.icon) {
                    opener.iconName = entry.icon;
                }
                if (opener && entry.themeIcon) {
                    opener.themeIcon = entry.themeIcon;
                }
                if (opener && entry.accessKey) {
                    opener.accessKey = entry.accessKey;
                }
                made.push({ object: sub, isMenu: true });
            } else {
                const item = itemComponent.createObject(null, {
                    text: entry.text ?? "",
                    iconName: entry.icon ?? "",
                    themeIcon: entry.themeIcon ?? "",
                    iconSource: entry.iconSource,
                    shortcutText: entry.shortcut ?? "",
                    checkable: entry.checked !== undefined,
                    checked: entry.checked === true,
                    radio: entry.radio === true,
                    markColumn: control.markColumn,
                    enabled: entry.enabled !== false,
                    danger: entry.danger === true,
                    bold: entry.bold === true,
                    accessKey: entry.accessKey ?? ""
                });
                if (item.checkable) {
                    // A click flips the row's own mark. The mark shows what
                    // the entry says, so a choice that changes nothing must
                    // not leave a second one ticked.
                    item.triggered.connect(() => item.checked = entry.checked === true);
                }
                if (entry.run) {
                    item.triggered.connect(() => control.run(entry.run));
                }
                control.addItem(item);
                made.push({ object: item, isMenu: false });
            }
        }
        built = made;
        rebuilding = false;
    }

    Component {
        id: itemComponent
        MenuItem {}
    }

    Component {
        id: separatorComponent
        MenuSeparator {}
    }

    Component {
        id: headerComponent
        MenuHeader {}
    }

    function hasAccessKeys(): bool {
        for (let i = 0; i < count; ++i) {
            const item = itemAt(i);
            if (item && item.accessKey) {
                return true;
            }
        }
        return false;
    }

    // A row's letter runs it, and opens a row's submenu, without Alt and
    // without moving to it first. The list takes the keys: the menu's own
    // arrow and Enter handling sits behind it and still gets the rest.
    onOpened: {
        noteButton();
        lineUp();
        updateBackdrop();
        if (hasAccessKeys()) {
            contentItem.forceActiveFocus();
        }
    }

    function runAccessKey(event: var): void {
        if ((event.modifiers & ~Qt.ShiftModifier) !== Qt.NoModifier || event.text.length !== 1) {
            return;
        }
        const letter = event.text.toLowerCase();
        for (let i = 0; i < count; ++i) {
            const item = itemAt(i);
            if (item && item.enabled && item.accessKey && item.accessKey.toLowerCase() === letter) {
                event.accepted = true;
                currentIndex = i;
                // After the key is done with: closing the menu, or a
                // submenu, inside its own key handling left it unable to
                // open again.
                Qt.callLater(() => item.triggered());
                return;
            }
        }
    }

    // Lined up with the screen's own pixels, which at 125% or 150% are not
    // the window's: Qt puts letters on whole ones, so rows part of the way
    // between two would move against their words as the menu comes to rest.
    // A menu in a window of its own is lined up by the compositor.
    property real pixelRatio: 1
    function wholePixels(length: real): real {
        return popupType === T.Popup.Window ? Math.ceil(length - 0.01) : Math.ceil(length * pixelRatio - 0.01) / pixelRatio;
    }
    function lineUp(): void {
        const holder = background ? background.parent : null;
        const at = holder && popupType !== T.Popup.Window ? holder.mapToItem(null, 0, 0) : Qt.point(0, 0);
        const rest = holder && popupType !== T.Popup.Window ? unpressed(at) : at;
        drop.x = Math.round(rest.x * pixelRatio) / pixelRatio - at.x;
        drop.restY = Math.round(rest.y * pixelRatio) / pixelRatio - at.y;
    }
    // A button gives a little under the pointer and is still springing back
    // when its menu opens. Qt places the menu by the button as it is drawn
    // at that moment, and moves it once the menu has opened; this is where
    // it ends up, for the whole of the way (#851).
    function unpressed(at: point): point {
        const over = parent ? parent.parent : null;
        if (!over) {
            return at;
        }
        const own = over.mapToItem(null, parent.x + x, parent.y + y);
        return Qt.point(Math.abs(own.x - at.x) < 4 ? own.x : at.x, Math.abs(own.y - at.y) < 4 ? own.y : at.y);
    }

    // Opening, the menu is put in its place after its own x and y are known,
    // and those stay the same the second time it opens at one button. Lined
    // up for where it was before, it moved by a pixel as it came to rest
    // (#851).
    Connections {
        target: control.background ? control.background.parent : null
        function onXChanged() {
            control.lineUp();
        }
        function onYChanged() {
            control.lineUp();
        }
        function onParentChanged() {
            control.lineUp();
        }
    }

    // Set where a menu is placed above its button while belonging to
    // something larger, whose edges say nothing of where the button is.
    property bool above: false

    contentItem: ListView {
        implicitHeight: contentHeight
        // The menu moves through its rows itself.
        keyNavigationEnabled: false
        Keys.onPressed: event => control.runAccessKey(event)
        model: control.contentModel
        interactive: contentHeight + control.topPadding + control.bottomPadding > control.height
        clip: true
        currentIndex: control.currentIndex
        boundsBehavior: Flickable.StopAtBounds
        T.ScrollBar.vertical: ScrollBar {}
        header: control.quickActions.length > 0 ? quickRow : null
        transform: drop
        HoverHandler {
            id: overRows
        }

        // Moving, the rows are one picture. Drawn straight onto the window
        // their words jump from one pixel to the next while the panel
        // glides, which shows as the menu slows down (#851).
        layer.enabled: control.sliding && width > 0 && height > 0
        layer.smooth: true
        layer.sourceRect: Qt.rect(0, 0, width, height)
        layer.textureSize: Qt.size(Math.ceil(width * control.pixelRatio - 0.01), Math.ceil(height * control.pixelRatio - 0.01))
    }

    property bool sliding: false

    // Moves the panel and its rows together while it opens.
    Translate {
        id: drop
        property real restY: 0
        property real slide: 0
        y: restY + slide
    }

    // Whether it opened upwards: it sits wholly above what opened it (a
    // taskbar or bottom bar button), or it was pushed up against the foot
    // of the window to fit.
    function openedUpwards(): bool {
        if (above || y + height <= 1) {
            return true;
        }
        const window = parent ? parent.Window.window : null;
        if (!window || popupType !== T.Popup.Item) {
            return false;
        }
        const bottom = parent.mapToItem(null, 0, y + height).y;
        return bottom >= window.height - Math.max(0, bottomMargin) - 1;
    }

    Component {
        id: quickRow

        Item {
            width: ListView.view ? ListView.view.width : 0
            height: 32 + 6 + 5

            Repeater {
                model: control.quickActions

                delegate: IconButton {
                    required property var modelData
                    required property int index
                    readonly property int count: control.quickActions.length
                    x: 4 + (count > 1 ? index * (parent.width - 8 - width) / (count - 1) : 0)
                    y: 2
                    width: 36
                    height: 32
                    iconName: modelData.icon
                    tip: modelData.tip
                    enabled: modelData.enabled !== false
                    focusPolicy: Qt.NoFocus
                    onClicked: {
                        const run = modelData.run;
                        control.close();
                        if (run) {
                            run();
                        }
                    }
                }
            }

            Rectangle {
                x: 8
                y: parent.height - 5
                width: parent.width - 16
                height: 1
                color: Style.tone(0.10)
            }
        }
    }

    background: Item {
        implicitWidth: control.minimumWidth
        transform: drop

        HoverHandler {
            id: overPanel
        }

        DeviceScale {
            onRatioChanged: {
                control.pixelRatio = ratio;
                control.lineUp();
            }
        }

        Item {
            anchors.fill: parent
            visible: control.backdrop !== null

            ShaderEffectSource {
                id: behind
                anchors.fill: parent
                visible: false
                sourceItem: control.backdrop
                sourceRect: control.backdropRect
                live: control.visible
            }

            MultiEffect {
                anchors.fill: parent
                source: behind
                blurEnabled: true
                blur: 1.0
                blurMax: 40
                saturation: 0.5
                maskEnabled: true
                maskSource: frostMask
            }

            Rectangle {
                id: frostMask
                anchors.fill: parent
                radius: control.panelRadius
                visible: false
                layer.enabled: true
            }
        }

        Rectangle {
            anchors.fill: parent
            visible: !control.shadowDrawn
            radius: control.panelRadius
            color: control.panelColor
            border.width: 1
            border.color: control.panelBorder
        }

        BoxShadow {
            anchors.fill: parent
            visible: control.shadowDrawn
            radius: control.panelRadius
            surfaceColor: control.panelColor
            borderWidth: 1
            borderColor: control.panelBorder
            color: Style.shadowPopup
            verticalOffset: Style.shadowPopupOffset
            blur: 1.0
            blurMax: Style.shadowPopupBlur
            ambientColor: Style.shadowAmbient
        }
    }

    // As Dialog: Fluent's 250ms in and 83ms out, all 0 with reduced motion,
    // as is the slide.
    enter: Transition {
        SequentialAnimation {
            ScriptAction {
                script: {
                    control.lineUp();
                    drop.slide = control.openedUpwards() ? Style.travelSmall : -Style.travelSmall;
                    control.sliding = !Style.reducedMotion;
                }
            }
            ParallelAnimation {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: Style.motionNormal; easing: Style.easeDecelerate }
                NumberAnimation { target: drop; property: "slide"; to: 0; duration: Style.motionNormal; easing: Style.easeDecelerate }
            }
            ScriptAction { script: control.sliding = false }
        }
    }
    onClosed: {
        sliding = false;
        dropsFrom = null;
    }

    // The button a drop-down menu hangs from closes it again. Closing on the
    // press alone left the click that followed to open it once more, for any
    // press longer than the menu takes to fade (#897). A menu opened over the
    // item clicked, at the pointer, still goes at the press.
    property Item dropsFrom: null
    property bool pressedOpen: false
    closePolicy: T.Popup.CloseOnEscape | (dropsFrom ? T.Popup.CloseOnPressOutsideParent : T.Popup.CloseOnPressOutside)
    function noteButton(): void {
        const from = opener === null && parent instanceof T.AbstractButton ? parent : null;
        dropsFrom = from && (y >= from.height - 1 || y + height <= 1) ? from : null;
    }
    // Noted as the menu starts to open as well as once it has: a second click
    // can come while it is still fading in.
    property bool leavingNow: false
    onAboutToHide: leavingNow = true
    readonly property Connections fromButton: Connections {
        target: control.dropsFrom
        function onPressedChanged() {
            if (control.dropsFrom.pressed) {
                control.pressedOpen = control.visible && !control.leavingNow;
            }
        }
        // After the button's own handler, which asks for the menu again.
        function onClicked() {
            if (control.pressedOpen) {
                control.pressedOpen = false;
                Qt.callLater(control.close);
            }
        }
    }
    // A click elsewhere takes a menu's own window away at once. What was left
    // to fade was then drawn in the corner of the window it belongs to, the
    // top left of the screen for the desktop's menu (#872).
    exit: popupType === T.Popup.Window ? null : fadeOut
    readonly property Transition fadeOut: Transition {
        NumberAnimation { property: "opacity"; from: 1; to: 0; duration: Style.motionFaster; easing: Style.easeAccelerate }
    }
}
