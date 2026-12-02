import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// Docked windows: off, windows float as they always have; on, they fill
// the screen side by side in tab rows that can become groups. Both
// switches write kwinrc and load, unload or refresh wildos-shell's KWin
// effect, so they apply at once.
PageScroll {
    id: page

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            UI.SettingRow {
                iconName: "split-right"
                title: qsTr("Docked windows")
                description: qsTr("Drag a window to the edge of the screen or of a docked window to dock it beside them. Docked windows share the screen side by side, in tabs and groups. Windows you don't dock float as usual.")
                status: System.dockedWindows ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: System.dockedWindows
                    Accessible.name: qsTr("Docked windows")
                    onToggled: System.dockedWindows = checked
                }

                below: UI.Label {
                    visible: EdgeWidgets.installed && EdgeWidgets.enabled
                    width: parent ? parent.width : implicitWidth
                    wrapMode: Text.WordWrap
                    text: qsTr("Turning this on also makes windows stop at your edge widgets instead of covering them.")
                    size: 12
                    color: UI.Style.inkMuted
                }
            }

            UI.SettingRow {
                title: qsTr("Gaps between windows")
                description: qsTr("Leave a little of the wallpaper showing between docked windows.")
                enabled: System.dockedWindows
                opacity: enabled ? 1 : 0.5

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: System.dockedGaps
                    Accessible.name: qsTr("Gaps between windows")
                    onToggled: System.dockedGaps = checked
                }
            }

            UI.SettingRow {
                title: qsTr("Step into a group")

                UI.ShortcutKeys {
                    anchors.verticalCenter: parent.verticalCenter
                    keys: ["Super", "Page Down"]
                }
            }

            UI.SettingRow {
                title: qsTr("Step out")

                UI.ShortcutKeys {
                    anchors.verticalCenter: parent.verticalCenter
                    keys: ["Super", "Page Up"]
                }
            }
        }
    }
}
