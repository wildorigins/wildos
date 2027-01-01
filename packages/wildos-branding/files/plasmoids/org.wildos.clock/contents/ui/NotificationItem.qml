pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import org.kde.kirigami as Kirigami
import org.kde.notificationmanager as NotificationManager
import WildOS.UI as UI
import "Formats.js" as Formats

// One notification as the design draws it: a 20 px icon, a 13 px semibold
// title with the time on the right, a 12 px body, and any actions as a row of
// buttons, the last one filled. Notifications asking for a decision (with
// actions, or critical) sit on the accent tint; the rest on a light fill.
// In a pop-up toast the window's glass is the card, so no fill is drawn, and
// the app's name sits over the title; in the list the group's heading names
// the app. A body longer than its few lines gets a chevron that opens it.
// The cross that dismisses it sits in the card's top right corner, as on
// Windows. The app's own buttons are the same in a pop-up as in the list; a
// pop-up that comes with none, and nothing to reply to, offers Dismiss and
// Open. A message that can be answered has Reply, which turns the buttons
// into a text box.
CardButton {
    id: item

    required property var notification
    // The model row goes away a moment before this item does.
    readonly property var n: notification ? notification : ({})
    property bool toast: false
    // The pointer is on the pop-up around it, whose margins are outside
    // this item, so its cross shows as soon as the pop-up is pointed at.
    property bool cardHovered: false
    property real now: Date.now()
    // Toasts draw a 24px icon (Overlays.dc), the list 20px (Flyouts.dc).
    readonly property int iconSize: toast ? 24 : 20

    readonly property bool isJob: n?.type === NotificationManager.Notifications.JobType
    // A copy still going is drawn by JobProgress (DialogCopy.dc); a finished
    // one is an ordinary notification again.
    readonly property bool runningJob: isJob && n?.jobState !== NotificationManager.Notifications.JobStateStopped
    readonly property var actionNames: n?.actionNames || []
    readonly property var actionLabels: n?.actionLabels || []
    readonly property bool tinted: actionNames.length > 0
        || n?.urgency === NotificationManager.Notifications.CriticalUrgency
    readonly property bool hasDefault: !!n?.hasDefaultAction
    readonly property bool canReply: !!n?.hasReplyAction && !isJob
    // The text box is open. Only a pop-up opens one: the list's window never
    // has the keyboard, so it asks for a pop-up with replyRequested.
    property bool replying: false
    // A pop-up names the app on a line of its own above the title.
    readonly property bool nameLine: toast && appName.length > 0 && appName !== title
    readonly property bool plainButtons: toast && !isJob && !canReply && actionLabels.length === 0
        && n?.urgency !== NotificationManager.Notifications.CriticalUrgency
    // A pop-up without a Dismiss button always shows its cross, so there is
    // a way to put it away that does not have to be found by pointing.
    readonly property bool crossStays: toast && canClose && !runningJob && !dismissAction.wanted
    readonly property string category: String(n?.category || "")
    // A finished or failed copy closes like any other notification. One still
    // going can only be hidden from its pop-up, as Plasma's does: the copy
    // carries on in the list, and only Cancel stops it.
    readonly property bool canClose: runningJob ? toast : n?.closable !== false
    // The keyboard is on this notification or one of its buttons.
    readonly property bool keyboardInside: Nav.keyboard && Nav.current !== null
        && (Nav.current === item || Nav.current === closeButton || Nav.current === minimiseButton || Nav.current === cancelJob
            || Nav.current === expandButton || Nav.current.parent === actionsGrid)
    readonly property var iconSource: n?.image || n?.iconName || n?.applicationIconName || ""
    // A notification about one picture (Capture's "Screenshot copied")
    // shows it, as Windows does.
    readonly property string picture: {
        const urls = n?.urls || [];
        if (urls.length !== 1) {
            return "";
        }
        const url = String(urls[0]);
        return /^file:.*\.(png|jpe?g|webp|gif|bmp)$/i.test(url) ? url : "";
    }
    readonly property string appName: String(n?.applicationName || "")
    readonly property string title: {
        const summary = String(n?.summary || "").trim();
        return summary.length > 0 ? summary : appName;
    }
    // A copy still going: its heading, the narrowest it can be, and what it
    // has gathered so far, to carry over to its own window.
    readonly property string jobHeading: jobProgress.item?.heading ?? ""
    readonly property real leastWidth: jobProgress.item?.leastWidth ?? 0
    readonly property bool jobExpanded: jobProgress.item?.expanded ?? false

    function jobSnapshot(): var {
        return jobProgress.item ? jobProgress.item.snapshot() : ({});
    }

    function restoreJob(was: var): void {
        if (jobProgress.item) {
            jobProgress.item.restore(was);
        }
    }

    // The whole body instead of its first few lines.
    property bool expanded: false

    // Every button in the item, in reading order, for keyboard focus.
    function stops(): var {
        if (runningJob) {
            const stops = jobProgress.item ? jobProgress.item.stops() : [];
            return canClose ? stops.concat([minimiseButton, closeButton]) : stops;
        }
        const list = [];
        if (opensSomething) {
            list.push(item);
        }
        if (expandButton.visible) {
            list.push(expandButton);
        }
        for (let i = 0; i < actionRepeater.count; i++) {
            list.push(actionRepeater.itemAt(i));
        }
        if (dismissAction.visible) {
            list.push(dismissAction);
        }
        if (openAction.visible) {
            list.push(openAction);
        }
        if (replyAction.visible) {
            list.push(replyAction);
        }
        if (cancelJob.visible) {
            list.push(cancelJob);
        }
        if (canClose) {
            list.push(closeButton);
        }
        return list.filter(b => b !== null);
    }

    // Which end of a call one of the app's buttons is, if any.
    function callAction(name: string): string {
        if (!category.startsWith("call")) {
            return "";
        }
        return ["answer", "accept"].includes(name) ? "answer" : ["decline", "reject", "hangup"].includes(name) ? "end" : "";
    }

    signal defaultActionInvoked()
    signal actionInvoked(string name)
    signal closeRequested()
    signal killJobRequested()
    signal minimiseRequested()
    signal replyRequested()
    signal replied(string text)
    signal replyCancelled()
    // The cross on a copy still going.
    signal hideRequested()
    signal linkActivated(string link)
    // A right click, or the Menu key, at this point on the item.
    signal menuRequested(real x, real y)

    function startReply(): void {
        if (toast) {
            replying = true;
            replyField.forceActiveFocus();
        } else {
            replyRequested();
        }
    }

    function sendReply(): void {
        const text = replyField.text.trim();
        if (text.length > 0) {
            replied(text);
        }
    }

    // What a pop-up of its own needs to draw this notification, which the
    // list's row does not outlive.
    function snapshot(): var {
        const copy = {};
        for (const role of ["notificationId", "type", "urgency", "summary", "body", "applicationName", "applicationIconName",
                "iconName", "image", "urls", "created", "updated", "closable", "resident", "desktopEntry", "hasDefaultAction",
                "hasReplyAction", "category", "replyActionLabel", "replyPlaceholderText", "replySubmitButtonText"]) {
            copy[role] = n[role];
        }
        return copy;
    }

    function requestMenu(): void {
        menuRequested(width / 2, height / 2);
    }

    implicitHeight: (runningJob ? jobProgress.implicitHeight : content.implicitHeight) + (toast ? 0 : 28)
    // In a pop-up the highlight fills the whole card, up to its border.
    property real cardMarginX: 0
    property real cardMarginY: 0
    fillWidth: width + Math.max(0, cardMarginX - 1) * 2
    fillHeight: height + Math.max(0, cardMarginY - 1) * 2
    wholeFill: toast
    lit: hovered || (toast && cardHovered)
    radius: toast ? UI.Style.radius2xl - 1 : Metrics.itemRadius
    // Without an action of its own, a click opens the app that sent it.
    readonly property bool opensSomething: hasDefault || String(n?.desktopEntry || "").length > 0
    clickable: opensSomething && !runningJob
    baseColor: toast ? "transparent" : tinted ? UI.Style.accentSoft : UI.Style.surfaceControl
    hoverColor: toast ? UI.Style.tone(0.04) : tinted ? UI.Style.fillSelected(0.16, 0.13) : UI.Style.surfaceHover
    accessibleName: (appName.length > 0 && appName !== title ? appName + ". " : "") + title + ". " + body.text.replace(/<[^>]*>/g, "")
    onClicked: defaultActionInvoked()

    function ago(time: var): string {
        if (!time) {
            return "";
        }
        const minutes = Math.floor((now - time.getTime()) / 60000);
        if (minutes < 1) {
            return qsTr("now");
        }
        if (minutes < 60) {
            return qsTr("%1 min").arg(minutes);
        }
        const hours = Math.floor(minutes / 60);
        if (hours < 24) {
            return qsTr("%1 hr").arg(hours);
        }
        return hours < 48 ? qsTr("Yesterday") : Formats.shortDate(time);
    }

    Rectangle {
        anchors.fill: parent
        visible: item.tinted && !item.toast
        radius: Metrics.itemRadius
        color: "transparent"
        border.width: 1
        border.color: UI.Style.accentBorder
    }

    HoverHandler {
        id: hover
    }

    TapHandler {
        acceptedButtons: Qt.RightButton
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
        onTapped: eventPoint => item.menuRequested(eventPoint.position.x, eventPoint.position.y)
    }

    function close(): void {
        if (runningJob) {
            n.dismissed = true;
            hideRequested();
        } else {
            closeRequested();
        }
    }

    // On the card's first line, in its top right corner, while the pointer
    // or the keyboard is on the card. A copy's pop-up has it in its title
    // bar, always there, beside Minimise.
    CardButton {
        id: closeButton
        visible: item.canClose && (item.runningJob || item.crossStays || hover.hovered || item.cardHovered || item.keyboardInside)
        x: item.width - width - (item.toast ? 0 : 14)
        y: item.toast ? (item.runningJob ? 6 : 0) : 15
        z: 1
        width: 20
        height: 16
        fillWidth: 22
        fillHeight: 22
        radius: 6
        accessibleName: qsTr("Dismiss %1").arg(item.title)
        onClicked: item.close()

        UI.Glyph {
            anchors.centerIn: parent
            width: 12
            height: 12
            path: "M6 6l12 12M18 6L6 18"
            strokeWidth: 2.4
            color: UI.Style.inkMuted
        }

        // A finger-sized target around the small cross.
        MouseArea {
            anchors.centerIn: parent
            width: item.runningJob ? 32 : 44
            height: 44
            onClicked: item.close()
        }
    }

    CardButton {
        id: minimiseButton
        visible: item.runningJob && item.toast
        x: closeButton.x - width - 12
        y: closeButton.y
        z: 1
        width: 20
        height: 16
        fillWidth: 22
        fillHeight: 22
        radius: 6
        accessibleName: qsTr("Minimise")
        onClicked: item.minimiseRequested()

        UI.Glyph {
            anchors.centerIn: parent
            width: 12
            height: 12
            path: "M5 12h14"
            strokeWidth: 2.4
            color: UI.Style.inkMuted
        }

        // Finger sized too, but stopping halfway to the cross.
        MouseArea {
            anchors.verticalCenter: parent.verticalCenter
            x: -18
            width: 44
            height: 44
            onClicked: item.minimiseRequested()
        }
    }

    Loader {
        id: jobProgress
        x: item.toast ? 0 : 14
        y: item.toast ? 0 : 14
        width: parent.width - (item.toast ? 0 : 28)
        active: item.runningJob
        visible: active
        sourceComponent: JobProgress {
            n: item.n
            toast: item.toast
            titleRoom: 60
            onKillRequested: item.killJobRequested()
        }
    }

    ColumnLayout {
        id: content
        x: item.toast ? 0 : 14
        y: item.toast ? 0 : 14
        width: parent.width - (item.toast ? 0 : 28)
        visible: !item.runningJob
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Kirigami.Icon {
                Layout.preferredWidth: item.iconSize
                Layout.preferredHeight: item.iconSize
                Layout.alignment: Qt.AlignTop
                Layout.topMargin: item.toast ? 0 : 1
                visible: item.iconSource !== ""
                source: item.iconSource
                roundToIconSize: false
            }

            UI.Glyph {
                Layout.preferredWidth: item.iconSize
                Layout.preferredHeight: item.iconSize
                Layout.alignment: Qt.AlignTop
                Layout.topMargin: item.toast ? 0 : 1
                visible: item.iconSource === ""
                path: "M6 16V11a6 6 0 0 1 12 0v5l1.5 2h-15zM10 20.5a2 2 0 0 0 4 0"
                color: UI.Style.iconInk
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 3

                UI.Label {
                    Layout.fillWidth: true
                    Layout.rightMargin: item.crossStays ? 28 : 0
                    visible: item.nameLine
                    text: item.appName
                    size: 11
                    color: UI.Style.inkMuted
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    UI.Label {
                        Layout.fillWidth: true
                        text: item.title
                        font.weight: UI.Style.weightSemiBold
                    }

                    CardButton {
                        id: expandButton
                        visible: body.visible && (body.truncated || item.expanded)
                        Layout.preferredWidth: 20
                        Layout.preferredHeight: 16
                        fillWidth: 22
                        fillHeight: 22
                        radius: 6
                        accessibleName: item.expanded ? qsTr("Show less") : qsTr("Show more")
                        onClicked: item.expanded = !item.expanded

                        UI.Icon {
                            anchors.centerIn: parent
                            name: item.expanded ? "chevron-up" : "chevron-down"
                            size: 12
                            strokeWidth: 2.4
                            color: UI.Style.inkMuted
                        }

                        // A finger-sized target around the small chevron.
                        MouseArea {
                            anchors.centerIn: parent
                            width: parent.width
                            height: 44
                            onClicked: expandButton.activate()
                        }
                    }

                    // The cross covers the time while the pointer is on the
                    // card; the time keeps its room so nothing shifts. Beside
                    // a cross that is always there, it moves over instead.
                    UI.Label {
                        Layout.rightMargin: item.crossStays && !item.nameLine ? 28 : 0
                        opacity: closeButton.visible && !item.crossStays && !item.nameLine ? 0 : 1
                        text: item.isJob ? (item.n?.percentage || 0) + "%" : item.ago(item.n?.updated || item.n?.created)
                        size: 11
                        color: UI.Style.inkMuted
                    }

                }

                UI.Label {
                    id: body
                    Layout.fillWidth: true
                    // A long body opens in place with the expand button.
                    tipWhenTruncated: false
                    visible: text.length > 0
                    text: item.n?.body || ""
                    color: UI.Style.inkStatus
                    size: 12
                    // The design sets this body at 1.45 line height (17 px lines) and
                    // the others at the font's natural spacing.
                    lineHeightMode: item.tinted ? Text.FixedHeight : Text.ProportionalHeight
                    lineHeight: item.tinted ? 17 : 1
                    wrapMode: Text.Wrap
                    maximumLineCount: item.expanded ? (item.toast ? 15 : 30) : item.toast ? 3 : 4
                    elide: Text.ElideRight
                    textFormat: Text.StyledText
                    linkColor: UI.Style.accentText
                    onLinkActivated: link => item.linkActivated(link)
                }

                Kirigami.ShadowedImage {
                    id: thumbnail
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    // A screen's shape whatever the picture's, filled and
                    // cropped, as Windows draws a notification's picture.
                    Layout.preferredHeight: Math.round(width * 0.5625)
                    visible: item.picture !== "" && status === Image.Ready
                    radius: 6
                    source: item.picture
                    sourceSize.width: 640
                    fillMode: Image.PreserveAspectCrop
                    asynchronous: true
                }

                // Copying or downloading: how far along it is.
                Item {
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    Layout.preferredHeight: 4
                    visible: item.isJob

                    Rectangle {
                        anchors.fill: parent
                        radius: 2
                        color: UI.Style.surfaceTrack
                    }

                    Rectangle {
                        width: parent.width * Math.min(100, item.n?.percentage || 0) / 100
                        height: parent.height
                        radius: 2
                        color: UI.Style.accent
                    }
                }
            }
        }

        Item {
            id: actionsGrid

            readonly property int gap: 8
            // Counted from what decides each one: asking whether a button is
            // visible would depend on this row being visible.
            readonly property int buttons: actionRepeater.count + (cancelJob.wanted ? 1 : 0)
                + (dismissAction.wanted ? 1 : 0) + (openAction.wanted ? 1 : 0) + (item.canReply ? 1 : 0)
            // The buttons that are shown, in order, the main one last.
            readonly property var shown: {
                const list = [];
                for (let i = 0; i < actionRepeater.count; i++) {
                    list.push(actionRepeater.itemAt(i));
                }
                for (const [button, wanted] of [[dismissAction, dismissAction.wanted], [openAction, openAction.wanted],
                        [replyAction, item.canReply], [cancelJob, cancelJob.wanted]]) {
                    if (wanted) {
                        list.push(button);
                    }
                }
                return list.filter(button => button);
            }
            // One row, or two buttons a row. Whether three or four fit is
            // asked of the list's width in the pop-up too, which is a little
            // wider, so both always choose the same.
            readonly property int perRow: {
                if (shown.length <= 2) {
                    return 2;
                }
                const needed = shown.reduce((sum, button) => sum + button.neededWidth, gap * (shown.length - 1));
                return shown.length <= 4 && needed <= Metrics.listItemWidth ? shown.length : 2;
            }
            // Where each button goes. A row's buttons are the same width if
            // the longest words fit, and otherwise share it by their length.
            // With no room for both, only the longer one is cut short.
            readonly property var places: {
                const places = [];
                for (let start = 0; start < shown.length; start += perRow) {
                    const row = shown.slice(start, start + perRow);
                    const room = Math.max(0, width - gap * (row.length - 1));
                    const needs = row.map(button => button.neededWidth);
                    const total = needs.reduce((sum, need) => sum + need, 0);
                    const equal = Math.max(...needs) <= room / row.length;
                    const spare = Math.max(0, room - total) / row.length;
                    const longest = needs.indexOf(Math.max(...needs));
                    let x = 0;
                    for (let i = 0; i < row.length; i++) {
                        const fair = room / row.length;
                        const wide = equal ? fair : total <= room ? needs[i] + spare
                            : i === longest ? Math.max(fair, room - (total - needs[i])) : Math.min(fair, needs[i]);
                        const left = Math.round(x);
                        const right = Math.round(x + wide);
                        places.push({
                            x: LayoutMirroring.enabled ? width - right : left,
                            y: start / perRow * (44 - 12 + gap),
                            width: right - left,
                        });
                        x += wide + gap;
                    }
                }
                return places;
            }

            function place(button: Item): var {
                return places[shown.indexOf(button)] ?? { x: 0, y: 0, width: 0 };
            }

            Layout.fillWidth: true
            // One or two line up with the words above; more take the card's
            // whole width.
            Layout.leftMargin: buttons > 2 ? 0 : item.iconSize + 12
            // Each button is 44 tall to click and 32 to look at.
            Layout.topMargin: -6
            Layout.bottomMargin: -6
            visible: buttons > 0 && !item.replying
            implicitHeight: Math.ceil(shown.length / perRow) * (32 + gap) - gap + 12

            Repeater {
                id: actionRepeater
                model: item.plainButtons ? 0 : item.actionLabels.length

                CardAction {
                    id: ownAction
                    required property int index
                    readonly property var spot: actionsGrid.place(ownAction)
                    x: spot.x
                    y: spot.y
                    width: spot.width
                    call: item.callAction(item.actionNames[index])
                    text: item.actionLabels[index] || ""
                    primary: !item.canReply && index === item.actionLabels.length - 1 && item.actionLabels.length > 1
                    onClicked: item.actionInvoked(item.actionNames[index])
                }
            }

            CardAction {
                id: dismissAction
                readonly property bool wanted: item.plainButtons && item.n?.closable !== false
                visible: wanted
                readonly property var spot: actionsGrid.place(dismissAction)
                x: spot.x
                y: spot.y
                width: spot.width
                text: qsTr("Dismiss")
                onClicked: item.closeRequested()
            }

            CardAction {
                id: openAction
                readonly property bool wanted: item.plainButtons && item.opensSomething && !item.canReply
                visible: wanted
                readonly property var spot: actionsGrid.place(openAction)
                x: spot.x
                y: spot.y
                width: spot.width
                text: qsTr("Open")
                primary: true
                onClicked: item.defaultActionInvoked()
            }

            CardAction {
                id: replyAction
                visible: item.canReply
                readonly property var spot: actionsGrid.place(replyAction)
                x: spot.x
                y: spot.y
                width: spot.width
                text: item.n?.replyActionLabel || i18ndc("plasma_applet_org.kde.plasma.notifications", "@action:button", "Reply")
                primary: true
                onClicked: item.startReply()
            }

            CardAction {
                id: cancelJob
                readonly property bool wanted: item.isJob && !!item.n?.killable
                    && item.n?.jobState !== NotificationManager.Notifications.JobStateStopped
                visible: wanted
                readonly property var spot: actionsGrid.place(cancelJob)
                x: spot.x
                y: spot.y
                width: spot.width
                text: qsTr("Cancel")
                onClicked: item.killJobRequested()
            }
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.leftMargin: item.iconSize + 12
            visible: item.replying
            spacing: 8

            // Grows with what is written, up to five lines, then scrolls.
            Rectangle {
                Layout.fillWidth: true
                implicitHeight: Math.max(UI.Style.controlHeight, Math.min(replyField.contentHeight, replyMetrics.height * 5) + replyField.topPadding * 2)
                radius: UI.Style.radiusSm
                color: UI.Style.surfaceSunken
                border.width: 1
                border.color: UI.Style.borderField

                UI.FieldFocusBar {
                    shown: replyField.activeFocus
                    radius: parent.radius
                }
                Flickable {
                    anchors.fill: parent
                    clip: true
                    contentWidth: width
                    boundsBehavior: Flickable.StopAtBounds
                    T.ScrollBar.vertical: UI.ScrollBar {}
                    T.TextArea.flickable: UI.TextArea {
                        id: replyField
                        background: null
                        topPadding: Math.max(4, (UI.Style.controlHeight - replyMetrics.height) / 2)
                        bottomPadding: topPadding
                        implicitHeight: contentHeight + topPadding + bottomPadding
                        textFormat: TextEdit.PlainText
                        placeholderText: item.n?.replyPlaceholderText
                            || i18ndc("plasma_applet_org.kde.plasma.notifications", "Text field placeholder", "Type a reply…")
                        FontMetrics {
                            id: replyMetrics
                            font: replyField.font
                        }
                        Keys.priority: Keys.BeforeItem
                        Keys.onPressed: event => {
                            if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && !(event.modifiers & Qt.ShiftModifier) && preeditText.length === 0) {
                                item.sendReply();
                                event.accepted = true;
                            } else if (event.key === Qt.Key_Escape) {
                                item.replyCancelled();
                                event.accepted = true;
                            }
                        }
                        // Left without a word typed, it is not being answered.
                        onActiveFocusChanged: {
                            if (!activeFocus && !textMenuOpen && text.length === 0) {
                                item.replying = false;
                            }
                        }
                    }
                }
            }

            CardAction {
                Layout.alignment: Qt.AlignBottom
                Layout.preferredWidth: Math.max(64, implicitTextWidth + 24)
                Layout.topMargin: -4
                Layout.bottomMargin: -4
                fillHeight: 36
                enabled: replyField.text.trim().length > 0
                opacity: enabled ? 1 : UI.Style.disabledOpacity
                text: item.n?.replySubmitButtonText || i18ndc("plasma_applet_org.kde.plasma.notifications", "@action:button", "Send")
                primary: true
                onClicked: item.sendReply()
            }
        }
    }
}
