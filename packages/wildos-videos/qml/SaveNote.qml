import QtQuick
import QtQuick.Layouts
import WildOS.Videos
import WildOS.UI as UI

// How far the copy being saved has got, with Cancel. It stays until the copy
// is there, while the person goes on watching.
Rectangle {
    id: note

    readonly property string text: qsTr("Saving a copy, %1%").arg(Math.floor(Cutter.progress * 100))

    implicitWidth: row.implicitWidth + 16 + 8
    width: parent ? Math.min(implicitWidth, parent.width - 24) : implicitWidth
    implicitHeight: 52
    radius: UI.Style.radiusMd
    color: UI.Style.glassMenu
    border.width: 1
    border.color: UI.Style.borderMenu
    opacity: Cutter.saving ? 1 : 0
    visible: opacity > 0
    Behavior on opacity {
        NumberAnimation { duration: UI.Style.motionNormal }
    }
    Accessible.role: Accessible.ProgressBar
    Accessible.name: text

    UI.BoxShadow {
        z: -1
        anchors.fill: parent
        radius: note.radius
        surfaceColor: note.color
        cutOut: true
        color: UI.Style.shadowTooltip
        verticalOffset: UI.Style.shadowTooltipOffset
        blur: 1.0
        blurMax: UI.Style.shadowTooltipBlur
        ambientColor: UI.Style.shadowAmbient
    }

    RowLayout {
        id: row
        anchors.verticalCenter: parent.verticalCenter
        x: 16
        width: parent.width - 16 - 8
        spacing: 12

        UI.Label {
            Layout.fillWidth: true
            elide: Text.ElideRight
            text: note.text
        }
        UI.ProgressBar {
            Layout.preferredWidth: note.parent && note.parent.width < 420 ? 40 : 140
            value: Cutter.progress
        }
        UI.Button {
            size: "small"
            focusPolicy: Qt.NoFocus
            text: qsTr("Cancel")
            onClicked: Cutter.cancel()
        }
    }
}
