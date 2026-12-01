pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// One numbered part of a step (Set up your YubiKey): a tick once passed,
// the number on the accent while it is the current one, the title and
// its line, and anything the part needs under them.
Item {
    id: sub

    property int number: 1
    property bool passed: false
    property bool here: false
    property string title
    property string text
    default property alias extra: words.data

    implicitHeight: subRow.implicitHeight + 28

    RowLayout {
        id: subRow
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        spacing: 14

        Rectangle {
            Layout.alignment: Qt.AlignTop
            Layout.preferredWidth: 26
            Layout.preferredHeight: 26
            radius: 7
            color: sub.passed ? Qt.alpha(UI.Style.success, 0.18) : sub.here ? UI.Style.accent : "transparent"
            border.width: sub.passed || sub.here ? 0 : 1
            border.color: UI.Style.tone(0.22)

            UI.Icon {
                visible: sub.passed
                anchors.centerIn: parent
                name: "check"
                size: 14
                strokeWidth: 2.4
                color: UI.Style.success
            }

            UI.Label {
                visible: !sub.passed
                anchors.centerIn: parent
                text: sub.number
                size: 12
                font.weight: UI.Style.weightBold
                color: sub.here ? UI.Style.textOnAccent : UI.Style.inkSubtle
            }
        }

        ColumnLayout {
            id: words
            Layout.fillWidth: true
            spacing: 3

            UI.Label {
                Layout.fillWidth: true
                text: sub.title
                size: 14
            }

            UI.Label {
                Layout.fillWidth: true
                text: sub.text
                size: 12.5
                lineHeight: 1.35
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }
    }

    Rectangle {
        anchors.bottom: parent.bottom
        width: parent.width
        height: 1
        color: UI.Style.borderSubtle
    }
}
