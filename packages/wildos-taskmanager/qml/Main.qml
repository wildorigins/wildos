import QtQuick
import QtQuick.Layouts
import WildOS.TaskManager
import WildOS.UI as UI

// The Task Manager window as TaskManager.dc.html draws it: one glass sheet,
// 1140 by 690, with a 46px title bar (icon, "Task Manager", the search box
// in the middle, window buttons), the page list on the left and the page
// on the right under its own 54px header. KWin's snap layouts find the
// maximise button by the app id org.wildos.taskmanager (46px bar).
UI.AppWindow {
    id: window

    required property string requestedPage
    // From --show: a topic in Help's showme.json to point at.
    property string requestedTopic: ""
    property string currentPage: ""
    readonly property var pages: [
        { id: "processes", title: qsTr("Processes"), icon: "processes" },
        { id: "performance", title: qsTr("Performance"), icon: "performance" },
        { id: "startup", title: qsTr("Startup apps"), icon: "startup-apps" },
        { id: "windowsapps", title: qsTr("Windows apps"), icon: "monitor" },
        { id: "services", title: qsTr("Services"), icon: "services" }
    ]
    readonly property var placeholders: ({
        processes: qsTr("Search for a name or process"),
        performance: qsTr("Search for a name or process"),
        startup: qsTr("Search for an app"),
        windowsapps: qsTr("Search for an app"),
        services: qsTr("Search for a service"),
        settings: qsTr("Search for a name or process")
    })

    width: 1140
    height: 690
    minimumWidth: 500
    minimumHeight: 520
    visible: true
    title: qsTr("Task Manager")
    deep: true

    // "performance/<resource>" opens Performance on that resource ("cpu",
    // "memory", "gpu"...), as the top bar's readings ask for.
    property string performanceResource: ""

    // Under 900px the page list folds to its icons, as Windows' Task
    // Manager does, so the window fits half a small screen. The menu
    // button opens it over the page. In a wider window the same button folds
    // and unfolds it, and it stays that way next time.
    readonly property bool tooNarrow: width < 900
    readonly property bool navCompact: tooNarrow || Prefs.navFolded
    property bool navOpen: false
    onNavCompactChanged: navOpen = false

    function showPage(id) {
        const parts = String(id).split("/");
        const known = pages.some(p => p.id === parts[0]) || parts[0] === "settings";
        if (known && parts[0] === "performance" && parts.length > 1
                && (["cpu", "memory", "gpu", "network", "disk-system"].includes(parts[1]) || SystemStats.resourceIds.indexOf(parts[1]) >= 0)) {
            performanceResource = parts[1];
            if (performanceLoader.item) {
                performanceLoader.item.current = parts[1];
            }
        }
        currentPage = known ? parts[0] : "processes";
        navOpen = false;
        searchField.text = "";
    }

    function showTopic(topic) {
        showMe.start(topic);
    }

    function toast(message) {
        if (message && message.length > 0) {
            toastItem.show(message);
        }
    }

    Component.onCompleted: {
        const column = Prefs.sortColumn("processes", "name");
        if (["name", "status", "cpu", "memory", "disk", "network"].includes(column)) {
            // Read before the column is set: setting it saves the sort, with
            // the direction as it stands, over the one saved last time.
            const descending = Prefs.sortDescending("processes");
            Processes.sortColumn = column;
            Processes.sortDescending = descending;
        }
        showPage(requestedPage.length > 0 ? requestedPage : Prefs.startPage);
        showTopic(requestedTopic);
    }

    Connections {
        target: Processes
        function onSortChanged() {
            Prefs.setSort("processes", Processes.sortColumn, Processes.sortDescending);
        }
    }

    // The numbers update at the speed chosen in Task Manager's settings;
    // "Paused" stops both the list and the graphs, as in Windows.
    Binding {
        target: SystemStats
        property: "interval"
        value: Prefs.updateInterval
    }
    Binding {
        target: SystemStats
        property: "paused"
        value: Prefs.updateSpeed === "paused"
    }
    Binding {
        target: Processes
        property: "paused"
        value: Prefs.updateSpeed === "paused"
    }
    Binding {
        target: Processes
        property: "showSystem"
        value: Prefs.showSystem
    }
    Binding {
        target: Processes
        property: "search"
        value: window.currentPage === "processes" ? searchField.text : ""
    }
    Binding {
        target: Services
        property: "search"
        value: window.currentPage === "services" ? searchField.text : ""
    }
    Binding {
        target: Services
        property: "active"
        value: window.currentPage === "services" && window.active
    }

    Shortcut {
        sequences: [StandardKey.Find, "Ctrl+E"]
        onActivated: searchField.forceActiveFocus()
    }

    Shortcut {
        sequence: "F5"
        onActivated: {
            Services.reload();
            StartupApps.reload();
        }
    }

    UI.TitleBar {
        id: titleBar
        width: parent.width
        height: 46
        frame: window.frame
        buttons.buttonHeight: 46

        Row {
            id: titleRow
            x: -2
            height: parent.height
            spacing: 12

            UI.ThemeIcon {
                anchors.verticalCenter: parent.verticalCenter
                width: 18
                height: 18
                name: "org.wildos.taskmanager"
            }

            UI.Label {
                anchors.verticalCenter: parent.verticalCenter
                // The search box needs the room more in a narrow window.
                visible: !searchField.visible || titleBar.width - implicitWidth > 330 * UI.Style.textScale
                text: qsTr("Task Manager")
                font.weight: UI.Style.weightMedium
                color: window.active ? UI.Style.ink : UI.Style.inkMuted
            }
        }

        UI.SearchField {
            id: searchField
            // Centred in the space between the title and the window
            // buttons, as the artboard's two equal spacers put it.
            x: Math.round(Math.max(titleRow.x + titleRow.width + 16, (114 + parent.width - width) / 2))
            width: Math.min(320, parent.width - titleRow.x - titleRow.width - 32)
            height: 30
            anchors.verticalCenter: parent.verticalCenter
            pill: true
            iconSize: 14
            iconInset: 12
            leftPadding: 34
            font.pixelSize: UI.Style.px(12)
            visible: window.currentPage !== "performance" && window.currentPage !== "settings"
            placeholderText: window.placeholders[window.currentPage] || ""
            onEscapePressed: window.contentItem.forceActiveFocus()
        }
    }

    Rectangle {
        y: titleBar.height
        width: parent.width
        height: 1
        color: UI.Style.divider
    }

    Item {
        id: body
        y: titleBar.height + 1
        width: parent.width
        height: parent.height - y

        Item {
            id: pane
            readonly property bool expanded: !window.navCompact || window.navOpen
            width: expanded ? 230 : 60
            height: parent.height
            z: 2

            NavSheet {
                visible: window.navOpen
                anchors.fill: parent
                maximised: window.maximised
            }

            UI.IconButton {
                id: menuButton
                x: 10
                y: 12
                width: 40
                height: 38
                iconName: "list"
                tip: pane.expanded ? qsTr("Close navigation") : qsTr("Open navigation")
                onClicked: {
                    if (window.tooNarrow) {
                        window.navOpen = !window.navOpen;
                    } else {
                        Prefs.navFolded = !Prefs.navFolded;
                    }
                }
            }

            Column {
                id: nav
                x: 10
                y: menuButton.y + menuButton.height + 6
                width: parent.width - 20
                spacing: 2

                Repeater {
                    model: window.pages

                    NavItem {
                        required property var modelData
                        width: nav.width
                        text: modelData.title
                        iconName: modelData.icon
                        compact: !pane.expanded
                        current: window.currentPage === modelData.id
                        onClicked: window.showPage(modelData.id)
                    }
                }
            }

            NavItem {
                x: 10
                y: parent.height - height - 12
                width: nav.width
                text: qsTr("Settings")
                iconName: "options"
                compact: !pane.expanded
                current: window.currentPage === "settings"
                onClicked: window.showPage("settings")
            }
        }

        // Clicking the page closes the list opened over it.
        MouseArea {
            visible: window.navOpen
            anchors.fill: parent
            z: 1
            onClicked: window.navOpen = false
        }

        Shortcut {
            enabled: window.navOpen
            sequence: "Escape"
            onActivated: window.navOpen = false
        }

        Rectangle {
            x: content.x - 1
            width: 1
            height: parent.height
            color: UI.Style.divider
        }

        Item {
            id: content
            x: window.navCompact ? 61 : 231
            width: parent.width - x
            height: parent.height
            clip: true
            // Each page rises a little as it fades in, as Windows Task
            // Manager does.
            transform: UI.Reveal {
                item: content
                key: window.currentPage
                dy: UI.Style.travelMedium
            }

            Loader {
                id: processesLoader
                anchors.fill: parent
                active: window.currentPage === "processes"
                visible: active
                sourceComponent: ProcessesPage {
                    onMessage: text => window.toast(text)
                    onRunTask: runDialog.open()
                }
            }

            Loader {
                id: performanceLoader
                anchors.fill: parent
                active: window.currentPage === "performance"
                visible: active
                sourceComponent: PerformancePage {
                    current: window.performanceResource.length > 0 ? window.performanceResource : "cpu"
                    onMessage: text => window.toast(text)
                    onRunTask: runDialog.open()
                }
            }

            Loader {
                anchors.fill: parent
                active: window.currentPage === "startup"
                visible: active
                sourceComponent: StartupPage {
                    search: searchField.text
                }
            }

            Loader {
                anchors.fill: parent
                active: window.currentPage === "windowsapps"
                visible: active
                sourceComponent: WindowsAppsPage {
                    search: searchField.text
                }
            }

            Loader {
                anchors.fill: parent
                active: window.currentPage === "services"
                visible: active
                sourceComponent: ServicesPage {
                    onMessage: text => window.toast(text)
                }
            }

            Loader {
                anchors.fill: parent
                active: window.currentPage === "settings"
                visible: active
                sourceComponent: SettingsPage {}
            }
        }
    }

    UI.Toast {
        id: toastItem
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.horizontalCenterOffset: content.x / 2
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 24
    }

    RunDialog {
        id: runDialog
    }

    UI.ShowMe {
        id: showMe
        anchors.fill: parent
        targets: ({
            "end-task": () => {
                if (window.currentPage !== "processes") {
                    window.showPage("processes");
                }
                return processesLoader.item ? processesLoader.item.endButton : null;
            }
        })
    }
}
