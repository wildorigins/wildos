import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// "Turn on sticky keys?", when Shift is pressed five times while they are
// off. Windows asks the same question with Yes and No and a link to its
// keyboard settings; Turn on is the choice Enter takes, as Yes is there.
PromptCard {
    id: card

    signal declined()
    signal accepted()
    signal settingsChosen()

    width: 440
    title: qsTr("Turn on sticky keys?")
    text: qsTr("Sticky keys let you press the keys of a shortcut, such as Shift, Ctrl, Alt and Super, one at a time. Pressing Shift five times turns them on or off.")

    picture: Rectangle {
        width: 40
        height: 40
        radius: 20
        color: UI.Style.accentSoft

        UI.Icon {
            anchors.centerIn: parent
            name: "accessibility"
            size: 22
            color: UI.Style.accentText
        }
    }

    extra: [
        UI.LinkButton {
            id: settingsLink
            Layout.leftMargin: -4
            text: qsTr("Keyboard accessibility settings")
            onClicked: card.settingsChosen()
        }
    ]

    buttons: [
        UI.Button {
            id: noButton
            text: qsTr("No")
            onClicked: card.declined()
        },
        UI.Button {
            id: turnOnButton
            kind: "primary"
            text: qsTr("Turn on")
            onClicked: card.accepted()
        }
    ]

    Keys.onEscapePressed: card.declined()
    // Enter presses whatever has the keyboard, Turn on unless Tab moved on,
    // as in Windows' own prompt.
    function pressFocused() {
        if (settingsLink.activeFocus) {
            card.settingsChosen();
        } else if (noButton.activeFocus) {
            card.declined();
        } else {
            card.accepted();
        }
    }
    Keys.onReturnPressed: pressFocused()
    Keys.onEnterPressed: pressFocused()
    function takeFocus() {
        turnOnButton.forceActiveFocus();
    }
}
