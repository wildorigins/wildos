import QtQuick
import QtQuick.Layouts
import WildOS.Help
import WildOS.UI as UI

// Help: the subjects down the left, the question on top, and on the right
// the front page, a subject, a guide or an answer.
UI.AppWindow {
    id: window

    // Where the person has been, each {kind, ...}: "home", "subject",
    // "guide", "search" and "answer". The last one is on screen.
    property var history: [{ kind: "home" }]
    readonly property var view: history[history.length - 1]
    readonly property bool small: width < UI.Style.px(720)
    readonly property bool mirrored: Guides.windowRightToLeft
    readonly property alias page: loader.item

    // Which question or topic the search still owes an answer to.
    property int asked: -1
    property string question
    property bool answering: false
    property int looking: -1
    property string lookingFor

    width: 960
    height: 650
    minimumWidth: 400
    minimumHeight: 420
    title: qsTr("Help")
    helpKey: false

    onActiveChanged: if (active) SetupState.refresh()

    function go(next: var, replace: bool): void {
        const past = history.slice();
        if (loader.item) {
            past[past.length - 1] = Object.assign({}, view, { scroll: loader.item.contentY });
        }
        if (replace) {
            past.pop();
        }
        past.push(next);
        // As far back as anyone goes.
        history = past.slice(-50);
        show();
    }
    function show(): void {
        findBar.visible = false;
        const kind = view.kind;
        const file = kind === "home" ? "HomePage.qml" : kind === "subject" ? "SubjectPage.qml" : kind === "guide" ? "GuidePage.qml" : "AnswerPage.qml";
        loader.setSource(file, { app: window, view: view });
        if (kind !== "search") {
            asked = -1;
            looking = -1;
            typing.stop();
            search.quietly(kind === "answer" ? search.text : "");
        } else if (!answering) {
            search.quietly(view.question);
        }
        if (kind === "guide") {
            loader.item.prose.forceActiveFocus();
        }
    }
    function goHome(): void {
        if (view.kind !== "home") {
            go({ kind: "home" }, false);
        }
    }
    function openSubject(id: string): void {
        if (id === "home") {
            goHome();
        } else if (view.kind !== "subject" || view.subject !== id) {
            go({ kind: "subject", subject: id }, false);
        }
    }
    // "using/displays#night-light" or an address on help.wildos.io. False
    // when there is no such guide.
    function openGuide(text: string): bool {
        const to = Guides.address(text);
        if (!to.known) {
            return false;
        }
        if (to.article === "" ) {
            goHome();
        } else if (to.article.indexOf("/") < 0) {
            openSubject(to.article);
        } else if (view.kind === "guide" && view.article === to.article && loader.item) {
            // Already open: only go to the place in it.
            loader.item.goTo(Guides.heading(to.article, to.anchor));
        } else {
            go({ kind: "guide", article: to.article, anchor: to.anchor }, false);
        }
        return true;
    }
    // A link in a guide: another guide opens here, the web in the browser.
    function follow(address: string, article: string, from: Item): void {
        if (address.startsWith("#")) {
            openGuide(article + address);
        } else if (!openGuide(address)) {
            if (/^[a-z]+:/i.test(address)) {
                Launcher.openLink(address, from);
            } else {
                toast.show(qsTr("That guide isn't in Help on this PC."));
            }
        }
    }
    function openResult(result: var): void {
        if (result.kind === "guide" && !result.steps) {
            openGuide(result.article + (result.anchor ? "#" + result.anchor : ""));
        } else {
            go({ kind: "answer", result: result }, false);
        }
    }
    function openTopic(id: string): void {
        lookingFor = id;
        looking = Search.topic(id);
    }
    function ask(words: string): void {
        search.quietly(words);
        search.forceActiveFocus();
        askNow();
    }
    function askNow(): void {
        typing.stop();
        question = search.text.trim();
        if (question.length > 0) {
            asked = Search.find(question);
        }
    }

    function backText(subject: string): string {
        const before = history[history.length - 2];
        if (before && before.kind === "search") {
            return qsTr("Search results");
        }
        if (before && before.kind === "answer") {
            return before.result.title;
        }
        if (before && before.kind === "guide") {
            return Guides.title(before.article);
        }
        return HelpStyle.subjectName(subject);
    }
    // To where the person came from, or to the guide's subject.
    function back(subject: string): void {
        const before = history[history.length - 2];
        if (before && before.kind !== "home" && !(before.kind === "subject" && before.subject !== subject)) {
            goBack();
        } else {
            go({ kind: "subject", subject: subject }, true);
        }
    }
    function goBack(): void {
        if (history.length > 1) {
            history = history.slice(0, -1);
            show();
        }
    }

    // What a start of the app asks for: main.cpp calls this for the first
    // one and for every one after it.
    function handle(address: string, words: string, topic: string): void {
        if (words.length > 0) {
            ask(words);
        } else if (topic.length > 0) {
            openTopic(topic);
        } else if (address.length > 0 && !openGuide(address)) {
            goHome();
            toast.show(qsTr("That guide isn't in Help on this PC."));
        }
    }

    Connections {
        target: Search
        function onAnswered(number: int, answer: var): void {
            if (number === window.asked) {
                window.asked = -1;
                // The box may already hold more than what was asked, if only
                // the space before the next word (#919).
                window.answering = true;
                window.go({ kind: "search", question: window.question, answer: answer }, window.view.kind === "search");
                window.answering = false;
            }
        }
        function onTopicFound(number: int, result: var): void {
            if (number !== window.looking) {
                return;
            }
            window.looking = -1;
            const id = window.lookingFor;
            if (result.id) {
                window.openResult(result);
            } else if (id.startsWith("page:")) {
                Launcher.openPage(id.slice(5), search);
            } else {
                window.openGuide(id);
            }
        }
    }

    Shortcut {
        sequences: [StandardKey.Find]
        onActivated: {
            if (window.view.kind === "guide") {
                findBar.start();
            } else {
                search.forceActiveFocus();
                search.selectAll();
            }
        }
    }
    Shortcut {
        sequences: [StandardKey.Back]
        onActivated: window.goBack()
    }
    Shortcut {
        sequence: "Alt+Home"
        onActivated: window.goHome()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: window.maximised ? 0 : 1
        spacing: 0

        UI.TitleBar {
            Layout.fillWidth: true
            frame: window.frame
            showTitle: false

            Row {
                anchors.left: parent.left
                anchors.leftMargin: -2
                anchors.verticalCenter: parent.verticalCenter
                spacing: 10

                Image {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 20
                    height: 20
                    source: HelpStyle.icon
                    sourceSize.width: 40
                    sourceSize.height: 40
                }
                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Help")
                    font.weight: UI.Style.weightMedium
                    color: window.active ? UI.Style.ink : UI.Style.inkMuted
                }
            }
        }

        Item {
            id: body
            Layout.fillWidth: true
            Layout.fillHeight: true
            LayoutMirroring.enabled: window.mirrored
            LayoutMirroring.childrenInherit: true

            Rectangle {
                id: side
                anchors.left: parent.left
                anchors.top: parent.top
                width: window.small ? parent.width : Math.round(UI.Style.px(216))
                height: window.small ? 50 : parent.height
                bottomLeftRadius: window.maximised || window.small || window.mirrored ? 0 : UI.Style.windowRadius - 1
                bottomRightRadius: window.maximised || window.small || !window.mirrored ? 0 : UI.Style.windowRadius - 1
                color: HelpStyle.sideShade

                Rectangle {
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    width: window.small ? parent.width : 1
                    height: window.small ? 1 : parent.height
                    color: HelpStyle.hairline
                }

                Flickable {
                    anchors.fill: parent
                    contentWidth: window.small ? Math.max(width, subjects.implicitWidth + 12) : width
                    contentHeight: window.small ? height : subjects.implicitHeight + 20
                    boundsBehavior: Flickable.StopAtBounds
                    clip: true

                    Grid {
                        id: subjects
                        x: !window.small ? 10 : window.mirrored ? parent.width - width - 6 : 6
                        y: window.small ? 7 : 10
                        columns: window.small ? HelpStyle.subjects.length : 1
                        spacing: 2

                        Repeater {
                            model: HelpStyle.subjects
                            delegate: SubjectRow {
                                required property var modelData
                                width: window.small ? implicitWidth : side.width - 20
                                compact: window.small
                                iconName: modelData.icon
                                text: modelData.text
                                current: modelData.id === (window.view.kind === "home" ? "home" : window.view.kind === "subject" ? window.view.subject
                                                          : window.view.kind === "guide" ? window.view.article.split("/")[0] : "")
                                onClicked: window.openSubject(modelData.id)
                            }
                        }
                    }
                }
            }

            Item {
                anchors.left: window.small ? parent.left : side.right
                anchors.right: parent.right
                anchors.top: window.small ? side.bottom : parent.top
                anchors.bottom: parent.bottom

                UI.SearchField {
                    id: search

                    property bool quiet: false
                    // Fills the box without asking.
                    function quietly(words: string): void {
                        quiet = true;
                        text = words;
                        quiet = false;
                    }

                    readonly property real margin: window.small ? 14 : 28
                    anchors.horizontalCenter: parent.horizontalCenter
                    y: 16
                    width: Math.min(parent.width - 2 * margin, UI.Style.px(820))
                    height: Math.max(UI.Style.fieldHeightLarge, implicitHeight)
                    font.pixelSize: UI.Style.px(14)
                    iconLeading: true
                    iconSize: 18
                    placeholderText: qsTr("What do you want to do?")
                    accessibleName: placeholderText
                    focus: true

                    onTextChanged: {
                        if (quiet) {
                            return;
                        }
                        const words = text.trim();
                        if (words.length === 1) {
                            Search.warm();
                        }
                        // Two letters say nothing yet, unless one is a word.
                        const enough = /[\u3040-\u30ff\u3400-\u9fff\uac00-\ud7af]/.test(words) ? 1 : 3;
                        if (words.length >= enough) {
                            typing.restart();
                        } else {
                            typing.stop();
                            window.asked = -1;
                            if (window.view.kind === "search" || words.length === 0) {
                                const kept = text;
                                window.goHome();
                                quietly(kept);
                            }
                        }
                    }
                    onAccepted: window.askNow()
                    onDownPressed: nextItemInFocusChain(true).forceActiveFocus(Qt.TabFocusReason)

                    Timer {
                        id: typing
                        interval: 200
                        onTriggered: window.askNow()
                    }
                }

                Loader {
                    id: loader
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: search.bottom
                    anchors.topMargin: 8
                    anchors.bottom: parent.bottom
                }

                FindBar {
                    id: findBar
                    anchors.right: parent.right
                    anchors.rightMargin: 18
                    anchors.top: loader.top
                    anchors.topMargin: 10
                    page: loader.item
                    prose: loader.item && loader.item.prose ? loader.item.prose : null
                }
            }

            // The mouse's own Back button.
            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.BackButton
                onClicked: window.goBack()
            }
        }
    }

    UI.Toast {
        id: toast
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 24
    }

    Component.onCompleted: show()
}
