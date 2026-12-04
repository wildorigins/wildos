import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// A long setup's steps (NVIDIA's driver): a green tick for each one done,
// the orbit ring and the step's own sub line for the one under way, and a
// faint dot for those still to come.
ColumnLayout {
    id: list

    property var stages: []
    property string hint

    spacing: 9

    Repeater {
        model: list.stages

        RowLayout {
            id: stage

            required property var modelData
            readonly property string step: modelData.state || "pending"

            Layout.fillWidth: true
            spacing: 10

            Item {
                Layout.alignment: Qt.AlignTop
                implicitWidth: 16
                implicitHeight: 16

                UI.Glyph {
                    visible: stage.step === "done"
                    anchors.fill: parent
                    path: "M5 12.5l4.5 4.5L19 7.5"
                    strokeWidth: 2.2
                    color: InstallInk.done
                }

                UI.Glyph {
                    visible: stage.step === "failed"
                    anchors.fill: parent
                    path: "M7 7l10 10M17 7L7 17"
                    strokeWidth: 2.2
                    color: UI.Style.danger
                }

                StageOrbit {
                    visible: stage.step === "active"
                    anchors.fill: parent
                }

                Rectangle {
                    visible: stage.step === "pending"
                    anchors.centerIn: parent
                    width: 6
                    height: 6
                    radius: 3
                    color: InstallInk.faint
                    opacity: 0.6
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 3

                UI.Label {
                    Layout.fillWidth: true
                    text: stage.modelData.title || ""
                    size: 13
                    lineHeightMode: Text.FixedHeight
                    lineHeight: 16
                    wrapMode: Text.Wrap
                    elide: Text.ElideNone
                    font.weight: stage.step === "active" ? UI.Style.weightSemiBold : UI.Style.weightRegular
                    color: stage.step === "active" ? UI.Style.ink : stage.step === "pending" ? InstallInk.faint : InstallInk.muted
                }

                UI.Label {
                    Layout.fillWidth: true
                    visible: stage.step === "active" && list.hint.length > 0
                    text: list.hint
                    size: 12.5
                    wrapMode: Text.Wrap
                    elide: Text.ElideNone
                    color: InstallInk.muted
                }
            }
        }
    }
}
