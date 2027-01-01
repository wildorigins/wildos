import QtQuick
import WildOS.UI as UI

// One message in a chat, with the day over the first of a day, who wrote it
// in a group, and what can be done with it below.
Item {
    id: bubble

    required property var entry
    property bool flashing: false
    readonly property bool mine: entry.out === true
    readonly property string stage: entry.state ?? ""
    readonly property bool failed: stage === "failed"
    readonly property bool hasCode: (entry.code ?? "").length > 0
    readonly property bool hasDate: !hasCode && entry.when !== undefined && !isNaN(entry.when)
    // The one it was made for, as the open one changes before the messages do.
    property string conversation
    Component.onCompleted: conversation = Phone.open
    readonly property string note: Look.note(entry)
    readonly property bool hidden: (hasCode || entry.sensitive === true) && entry.text.length === 0
    // Its chat is on the screen and so is this message.
    property bool onScreen: false
    property string messenger
    property bool group: false
    // Beside those of others in a messenger's group: who wrote them.
    readonly property bool faced: group && messenger.length > 0 && !mine
    readonly property real indent: faced ? 38 : 0
    readonly property real widest: Math.min(width * 0.78, 500) - indent
    readonly property color link: mine && UI.Style.contrast ? UI.Style.textOnAccent : UI.Style.accentText
    property bool unveiled: false

    signal pictureWanted(var part)
    signal menuWanted(real x, real y)
    signal replyWanted()
    // Whether the chat's service can answer one message in particular.
    property bool answerable: false

    implicitHeight: column.height

    // A new one rises into place, from the corner it is on.
    function rise(): void {
        if (!UI.Style.reducedMotion) {
            entrance.restart();
        }
    }
    function flash(): void {
        hit.restart();
    }
    ParallelAnimation {
        id: entrance
        readonly property int length: Math.round(280 * UI.Style.motionPace)
        readonly property list<real> easeCurve: [0.2, 0.9, 0.3, 1, 1, 1]
        readonly property var ease: ({ type: Easing.BezierSpline, bezierCurve: easeCurve })
        NumberAnimation { target: body; property: "opacity"; from: 0; to: 1; duration: entrance.length; easing: entrance.ease }
        NumberAnimation { target: lift; property: "y"; from: 14; to: 0; duration: entrance.length; easing: entrance.ease }
        NumberAnimation { target: body; property: "scale"; from: 0.96; to: 1; duration: entrance.length; easing: entrance.ease }
    }

    // Holding a finger on it opens its menu too.
    TapHandler {
        acceptedDevices: PointerDevice.TouchScreen
        onLongPressed: bubble.menuWanted(point.position.x, point.position.y)
    }
    TapHandler {
        acceptedButtons: Qt.RightButton
        acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
        onTapped: point => bubble.menuWanted(point.position.x, point.position.y)
    }

    HoverHandler {
        id: over
    }
    UI.IconButton {
        id: answer
        visible: bubble.answerable && (over.hovered || activeFocus || more.activeFocus) && bubble.note.length === 0
        x: bubble.mine ? more.x - width - 2 : more.x + more.width + 2
        y: more.y
        compact: true
        iconName: "back"
        iconSize: 16
        iconColor: UI.Style.inkMuted
        tip: qsTr("Reply")
        onClicked: bubble.replyWanted()
    }
    UI.IconButton {
        id: more
        visible: (over.hovered || activeFocus || answer.activeFocus) && bubble.note.length === 0
        x: bubble.mine ? body.x - width - 6 : body.x + body.width + 6
        y: Math.max(body.y, body.y + pieces.height / 2 - height / 2)
        compact: true
        iconName: "more"
        iconSize: 16
        iconColor: UI.Style.inkMuted
        tip: qsTr("More")
        onClicked: bubble.menuWanted(x, y + height + 2)
    }
    Loader {
        active: bubble.faced && bubble.entry.last === true && bubble.note.length === 0
        y: body.y + pieces.height - 30
        sourceComponent: Face {
            size: 30
            badge: false
            name: bubble.entry.by ?? ""
            service: bubble.messenger
            photo: bubble.entry.photo ?? ""
        }
    }

    component Under: UI.Button {
        id: under
        property string glyph
        size: "small"
        height: 30
        leftPadding: 11
        rightPadding: 11
        contentItem: Row {
            spacing: 7
            UI.Icon {
                visible: under.iconName.length > 0
                anchors.verticalCenter: parent.verticalCenter
                name: under.iconName
                size: 15
                strokeWidth: 1.7
            }
            UI.Glyph {
                visible: under.glyph.length > 0
                anchors.verticalCenter: parent.verticalCenter
                width: 15
                height: 15
                path: under.glyph
                strokeWidth: 1.7
            }
            UI.Label {
                anchors.verticalCenter: parent.verticalCenter
                text: under.text
                size: 13
                font.weight: UI.Style.weightMedium
            }
        }
    }

    Column {
        id: column
        width: parent.width

        UI.Label {
            visible: bubble.entry.newDay === true
            width: parent.width
            topPadding: 14
            bottomPadding: 8
            horizontalAlignment: Text.AlignHCenter
            text: visible ? Look.day(bubble.entry.time) : ""
            size: 12
            color: Look.sub
        }

        UI.Label {
            visible: bubble.note.length > 0
            width: parent.width
            topPadding: 6
            bottomPadding: 4
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: bubble.note
            size: 12
            color: Look.sub
        }

        Item {
            width: 1
            height: bubble.entry.newDay ? 0 : bubble.entry.first ? 12 : 3
        }

        Column {
            id: body
            visible: bubble.note.length === 0
            x: bubble.mine ? parent.width - width : bubble.indent
            transformOrigin: bubble.mine ? Item.BottomRight : Item.BottomLeft
            transform: Translate { id: lift }
            spacing: 3

            Column {
                id: pieces
                anchors.right: bubble.mine ? parent.right : undefined
                spacing: 3

                UI.Label {
                    visible: text.length > 0
                    x: 12
                    text: bubble.entry.first ? bubble.entry.by ?? "" : ""
                    size: 12
                    color: Look.sub
                }

                UI.Label {
                    visible: (bubble.entry.from ?? "").length > 0
                    anchors.right: bubble.mine ? parent.right : undefined
                    leftPadding: 12
                    rightPadding: 12
                    width: Math.min(implicitWidth, bubble.widest)
                    text: visible ? qsTr("Forwarded from %1").arg(bubble.entry.from) : ""
                    size: 12
                    color: Look.sub
                }

                Loader {
                    active: bubble.entry.reply?.id !== undefined
                    visible: active
                    anchors.right: bubble.mine ? parent.right : undefined
                    sourceComponent: Rectangle {
                        implicitWidth: Math.min(bubble.widest, quote.implicitWidth + 24)
                        implicitHeight: quote.implicitHeight + 14
                        radius: 13
                        color: bubble.mine ? Look.bubbleMine : Look.bubble
                        border.width: UI.Style.contrast ? 1 : 0
                        border.color: UI.Style.contrastEdge
                        Accessible.role: Accessible.Button
                        Accessible.name: quote.who + ", " + quote.words
                        Quote {
                            id: quote
                            x: 11
                            y: 7
                            width: parent.width - 22
                            reply: bubble.entry.reply
                            ink: bubble.mine ? Look.inkMine : UI.Style.ink
                            bar: bubble.link
                        }
                        TapHandler {
                            enabled: (bubble.entry.reply?.id ?? "").length > 0
                            onTapped: Phone.reach(bubble.entry.reply.id)
                        }
                    }
                }

                Repeater {
                    model: bubble.entry.parts ?? []
                    delegate: Loader {
                        id: shot
                        required property var modelData
                        anchors.right: bubble.mine ? parent?.right : undefined
                        readonly property string mime: modelData.mime ?? ""
                        sourceComponent: modelData.gone === true ? away : mime.startsWith("image/") ? (bubble.entry.kind === "sticker" ? sticker : picture)
                            : mime.startsWith("video/") ? film : bubble.entry.kind === "voice" ? voice : file

                        Component {
                            id: picture
                            Item {
                                readonly property size fit: Look.fitted(shot.modelData, bubble.widest)
                                implicitWidth: fit.width
                                implicitHeight: fit.height
                                Accessible.role: Accessible.Button
                                Accessible.name: qsTr("Open picture")
                                Accessible.onPressAction: bubble.pictureWanted(shot.modelData)

                                Item {
                                    anchors.fill: parent
                                    layer.enabled: true
                                    layer.effect: Rounded { radius: 13 }
                                    Rectangle {
                                        anchors.fill: parent
                                        color: bubble.mine ? Look.bubbleMine : Look.bubble
                                    }
                                    Image {
                                        anchors.fill: parent
                                        visible: full.status !== Image.Ready
                                        fillMode: Image.PreserveAspectCrop
                                        source: shot.modelData.thumbnail ? "data:image/jpeg;base64," + shot.modelData.thumbnail : ""
                                    }
                                    Picture {
                                        id: full
                                        anchors.fill: parent
                                        sourceSize: Qt.size(parent.width * Screen.devicePixelRatio, parent.height * Screen.devicePixelRatio)
                                        from: bubble.conversation
                                        message: bubble.entry.id
                                        part: shot.modelData.id
                                    }
                                }
                                TapHandler {
                                    onTapped: bubble.pictureWanted(shot.modelData)
                                }
                            }
                        }
                        Component {
                            id: film
                            Film {
                                readonly property size fit: Look.fitted(shot.modelData, bubble.widest)
                                implicitWidth: fit.width
                                implicitHeight: fit.height
                                radius: part.round ? width / 2 : 13
                                part: shot.modelData
                                conversation: bubble.conversation
                                message: bubble.entry.id
                                gif: bubble.entry.kind === "gif"
                                onScreen: bubble.onScreen && bubble.conversation.length > 0
                                empty: bubble.mine ? Look.bubbleMine : Look.bubble
                                onTapped: bubble.pictureWanted(part)
                                Accessible.role: Accessible.Button
                                Accessible.name: gif ? qsTr("GIF") : qsTr("Play video")
                                Accessible.onPressAction: bubble.pictureWanted(part)
                            }
                        }
                        Component {
                            id: sticker
                            Picture {
                                width: 140
                                height: 140
                                fillMode: Image.PreserveAspectFit
                                sourceSize: Qt.size(280, 280)
                                from: bubble.conversation
                                message: bubble.entry.id
                                part: shot.modelData.id
                                Accessible.role: Accessible.Graphic
                                Accessible.name: Look.kindOf(bubble.entry)
                            }
                        }
                        Component {
                            id: voice
                            Voice {
                                entry: bubble.entry
                                recording: shot.modelData
                                mine: bubble.mine
                            }
                        }
                        Component {
                            // Signal no longer has it to give, and the phone may.
                            id: away
                            Rectangle {
                                id: tile
                                readonly property string again: shot.modelData.again ?? ""
                                // A picture comes when it is looked at. Others can be large.
                                readonly property bool wanted: bubble.onScreen && again.length === 0 && shot.mime.startsWith("image/")
                                readonly property bool open: again.length === 0 || again === "failed"
                                function fetch(): void {
                                    if (open) {
                                        Phone.fetchAgain(bubble.entry.id);
                                    }
                                }
                                onWantedChanged: if (wanted) soon.restart()
                                Component.onCompleted: if (wanted) soon.restart()
                                implicitWidth: Math.min(bubble.widest, what.implicitWidth + 56)
                                implicitHeight: what.implicitHeight + 20
                                radius: 13
                                color: bubble.mine ? Look.bubbleMine : Look.bubble
                                Accessible.role: open ? Accessible.Button : Accessible.StaticText
                                Accessible.name: what.text
                                Accessible.onPressAction: fetch()
                                // Not for what only goes by.
                                Timer {
                                    id: soon
                                    interval: 400
                                    onTriggered: if (tile.wanted) tile.fetch()
                                }
                                TapHandler {
                                    enabled: tile.open
                                    onTapped: tile.fetch()
                                }
                                HoverHandler {
                                    enabled: tile.open
                                    cursorShape: Qt.PointingHandCursor
                                }
                                UI.Icon {
                                    x: 14
                                    anchors.verticalCenter: parent.verticalCenter
                                    name: "phone"
                                    size: 18
                                    color: what.color
                                }
                                UI.Label {
                                    id: what
                                    x: 42
                                    width: parent.width - 56
                                    anchors.verticalCenter: parent.verticalCenter
                                    wrapMode: Text.Wrap
                                    text: (shot.modelData.name || Look.kindOf(Object.assign({}, bubble.entry, { text: "" })) || qsTr("File")) + "\n"
                                        + (tile.again === "asked" || tile.wanted ? qsTr("Getting it from your phone") : tile.again === "failed" ? qsTr("Your phone did not answer. Click to try again.")
                                           : tile.again === "lost" ? qsTr("No longer on your phone") : qsTr("Only on your phone. Click to get it."))
                                    color: bubble.mine ? Look.inkMine : UI.Style.ink
                                }
                            }
                        }
                        Component {
                            id: file
                            Rectangle {
                                implicitWidth: Math.min(bubble.widest, label.implicitWidth + 56)
                                implicitHeight: Math.max(44, label.implicitHeight + 20)
                                radius: 13
                                color: bubble.mine ? Look.bubbleMine : Look.bubble
                                Accessible.role: Accessible.Button
                                Accessible.name: label.text
                                UI.Icon {
                                    x: 14
                                    anchors.verticalCenter: parent.verticalCenter
                                    name: "document"
                                    size: 18
                                    color: label.color
                                }
                                UI.Label {
                                    id: label
                                    x: 42
                                    width: parent.width - 56
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: shot.modelData.name || Look.kindOf(Object.assign({}, bubble.entry, { text: "" })) || qsTr("File")
                                    color: bubble.mine ? Look.inkMine : UI.Style.ink
                                }
                                TapHandler {
                                    onTapped: Phone.attachment(bubble.entry.id, shot.modelData, "open")
                                }
                            }
                        }
                    }
                }

                Rectangle {
                    visible: words.text.length > 0
                    anchors.right: bubble.mine ? parent.right : undefined
                    width: Math.min(bubble.widest, Math.ceil(words.implicitWidth) + 26)
                    height: words.height + 16
                    radius: 13
                    color: bubble.mine ? Look.bubbleMine : Look.bubble
                    border.width: UI.Style.contrast ? 1 : 0
                    border.color: UI.Style.contrastEdge

                    TextEdit {
                        id: words
                        x: 13
                        y: 8
                        width: parent.width - 26
                        readonly property string plain: bubble.hidden ? qsTr("Verification code") : bubble.note.length > 0 || bubble.entry.kind === "sticker" && (bubble.entry.parts ?? []).length > 0 ? ""
                            : ["", "picture", "video", "gif", "voice", "file"].includes(bubble.entry.kind ?? "") ? bubble.entry.text ?? "" : Look.kindOf(bubble.entry)
                        readonly property var marks: Look.marksOf(bubble.entry, plain)
                        readonly property bool marked: marks.length > 0 && plain === bubble.entry.text
                        textFormat: marked ? TextEdit.RichText : TextEdit.PlainText
                        text: marked ? Look.rich(plain, marks, bubble.link, color, bubble.unveiled) : plain
                        readOnly: true
                        selectByMouse: true
                        wrapMode: TextEdit.Wrap
                        color: bubble.mine ? Look.inkMine : UI.Style.ink
                        selectionColor: UI.Style.textSelection
                        selectedTextColor: UI.Style.ink
                        font.family: UI.Style.fontFamily
                        font.pixelSize: UI.Style.px(14)
                        font.letterSpacing: UI.Style.tracking(UI.Style.px(14))
                        onLinkActivated: link => {
                            if (link === "spoiler:") {
                                bubble.unveiled = true;
                            } else {
                                Qt.openUrlExternally(link);
                            }
                        }
                        onActiveFocusChanged: if (!activeFocus) deselect()
                        HoverHandler {
                            enabled: words.marked
                            cursorShape: words.hoveredLink.length > 0 ? Qt.PointingHandCursor : Qt.IBeamCursor
                        }
                    }

                    Rectangle {
                        id: ring
                        anchors.fill: parent
                        anchors.margins: -2
                        radius: 15
                        color: "transparent"
                        border.width: 2
                        border.color: UI.Style.accent
                        opacity: 0
                        SequentialAnimation {
                            id: hit
                            PropertyAction { target: ring; property: "opacity"; value: 1 }
                            PauseAnimation { duration: 960 }
                            NumberAnimation { target: ring; property: "opacity"; to: 0; duration: 640 }
                        }
                    }
                }

                // The page a link goes to.
                Loader {
                    active: (bubble.entry.preview?.title ?? "").length > 0 || (bubble.entry.preview?.part ?? "").length > 0
                    visible: active
                    anchors.right: bubble.mine ? parent.right : undefined
                    sourceComponent: Rectangle {
                        id: page
                        readonly property var about: bubble.entry.preview
                        readonly property bool shown: (about.part ?? "").length > 0
                        implicitWidth: Math.min(300, bubble.widest)
                        implicitHeight: sayings.y + sayings.height + 10
                        radius: 13
                        color: bubble.mine ? Look.bubbleMine : Look.bubble
                        border.width: UI.Style.contrast ? 1 : 0
                        border.color: UI.Style.contrastEdge
                        Accessible.role: Accessible.Link
                        Accessible.name: about.title || about.url
                        Item {
                            id: cover
                            x: 6
                            y: 6
                            visible: page.shown
                            width: parent.width - 12
                            height: visible ? Math.min(170, page.about.width > 0 ? width * page.about.height / page.about.width : 150) : 0
                            layer.enabled: visible
                            layer.effect: Rounded { radius: 8 }
                            Image {
                                anchors.fill: parent
                                fillMode: Image.PreserveAspectCrop
                                source: page.about.thumbnail ? "data:image/jpeg;base64," + page.about.thumbnail : ""
                            }
                            Picture {
                                anchors.fill: parent
                                sourceSize: Qt.size(width * Screen.devicePixelRatio, height * Screen.devicePixelRatio)
                                from: page.shown ? bubble.conversation : ""
                                message: bubble.entry.id
                                part: page.about.part ?? ""
                            }
                        }
                        Column {
                            id: sayings
                            x: 13
                            y: cover.y + cover.height + 6
                            width: parent.width - 26
                            spacing: 1
                            UI.Label {
                                visible: text.length > 0
                                width: parent.width
                                text: page.about.site ?? ""
                                size: 12
                                color: bubble.link
                            }
                            UI.Label {
                                visible: text.length > 0
                                width: parent.width
                                text: page.about.title ?? ""
                                size: 13
                                wrapMode: Text.Wrap
                                maximumLineCount: 2
                                font.weight: UI.Style.weightSemiBold
                                color: bubble.mine ? Look.inkMine : UI.Style.ink
                            }
                            UI.Label {
                                visible: text.length > 0
                                width: parent.width
                                text: page.about.text ?? ""
                                size: 12.5
                                wrapMode: Text.Wrap
                                maximumLineCount: 3
                                color: bubble.mine ? Look.inkMine : UI.Style.ink
                                opacity: 0.8
                            }
                        }
                        TapHandler {
                            onTapped: if (/^https?:/i.test(page.about.url)) Qt.openUrlExternally(page.about.url)
                        }
                        HoverHandler {
                            cursorShape: Qt.PointingHandCursor
                        }
                    }
                }
            }

            Flow {
                visible: reactions.count > 0
                anchors.right: bubble.mine ? parent.right : undefined
                width: Math.min(bubble.widest, reactions.wide)
                layoutDirection: bubble.mine ? Qt.RightToLeft : Qt.LeftToRight
                spacing: 4
                Repeater {
                    id: reactions
                    readonly property real wide: {
                        let w = 0;
                        for (let i = 0; i < count; ++i) {
                            w += (itemAt(i)?.width ?? 0) + 4;
                        }
                        return Math.ceil(w);
                    }
                    model: bubble.entry.reactions ?? []
                    delegate: Rectangle {
                        id: chip
                        required property var modelData
                        width: inside.implicitWidth + 16
                        height: 26
                        radius: 13
                        color: modelData.mine ? Qt.alpha(UI.Style.accent, UI.Style.dark ? 0.38 : 0.22) : touch.hovered ? UI.Style.surfaceSubtlePressed : Look.bubble
                        border.width: modelData.mine || UI.Style.contrast ? 1 : 0
                        border.color: modelData.mine ? UI.Style.accent : UI.Style.contrastEdge
                        Accessible.role: Accessible.Button
                        Accessible.name: modelData.emoji + " " + modelData.count
                        Row {
                            id: inside
                            anchors.centerIn: parent
                            spacing: 5
                            Text {
                                anchors.verticalCenter: parent.verticalCenter
                                text: chip.modelData.emoji
                                font.family: "Noto Color Emoji"
                                font.pixelSize: 14
                            }
                            UI.Label {
                                visible: chip.modelData.count > 1
                                anchors.verticalCenter: parent.verticalCenter
                                text: chip.modelData.count
                                size: 12
                            }
                        }
                        HoverHandler {
                            id: touch
                        }
                        TapHandler {
                            enabled: chip.modelData.own !== false
                            onTapped: Phone.react(bubble.entry.id, chip.modelData.emoji, !chip.modelData.mine)
                        }
                    }
                }
            }

            Item {
                visible: bubble.hasCode || bubble.hasDate
                width: bubble.hasCode ? codeButton.width : calendarButton.width
                height: 33
                Under {
                    id: codeButton
                    y: 3
                    visible: bubble.hasCode
                    iconName: "copy"
                    text: qsTr("Copy %1").arg(bubble.entry.code ?? "")
                    onClicked: Phone.copyCode(bubble.entry.id)
                }
                Under {
                    id: calendarButton
                    y: 3
                    readonly property bool done: bubble.entry.inCalendar === true
                    visible: bubble.hasDate
                    iconName: done ? "check" : ""
                    glyph: done ? "" : Look.calendarPlus
                    text: done ? qsTr("In your calendar") : qsTr("Add to Calendar")
                    onClicked: if (!done) Phone.addToCalendar(bubble.entry)
                }
            }

            Row {
                visible: bubble.entry.last === true || bubble.entry.edited === true || bubble.stage === "waiting" || bubble.failed
                anchors.right: bubble.mine ? parent.right : undefined
                leftPadding: 12
                rightPadding: 12
                spacing: 8
                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    size: 11.5
                    width: Math.min(implicitWidth, bubble.width - 40)
                    wrapMode: Text.Wrap
                    color: bubble.failed ? UI.Style.danger : Look.sub
                    text: {
                        const time = Look.clock(bubble.entry.time);
                        const at = bubble.entry.edited ? qsTr("%1, edited", "a time").arg(time) : time;
                        const how = !bubble.mine ? "" : bubble.stage === "waiting" ? qsTr("waiting for phone") : bubble.stage === "sending" ? qsTr("sending")
                            : bubble.failed ? bubble.why : bubble.stage === "read" ? qsTr("read") : bubble.stage.length > 0 ? qsTr("sent") : "";
                        return how.length > 0 ? qsTr("%1, %2", "a time, then what became of the message: 13:10, sent").arg(at).arg(how) : at;
                    }
                }
            }

            Under {
                visible: bubble.failed
                anchors.right: bubble.mine ? parent.right : undefined
                iconName: "refresh"
                text: qsTr("Try again")
                onClicked: Phone.retry(bubble.entry.id)
            }
        }
    }

    readonly property string why: {
        switch (entry.error) {
        case "old-app": return qsTr("not sent, pictures need a newer Wild OS Link on the phone");
        case "file": return qsTr("not sent, the file could not be read");
        case "too-big": return qsTr("not sent, the file is too big for a text");
        case "offline": return qsTr("not sent, there is no connection");
        case "too-often": return qsTr("not sent, wait a while and try again");
        case "no-signal": return qsTr("not sent, the phone has no signal");
        case "no-answer": return qsTr("not sent, the phone did not answer");
        }
        return qsTr("not sent");
    }
}
