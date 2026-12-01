pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The start-up PIN as the TPM board draws it: one box per character, a
// dot in each typed one and the accent edge on the next. Six boxes to
// begin with; more appear as the PIN grows, up to 20, narrowing to fit.
Item {
    id: boxes

    property alias text: input.text
    property int minimum: 6
    property int maximum: 20
    readonly property int shown: Math.max(minimum, Math.min(maximum, input.text.length + (input.text.length < maximum ? 1 : 0)))
    readonly property real boxWidth: Math.min(44, (width - (shown - 1) * 8) / shown)

    signal accepted()

    implicitWidth: minimum * 44 + (minimum - 1) * 8
    implicitHeight: 52
    activeFocusOnTab: true
    onActiveFocusChanged: if (activeFocus) input.forceActiveFocus()
    Accessible.role: Accessible.EditableText
    Accessible.name: qsTr("Start-up PIN")
    Accessible.passwordEdit: true

    TextInput {
        id: input
        width: 1
        height: 1
        opacity: 0
        maximumLength: boxes.maximum
        echoMode: TextInput.Password
        inputMethodHints: Qt.ImhSensitiveData | Qt.ImhNoPredictiveText | Qt.ImhNoAutoUppercase
        validator: RegularExpressionValidator {
            regularExpression: /[A-Za-z0-9]*/
        }
        onAccepted: boxes.accepted()
    }

    Row {
        spacing: 8

        Repeater {
            model: boxes.shown

            Rectangle {
                id: box
                required property int index
                width: boxes.boxWidth
                height: 52
                radius: 10
                color: UI.Style.dark ? Qt.rgba(0, 0, 0, 0.25) : Qt.rgba(0, 0, 0, 0.04)
                border.width: 1
                border.color: input.activeFocus && box.index === input.text.length ? UI.Style.accent : UI.Style.borderSubtle

                UI.Label {
                    anchors.centerIn: parent
                    visible: box.index < input.text.length
                    text: "•"
                    size: 22
                }
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        cursorShape: Qt.IBeamCursor
        onClicked: input.forceActiveFocus()
    }

    function clear() {
        input.text = "";
    }
}
