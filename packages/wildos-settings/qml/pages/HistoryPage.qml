import QtQuick
import QtQuick.Layouts
import QtQuick.Dialogs
import QtQuick.Templates as T
import WildOS.Settings
import WildOS.UI as UI

// System > History (SettingsHistory.dc): what happened on this PC, in plain
// words, newest first and grouped by day. The records are settings-history's
// (History), the words HistoryWords'. Details opens HistoryDetailDialog
// (HistoryDetail.dc). Kept 30 days; nothing is sent anywhere.
PageScroll {
    id: page

    property string filter: "all"
    property string period: "week"
    property int limit: 120
    property date now: new Date()

    readonly property var periodStart: period === "today" ? new Date(now.getFullYear(), now.getMonth(), now.getDate())
        : new Date(now.getTime() - (period === "week" ? 7 : 30) * 86400000)
    readonly property string periodWords: period === "today" ? qsTr("today") : period === "week" ? qsTr("this week") : qsTr("in the last 30 days")
    readonly property string periodSpan: period === "today" ? qsTr("today") : period === "week" ? qsTr("in the last 7 days") : qsTr("in the last 30 days")

    readonly property var events: History.events
    readonly property var inPeriod: {
        const from = periodStart;
        return events.filter(e => e.when >= from);
    }
    readonly property int problems: inPeriod.filter(e => HistoryWords.isProblem(e)).length
    // "camera" is the camera and microphone lights' This week link, not one
    // of the filters on the page.
    readonly property var shown: unreadable ? [] : filter === "all" ? inPeriod
        : inPeriod.filter(e => filter === "problems" ? HistoryWords.isProblem(e) : filter === "camera" ? e.kind === "device-use"
            : filter === "screen" ? screenKinds.includes(e.kind) : HistoryWords.group(e) === filter)
    // Sleep and lock: what a person sees as the screen going away.
    readonly property var screenKinds: ["sleep", "lid-on", "saver", "lock", "unlock"]
    readonly property bool waiting: History.loading && events.length === 0
    readonly property bool unreadable: History.problem === "unreadable"

    // [{ label, rows: [{event, words}] }], newest day first.
    readonly property var days: {
        const out = [];
        const list = shown.slice(0, limit);
        for (let i = 0; i < list.length; ++i) {
            const day = Format.day(list[i].when);
            const label = day === "today" ? qsTr("Today") : day === "yesterday" ? qsTr("Yesterday") : day;
            if (out.length === 0 || out[out.length - 1].label !== label) {
                out.push({ label: label, rows: [] });
            }
            out[out.length - 1].rows.push({ event: list[i], words: HistoryWords.describe(list[i]) });
        }
        return out;
    }

    function emptyText() {
        if (page.filter === "problems") {
            return qsTr("No problems %1.").arg(page.periodSpan);
        }
        if (page.filter === "security") {
            return qsTr("Nothing to do with security %1.").arg(page.periodSpan);
        }
        if (page.filter === "updates") {
            return qsTr("No updates or restore points %1.").arg(page.periodSpan);
        }
        if (page.filter === "camera") {
            return qsTr("No app used the camera or microphone %1.").arg(page.periodSpan);
        }
        if (page.filter === "screen") {
            return qsTr("No sleep, screen saver or lock %1.").arg(page.periodSpan);
        }
        if (page.filter === "apps") {
            return qsTr("No apps installed, removed or closed unexpectedly %1.").arg(page.periodSpan);
        }
        return qsTr("Nothing has happened on this PC %1.").arg(page.periodSpan);
    }

    function filterName() {
        return ({ all: qsTr("Everything"), problems: qsTr("Problems"), security: qsTr("Security"), updates: qsTr("Updates"), apps: qsTr("Apps"), screen: qsTr("Sleep and lock"), camera: qsTr("Camera and microphone") })[page.filter];
    }

    function exportText() {
        const head = qsTr("Wild OS history: %1, %2").arg(filterName()).arg(page.periodSpan) + "\n"
            + qsTr("Saved %1 at %2 from Settings > System > History").arg(Format.longDate(new Date())).arg(Format.time(new Date())) + "\n";
        const body = page.shown.map(e => HistoryWords.fullText(e)).join("\n----------------------------------------\n\n");
        return head + "\n" + (body.length > 0 ? body : emptyText() + "\n");
    }

    // wildos-settings --page history-camera, from the lights' This week.
    function takeRequest() {
        if (Navigator.request === "camera-mic") {
            Navigator.request = "";
            page.filter = "camera";
            page.period = "week";
            page.limit = 120;
        }
    }

    Connections {
        target: Navigator
        function onRequestChanged() {
            page.takeRequest();
        }
    }

    Component.onCompleted: {
        takeRequest();
        History.refresh();
    }

    Notice {
        id: notice
        Layout.fillWidth: true
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 14

        // The summary: problems in the period, or that all went well.
        Rectangle {
            id: hero
            readonly property bool worry: page.unreadable || page.problems > 0
            Layout.fillWidth: true
            implicitHeight: heroRow.implicitHeight + 28
            radius: 12
            color: UI.Style.tone(0.05)
            border.width: 1
            border.color: UI.Style.tone(0.07)

            GridLayout {
                id: heroRow
                // The button goes under the words in a narrow window.
                readonly property bool narrow: page.width < 480 * UI.Style.textScale
                columns: narrow ? 2 : 3
                columnSpacing: 18
                rowSpacing: 12
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.leftMargin: 18
                anchors.rightMargin: 18

                Rectangle {
                    Layout.preferredWidth: 46
                    Layout.preferredHeight: 46
                    radius: 23
                    color: Qt.rgba(heroIcon.color.r, heroIcon.color.g, heroIcon.color.b, 0.16)

                    PathIcon {
                        id: heroIcon
                        anchors.centerIn: parent
                        name: hero.worry ? "triangle-alert" : "status-ok"
                        size: 24
                        strokeWidth: 2.1
                        color: hero.worry ? HistoryWords.amber : HistoryWords.green
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 3

                    UI.Label {
                        Layout.fillWidth: true
                        text: page.unreadable ? qsTr("History can't be shown")
                            : page.waiting ? qsTr("Looking at what happened…")
                            : page.problems === 1 ? qsTr("1 thing worth a look %1").arg(page.periodWords)
                            : page.problems > 0 ? qsTr("%1 things worth a look %2").arg(page.problems).arg(page.periodWords)
                            : qsTr("Nothing needs a look %1").arg(page.periodWords)
                        size: 16.5
                        font.weight: UI.Style.weightBold
                        wrapMode: Text.Wrap
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        visible: !page.waiting
                        text: page.unreadable ? qsTr("%1 Restarting the PC usually fixes this.").arg(History.problemDetail)
                            : page.problems > 0 ? qsTr("Everything else went as it should. Choose Problems to see only those.")
                            : qsTr("Everything went as it should.")
                        size: 13
                        color: UI.Style.inkMuted
                        wrapMode: Text.Wrap
                    }
                }

                UI.Button {
                    Layout.column: heroRow.narrow ? 1 : 2
                    Layout.row: heroRow.narrow ? 1 : 0
                    implicitHeight: 32
                    text: qsTr("Report a problem")
                    onClicked: {
                        if (!History.openReport()) {
                            notice.show(qsTr("Report a problem isn't installed"), qsTr("Install it from the Store to send a report."), true);
                        }
                    }
                }
            }
        }

        // The period goes under the filters where they leave it no room: a
        // narrow window, or a language with long words.
        GridLayout {
            id: filters
            Layout.fillWidth: true
            // By the page, as this can't get narrower than three columns need.
            columns: page.width - Metrics.contentLeft - Metrics.contentRight >= filterBar.implicitWidth + periodBox.Layout.preferredWidth + 2 * columnSpacing ? 3 : 1
            columnSpacing: 12
            rowSpacing: 10

            // Scrolls sideways in a window too narrow for it.
            Flickable {
                Layout.fillWidth: true
                Layout.maximumWidth: filterBar.implicitWidth
                Layout.preferredWidth: filterBar.implicitWidth
                Layout.minimumWidth: 0
                implicitHeight: filterBar.implicitHeight
                contentWidth: filterBar.implicitWidth
                interactive: contentWidth > width
                clip: interactive
                boundsBehavior: Flickable.StopAtBounds

                Segmented {
                    id: filterBar
                    enabled: !page.unreadable
                    options: [{ value: "all", text: qsTr("Everything") }, { value: "problems", text: qsTr("Problems") }, { value: "security", text: qsTr("Security") },
                        { value: "updates", text: qsTr("Updates") }, { value: "apps", text: qsTr("Apps") },
                        { value: "screen", text: qsTr("Sleep and lock") }]
                    value: page.filter
                    onPicked: v => {
                        page.filter = v;
                        page.limit = 120;
                    }
                }
            }

            Item {
                visible: filters.columns > 1
                Layout.fillWidth: true
            }

            UI.ComboBox {
                id: periodBox
                Layout.preferredWidth: 150
                enabled: !page.unreadable
                Accessible.name: qsTr("Period")
                model: [{ value: "today", text: qsTr("Today") }, { value: "week", text: qsTr("Last 7 days") }, { value: "month", text: qsTr("Last 30 days") }]
                currentIndex: model.findIndex(o => o.value === page.period)
                onActivated: index => {
                    page.period = model[index].value;
                    page.limit = 120;
                }
            }
        }

        // The latest events could not be gathered, but older ones are here.
        RowLayout {
            Layout.fillWidth: true
            visible: History.problem === "stale"
            spacing: 8

            PathIcon {
                name: "triangle-alert"
                size: 14
                strokeWidth: 2
                color: HistoryWords.amber
            }

            UI.Label {
                Layout.fillWidth: true
                text: qsTr("Some of the latest events may be missing. %1").arg(History.problemDetail)
                size: 12.5
                color: UI.Style.inkMuted
                wrapMode: Text.Wrap
                elide: Text.ElideNone
            }
        }

        Repeater {
            model: page.days

            ColumnLayout {
                id: dayBlock
                required property var modelData
                Layout.fillWidth: true
                spacing: 14

                UI.Label {
                    Layout.fillWidth: true
                    text: dayBlock.modelData.label
                    size: 12.5
                    font.weight: UI.Style.weightBold
                    color: UI.Style.inkSubtle
                    Accessible.role: Accessible.Heading
                }

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: rowsColumn.implicitHeight
                    radius: 12
                    color: UI.Style.tone(0.05)
                    border.width: 1
                    border.color: UI.Style.tone(0.07)
                    clip: true

                    Column {
                        id: rowsColumn
                        width: parent.width

                        Repeater {
                            model: dayBlock.modelData.rows

                            T.AbstractButton {
                                id: eventRow
                                required property var modelData
                                required property int index
                                width: rowsColumn.width
                                height: 54
                                hoverEnabled: true
                                focusPolicy: Qt.StrongFocus
                                Accessible.role: Accessible.Button
                                Accessible.name: qsTr("%1. %2").arg(modelData.words.title).arg(modelData.words.detail)
                                Accessible.description: qsTr("Details")
                                onClicked: details.openFor(modelData.event)

                                background: Rectangle {
                                    color: eventRow.hovered ? UI.Style.tone(0.03) : "transparent"
                                    radius: 12

                                    Rectangle {
                                        visible: eventRow.index > 0
                                        anchors.left: parent.left
                                        anchors.right: parent.right
                                        height: 1
                                        color: UI.Style.tone(0.07)
                                    }

                                    UI.FocusRing {
                                        visible: eventRow.visualFocus
                                        targetRadius: 12
                                    }
                                }

                                contentItem: RowLayout {
                                    spacing: 14

                                    Item {
                                        Layout.leftMargin: 18
                                        // The board's 38px fits a 24-hour clock; "10:42 PM" needs more.
                                        Layout.preferredWidth: Format.twelveHour() ? 60 : 38
                                        Layout.fillHeight: true

                                        UI.Label {
                                            anchors.verticalCenter: parent.verticalCenter
                                            text: Format.time(eventRow.modelData.event.when)
                                            size: 12.5
                                            color: UI.Style.inkMuted
                                            font.features: ({ "tnum": 1 })
                                        }
                                    }

                                    PathIcon {
                                        name: eventRow.modelData.words.icon
                                        size: 19
                                        strokeWidth: 1.9
                                        color: eventRow.modelData.words.tone
                                    }

                                    ColumnLayout {
                                        Layout.fillWidth: true
                                        spacing: 2

                                        UI.Label {
                                            Layout.fillWidth: true
                                            text: eventRow.modelData.words.title
                                            size: 13.5
                                            font.weight: UI.Style.weightMedium
                                        }

                                        UI.Label {
                                            Layout.fillWidth: true
                                            text: eventRow.modelData.words.detail
                                            size: 12.5
                                            color: UI.Style.inkMuted
                                        }
                                    }

                                    UI.LinkButton {
                                        Layout.rightMargin: 18
                                        text: qsTr("Details")
                                        Accessible.name: qsTr("Details of %1").arg(eventRow.modelData.words.title)
                                        onClicked: details.openFor(eventRow.modelData.event)
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }

        // Nothing in the period, or nothing for the filter chosen.
        Rectangle {
            Layout.fillWidth: true
            visible: page.shown.length === 0 && !page.unreadable
            implicitHeight: 54
            radius: 12
            color: UI.Style.tone(0.05)
            border.width: 1
            border.color: UI.Style.tone(0.07)

            UI.Label {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.leftMargin: 18
                anchors.rightMargin: 18
                anchors.verticalCenter: parent.verticalCenter
                text: page.waiting ? qsTr("Looking at what happened…") : page.emptyText()
                size: 13
                color: UI.Style.inkMuted
            }
        }

        UI.LinkButton {
            visible: page.shown.length > page.limit
            text: qsTr("Show %1 more").arg(Math.min(120, page.shown.length - page.limit))
            onClicked: page.limit += 120
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8

            PathIcon {
                name: "lock-round"
                size: 14
                strokeWidth: 2
                color: UI.Style.inkMuted
            }

            UI.Label {
                Layout.fillWidth: true
                text: qsTr("Kept for 30 days, then deleted.")
                size: 12.5
                color: UI.Style.inkMuted
                wrapMode: Text.Wrap
                elide: Text.ElideNone
            }

            UI.LinkButton {
                text: qsTr("Save as a file")
                visible: !page.unreadable
                onClicked: {
                    saveDialog.selectedFile = History.defaultSaveFile();
                    saveDialog.open();
                }
            }
        }
    }

    Timer {
        interval: 60000
        running: page.visible
        repeat: true
        onTriggered: {
            page.now = new Date();
            History.refresh();
        }
    }

    HistoryDetailDialog {
        id: details
        onFailed: message => notice.show(qsTr("Report a problem couldn't open"), message, true)
    }

    FileDialog {
        id: saveDialog
        title: qsTr("Save history as a file")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "txt"
        nameFilters: [qsTr("Text files (*.txt)")]
        onAccepted: {
            if (History.saveTo(selectedFile, page.exportText())) {
                const parts = decodeURIComponent(selectedFile.toString()).split("/");
                notice.show(qsTr("History saved"), page.shown.length === 1 ? qsTr("1 event was saved as %1, in %2.").arg(parts[parts.length - 1]).arg(parts[parts.length - 2])
                    : qsTr("%1 events were saved as %2, in %3.").arg(page.shown.length).arg(parts[parts.length - 1]).arg(parts[parts.length - 2]), false);
            } else {
                notice.show(qsTr("History wasn't saved"), qsTr("That folder can't be written to. Choose another one."), true);
            }
        }
    }
}
