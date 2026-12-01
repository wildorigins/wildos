import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// A one-line notice inside an Anti-cheat step (AcSecureBoot.dc): amber for
// "do this first", accent for something worth knowing, green when a step
// went through. Its first words can be bold, and a link can sit at the end.
Rectangle {
    id: notice

    // warning, info, success
    property string tone: "info"
    property string iconName: tone === "warning" ? "triangle-alert" : tone === "success" ? "check" : "info-round"
    property string lead
    property string text
    property string linkText
    // A button at the end instead of a link (AcSkipped.dc's Try again).
    property string buttonText

    signal linkClicked()

    AcPalette {
        id: colours
    }

    readonly property color tint: tone === "warning" ? colours.amber : tone === "success" ? colours.green : UI.Style.accent

    Layout.fillWidth: true
    implicitHeight: Math.max(layout.implicitHeight + 22, 44)
    radius: 10
    color: Qt.rgba(tint.r, tint.g, tint.b, 0.12)
    border.width: 1
    border.color: Qt.rgba(tint.r, tint.g, tint.b, 0.32)

    RowLayout {
        id: layout
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        spacing: 12

        PathIcon {
            Layout.alignment: Qt.AlignVCenter
            name: notice.iconName
            size: 17
            strokeWidth: 2.1
            color: notice.tone === "warning" ? colours.amberIcon : notice.tone === "success" ? colours.green : UI.Style.accentText
        }

        UI.Label {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            textFormat: Text.StyledText
            text: notice.lead.length > 0 ? "<b>" + notice.lead + "</b> " + notice.text : notice.text
            size: 13
            lineHeight: 1.2
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }

        UI.LinkButton {
            visible: notice.linkText.length > 0
            Layout.alignment: Qt.AlignVCenter
            text: notice.linkText
            onClicked: notice.linkClicked()
        }

        UI.Button {
            visible: notice.buttonText.length > 0
            Layout.alignment: Qt.AlignVCenter
            implicitHeight: 32
            text: notice.buttonText
            onClicked: notice.linkClicked()
        }
    }
}
