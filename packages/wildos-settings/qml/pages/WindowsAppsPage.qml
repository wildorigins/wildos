import QtQuick
import QtQuick.Controls.Basic as T
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// Windows apps, laid out as WinAppsSettings.dc.html. Every Windows app runs in
// Windows mode, where they all share one Windows; each opens a page saying
// what it can reach. Apps an early Wild OS ran with Wine, in a sandbox each,
// can't open any more and are listed only so their folders can be removed.
PageScroll {
    id: page

    property var removing: null
    readonly property var windowsModeApps: WindowsMode.state === "ready" ? (WindowsMode.status.apps || []).concat(WindowsMode.status.keptOffline || []) : []

    property string startProblem

    UI.Label {
        Layout.fillWidth: true
        Layout.maximumWidth: 720
        text: qsTr("Windows apps run in Windows mode, a copy of Windows kept apart from the rest of this PC. They all share the folders and devices you allow there. Choose an app to stop it going online.")
        size: 14
        lineHeightMode: Text.FixedHeight
        lineHeight: 22 * UI.Style.textScale
        color: UI.Style.inkStatus
        wrapMode: Text.Wrap
        elide: Text.ElideNone
    }

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            UI.SettingRow {
                title: qsTr("Windows app support")
                description: WindowsApps.installed
                    ? qsTr("Opens Windows programs and installers. Apps already in Windows mode still open when this is off.")
                    : qsTr("The part of Wild OS that runs Windows apps is not installed on this computer yet.")
                enabled: WindowsApps.installed
                status: (WindowsApps.installed && WindowsApps.enabled) ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: WindowsApps.installed && WindowsApps.enabled
                    Accessible.name: qsTr("Windows app support")
                    onToggled: WindowsApps.setEnabled(checked)
                }
            }

            UI.SettingRow {
                visible: WindowsMode.state === "ready"
                title: qsTr("What a new Windows app can reach")
                description: qsTr("The internet, and the folders and devices you share with Windows mode")
                chevron: true
                onClicked: Navigator.openSetting("windowsmode", "Folders Windows apps can see")
            }

            UI.SettingRow {
                readonly property var apps: WindowsMode.status.apps || []
                readonly property int hiddenCount: apps.filter(a => a.inStart === false).length
                visible: WindowsMode.state === "ready" && apps.length > 0
                title: qsTr("Show in Start menu")
                description: hiddenCount === 0 ? qsTr("All your Windows apps")
                    : qsTr("%1 of %2 Windows apps").arg(apps.length - hiddenCount).arg(apps.length)
                chevron: true
                onClicked: startDialog.open()
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("When a Windows app won't run")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                // Windows mode, the background Windows VM, has a page of
                // its own (WinModeSettings.dc).
                UI.SettingRow {
                    title: qsTr("Windows mode")
                    description: WindowsMode.state === "ready" ? qsTr("Set up. Office and other Windows programs open in their own windows.")
                        : WindowsMode.state === "setup" ? qsTr("Setting up in the background")
                        : qsTr("Runs the hardest apps in a real copy of Windows, using the licence built into this PC")
                    chevron: true
                    onClicked: Navigator.open("windowsmode")
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("Installed Windows apps")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                Repeater {
                    model: WindowsApps.apps

                    UI.SettingRow {
                        id: app
                        required property var modelData
                        minHeight: 68
                        iconTile: true
                        iconName: "windowsapps"
                        themeIcon: modelData.icon
                        title: modelData.title
                        description: qsTr("From an earlier Wild OS. It can't open any more, but its files are kept until you uninstall it.")

                        UI.Button {
                            anchors.verticalCenter: parent.verticalCenter
                            text: qsTr("Uninstall")
                            onClicked: {
                                page.removing = app.modelData;
                                appDialog.open();
                            }
                        }
                    }
                }

                // Apps installed inside Windows mode, as its Start menu lists
                // them, then blocked ones that have gone from it.
                Repeater {
                    model: page.windowsModeApps

                    UI.SettingRow {
                        id: modeApp
                        required property var modelData
                        readonly property var access: WindowsMode.internetAccess(modelData)
                        minHeight: 68
                        iconTile: true
                        iconName: "windowsapps"
                        themeIcon: modelData.icon || ""
                        title: modelData.name
                        description: modelData.icon ? qsTr("Runs in Windows mode") : qsTr("No longer installed. It stays offline if you install it again.")
                        // The one or two words always fit beside the name, and
                        // wrapping them made the row measure itself in a circle.
                        wrapBelow: 0
                        status: access.status
                        statusColor: access.warning ? UI.Style.warning : UI.Style.inkMuted
                        chevron: true
                        onClicked: {
                            Navigator.subject = modeApp.modelData.id;
                            Navigator.open("windowsapp");
                        }
                    }
                }

                UI.SettingRow {
                    visible: WindowsApps.apps.length === 0 && page.windowsModeApps.length === 0
                    title: qsTr("No Windows apps yet")
                    description: WindowsApps.installed
                        ? qsTr("Open a Windows installer, an .exe or .msi file, and Wild OS offers to set it up here.")
                        : qsTr("Once Windows app support is installed, apps you set up appear here.")
                }
            }
        }
    }

    UI.Dialog {
        id: startDialog
        title: qsTr("Show in Start menu")
        text: qsTr("An app you turn off stays installed and still opens its files.")
        onOpened: page.startProblem = ""

        ListView {
            id: startList
            Layout.fillWidth: true
            Layout.preferredHeight: Math.min(contentHeight, 400)
            clip: true
            boundsBehavior: Flickable.StopAtBounds
            // A count, so a switch doesn't send the list back to the top.
            model: startDialog.visible ? (WindowsMode.status.apps || []).length : 0
            T.ScrollBar.vertical: UI.ScrollBar {}

            delegate: UI.SettingRow {
                id: startRow
                required property int index
                readonly property var app: (WindowsMode.status.apps || [])[index] || ({})
                width: startList.width
                iconTile: true
                iconName: "windowsapps"
                themeIcon: app.icon || ""
                title: app.name || ""

                UI.Toggle {
                    id: startToggle
                    anchors.verticalCenter: parent.verticalCenter
                    checked: startRow.app.inStart !== false
                    Accessible.name: startRow.title
                    onToggled: {
                        const failed = WindowsMode.setOption("inStart", JSON.stringify({ app: startRow.app.id, on: checked })).length > 0;
                        page.startProblem = failed ? qsTr("Something went wrong. Nothing was changed.") : "";
                        if (failed) {
                            follow();
                        }
                    }

                    function follow() {
                        checked = Qt.binding(() => startRow.app.inStart !== false);
                    }

                    // The switch shows what the service has, not only what was asked.
                    Connections {
                        target: WindowsMode
                        function onStatusChanged() {
                            startToggle.follow();
                        }
                    }
                }
            }
        }

        UI.Label {
            Layout.fillWidth: true
            visible: text.length > 0
            text: page.startProblem
            color: UI.Style.warning
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }

        buttons: [
            UI.Button {
                kind: "primary"
                text: qsTr("Done")
                onClicked: startDialog.close()
            }
        ]
    }

    UI.Dialog {
        id: appDialog
        title: page.removing ? qsTr("Uninstall %1?").arg(page.removing.title) : ""
        text: qsTr("Uninstalling removes the app and everything saved inside its sandbox. Files it saved to your Documents stay where they are. You can bring it back from the Recycle Bin.")
        buttons: [
            UI.Button {
                text: qsTr("Uninstall")
                kind: "primary"
                onClicked: {
                    WindowsApps.uninstall(page.removing.name);
                    appDialog.close();
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: appDialog.close()
            }
        ]
    }
}
