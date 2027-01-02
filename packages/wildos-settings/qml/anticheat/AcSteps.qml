import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// "What to look for" on a firmware or blue screen step (AcSecureBoot.dc,
// AcSign3.dc): numbered lines of 13.5 px text whose firmware words are bold,
// and a muted note under them.
ColumnLayout {
    id: steps

    property string title
    // Each line as styled text, the words that are on screen in <b>.
    property var lines: []
    property string note

    spacing: 12

    UI.Label {
        Layout.fillWidth: true
        text: steps.title
        size: 14.5
        font.weight: UI.Style.weightSemiBold
        Accessible.role: Accessible.Heading
    }

    ColumnLayout {
        Layout.fillWidth: true
        spacing: 9

        Repeater {
            model: steps.lines

            RowLayout {
                id: line
                required property string modelData
                required property int index
                Layout.fillWidth: true
                spacing: 12

                UI.Label {
                    Layout.preferredWidth: Math.max(16, Math.ceil(implicitWidth))
                    Layout.alignment: Qt.AlignTop
                    text: (line.index + 1) + "."
                    size: 13.5
                    color: UI.Style.inkMuted
                    font.features: { "tnum": 1 }
                }

                UI.Label {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignTop
                    text: line.modelData
                    textFormat: Text.StyledText
                    size: 13.5
                    lineHeight: 1.2
                    wrapMode: Text.Wrap
                    elide: Text.ElideNone
                }
            }
        }
    }

    UI.Label {
        Layout.fillWidth: true
        visible: text.length > 0
        text: steps.note
        size: 12.5
        color: UI.Style.inkMuted
        wrapMode: Text.Wrap
        elide: Text.ElideNone
    }
}
