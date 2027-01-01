pragma ComponentBehavior: Bound

import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.wildos.shell as WildOS

// The phone icon on the taskbar and its flyout (the Tray board): there only
// while a phone is linked, with the phone's own screen, its battery, a Ring
// button and what it sent lately. LinkedPhone starts the phone link only once
// a phone is paired.
PlasmoidItem {
    id: phone

    readonly property WildOS.LinkedPhone link: WildOS.LinkedPhone {}
    // Settings > Personalisation > Taskbar can hide the icon while a phone
    // stays linked. Undefined on a taskbar older than that switch, which
    // counts as shown.
    readonly property bool shown: link.paired && WildOS.TaskbarStyle.phoneIcon !== false

    readonly property string summary: !link.paired ? qsTr("No phone linked")
        : !link.reachable ? qsTr("%1, not connected").arg(link.name)
        : link.battery >= 0 ? qsTr("%1, %2% battery").arg(link.name).arg(link.battery)
        : qsTr("%1, connected").arg(link.name)

    // The phone's screen, live: null until it is first asked for.
    readonly property var session: sessionLoader.item
    property bool ownWindow: false

    // Its mouse and keyboard, over Bluetooth. Offered to the phone only while
    // its screen is showing, as a keyboard there hides the phone's own.
    readonly property WildOS.PhoneInput input: WildOS.PhoneInput {
        device: phone.link.canShow ? phone.link.device : ""
        active: phone.settingUp || phone.handingOver || (phone.session !== null && phone.session.state === "showing")
        rotation: phone.session ? phone.session.rotation : 0
        onClip: text => phone.session?.clip(text)
        onUsed: phone.session?.touched()
        onStateChanged: phone.setupMoved()
    }
    property bool settingUp: false
    // Paired just now and waiting for the picture: stays connected meanwhile.
    property bool handingOver: false
    property bool pairFailed: false
    property bool pairStarted: false
    readonly property bool setupCard: link.reachable && link.canShow
        && (settingUp || pairFailed || (input.state === "unpaired" && !Plasmoid.configuration.setupLater && (session === null || session.state === "idle")))

    function setUp(): void {
        pairFailed = false;
        pairStarted = false;
        settingUp = true;
        input.pair();
        expanded = true;
    }

    function cancelSetup(): void {
        settingUp = false;
        pairFailed = false;
    }

    function setupLater(): void {
        Plasmoid.configuration.setupLater = true;
    }

    function setupMoved(): void {
        if (!settingUp) {
            return;
        }
        switch (input.state) {
        case "pairing":
            pairStarted = true;
            break;
        case "code":
            expanded = true;
            break;
        case "unpaired":
            // Where it also starts from.
            if (pairStarted) {
                settingUp = false;
                pairFailed = true;
            }
            break;
        case "failed":
        case "none":
            settingUp = false;
            pairFailed = true;
            break;
        case "ready":
        case "lost":
            if (!session || session.state === "idle") {
                showScreen();
                handingOver = true;
            }
            settingUp = false;
            break;
        }
    }

    Loader {
        id: sessionLoader
        active: false
        source: "ScreenSession.qml"
        onLoaded: {
            item.device = Qt.binding(() => phone.link.device);
            item.watched = Qt.binding(() => phone.expanded || phone.ownWindow);
        }
    }

    Loader {
        active: phone.ownWindow
        sourceComponent: ScreenWindow {
            phone: phone
            visible: true
        }
    }

    Connections {
        target: phone.session
        function onStateChanged(): void {
            if (phone.session.state !== "asking") {
                phone.handingOver = false;
            }
            if (phone.session.state === "idle") {
                phone.ownWindow = false;
            }
        }
    }

    function showScreen(): void {
        sessionLoader.active = true;
        session.ask();
    }

    function stopScreen(): void {
        if (session) {
            session.stop();
        }
    }

    // The window asking is the one in front, which is the one this acts on.
    function keepOnTop(): void {
        run("dbus-send --session --type=method_call --dest=org.kde.kglobalaccel /component/kwin"
            + " org.kde.kglobalaccel.Component.invokeShortcut string:'Window Above Other Windows' >/dev/null 2>&1");
    }

    WildOS.CommandSource {
        id: shell
        onNewData: source => disconnectSource(source)
    }

    property int runCount: 0

    function run(command: string): void {
        runCount += 1;
        shell.connectSource(command + " #" + runCount);
    }

    function quoted(text: string): string {
        return "'" + text.replace(/'/g, "'\\''") + "'";
    }

    function openSettings(): void {
        WildOS.AppLauncher.start(phone.fullRepresentationItem ?? phone, "org.wildos.settings", ["wildos-settings", "--page", "phone"]);
        expanded = false;
    }

    function openFile(path: string): void {
        run("setsid -f xdg-open " + quoted(path) + " >/dev/null 2>&1");
        expanded = false;
    }

    function openDownloads(): void {
        run("setsid -f xdg-open \"$(xdg-user-dir DOWNLOAD)\" >/dev/null 2>&1");
        expanded = false;
    }

    onExpandedChanged: {
        if (expanded) {
            link.refreshRecent();
            input.look();
        }
    }

    Plasmoid.backgroundHints: PlasmaCore.Types.NoBackground
    // On the floating bar it fills its pill's height, so a click above or
    // below the highlight counts too.
    Plasmoid.constraintHints: WildOS.TaskbarStyle.spaced ? Plasmoid.CanFillArea : Plasmoid.NoHint
    Plasmoid.icon: "smartphone"
    Plasmoid.title: qsTr("Phone")
    Plasmoid.status: shown ? PlasmaCore.Types.ActiveStatus : PlasmaCore.Types.HiddenStatus
    toolTipMainText: summary

    preferredRepresentation: compactRepresentation
    compactRepresentation: PhoneButton {
        phone: phone
    }
    fullRepresentation: Flyout {
        phone: phone
    }

    Component.onCompleted: {
        if (Plasmoid.hasOwnProperty("activationTogglesExpanded")) {
            Plasmoid.activationTogglesExpanded = true;
        }
    }
}
