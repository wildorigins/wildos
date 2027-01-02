pragma ComponentBehavior: Bound

import QtCore
import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.Settings
import WildOS.UI as UI

// Themes, laid out as SettingsThemes.dc: the six themes three to a row,
// then the wallpaper and, for a theme that brings it (Overclock) or once the
// person has turned it on, the taskbar underglow and keyboard and mouse
// lighting (UnderglowOptions.dc). A theme sets the wallpaper, light or dark,
// the accent and the glass at once; each can still be changed on its own
// page afterwards.
PageScroll {
    id: page

    readonly property var theme: Themes.currentTheme
    readonly property bool underglowShown: (theme.underglow || false) || Themes.underglow
    readonly property bool custom: Themes.underglowColour === "custom"

    function say(problem: string): void {
        if (problem.length > 0) {
            notice.show(qsTr("Nothing was changed"), problem, true);
        } else {
            notice.hide();
        }
    }

    Component.onCompleted: {
        Themes.refreshRgbDevices();
        const problem = Themes.takeProblem();
        if (problem.length > 0) {
            say(problem);
        }
    }

    Connections {
        target: Themes
        function onFileOpened() {
            page.say(Themes.takeProblem());
        }
    }

    Notice {
        id: notice
    }

    GridLayout {
        Layout.fillWidth: true
        columns: 3
        columnSpacing: 18
        rowSpacing: 16
        Accessible.role: Accessible.Grouping
        Accessible.name: qsTr("Theme")

        Repeater {
            model: Themes.themes

            T.AbstractButton {
                id: card

                required property var modelData
                readonly property bool selected: Themes.current === modelData.id

                Layout.fillWidth: true
                Layout.preferredWidth: 1
                implicitHeight: frame.height + 8 + nameRow.implicitHeight
                padding: 0
                hoverEnabled: true
                focusPolicy: Qt.StrongFocus
                Accessible.role: Accessible.RadioButton
                Accessible.name: modelData.name
                Accessible.description: modelData.description
                Accessible.checked: selected
                onClicked: Themes.apply(modelData.id)
                Keys.onMenuPressed: if (modelData.isMine) page.openMenu(modelData, card, width / 2, frame.height / 2)

                TapHandler {
                    acceptedButtons: Qt.RightButton
                    enabled: card.modelData.isMine
                    onTapped: point => page.openMenu(card.modelData, card, point.position.x, point.position.y)
                }

                UI.Tooltip {
                    text: card.modelData.description
                    visible: card.hovered && card.modelData.description.length > 0
                }

                // Not in the background with the rest: the card takes every
                // click that lands on what is behind it.
                UI.IconButton {
                    id: more
                    visible: card.modelData.isMine
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    width: 24
                    height: 24
                    iconName: "more"
                    tip: qsTr("Options for %1").arg(card.modelData.name)
                    onClicked: page.openMenu(card.modelData, more, 0, height + 4)
                }

                background: Item {
                    Rectangle {
                        id: frame
                        width: parent.width
                        height: Math.round((width - 8) * 124 / 250) + 8
                        radius: UI.Style.radiusMd
                        color: "transparent"
                        border.width: card.selected ? 2 : 1
                        border.color: card.selected ? UI.Style.accent : card.hovered ? UI.Style.borderControl : UI.Style.borderGlass
                        Behavior on border.color {
                            ColorAnimation { duration: UI.Style.hoverDuration }
                        }

                        ThemePreview {
                            anchors.fill: parent
                            anchors.margins: 4
                            theme: card.modelData
                        }

                        UI.FocusRing {
                            visible: card.visualFocus
                            anchors.margins: -3
                            targetRadius: UI.Style.radiusMd + 3
                        }
                    }

                    RowLayout {
                        id: nameRow
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: frame.bottom
                        anchors.topMargin: 8
                        spacing: 8

                        UI.Label {
                            Layout.fillWidth: true
                            text: card.modelData.name
                            textFormat: Text.PlainText
                            elide: Text.ElideRight
                            size: 13
                            font.weight: card.selected ? UI.Style.weightSemiBold : UI.Style.weightMedium
                        }

                        Rectangle {
                            Layout.preferredWidth: 12
                            Layout.preferredHeight: 12
                            radius: 6
                            color: card.modelData.accent
                            border.width: 1
                            border.color: UI.Style.tone(0.20)
                            Accessible.ignored: true
                        }

                        // Room for the options button below.
                        Item {
                            visible: card.modelData.isMine
                            Layout.preferredWidth: 24
                            Layout.preferredHeight: 24
                        }
                    }
                }
            }
        }
    }

    function openMenu(theme: var, item: Item, x: real, y: real): void {
        themeMenu.entries = [
            { text: qsTr("Rename"), icon: "pencil", run: () => nameDialog.ask(theme) },
            { text: qsTr("Share"), icon: "share", run: () => shareDialog.ask(theme) },
            { separator: true },
            { text: qsTr("Delete"), icon: "trash", danger: true, run: () => deleteDialog.ask(theme) }
        ];
        themeMenu.popup(item, x, y);
    }

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            UI.SettingRow {
                title: qsTr("Your own themes")
                description: qsTr("Save how your PC looks now as a theme: wallpaper, light or dark, accent colour, taskbar and underglow. You can share it as a file, and open one somebody shared with you")

                UI.Button {
                    anchors.verticalCenter: parent.verticalCenter
                    size: "small"
                    text: qsTr("Open a theme")
                    onClicked: openDialog.open()
                }
                UI.Button {
                    anchors.verticalCenter: parent.verticalCenter
                    size: "small"
                    text: qsTr("Save this look")
                    onClicked: nameDialog.ask(null)
                }
            }
        }
    }

    UI.Menu {
        id: themeMenu
    }

    UI.Dialog {
        id: nameDialog

        // The theme being renamed; null to save a new one.
        property var theme: null
        readonly property string trimmed: nameField.text.trim()

        function ask(which): void {
            theme = which;
            nameField.text = which ? which.name : Themes.freeName();
            open();
            nameField.selectAll();
            nameField.forceActiveFocus();
        }

        title: theme ? qsTr("Rename") : qsTr("Save this look")

        UI.TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("Theme name")
            maximumLength: 40
            onAccepted: nameButton.clicked()
        }

        buttons: [
            UI.Button {
                id: nameButton
                kind: "primary"
                text: nameDialog.theme ? qsTr("Rename") : qsTr("Save")
                enabled: nameDialog.trimmed.length > 0
                onClicked: {
                    if (!enabled) {
                        return;
                    }
                    const theme = nameDialog.theme;
                    nameDialog.close();
                    page.say(theme ? Themes.rename(theme.id, nameDialog.trimmed) : Themes.saveCurrent(nameDialog.trimmed));
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: nameDialog.close()
            }
        ]
    }

    UI.Dialog {
        id: deleteDialog
        property var theme: ({})
        function ask(which): void {
            theme = which;
            open();
        }
        title: qsTr("Delete %1?").arg(theme.name || "")
        text: qsTr("Your PC keeps looking as it does now.")
        buttons: [
            UI.Button {
                kind: "primary"
                text: qsTr("Delete")
                onClicked: {
                    deleteDialog.close();
                    Themes.remove(deleteDialog.theme.id);
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: deleteDialog.close()
            }
        ]
    }

    FileDialog {
        id: openDialog
        title: qsTr("Open a theme")
        nameFilters: ["Wild OS" + " (*.wildostheme)"]
        currentFolder: StandardPaths.writableLocation(StandardPaths.DownloadLocation)
        onAccepted: page.say(Themes.importFrom(selectedFile))
    }

    FileDialog {
        id: shareDialog
        property var theme: ({})
        function ask(which): void {
            theme = which;
            selectedFile = StandardPaths.writableLocation(StandardPaths.DocumentsLocation) + "/"
                + encodeURIComponent(which.name.replace(/[\/\\:*?"<>|]/g, " ").trim() || "theme") + ".wildostheme";
            open();
        }
        title: qsTr("Share")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "wildostheme"
        nameFilters: ["Wild OS" + " (*.wildostheme)"]
        onAccepted: page.say(Themes.exportTo(theme.id, selectedFile))
    }

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            UI.SettingRow {
                title: qsTr("Wallpaper")
                description: {
                    const more = page.theme.moreWallpaperNames || [];
                    return more.length === 0 ? System.wallpaperName + "."
                        : more.length === 1 ? qsTr("%1. %2 is also included.").arg(System.wallpaperName).arg(more[0])
                        : qsTr("%1. %2 and %3 are also included.").arg(System.wallpaperName).arg(more.slice(0, -1).join(", ")).arg(more[more.length - 1]);
                }

                UI.Button {
                    anchors.verticalCenter: parent.verticalCenter
                    size: "small"
                    text: qsTr("Change")
                    Accessible.name: qsTr("Change wallpaper")
                    onClicked: Navigator.open("background")
                }
            }

            UI.SettingRow {
                visible: page.underglowShown && Themes.rgbDevices > 0
                title: qsTr("Lighting on RGB keyboards and mice")
                description: qsTr("On most gaming keyboards, mice and laptops. Follows the underglow unless Cooler sets an effect")
                status: Themes.lightingRgb ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: Themes.lightingRgb
                    Accessible.name: qsTr("Lighting on RGB keyboards and mice")
                    onToggled: Themes.setLightingRgb(checked)
                }
            }

            UI.SettingRow {
                visible: page.underglowShown
                title: qsTr("Taskbar underglow")
                description: qsTr("A thin line of light along the top of the taskbar")
                status: Themes.underglow ? qsTr("On") : qsTr("Off")

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: Themes.underglow
                    Accessible.name: qsTr("Taskbar underglow")
                    onToggled: Themes.setUnderglow(checked)
                }
            }

            UI.SettingRow {
                visible: page.underglowShown && Themes.underglow
                title: qsTr("Underglow colour and effect")
                description: Themes.rgbDevices > 0 && Themes.lightingRgb
                    ? qsTr("Keyboard and mouse lighting copies these unless Cooler sets an effect")
                    : qsTr("Your accent, a colour of your own, or every colour in turn")

                UI.ComboBox {
                    anchors.verticalCenter: parent.verticalCenter
                    Accessible.name: qsTr("Underglow colour")
                    model: [
                        { value: "accent", text: qsTr("Accent") },
                        { value: "rgb", text: "RGB" },
                        { value: "custom", text: qsTr("Custom") }
                    ]
                    readonly property string choice: Themes.underglowColour
                    currentIndex: model.findIndex(o => o.value === choice)
                    onActivated: index => Themes.setUnderglowColour(model[index].value)
                }

                UI.ComboBox {
                    anchors.verticalCenter: parent.verticalCenter
                    Accessible.name: qsTr("Underglow effect")
                    // RGB flows along the bar; a single colour is steady or
                    // breathes.
                    model: Themes.underglowColour === "rgb"
                        ? [{ value: "flowing", text: qsTr("Flowing") }]
                        : [{ value: "steady", text: qsTr("Steady") }, { value: "breathing", text: qsTr("Breathing") }]
                    readonly property string choice: Themes.underglowEffect
                    currentIndex: model.findIndex(o => o.value === choice)
                    onActivated: index => Themes.setUnderglowEffect(model[index].value)
                }
            }

            UI.SettingRow {
                id: customRow
                visible: page.underglowShown && Themes.underglow && page.custom
                title: qsTr("Custom colour")

                readonly property var swatches: [
                    { colour: "#3dff7a", name: qsTr("Green") },
                    { colour: "#ff2d95", name: qsTr("Pink") },
                    { colour: "#3dd5ff", name: qsTr("Cyan") },
                    { colour: "#ffb03d", name: qsTr("Amber") },
                    { colour: "#c85cff", name: qsTr("Violet") },
                    { colour: "#ffffff", name: qsTr("White") }
                ]

                Row {
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 12
                    Accessible.role: Accessible.Grouping
                    Accessible.name: qsTr("Custom colour")

                    Repeater {
                        model: customRow.swatches

                        UI.Swatch {
                            required property var modelData
                            anchors.verticalCenter: parent.verticalCenter
                            size: 28
                            colour: modelData.colour
                            name: modelData.name
                            selected: Qt.colorEqual(Themes.underglowCustom, modelData.colour)
                            onClicked: Themes.setUnderglowCustom(modelData.colour)
                        }
                    }
                }

                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    leftPadding: 6
                    text: qsTr("Or any colour")
                    size: 12
                    color: UI.Style.inkMuted
                }

                UI.TextField {
                    id: hexField
                    anchors.verticalCenter: parent.verticalCenter
                    width: 124
                    leftPadding: 36
                    placeholderText: "#RRGGBB"
                    maximumLength: 7
                    Accessible.name: qsTr("Underglow colour, as a hex code")
                    validator: RegularExpressionValidator { regularExpression: /#?[0-9A-Fa-f]{0,6}/ }
                    readonly property string normalised: (text.startsWith("#") ? text : "#" + text).toLowerCase()
                    readonly property bool complete: /^#[0-9a-f]{6}$/.test(normalised)
                    error: activeFocus && text.length > 0 && !complete
                    onAccepted: save()
                    // Saving puts the stored colour back in the box, which would
                    // undo a paste from the text menu; the menu holds focus while
                    // it is up.
                    onActiveFocusChanged: {
                        if (!activeFocus && !textMenuOpen) {
                            save();
                        }
                    }
                    onTextMenuFocusLeft: save()
                    function save(): void {
                        if (complete) {
                            Themes.setUnderglowCustom(normalised);
                        }
                        text = Themes.underglowCustom.toString().toUpperCase();
                    }
                    Component.onCompleted: text = Themes.underglowCustom.toString().toUpperCase()

                    Connections {
                        target: Themes
                        function onUnderglowChanged() {
                            if (!hexField.activeFocus) {
                                hexField.text = Themes.underglowCustom.toString().toUpperCase();
                            }
                        }
                    }

                    Rectangle {
                        x: 12
                        anchors.verticalCenter: parent.verticalCenter
                        width: 16
                        height: 16
                        radius: 4
                        color: hexField.complete ? hexField.normalised : Themes.underglowCustom
                        border.width: 1
                        border.color: UI.Style.tone(0.20)
                    }
                }
            }
        }
    }
}
