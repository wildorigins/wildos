import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// Any colour: a square of shades (saturation across, brightness down) for
// the hue picked on the strip under it, with the colour also typed as a hex
// code or as red, green and blue from 0 to 255. Nothing is applied until
// the main button is pressed, as every app redraws when the accent changes.
UI.Dialog {
    id: dialog

    property color initial: "#8fb4ff"
    property string applyText: qsTr("Use this colour")
    signal picked(color colour)

    // The colour is kept as hue, saturation and value, so dragging to
    // black or white keeps the hue that was there.
    property real hue: 0
    property real sat: 0
    property real val: 1
    readonly property color colour: Qt.hsva(hue, sat, val, 1)

    function show(start: color): void {
        initial = start;
        setColour(start);
        open();
    }

    function setColour(c: color): void {
        if (c.hsvHue >= 0) {
            hue = c.hsvHue;
        }
        sat = c.hsvSaturation;
        val = c.hsvValue;
    }

    function hex(c: color): string {
        return c.toString().toUpperCase();
    }

    title: qsTr("Choose a colour")
    buttons: [
        UI.Button {
            text: dialog.applyText
            kind: "primary"
            onClicked: {
                dialog.picked(dialog.colour);
                dialog.close();
            }
        },
        UI.Button {
            text: qsTr("Cancel")
            onClicked: dialog.close()
        }
    ]

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 14

        Item {
            id: field
            Layout.fillWidth: true
            Layout.preferredHeight: 170

            Rectangle {
                id: shades
                anchors.fill: parent
                radius: 8
                color: Qt.hsva(dialog.hue, 1, 1, 1)

                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0; color: "#ffffffff" }
                        GradientStop { position: 1; color: "#00ffffff" }
                    }
                }
                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    gradient: Gradient {
                        GradientStop { position: 0; color: "#00000000" }
                        GradientStop { position: 1; color: "#ff000000" }
                    }
                }
                Rectangle {
                    anchors.fill: parent
                    radius: parent.radius
                    color: "transparent"
                    border.width: 1
                    border.color: UI.Style.tone(0.16)
                }
            }

            Rectangle {
                x: dialog.sat * field.width - width / 2
                y: (1 - dialog.val) * field.height - height / 2
                width: 18
                height: 18
                radius: 9
                color: dialog.colour
                border.width: 2
                border.color: "#ffffff"

                Rectangle {
                    anchors.fill: parent
                    anchors.margins: -1
                    radius: width / 2
                    color: "transparent"
                    border.width: 1
                    border.color: Qt.rgba(0, 0, 0, 0.35)
                }
            }

            MouseArea {
                anchors.fill: parent
                preventStealing: true
                cursorShape: Qt.CrossCursor
                function pick(mouse): void {
                    dialog.sat = Math.max(0, Math.min(1, mouse.x / width));
                    dialog.val = 1 - Math.max(0, Math.min(1, mouse.y / height));
                }
                onPressed: mouse => pick(mouse)
                onPositionChanged: mouse => pick(mouse)
            }

            Accessible.role: Accessible.Graphic
            Accessible.name: qsTr("Shade")
        }

        Item {
            id: strip
            Layout.fillWidth: true
            Layout.preferredHeight: 18

            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: parent.width
                height: 12
                radius: 6
                gradient: Gradient {
                    orientation: Gradient.Horizontal
                    GradientStop { position: 0 / 6; color: "#ff0000" }
                    GradientStop { position: 1 / 6; color: "#ffff00" }
                    GradientStop { position: 2 / 6; color: "#00ff00" }
                    GradientStop { position: 3 / 6; color: "#00ffff" }
                    GradientStop { position: 4 / 6; color: "#0000ff" }
                    GradientStop { position: 5 / 6; color: "#ff00ff" }
                    GradientStop { position: 6 / 6; color: "#ff0000" }
                }
            }

            Rectangle {
                x: dialog.hue * strip.width - width / 2
                anchors.verticalCenter: parent.verticalCenter
                width: 18
                height: 18
                radius: 9
                color: Qt.hsva(dialog.hue, 1, 1, 1)
                border.width: 2
                border.color: "#ffffff"
            }

            MouseArea {
                anchors.fill: parent
                anchors.topMargin: -4
                anchors.bottomMargin: -4
                preventStealing: true
                function pick(mouse): void {
                    dialog.hue = Math.max(0, Math.min(0.9999, mouse.x / width));
                }
                onPressed: mouse => pick(mouse)
                onPositionChanged: mouse => pick(mouse)
            }

            Accessible.role: Accessible.Slider
            Accessible.name: qsTr("Hue")
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            // Before and after, side by side.
            Row {
                Layout.alignment: Qt.AlignVCenter
                Rectangle {
                    width: 22
                    height: 36
                    topLeftRadius: 8
                    bottomLeftRadius: 8
                    color: dialog.initial
                }
                Rectangle {
                    width: 22
                    height: 36
                    topRightRadius: 8
                    bottomRightRadius: 8
                    color: dialog.colour
                }
            }

            UI.TextField {
                id: hexField
                Layout.preferredWidth: 104
                placeholderText: "#RRGGBB"
                maximumLength: 7
                Accessible.name: qsTr("Hex code")
                validator: RegularExpressionValidator { regularExpression: /#?[0-9A-Fa-f]{0,6}/ }
                readonly property string normalised: (text.startsWith("#") ? text : "#" + text).toLowerCase()
                readonly property bool complete: /^#[0-9a-f]{6}$/.test(normalised)
                error: activeFocus && text.length > 0 && !complete
                onTextEdited: if (complete) dialog.setColour(normalised)
                onEditingFinished: text = dialog.hex(dialog.colour)
            }

            Repeater {
                model: [
                    { label: qsTr("R"), name: qsTr("Red"), part: "r" },
                    { label: qsTr("G"), name: qsTr("Green"), part: "g" },
                    { label: qsTr("B"), name: qsTr("Blue"), part: "b" }
                ]

                RowLayout {
                    id: channel
                    required property var modelData
                    spacing: 4

                    UI.Label {
                        text: channel.modelData.label
                        color: UI.Style.inkMuted
                    }

                    UI.TextField {
                        id: number
                        Layout.preferredWidth: 52
                        maximumLength: 3
                        Accessible.name: channel.modelData.name
                        validator: IntValidator { bottom: 0; top: 255 }
                        readonly property int value: Math.round(dialog.colour[channel.modelData.part] * 255)
                        onTextEdited: {
                            const n = parseInt(text, 10);
                            if (isNaN(n) || n < 0 || n > 255) {
                                return;
                            }
                            const c = dialog.colour;
                            const parts = { r: c.r, g: c.g, b: c.b };
                            parts[channel.modelData.part] = n / 255;
                            dialog.setColour(Qt.rgba(parts.r, parts.g, parts.b, 1));
                        }
                        onEditingFinished: text = String(value)
                        onValueChanged: if (!activeFocus) text = String(value)
                        Component.onCompleted: text = String(value)
                    }
                }
            }
        }
    }

    // The boxes follow the square and the strip, except the one being typed in.
    onColourChanged: {
        if (!hexField.activeFocus) {
            hexField.text = hex(colour);
        }
    }
}
