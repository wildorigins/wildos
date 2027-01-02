import QtQuick
import QtQuick.Templates as T
import WildOS.UI as UI

// A small segmented control, as the firewall boards draw it
// (SettingsFirewall.dc, FirewallAllow.dc, FirewallActivity.dc): a 0.05
// well with a 0.10 edge and 2px inside it, 26px segments with 12px either
// side, the chosen one on a 0.12 fill in semibold, the others muted.
Rectangle {
    id: control

    // [{ value, text }]
    property var options: []
    property var value
    signal picked(var value)

    implicitWidth: row.implicitWidth + 6
    // Thai and Japanese letters need more height than Latin ones.
    readonly property real segmentHeight: {
        let most = 26;
        for (let i = 0; i < segments.count; ++i) {
            most = Math.max(most, Math.ceil(segments.itemAt(i)?.labelHeight ?? 0));
        }
        return most;
    }
    implicitHeight: segmentHeight + 6
    radius: 7
    color: UI.Style.tone(0.05)
    border.width: 1
    border.color: UI.Style.tone(0.10)
    opacity: enabled ? 1 : 0.5

    readonly property int currentIndex: options.findIndex(o => o.value === value)

    UI.SegmentFill {
        id: fill
        parts: segments
        index: control.currentIndex
        radius: 5
        color: UI.Style.tone(0.12)
    }

    Row {
        id: row
        anchors.centerIn: parent

        Repeater {
            id: segments
            model: control.options

            T.AbstractButton {
                id: segment
                required property var modelData
                readonly property bool chosen: control.value === modelData.value

                implicitWidth: label.implicitWidth + 24
                readonly property real labelHeight: label.implicitHeight
                implicitHeight: control.segmentHeight
                hoverEnabled: true
                focusPolicy: Qt.StrongFocus
                Accessible.role: Accessible.RadioButton
                Accessible.name: modelData.text
                Accessible.checked: chosen
                onPressedChanged: fill.under = pressed ? segment : null
                onClicked: {
                    if (!chosen) {
                        control.picked(modelData.value);
                    }
                }

                background: Rectangle {
                    radius: 5
                    color: fill.spot !== segment && segment.hovered && segment.enabled ? UI.Style.tone(0.06) : "transparent"

                    UI.FocusRing {
                        visible: segment.visualFocus
                        targetRadius: 5
                    }
                }

                contentItem: UI.Label {
                    id: label
                    text: segment.modelData.text
                    size: 12.5
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                    font.weight: segment.chosen ? UI.Style.weightSemiBold : UI.Style.weightRegular
                    color: segment.chosen ? UI.Style.ink : UI.Style.inkMuted
                }
            }
        }
    }
}
