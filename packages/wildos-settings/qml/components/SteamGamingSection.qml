import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// The kernel's 32-bit layer, which Steam and older games need. A boot
// option (settings-32bit), so a change offers a restart; Strict and
// Maximum keep it off.
// Shown in Privacy and security and on the Gaming page.
ColumnLayout {
    id: section

    // "Compatibility" in Privacy and security; Gaming names it after Steam.
    property string title: qsTr("Compatibility")

    Layout.fillWidth: true
    spacing: 10
    visible: Compat32.available

    RowLayout {
        Layout.fillWidth: true

        SectionTitle {
            Layout.fillWidth: true
            text: section.title
        }

        UI.LinkButton {
            text: qsTr("Learn more")
            Accessible.name: qsTr("Learn more about Steam and 32-bit apps")
            onClicked: Qt.openUrlExternally("https://help.wildos.io/apps/steam-and-32-bit-apps/")
        }
    }

    UI.Card {
        id: compatCard
        Layout.fillWidth: true
        readonly property bool pending: Compat32.enabled !== Compat32.active

        Column {
            width: parent.width

            UI.SettingRow {
                iconName: "games"
                minHeight: 64
                title: qsTr("Steam and 32-bit apps")
                description: Compat32.locked
                    ? qsTr("Off at Strict and Maximum protection, which keep the 32-bit part of the system out.")
                    : Compat32.busy
                    ? (compatToggle.checked ? qsTr("Turning it on. This can take a minute or two…") : qsTr("Turning it off. This can take a minute or two…"))
                    : compatCard.pending
                    ? (Compat32.enabled ? qsTr("Restart to finish turning it on.") : qsTr("Restart to finish turning it off."))
                    : Compat32.enabled
                    ? qsTr("On. Steam, older games and game controllers work, and your protection is a little lower while it is.")
                    : qsTr("Off for security. Steam and many older games are 32-bit and need this on, and it also turns on Steam's game controller support. Turning it on lowers your protection a little and needs a restart.")
                status: Compat32.enabled && !Compat32.locked ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    id: compatToggle
                    anchors.verticalCenter: parent.verticalCenter
                    checked: Compat32.enabled && !Compat32.locked
                    enabled: !Compat32.busy && !Compat32.locked
                    locked: Compat32.locked
                    lockedReason: qsTr("Strict and Maximum protection keep this off")
                    Accessible.name: qsTr("Steam and 32-bit apps")
                    onToggled: {
                        compatError.text = "";
                        Compat32.setEnabled(checked);
                    }
                }
            }

            // MangoHud for Flathub Steam (settings-game-overlay), only
            // while 32-bit apps are on.
            UI.SettingRow {
                visible: Compat32.enabled && !Compat32.locked
                title: qsTr("Show a performance overlay in games")
                description: Compat32.overlayBusy
                    ? (Compat32.overlay ? qsTr("Turning it off…") : qsTr("Downloading the overlay…"))
                    : !Compat32.steamInstalled && !Compat32.overlay
                    ? qsTr("Frame rate, frame time, and processor and graphics load and temperature. Install Steam from the Store first.")
                    : qsTr("Frame rate, frame time, and processor and graphics load and temperature, in Vulkan and Proton games. Left Shift+F12 hides it.")
                status: overlayToggle.checked ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    id: overlayToggle
                    anchors.verticalCenter: parent.verticalCenter
                    checked: Compat32.overlay
                    enabled: !Compat32.overlayBusy && (Compat32.steamInstalled || Compat32.overlay)
                    Accessible.name: qsTr("Show a performance overlay in games")
                    onToggled: {
                        compatError.text = "";
                        Compat32.setOverlay(checked);
                    }
                }
            }

            UI.SettingRow {
                visible: compatCard.pending && !Compat32.locked
                title: qsTr("Restart to apply")
                description: qsTr("Open apps are asked to save first.")

                UI.Button {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Restart now")
                    onClicked: Updates.restart()
                }
            }
        }

        Connections {
            target: Compat32
            // A cancelled password leaves the choice as it was, so the switch goes back to it.
            function onChanged() {
                compatToggle.checked = Compat32.enabled && !Compat32.locked;
                // Stays where it was flipped while the layer downloads.
                if (!Compat32.overlayBusy) {
                    overlayToggle.checked = Compat32.overlay;
                }
            }
            function onFailed(message) { compatError.text = message }
        }
    }

    UI.Label {
        id: compatError
        visible: text.length > 0
        Layout.fillWidth: true
        wrapMode: Text.WordWrap
        size: 13
        color: UI.Style.warning
    }
}
