import QtQuick
import QtQuick.Effects
import QtQuick.Window
import WildOS.Welcome
import WildOS.UI as UI

// The first run: the installer's glass sheet over the wallpaper, dimmed. It
// covers the whole screen so nothing else competes for attention until setup
// is done.
//
// With setupMode it is the first boot setup session (wildos-setup), before
// any account exists, with no way out but finishing: the account is made at
// step 3, and what comes after is saved for it and applied when Finish signs
// in to it. Without, it is the same steps from Make it yours on, for an
// account made later, which apply as they are chosen.
Window {
    id: root

    property bool windowed: false
    property bool setupMode: false
    property int startStep: 1
    property int step: Math.min(startStep, stepIds.length)

    // Windows programs is a last step of its own, only when Windows is on
    // this PC, Windows mode is installed, and the installer has not asked.
    readonly property bool windowsStep: windowsMode.item !== null && windowsMode.item.windowsFound
                                        && !(setupMode && Setup.windowsAsked)
    // Its two pages: 1 asks, 2 has the options.
    property int windowsPage: 1
    // Set up Windows mode was chosen on page 1.
    property bool windowsChosen: false
    property string windowsError

    readonly property var stepIds: (setupMode ? ["region", "wifi", "account"] : [])
        .concat(["home", "files", "privacy"]).concat(windowsStep ? ["windows"] : [])
    readonly property var stepNames: ({
        region: qsTr("Region and time"),
        wifi: qsTr("Wi-Fi"),
        account: qsTr("Your account"),
        home: qsTr("Make it yours"),
        files: qsTr("Your files"),
        privacy: qsTr("Your privacy"),
        windows: qsTr("Windows programs")
    })
    readonly property string stepId: stepIds[step - 1]
    // What was typed on the account page, except passwords, for coming Back.
    property var accountDraft: ({})

    // The time for the drawn taskbar, as the chosen region writes it.
    readonly property var clock: setupMode ? FirstBoot.preview : ({
        time: new Date().toLocaleTimeString(Qt.locale(), Locale.ShortFormat),
        shortDate: new Date().toLocaleDateString(Qt.locale(), Locale.ShortFormat)
    })

    width: 1440
    height: 900
    visible: true
    visibility: windowed ? Window.Windowed : Window.FullScreen
    flags: windowed ? Qt.Window : (Qt.Window | Qt.FramelessWindowHint)
    color: UI.Style.lakeNavy
    title: qsTr("Welcome")

    // Nothing may close the setup session but finishing it: the session
    // ends with this window, and SDDM would only start it again.
    onClosing: close => {
        if (setupMode) {
            close.accepted = false;
        }
    }

    // Wi-Fi has nothing to do on a computer a cable already has online.
    readonly property bool skipWifi: setupMode && FirstBoot.wifi.wiredOnline && FirstBoot.wifi.online

    function next() {
        if (step < stepIds.length) {
            step += setupMode && step === 1 && skipWifi ? 2 : 1;
            windowsPage = 1;
        } else {
            finish();
        }
    }

    // Finish goes to the desktop (board 9.11). Windows mode, if chosen,
    // starts setting up in the background: straight away for an account
    // that already exists, or at the new account's first sign-in, which
    // sends the request saved with its plan.
    function finish() {
        const windows = windowsStep && windowsChosen && windowsMode.item ? windowsMode.item.request() : "";
        if (setupMode) {
            try {
                WindowsImport.release();
                FirstBoot.finish({
                    home: Setup.plan(),
                    privacy: Privacy.plan(),
                    copy: WindowsImport.plan(),
                    windowsMode: windows
                });
            } catch (error) {
                console.warn("Finishing setup failed:", error);
                FirstBoot.fail(qsTr("Wild OS could not finish setting up. Restart the computer to try again."));
            }
        } else {
            if (windows.length > 0) {
                // Straight to the desktop (9.11), while the request is
                // passed on; back only to say why it couldn't start.
                root.visible = false;
                windowsError = windowsMode.item.start();
                if (windowsError.length > 0) {
                    root.visible = true;
                    return;
                }
            }
            Setup.finish();
            Setup.quit();
        }
    }

    function back() {
        if (stepId === "windows" && windowsPage === 2) {
            windowsPage = 1;
        } else if (step > 1) {
            step -= setupMode && step === 3 && skipWifi ? 2 : 1;
            windowsPage = 1;
        }
    }

    // Windows mode's checks start with the welcome, so they are done (and
    // the last step is known to be there or not) by the time it comes.
    Loader {
        id: windowsMode
        source: "steps/WindowsModeProbe.qml"
    }

    // The photo and the dim over it, drawn once and blurred again for the
    // part the sheet covers, the way the artboard's backdrop filter does.
    Item {
        id: backdrop
        anchors.fill: parent

        Image {
            id: photo

            readonly property real scale: implicitWidth > 0 ? Math.max(parent.width / implicitWidth, parent.height / implicitHeight) : 1

            width: implicitWidth * scale
            height: implicitHeight * scale
            x: (parent.width - width) / 2
            // object-position: center 45%
            y: (parent.height - height) * 0.45
            source: Setup.wallpaper
            asynchronous: true
            smooth: true
        }

        // Make it yours changes the desktop behind the sheet too. Before
        // that page there is no taskbar here, as it would not do anything.
        TaskbarPicture {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            leftAligned: Setup.taskbarLayout === Setup.LeftAligned
            floating: Setup.taskbarFloating
            time: root.clock.time
            date: root.clock.shortDate
            opacity: root.step >= root.stepIds.indexOf("home") + 1 ? 1 : 0
            visible: opacity > 0
            Behavior on opacity {
                NumberAnimation { duration: 200 }
            }
        }

        Rectangle {
            anchors.fill: parent
            color: UI.Style.scrim
        }
    }

    Item {
        id: sheetMask
        anchors.fill: parent
        visible: false
        layer.enabled: true

        Rectangle {
            x: sheet.x
            y: sheet.y
            width: sheet.width
            height: sheet.height
            radius: Metrics.radiusSheet
        }
    }

    UI.BoxShadow {
        x: sheet.x
        y: sheet.y
        width: sheet.width
        height: sheet.height
        radius: Metrics.radiusSheet
        surfaceColor: UI.Style.ground
        color: UI.Style.shadowFlyout
        blur: 1.0
        blurMax: 64
        verticalOffset: 40
    }

    MultiEffect {
        anchors.fill: backdrop
        source: backdrop
        blurEnabled: true
        blur: 1.0
        blurMax: 64
        saturation: 0.4
        // Padding would stretch the mask past the sheet's edges.
        autoPaddingEnabled: false
        maskEnabled: true
        maskSource: sheetMask
    }

    Item {
        id: sheet
        width: Math.min(root.width - 32, Metrics.sheetWidth)
        // Grows with larger text, up to the screen, then the step scrolls.
        height: Math.min(root.height - 48, Math.max(Metrics.sheetHeight, stepLoader.item ? stepLoader.item.implicitHeight + 2 : 0, sidebar.implicitHeight + 2))
        anchors.centerIn: parent

        Rectangle {
            anchors.fill: parent
            radius: Metrics.radiusSheet
            color: UI.Style.glassWindowDeep
            border.width: 1
            border.color: UI.Style.borderGlass
        }

        Sidebar {
            id: sidebar
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.margins: 1
            width: Metrics.sidebarWidth
            title: root.setupMode ? qsTr("Set up Wild OS") : qsTr("Welcome")
            steps: root.stepIds.map(id => ({ label: root.stepNames[id] }))
            current: root.step - 1
            canLeave: !root.setupMode
            onLater: Setup.quit()
        }

        Loader {
            id: stepLoader
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.right: parent.right
            anchors.left: sidebar.right
            anchors.margins: 1
            anchors.leftMargin: 0
            focus: true
            // Next slides in from the right and Back from the left, as the
            // Windows setup pages do.
            transform: UI.Reveal {
                item: stepLoader
                key: root.step
                directional: true
                dx: UI.Style.travelMedium
            }
            sourceComponent: ({
                region: regionStep, wifi: wifiStep, account: accountStep, home: homeStep, files: filesStep, privacy: privacyStep,
                windows: root.windowsPage === 1 ? windowsAskStep : windowsOptionsStep
            })[root.stepId]
        }
    }

    Component {
        id: regionStep
        RegionStep {
            onNext: root.next()
        }
    }

    Component {
        id: wifiStep
        WifiStep {
            onNext: root.next()
            onBack: root.back()
        }
    }

    Component {
        id: accountStep
        AccountStep {
            draft: root.accountDraft
            onDrafted: values => root.accountDraft = values
            onNext: root.next()
            onBack: root.back()
        }
    }

    Component {
        id: homeStep
        HomeStep {
            onNext: root.next()
            onBack: root.back()
            canGoBack: root.step > 1
            time: root.clock.time
            date: root.clock.shortDate
        }
    }

    Component {
        id: filesStep
        FilesStep {
            onNext: root.next()
            onBack: root.back()
        }
    }

    Component {
        id: privacyStep
        PrivacyStep {
            // The last step when Windows programs isn't there; its checks are still
            // running if this is reached quickly, and Continue waits for them.
            last: !root.windowsStep && !(windowsMode.item && windowsMode.item.checking)
            waiting: windowsMode.item !== null && windowsMode.item.checking
            onNext: root.next()
            onBack: root.back()
        }
    }

    // Windows programs' pages import Windows mode's module, so they load by URL: a
    // missing module then costs the step, never the welcome.
    Component {
        id: windowsAskStep
        Loader {
            id: askLoader
            source: "steps/WindowsAskStep.qml"
            focus: true

            Connections {
                target: askLoader.item
                function onBack() { root.back(); }
                function onNext() {
                    root.windowsChosen = true;
                    root.windowsPage = 2;
                }
                function onFinished() {
                    root.windowsChosen = false;
                    root.finish();
                }
            }
        }
    }

    Component {
        id: windowsOptionsStep
        Loader {
            id: optionsLoader
            source: "steps/WindowsOptionsStep.qml"
            focus: true
            onLoaded: item.error = Qt.binding(() => root.windowsError)

            Connections {
                target: optionsLoader.item
                function onBack() { root.back(); }
                function onFinished() { root.finish(); }
            }
        }
    }
}
