pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI

// Where sound plays: the speakers, headphones and screens that are plugged
// in or connected, also those on another profile of a sound card, as
// Settings > Sound lists them. Choosing one makes it the output for
// everything, as the tray button's own menu does.
FocusScope {
    id: page

    required property var quick
    readonly property var audio: quick.audio

    signal back()

    function focusFirst(): void {
        header.backButton.forceActiveFocus(Qt.TabFocusReason);
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 8

        PageHeader {
            id: header
            Layout.fillWidth: true
            title: qsTr("Sound output")
            onBack: page.back()
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: list
                anchors.fill: parent
                anchors.margins: -4
                leftMargin: 4
                rightMargin: 4
                topMargin: 4
                bottomMargin: 4
                clip: true
                spacing: 4
                visible: count > 0
                model: page.audio ? page.audio.outputList : []
                boundsBehavior: Flickable.StopAtBounds
                T.ScrollBar.vertical: UI.ScrollBar {}

                SmoothWheel {
                    view: list
                    rowHeight: 52 + list.spacing
                }

                delegate: ListRow {
                    id: row

                    required property var modelData
                    readonly property var device: modelData.device
                    // PulseAudio's word for the kind of device: "headphone",
                    // "headset", "speaker" and so on, when it knows.
                    readonly property string form: String(device && device.formFactor || "")

                    width: ListView.view.width - 8
                    title: modelData.name
                    active: device !== null && device.default
                    subtitle: active ? qsTr("Current output") : ""
                    icon: Component {
                        UI.Glyph {
                            path: row.form.indexOf("head") === 0 ? Icons.headphones : Icons.speaker + Icons.waveNear + Icons.waveFar
                            color: row.active ? UI.Style.accent : UI.Style.iconInk
                            strokeWidth: 1.9
                        }
                    }

                    onClicked: page.audio.choose(modelData)
                }
            }

            Placeholder {
                anchors.centerIn: parent
                width: Math.min(parent.width - 24, 320)
                visible: !list.visible
                iconPath: Icons.speaker + Icons.muteCross
                heading: qsTr("No sound output")
                explanation: qsTr("Plug in or connect speakers or headphones.")
            }
        }

        // Shrinks to fit rather than widening the page past the flyout.
        UI.LinkButton {
            Layout.fillWidth: true
            Layout.maximumWidth: implicitWidth
            Layout.leftMargin: -4
            text: qsTr("More sound settings")
            onClicked: page.quick.openSettings("sound")
        }
    }
}
