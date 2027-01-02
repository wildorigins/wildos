import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// An install, or a few, on the system prompt card (board: Install and
// starting cards). One bar and one line under it: the left says what is
// happening, the right how far along it is. Show details grows the card to
// 640 and shows the installer's own text; when the installer asks
// something the card opens that way by itself, with a box to answer in.
// Hide sends it to the ring on the taskbar. Several installs share the
// card, each on a row of its own.
PromptCard {
    id: card

    property var jobs: []
    property string currentId
    property bool details: false
    property string log

    signal hideRequested()
    signal detailsToggled(bool open)
    signal copyRequested()
    signal closeRequested(string id)
    signal openRequested(string id)
    signal retryRequested(string id)
    signal answered(string id, string text)
    signal passwordRequested(string id)

    // One that failed waits here to be closed, and is no longer going on.
    readonly property var underway: jobs.filter(j => j.state !== "failed" && j.state !== "done")
    // With none left underway, the failed ones are told one at a time.
    readonly property bool many: jobs.length > 1 && underway.length > 0
    readonly property var job: {
        for (let i = 0; i < jobs.length; i++) {
            if (jobs[i].id === currentId) {
                return jobs[i];
            }
        }
        return jobs.length > 0 ? jobs[0] : ({});
    }
    readonly property string jobId: job.id || ""
    readonly property string phase: job.state || "queued"
    readonly property string app: job.app || ""
    readonly property bool asking: phase === "waiting-input"
    readonly property bool needsPassword: phase === "waiting-password"
    readonly property bool done: phase === "done"
    readonly property bool failed: phase === "failed"
    readonly property bool working: !done && !failed && !asking && !needsPassword
    readonly property bool hasStages: (job.stages || []).length > 0
    readonly property bool canOpen: (job.desktopId || "").length > 0
    // A question takes the details with it; the box to answer in is there.
    readonly property bool detailsOpen: details && !many ? (working || asking || failed) : details && many

    width: detailsOpen ? 640 : 440
    Behavior on width {
        NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
    }

    contentTopMargin: many ? 16 : 20
    contentBottomMargin: many ? 6 : 20

    title: {
        if (many) {
            return underway.length === 1 && (underway[0].app || "").length > 0 ? qsTr("Installing %1").arg(underway[0].app)
                : qsTr("Installing %n things", "", underway.length);
        }
        switch (phase) {
        case "downloading": return qsTr("Downloading %1").arg(app);
        case "setup": return qsTr("Setting up %1").arg(app);
        case "waiting-input": return qsTr("%1's installer is asking something").arg(app);
        case "waiting-password": return qsTr("%1 needs your password to carry on").arg(app);
        case "done": return qsTr("%1 is ready").arg(app);
        case "failed": return qsTr("%1 couldn't be installed").arg(app);
        default: return qsTr("Installing %1").arg(app);
        }
    }

    text: {
        if (many) {
            return "";
        }
        switch (phase) {
        case "waiting-input":
            return card.detailsOpen ? qsTr("Answer in the box below. It carries on as soon as you do.") : qsTr("It has stopped until you answer.");
        case "waiting-password": return qsTr("It is about to change system files.");
        case "done": return card.canOpen ? qsTr("You can find it in the Start menu.") : (card.job.note || "");
        case "setup":
        case "failed":
            return card.job.note || "";
        default: return "";
        }
    }

    function leftText(j: var): string {
        const s = j.state || "";
        if (s === "waiting-input" || s === "waiting-password") {
            return qsTr("Waiting for you");
        }
        if (s === "queued") {
            return (j.behindApp || "").length > 0 ? qsTr("Waiting for %1 to finish").arg(j.behindApp) : qsTr("Waiting for another install to finish");
        }
        if (s === "failed") {
            return j.note || "";
        }
        return j.left || "";
    }

    function rightText(j: var): string {
        if ((j.state || "") === "queued") {
            return qsTr("Next");
        }
        return j.right || "";
    }

    function barValue(j: var): real {
        if ((j.state || "") === "queued") {
            return 0;
        }
        const p = j.progress === undefined ? -1 : Number(j.progress);
        return isNaN(p) ? -1 : p;
    }

    pictureShown: !many
    picture: AppPicture {
        iconName: (card.job.icon || "").startsWith("/") ? "" : (card.job.icon || "")
        iconSource: (card.job.icon || "").startsWith("/") ? card.job.icon : ""
    }

    extra: [
        ColumnLayout {
            Layout.fillWidth: true
            spacing: 8

            // One install.
            InstallStages {
                Layout.fillWidth: true
                Layout.topMargin: 4
                visible: !card.many && card.hasStages && !card.done && !card.failed
                stages: card.job.stages || []
                hint: card.job.stageHint || ""
            }

            InstallBar {
                Layout.fillWidth: true
                visible: !card.many && !card.hasStages && !card.done && !card.failed
                value: card.barValue(card.job)
                waiting: card.asking || card.needsPassword
            }

            RowLayout {
                Layout.fillWidth: true
                visible: !card.many && !card.hasStages && !card.done && !card.failed
                spacing: 8

                UI.Label {
                    Layout.fillWidth: true
                    text: card.leftText(card.job)
                    size: 12.5
                    color: InstallInk.muted
                    font.features: { "tnum": 1 }
                }

                UI.Label {
                    text: card.rightText(card.job)
                    size: 12.5
                    color: InstallInk.muted
                    font.features: { "tnum": 1 }
                }
            }

            // Several installs, one row each.
            ColumnLayout {
                Layout.fillWidth: true
                Layout.topMargin: -8
                visible: card.many
                spacing: 0

                Repeater {
                    model: card.many ? card.jobs : []

                    Item {
                        id: row

                        required property var modelData
                        required property int index

                        Layout.fillWidth: true
                        implicitHeight: rowLine.implicitHeight + 28

                        Rectangle {
                            visible: row.index > 0
                            width: parent.width
                            height: 1
                            color: UI.Style.divider
                        }

                        RowLayout {
                            id: rowLine
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.verticalCenter: parent.verticalCenter
                            spacing: 14

                            AppPicture {
                                Layout.alignment: Qt.AlignVCenter
                                width: 32
                                height: 32
                                implicitWidth: 32
                                implicitHeight: 32
                                iconName: (row.modelData.icon || "").startsWith("/") ? "" : (row.modelData.icon || "")
                                iconSource: (row.modelData.icon || "").startsWith("/") ? row.modelData.icon : ""
                            }

                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 7

                                RowLayout {
                                    Layout.fillWidth: true
                                    spacing: 8

                                    UI.Label {
                                        Layout.fillWidth: true
                                        text: row.modelData.app || ""
                                        size: 13.5
                                        font.weight: UI.Style.weightSemiBold
                                    }

                                    UI.Label {
                                        text: card.rightText(row.modelData)
                                        size: 12.5
                                        color: InstallInk.muted
                                        font.features: { "tnum": 1 }
                                    }
                                }

                                InstallBar {
                                    Layout.fillWidth: true
                                    visible: row.modelData.state !== "failed"
                                    value: card.barValue(row.modelData)
                                    waiting: row.modelData.state === "waiting-input" || row.modelData.state === "waiting-password"
                                }

                                UI.Label {
                                    Layout.fillWidth: true
                                    text: card.leftText(row.modelData)
                                    size: 12.5
                                    color: InstallInk.muted
                                }
                            }
                        }
                    }
                }
            }

            // Show details: the installer's own words, growing in from
            // nothing so the card grows with them.
            Item {
                id: detailsBox
                Layout.fillWidth: true
                readonly property real full: logWell.height + 6 + (answerRow.visible ? answerRow.implicitHeight + 4 : 0)
                Layout.preferredHeight: card.detailsOpen ? full : 0
                Layout.topMargin: card.detailsOpen ? 0 : -8
                Layout.bottomMargin: card.many && card.detailsOpen ? 14 : 0
                visible: Layout.preferredHeight > 0
                clip: true
                Behavior on Layout.preferredHeight {
                    NumberAnimation { duration: UI.Style.motionNormal; easing: UI.Style.easeOut }
                }

                InstallLog {
                    id: logWell
                    y: 6
                    width: parent.width
                    height: card.asking ? 232 : 208
                    text: card.log
                    caret: card.asking
                }

                RowLayout {
                    id: answerRow
                    y: logWell.y + logWell.height + 4
                    width: parent.width
                    visible: card.asking
                    spacing: 8

                    UI.TextField {
                        id: answerField
                        Layout.fillWidth: true
                        placeholderText: qsTr("Type your answer")
                        onAccepted: sendButton.clicked()
                    }

                    UI.Button {
                        id: sendButton
                        kind: "primary"
                        text: qsTr("Send")
                        onClicked: {
                            card.answered(card.jobId, answerField.text);
                            answerField.text = "";
                        }
                    }
                }
            }
        }
    ]

    footerStart: [
        FooterLink {
            visible: !card.detailsOpen && (card.many || card.working || card.failed)
            text: qsTr("Show details")
            onClicked: card.detailsToggled(true)
        },
        FooterLink {
            visible: card.detailsOpen
            text: qsTr("Hide details")
            onClicked: card.detailsToggled(false)
        },
        Item {
            visible: card.detailsOpen
            implicitWidth: 10
        },
        FooterLink {
            visible: card.detailsOpen
            text: qsTr("Copy")
            onClicked: card.copyRequested()
        }
    ]

    buttons: [
        UI.Button {
            visible: card.many || !(card.done || card.failed)
            text: qsTr("Hide")
            onClicked: card.hideRequested()
        },
        UI.Button {
            visible: !card.many && card.asking && !card.detailsOpen
            kind: "primary"
            text: qsTr("Answer")
            onClicked: card.detailsToggled(true)
        },
        UI.Button {
            visible: !card.many && card.needsPassword
            kind: "primary"
            text: qsTr("Enter password")
            onClicked: card.passwordRequested(card.jobId)
        },
        UI.Button {
            visible: !card.many && (card.done || card.failed)
            text: qsTr("Close")
            onClicked: card.closeRequested(card.jobId)
        },
        UI.Button {
            visible: !card.many && card.done && card.canOpen
            kind: "primary"
            text: qsTr("Open")
            onClicked: card.openRequested(card.jobId)
        },
        UI.Button {
            visible: !card.many && card.failed && card.job.retryable === true
            kind: "primary"
            text: qsTr("Try again")
            onClicked: card.retryRequested(card.jobId)
        }
    ]

    Keys.onEscapePressed: {
        if (card.done || card.failed) {
            card.closeRequested(card.jobId);
        } else {
            card.hideRequested();
        }
    }

    // The keyboard only for an answer: the box takes it.
    function takeFocus() {
        if (card.asking && card.detailsOpen) {
            answerField.forceActiveFocus();
        }
    }
}
