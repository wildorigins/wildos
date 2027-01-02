import QtQuick
import QtQuick.Effects
import QtQuick.Layouts
import QtQuick.Templates as T
import QtQuick.Window
import WildOS.Settings
import WildOS.UI as UI

// Personalisation > Top bar, as SettingsTopBar.dc.html (board 4.19). The
// bar is a Plasma panel on each screen holding the org.wildos.topbar widget;
// System makes, moves and removes those panels to match wildosrc [TopBar],
// which the bar itself watches for its size, look and layout.
PageScroll {
    id: page

    readonly property var bar: System.topBar
    readonly property bool each: bar.displays === "each"

    Component.onCompleted: System.readTopBar()

    // The main display's layout, made safe by the bar's own rules (its
    // Defaults.js), so a missing or unreadable one shows the default layout
    // exactly as the bar would.
    readonly property string barFolder: "file:///usr/share/plasma/plasmoids/org.wildos.topbar/contents/ui/bar/"
    readonly property QtObject defaults: {
        try {
            return Qt.createQmlObject('import QtQml; import "' + barFolder + 'Defaults.js" as D; '
                + 'QtObject { function normalise(l, p) { return D.normalise(l, p); } }', page, "TopBarDefaults");
        } catch (e) {
            return null;
        }
    }
    readonly property var layout: {
        let parsed = null;
        try {
            parsed = JSON.parse(String(bar.layout || ""));
        } catch (e) {
            parsed = null;
        }
        return defaults ? defaults.normalise(parsed, System.topBarProjectsFolder()) : parsed;
    }

    // Displays, for a bar on each one in its own place. The main display's
    // place is [TopBar] Position; the others have their own group.
    readonly property var displays: Displays.outputs.filter(o => o.enabled)
    property string chosenDisplay: ""
    readonly property var chosen: displays.find(o => o.name === chosenDisplay) ?? displays.find(o => o.primary) ?? displays[0] ?? null
    readonly property string position: {
        if (!each || !chosen || chosen.primary) {
            return bar.position;
        }
        return (bar.positions || {})[chosen.name] ?? bar.position;
    }
    function setPosition(value) {
        if (!each || !chosen || chosen.primary) {
            System.setTopBar("Position", value);
        } else {
            System.setTopBarScreenPosition(chosen.name, value);
        }
    }
    function displayText(o) {
        const name = o.label.length > 0 ? qsTr("Display %1, %2").arg(o.number).arg(o.label) : qsTr("Display %1").arg(o.number);
        return o.primary ? qsTr("%1 (main display)").arg(name) : name;
    }

    UI.Card {
        Layout.fillWidth: true

        Column {
            width: parent.width

            UI.SettingRow {
                title: qsTr("Show the top bar")
                description: qsTr("A second bar for shortcuts, what is playing and live readings. The taskbar stays as it is.")
                leading: PathIcon {
                    name: "topbar"
                    size: 20
                }

                UI.Toggle {
                    anchors.verticalCenter: parent.verticalCenter
                    checked: page.bar.enabled
                    onToggled: System.setTopBar("Enabled", checked)
                }
            }

            UI.SettingRow {
                title: qsTr("What is on it")
                description: qsTr("Add, remove and move things between the left, middle and right.")
                leading: PathIcon {
                    name: "layout-grid"
                    size: 20
                }

                UI.Button {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Edit the top bar")
                    onClicked: System.editTopBar()
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("Size and position")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                Item {
                    width: parent.width
                    height: sizeColumn.implicitHeight + 30

                    ColumnLayout {
                        id: sizeColumn
                        x: 16
                        y: 14
                        width: parent.width - 32
                        spacing: 12

                        RowLayout {
                            spacing: 16

                            PathIcon {
                                name: "rows-3"
                                size: 20
                            }

                            UI.Label {
                                text: qsTr("Size")
                                size: 14
                            }
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 12
                            Accessible.role: Accessible.Grouping
                            Accessible.name: qsTr("Size")

                            SizeCard {
                                value: "standard"
                                title: qsTr("Standard")
                                caption: qsTr("Names beside icons")
                                barHeight: 32
                            }

                            SizeCard {
                                value: "compact"
                                title: qsTr("Compact")
                                caption: qsTr("Slimmer, icons and numbers only")
                                barHeight: 24
                            }
                        }
                    }
                }

                UI.SettingRow {
                    id: placeRow
                    title: qsTr("Where it sits")
                    description: page.each
                        ? qsTr("Pick a display, then where its bar goes. On the left or right it stands upright and shows icons only.")
                        : qsTr("On the left or right it stands upright and shows icons only.")
                    leading: PathIcon {
                        name: "move"
                        size: 20
                    }

                    Flow {
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 10

                        UI.ComboBox {
                            visible: page.each && page.displays.length > 1
                            width: Math.min(implicitWidth, placeRow.wrapRoom)
                            accessibleName: qsTr("Display")
                            model: page.displays.map(o => ({ value: o.name, text: page.displayText(o) }))
                            currentIndex: page.chosen ? page.displays.indexOf(page.chosen) : -1
                            onActivated: index => page.chosenDisplay = page.displays[index].name
                        }

                        Segmented {
                            Accessible.role: Accessible.Grouping
                            Accessible.name: qsTr("Where it sits")
                            options: [
                                { value: "top", text: qsTr("Top") },
                                { value: "left", text: qsTr("Left") },
                                { value: "right", text: qsTr("Right") }
                            ]
                            value: page.position
                            onPicked: value => page.setPosition(value)
                        }
                    }
                }

                UI.SettingRow {
                    title: qsTr("Hide until the pointer touches the edge")
                    description: qsTr("Windows can then use the full height of the screen.")
                    leading: PathIcon {
                        name: "eye-off-round"
                        size: 20
                    }

                    UI.Toggle {
                        anchors.verticalCenter: parent.verticalCenter
                        checked: page.bar.autoHide
                        onToggled: System.setTopBar("AutoHide", checked)
                    }
                }

                UI.SettingRow {
                    title: qsTr("Other displays")
                    description: qsTr("Each display can have its own bar, in its own place, with its own layout.")
                    leading: PathIcon {
                        name: "monitor-round"
                        size: 20
                    }

                    UI.ComboBox {
                        anchors.verticalCenter: parent.verticalCenter
                        implicitWidth: 220
                        model: [
                            { value: "same", text: qsTr("Same as the main display") },
                            { value: "each", text: qsTr("Each display with its own bar") }
                        ]
                        readonly property string choice: page.bar.displays
                        currentIndex: model.findIndex(o => o.value === choice)
                        onActivated: index => System.setTopBar("Displays", model[index].value)
                    }
                }
            }
        }
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 10

        SectionTitle {
            text: qsTr("Look")
        }

        UI.Card {
            Layout.fillWidth: true

            Column {
                width: parent.width

                UI.SettingRow {
                    title: qsTr("Look")
                    description: qsTr("Glass is see-through and blurred. Clear lets the wallpaper through. Taskbar uses the taskbar's colour.")
                    leading: PathIcon {
                        name: "droplets"
                        size: 20
                    }

                    Segmented {
                        anchors.verticalCenter: parent.verticalCenter
                        Accessible.role: Accessible.Grouping
                        Accessible.name: qsTr("Look")
                        options: [
                            { value: "glass", text: qsTr("Glass") },
                            { value: "clear", text: qsTr("Clear") },
                            { value: "taskbar", text: qsTr("Taskbar") }
                        ]
                        value: page.bar.look
                        onPicked: value => System.setTopBar("Look", value)
                    }
                }
            }
        }
    }

    // One size choice: the wallpaper at the screen's own size with the real
    // bar on it, drawn by the bar's own BarView at true scale with the
    // current items, and the top of a window under it. Picking it applies
    // the size at once.
    component SizeCard: T.AbstractButton {
        id: card

        required property string value
        required property string title
        required property string caption
        required property int barHeight
        readonly property bool chosen: page.bar.size === value

        Layout.fillWidth: true
        Layout.preferredWidth: 1
        implicitHeight: 8 + 84 + 10 + captionRow.implicitHeight + 10
        hoverEnabled: true
        focusPolicy: Qt.StrongFocus
        Accessible.role: Accessible.RadioButton
        Accessible.name: title
        Accessible.description: caption
        Accessible.checked: chosen
        onClicked: {
            if (!chosen) {
                System.setTopBar("Size", value);
            }
        }

        background: Rectangle {
            radius: 12
            color: card.chosen ? Qt.rgba(UI.Style.accent.r, UI.Style.accent.g, UI.Style.accent.b, 0.09)
                : card.hovered ? UI.Style.tone(0.06) : UI.Style.tone(0.03)
            border.width: card.chosen ? 1.5 : 1
            border.color: card.chosen ? UI.Style.accent : UI.Style.tone(0.09)

            UI.FocusRing {
                visible: card.visualFocus
                targetRadius: 12
            }
        }

        contentItem: Item {
            Item {
                id: preview
                x: 8
                y: 8
                width: parent.width - 16
                height: 84
                visible: false
                clip: true

                Rectangle {
                    anchors.fill: parent
                    color: UI.Style.surfaceSunken
                }

                Image {
                    width: Screen.width
                    height: Screen.height
                    source: System.thumbnail(System.wallpaper)
                    fillMode: Image.PreserveAspectCrop
                    sourceSize.width: Screen.width
                    asynchronous: true
                }

                Loader {
                    id: barLoader
                    width: Screen.width
                    height: card.barHeight
                    Component.onCompleted: setSource(page.barFolder + "BarView.qml", {
                        preview: true,
                        live: false,
                        editing: false,
                        edge: "top",
                        host: null,
                        size: card.value,
                        look: page.bar.look,
                        layout: page.layout
                    })

                    Binding {
                        target: barLoader.item
                        when: barLoader.status === Loader.Ready
                        property: "layout"
                        value: page.layout
                    }
                    Binding {
                        target: barLoader.item
                        when: barLoader.status === Loader.Ready
                        property: "look"
                        value: page.bar.look
                    }
                }

                // The top of a window, 14 px under the bar.
                Rectangle {
                    x: 22
                    y: card.barHeight + 14
                    width: 300
                    height: 80
                    radius: 8
                    color: UI.Style.glassWindow
                    border.width: 1
                    border.color: UI.Style.windowEdge
                }
            }

            Rectangle {
                id: previewMask
                anchors.fill: preview
                radius: 8
                visible: false
                layer.enabled: true
            }

            MultiEffect {
                anchors.fill: preview
                source: preview
                maskEnabled: true
                maskSource: previewMask
            }

            RowLayout {
                id: captionRow
                x: 12
                y: preview.y + preview.height + 10
                width: parent.width - 24
                spacing: 10

                UI.RadioButton {
                    checked: card.chosen
                    focusPolicy: Qt.NoFocus
                    Accessible.ignored: true
                    onClicked: card.clicked()
                }

                UI.Label {
                    Layout.fillWidth: !barCaption.visible
                    text: card.title
                    size: 14
                }

                UI.Label {
                    id: barCaption
                    Layout.fillWidth: true
                    visible: captionRow.width > 190 * UI.Style.textScale
                    text: card.caption
                    size: 12.5
                    color: UI.Style.inkAlpha(0.68, 0.52)
                    elide: Text.ElideRight
                }
            }
        }
    }
}
