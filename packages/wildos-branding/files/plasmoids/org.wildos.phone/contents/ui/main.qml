pragma ComponentBehavior: Bound

import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.wildos.shell as WildOS

// The phone icon on the taskbar and its flyout (the Tray board): there only
// while a phone is linked, with its battery, a Ring button and the files it
// sent lately. LinkedPhone starts the phone link only once a phone is paired.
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
        return "'" + text.replace(/'/g, "'\''") + "'";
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
