pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Templates as T
import "code/helpers.js" as Helpers
import WildOS.UI as UI

// The details pane for an answer from Help: what it is, where it lives, the
// first steps, and the buttons that take you there. The buttons stay put at
// the bottom while long steps scroll above them.
Item {
    id: pane

    property string heading
    property string place
    // A little markdown, as the search service gives it.
    property string steps
    // { text, run }, the main one first, then the link under them or null.
    property var actions: []
    property var link: null

    // What Tab stops at, in order. The steps only when they need scrolling.
    readonly property var stops: {
        const list = scroller.interactive ? [scroller] : [];
        for (let i = 0; i < buttons.count; i++) {
            list.push(buttons.itemAt(i));
        }
        if (link) {
            list.push(linkButton);
        }
        return list;
    }
    signal leaveLeft()

    function enter(): void {
        const first = buttons.count > 0 ? buttons.itemAt(0) : linkButton;
        first.forceActiveFocus(Qt.TabFocusReason);
    }

    function step(from: Item, by: int): void {
        const next = stops[stops.indexOf(from) + by];
        if (next) {
            next.forceActiveFocus(by > 0 ? Qt.TabFocusReason : Qt.BacktabFocusReason);
        }
    }

    Flickable {
        id: scroller
        width: parent.width
        anchors.top: parent.top
        anchors.bottom: controls.top
        contentHeight: words.implicitHeight + 28
        interactive: contentHeight > height + 1
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        T.ScrollBar.vertical: UI.ScrollBar {}

        SmoothWheel {
            view: scroller
            rowHeight: 24
        }

        Accessible.role: Accessible.Pane
        Accessible.name: pane.heading

        Keys.onPressed: event => {
            const last = Math.max(0, contentHeight - height);
            if (event.key === Qt.Key_Down && contentY < last) {
                contentY = Math.min(last, contentY + 40);
            } else if (event.key === Qt.Key_Down) {
                pane.step(scroller, 1);
            } else if (event.key === Qt.Key_Up) {
                contentY = Math.max(0, contentY - 40);
            } else if (event.key === Qt.Key_Left) {
                pane.leaveLeft();
            } else {
                return;
            }
            event.accepted = true;
        }

        UI.FocusRing {
            parent: scroller
            anchors.margins: 4
            targetRadius: 12
            visible: scroller.activeFocus && Nav.keyboard
        }

        Column {
            id: words
            x: 20
            y: 20
            width: parent.width - 40

            UI.Label {
                width: parent.width
                size: 17
                font.weight: UI.Style.weightSemiBold
                wrapMode: Text.Wrap
                text: pane.heading
                Accessible.role: Accessible.Heading
                Accessible.name: text
            }

            UI.Label {
                width: parent.width
                visible: text.length > 0
                topPadding: 2
                size: 12
                color: UI.Style.inkMuted
                wrapMode: Text.Wrap
                text: pane.place
            }

            Item {
                width: 1
                height: 12
            }

            Repeater {
                model: Helpers.answerSteps(pane.steps)

                delegate: Item {
                    id: line

                    required property var modelData
                    readonly property bool listed: modelData.mark.length > 0

                    width: words.width
                    height: text.height + (listed ? 5 : 9)

                    UI.Label {
                        id: mark
                        visible: line.listed
                        width: 14
                        horizontalAlignment: Text.AlignRight
                        size: 13
                        color: UI.Style.inkMuted
                        text: line.modelData.mark
                        Accessible.ignored: true
                    }

                    UI.Label {
                        id: text
                        x: line.listed ? 21 : 0
                        width: parent.width - x
                        size: 13
                        lineHeight: 1.18
                        wrapMode: Text.Wrap
                        textFormat: Text.StyledText
                        text: line.modelData.text
                        Accessible.role: Accessible.StaticText
                        Accessible.name: (line.listed ? line.modelData.mark + " " : "") + line.modelData.plain
                    }
                }
            }
        }
    }

    Column {
        id: controls
        x: 20
        width: parent.width - 40
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 16
        topPadding: 12
        spacing: 8

        Grid {
            id: row
            // Side by side when their words fit, one above the other in a
            // language where they don't.
            readonly property real half: (width - spacing) / 2
            readonly property bool fits: {
                for (let i = 0; i < buttons.count; i++) {
                    const button = buttons.itemAt(i);
                    if (button && button.implicitWidth > half) {
                        return false;
                    }
                }
                return true;
            }
            width: parent.width
            columns: buttons.count > 1 && fits ? 2 : 1
            spacing: 8

            Repeater {
                id: buttons
                model: pane.actions

                delegate: UI.Button {
                    id: button

                    required property var modelData
                    required property int index

                    width: row.columns === 2 ? row.half : row.width
                    leftPadding: 10
                    kind: index === 0 ? "primary" : "secondary"
                    focusPolicy: Qt.NoFocus
                    accessKeys: false
                    text: modelData.text
                    onClicked: modelData.run()

                    Keys.onReturnPressed: clicked()
                    Keys.onEnterPressed: clicked()
                    Keys.onDownPressed: pane.step(button, 1)
                    Keys.onUpPressed: pane.step(button, -1)
                    Keys.onRightPressed: pane.step(button, 1)
                    Keys.onLeftPressed: index > 0 && row.columns === 2 ? pane.step(button, -1) : pane.leaveLeft()
                }
            }
        }

        UI.LinkButton {
            id: linkButton
            x: -4
            visible: pane.link !== null
            focusPolicy: Qt.NoFocus
            text: pane.link ? pane.link.text : ""
            onClicked: pane.link.run()

            Keys.onReturnPressed: clicked()
            Keys.onEnterPressed: clicked()
            Keys.onUpPressed: pane.step(linkButton, -1)
            Keys.onLeftPressed: pane.leaveLeft()
        }
    }

    onHeadingChanged: scroller.contentY = 0
}
