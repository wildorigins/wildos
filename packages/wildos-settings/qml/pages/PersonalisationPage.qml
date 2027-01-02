import QtQuick
import QtCore
import QtQuick.Dialogs
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// Personalisation, laid out as Personalisation.dc.html: a preview of the
// desktop beside the theme and accent, then the desktop settings. Everything
// applies at once through the same tools Plasma itself uses.
PageScroll {
    id: page

    Component.onCompleted: System.readDesktopWidgets()

    // The words go under the picture when they would be squeezed beside it.
    GridLayout {
        Layout.fillWidth: true
        columns: width >= 320 + 20 + 240 ? 2 : 1
        columnSpacing: 20
        rowSpacing: 16

        DesktopPreview {
            Layout.preferredWidth: 320
            Layout.preferredHeight: 190
            Layout.alignment: Qt.AlignTop
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignTop
            spacing: 16

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8

                UI.Label {
                    text: qsTr("Theme")
                    size: 14
                    font.weight: UI.Style.weightSemiBold
                    Accessible.role: Accessible.Heading
                }

                // Light and Automatic need the light colour scheme installed;
                // without it they are held back with the reason on hover.
                // Automatic switches at sunrise and sunset (wildos-auto-theme).
                // Custom keeps everything as it looks and shows a choice each
                // for the taskbar and for apps, as Windows 11 does.
                GridLayout {
                    Layout.fillWidth: true
                    // Four beside each other only where long names fit too.
                    columns: width >= 624 ? 4 : 2
                    columnSpacing: 8
                    rowSpacing: 8

                    Repeater {
                        model: [
                            // Each theme's page ground, as UI.Style draws it.
                            { name: qsTr("Dark"), scheme: "WildOS", swatch: ["#16181c"] },
                            { name: qsTr("Light"), scheme: "WildOSLight", swatch: ["#eef1f7"] },
                            { name: qsTr("Automatic"), scheme: "", swatch: ["#eef1f7", "#16181c"] },
                            { name: qsTr("Custom"), scheme: "", custom: true, swatch: ["#eef1f7", "#16181c"] }
                        ]

                        Item {
                            id: theme
                            required property var modelData
                            readonly property bool custom: modelData.custom === true
                            readonly property bool automatic: !custom && modelData.scheme.length === 0
                            readonly property bool available: System.hasColourScheme(modelData.scheme || "WildOSLight")
                            readonly property string reason: qsTr("The light theme is not installed on this computer")
                            Layout.fillWidth: true
                            Layout.preferredWidth: 1
                            implicitHeight: card.implicitHeight

                            HoverHandler {
                                id: themeHover
                            }

                            UI.Tooltip {
                                text: theme.reason
                                visible: !theme.available && themeHover.hovered
                            }

                            UI.ChoiceCard {
                                id: card
                                width: parent.width
                                padding: 13
                                radius: 10
                                checkable: false
                                checked: theme.custom ? System.customTheme : theme.automatic ? System.automaticTheme
                                    : !System.automaticTheme && !System.customTheme && (System.colourScheme === theme.modelData.scheme
                                        || (theme.modelData.scheme === "WildOS" && System.colourScheme.length === 0))
                                enabled: theme.available
                                Accessible.name: theme.modelData.name
                                Accessible.description: theme.available ? "" : theme.reason
                                onClicked: theme.custom ? System.setCustomTheme() : theme.automatic ? System.setAutomaticTheme() : System.setColourScheme(theme.modelData.scheme)

                                Row {
                                    spacing: 10

                                    Rectangle {
                                        width: 22
                                        height: 22
                                        radius: 6
                                        clip: true
                                        color: theme.modelData.swatch[0]
                                        border.width: 1
                                        border.color: UI.Style.borderControl

                                        // Half and half, or a bar along the foot
                                        // for Custom.
                                        Rectangle {
                                            visible: theme.modelData.swatch.length > 1
                                            x: theme.custom ? 0 : 11
                                            y: theme.custom ? 15 : 0
                                            width: theme.custom ? 22 : 11
                                            height: theme.custom ? 7 : 22
                                            color: theme.modelData.swatch[1] || "transparent"
                                        }
                                    }

                                    UI.Label {
                                        anchors.verticalCenter: parent.verticalCenter
                                        text: theme.modelData.name
                                        font.weight: card.checked ? UI.Style.weightSemiBold : UI.Style.weightRegular
                                    }
                                }
                            }
                        }
                    }
                }

                Repeater {
                    model: System.customTheme ? [
                        { shell: true, text: qsTr("Taskbar, Start and top bar") },
                        { shell: false, text: qsTr("App windows") }
                    ] : []

                    RowLayout {
                        id: half
                        required property var modelData
                        required property int index
                        Layout.fillWidth: true
                        Layout.topMargin: index === 0 ? 6 : 0
                        spacing: 12

                        UI.Label {
                            Layout.fillWidth: true
                            text: half.modelData.text
                        }

                        UI.ComboBox {
                            Accessible.name: half.modelData.text
                            model: [{ value: "light", text: qsTr("Light") }, { value: "dark", text: qsTr("Dark") }]
                            readonly property bool lightNow: half.modelData.shell ? System.shellTheme === "light" : System.colourScheme === "WildOSLight"
                            currentIndex: lightNow ? 0 : 1
                            onActivated: index => half.modelData.shell ? System.setShellTheme(model[index].value) : System.setAppsTheme(model[index].value)
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8

                UI.Label {
                    text: qsTr("Accent colour")
                    size: 14
                    font.weight: UI.Style.weightSemiBold
                    Accessible.role: Accessible.Heading
                }

                AccentPicker {
                    Layout.leftMargin: 5
                    Layout.topMargin: 5
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("Desktop")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                UI.SettingRow {
                    title: qsTr("Wallpaper")
                    description: System.wallpaperName
                    interactive: true
                    onClicked: Navigator.open("background")

                    UI.Button {
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("Browse photos")
                        onClicked: photoDialog.open()
                    }
                }

                UI.SettingRow {
                    title: qsTr("Change wallpaper automatically")
                    description: System.slideshow && System.slideshowFolder.length > 0
                        ? qsTr("A new photo from %1 every half hour").arg(System.slideshowFolder.split("/").pop())
                        : qsTr("Cycle through a folder of your photos")
                    status: (System.slideshow) ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        id: slideshowToggle
                        anchors.verticalCenter: parent.verticalCenter
                        checked: System.slideshow
                        Accessible.name: qsTr("Change wallpaper automatically")
                        onToggled: {
                            if (checked) {
                                folderDialog.open();
                            } else {
                                System.setSlideshow(false);
                            }
                        }
                    }
                }

                UI.SettingRow {
                    title: qsTr("Desktop icons")
                    description: qsTr("Show or hide This computer, your files and the Recycle Bin")
                    chevron: true
                    onClicked: Navigator.open("desktopicons")
                }

                UI.SettingRow {
                    title: qsTr("Widgets on the desktop")
                    description: qsTr("Add Plasma widgets, like a clock, a calendar or the weather, from the desktop's right-click menu")
                    status: (System.desktopWidgets) ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: System.desktopWidgets
                        Accessible.name: qsTr("Widgets on the desktop")
                        onToggled: System.setDesktopWidgets(checked)
                    }
                }

                UI.SettingRow {
                    title: qsTr("Taskbar layout")
                    description: qsTr("Centred like Windows 11, or left-aligned like Windows 10")

                    UI.ComboBox {
                        anchors.verticalCenter: parent.verticalCenter
                        Accessible.name: qsTr("Taskbar layout")
                        model: [
                            { value: true, text: qsTr("Centred") },
                            { value: false, text: qsTr("Left") }
                        ]
                        readonly property var choice: System.taskbarCentred
                        currentIndex: model ? model.findIndex(o => o.value === choice) : -1
                        onActivated: index => System.setTaskbarCentred(model[index].value)
                    }
                }

                UI.SettingRow {
                    title: qsTr("Taskbar style")
                    description: qsTr("Docked along the screen's edge like Windows, or floating panels")

                    UI.ComboBox {
                        anchors.verticalCenter: parent.verticalCenter
                        Accessible.name: qsTr("Taskbar style")
                        model: [
                            { value: false, text: qsTr("Docked") },
                            { value: true, text: qsTr("Floating") }
                        ]
                        readonly property var choice: System.taskbarFloating
                        currentIndex: model ? model.findIndex(o => o.value === choice) : -1
                        onActivated: index => System.setTaskbarFloating(model[index].value)
                    }
                }

                UI.SettingRow {
                    title: qsTr("Taskbar position")
                    description: qsTr("Along the bottom of the screen like Windows, or upright on the left or right")

                    // The same choices as the Taskbar page and the taskbar's
                    // own menu: Top only for a taskbar already there, so it
                    // can be seen and left.
                    UI.ComboBox {
                        anchors.verticalCenter: parent.verticalCenter
                        Accessible.name: qsTr("Taskbar position")
                        model: [{ value: "bottom", text: qsTr("Bottom") }]
                            .concat(System.taskbarPosition === "top" ? [{ value: "top", text: qsTr("Top") }] : [])
                            .concat([
                                { value: "left", text: qsTr("Left", "taskbar on the left edge of the screen") },
                                { value: "right", text: qsTr("Right", "taskbar on the right edge of the screen") }
                            ])
                        readonly property string choice: System.taskbarPosition
                        currentIndex: model ? model.findIndex(o => o.value === choice) : -1
                        onActivated: index => System.taskbarPosition = model[index].value
                    }
                }

                UI.SettingRow {
                    title: qsTr("Transparency effects")
                    description: qsTr("The frosted glass behind menus and windows")
                    status: (System.transparency) ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: System.transparency
                        Accessible.name: qsTr("Transparency effects")
                        onToggled: System.setTransparency(checked)
                    }
                }

                UI.SettingRow {
                    id: openingRow
                    property bool on: System.config("wildosrc", "Desktop", "OpeningIcon", false)
                    title: qsTr("Show an app's icon while it opens")
                    description: qsTr("In the middle of the screen, for any app that takes a moment. Some of Wild OS's own apps always show it.")
                    status: on ? qsTr("On") : qsTr("Off")

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: openingRow.on
                        Accessible.name: qsTr("Show an app's icon while it opens")
                        onToggled: {
                            System.setConfig("wildosrc", "Desktop", "OpeningIcon", checked);
                            openingRow.on = checked;
                        }
                    }
                }

                UI.SettingRow {
                    title: qsTr("Font")
                    description: qsTr("The font for menus, windows and text in every app")

                    FontButton {
                        anchors.verticalCenter: parent.verticalCenter
                        onClicked: fontPicker.start()
                    }
                }

                UI.SettingRow {
                    title: qsTr("Text size")
                    description: qsTr("Makes text larger across every app")

                    TextSizeBox {
                        anchors.verticalCenter: parent.verticalCenter
                    }
                }
            }
        }
    }

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            Repeater {
                model: ["themes", "background", "colours", "lockscreen", "screensaver", "taskbar", "topbar", "edgewidgets", "fonts"].filter(id => Pages.exists(id))

                UI.SettingRow {
                    required property string modelData
                    readonly property var info: Pages.page(modelData)
                    // Settings' own icons as well as WildOS.UI's (the top
                    // bar's is one of Settings').
                    leading: PathIcon {
                        name: info.icon
                        size: 20
                    }
                    title: info.title
                    description: info.description || ""
                    chevron: true
                    onClicked: Navigator.open(modelData)
                }
            }
        }
    }

    FileDialog {
        id: photoDialog
        title: qsTr("Choose a photo")
        nameFilters: [qsTr("Pictures (*.jpg *.jpeg *.png *.webp)")]
        currentFolder: StandardPaths.writableLocation(StandardPaths.PicturesLocation)
        onAccepted: System.setWallpaper(selectedFile.toString())
    }

    FolderDialog {
        id: folderDialog
        title: qsTr("Choose a folder of photos")
        currentFolder: StandardPaths.writableLocation(StandardPaths.PicturesLocation)
        onAccepted: System.setSlideshow(true, selectedFolder.toString())
        // No folder, no slideshow: the switch goes back to off.
        onRejected: slideshowToggle.checked = Qt.binding(() => System.slideshow)
    }

    FontPickerDialog {
        id: fontPicker
    }
}
