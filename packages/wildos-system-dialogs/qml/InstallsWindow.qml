import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import WildOS.SystemDialogs
import WildOS.SystemDialogs.Backend

// The window of the install card. It floats centred above the windows like
// the other prompts, but never takes the keyboard unless an installer is
// waiting for an answer. The window is made as wide as the card can grow
// and tall enough for its longest form, so the card grows and shrinks
// about its centre without the window moving; clicks outside the card go
// through to what is underneath.
Window {
    id: window

    readonly property int margin: 64
    readonly property bool wanted: Installs.shown

    visible: false
    color: "transparent"
    width: 640 + margin * 2
    height: Math.max(480, Math.min(screen ? screen.height - 96 : 900, 900))
    title: card.title

    Surface {
        id: surface
        window: window
        role: "prompt"
        scope: "wildos-installs"
        activates: false
        blurRect: Qt.rect(card.x, card.y, card.width, card.height)
        blurRadius: UI.Style.radiusLg
    }

    InstallCard {
        id: card
        x: Math.round((window.width - width) / 2)
        y: Math.round((window.height - height) / 2) + lift
        height: implicitHeight
        focus: true
        opacity: 0

        property real lift: UI.Style.travelSmall

        // Kept as they were while the card fades out, so it never empties
        // on its way.
        jobs: []
        currentId: ""
        details: Installs.details
        log: Installs.log

        onHideRequested: Installs.hide()
        onDetailsToggled: open => {
            Installs.details = open;
            if (open && card.asking) {
                window.askForKeyboard();
            }
        }
        onCopyRequested: Installs.copyLog()
        onCloseRequested: id => Installs.close(id)
        onOpenRequested: id => Installs.open(id)
        onRetryRequested: id => Installs.retry(id)
        onAnswered: (id, text) => Installs.answer(id, text)
        onPasswordRequested: id => Installs.raise(id)

        states: State {
            name: "in"
            when: window.wanted
            PropertyChanges { card.opacity: 1; card.lift: 0 }
        }
        transitions: [
            Transition {
                to: "in"
                NumberAnimation { properties: "opacity,lift"; duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
            },
            Transition {
                from: "in"
                SequentialAnimation {
                    NumberAnimation { properties: "opacity,lift"; duration: UI.Style.motionFast; easing.type: UI.Style.easeExit }
                    ScriptAction { script: surface.hide() }
                }
            }
        ]
    }

    function askForKeyboard() {
        surface.activate();
        Qt.callLater(card.takeFocus);
    }

    Connections {
        target: Installs
        function onQuestionAsked() {
            window.askForKeyboard();
        }
        function onJobsChanged() {
            if (Installs.jobs.length > 0) {
                card.jobs = Installs.jobs;
                card.currentId = Installs.current;
            }
        }
    }

    onWantedChanged: {
        if (wanted) {
            surface.show();
            if (card.asking && card.detailsOpen) {
                askForKeyboard();
            }
        }
    }

    Component.onCompleted: {
        card.jobs = Installs.jobs;
        card.currentId = Installs.current;
        if (wanted) {
            surface.show();
            if (card.asking && card.detailsOpen) {
                askForKeyboard();
            }
        }
    }
}
