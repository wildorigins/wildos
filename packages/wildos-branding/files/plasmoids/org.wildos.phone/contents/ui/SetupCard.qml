pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// Pairing the phone over Bluetooth, once, to use it from here. It takes the
// drawer's place under the phone's name while it is there.
ColumnLayout {
    id: card

    required property var phone
    readonly property var input: phone.input
    readonly property string step: phone.pairFailed ? "failed"
        : !phone.settingUp ? "first"
        : input.state === "code" ? "code"
        : input.state === "connecting" || input.state === "ready" ? "connecting"
        : input.state === "pairing" ? "pairing" : "starting"

    spacing: 0

    UI.Label {
        Layout.fillWidth: true
        size: 17
        font.weight: UI.Style.weightSemiBold
        wrapMode: Text.WordWrap
        elide: Text.ElideNone
        text: {
            switch (card.step) {
            case "failed":
                return qsTr("Your phone didn't pair");
            case "code":
                return card.input.typed ? qsTr("Type this code on your phone") : qsTr("Is this code on your phone?");
            case "connecting":
                return qsTr("Connecting");
            case "pairing":
                return qsTr("Now on your phone");
            case "starting":
                return qsTr("Getting Bluetooth ready");
            }
            return qsTr("Use your phone from here");
        }
    }

    UI.Label {
        Layout.fillWidth: true
        Layout.topMargin: 6
        visible: text.length > 0
        size: 13
        color: UI.Style.inkMuted
        wrapMode: Text.WordWrap
        elide: Text.ElideNone
        text: {
            switch (card.step) {
            case "failed":
                return qsTr("If this PC is already in your phone's Bluetooth settings, forget it there and try again.");
            case "code":
                return qsTr("Your phone is asking to pair over Bluetooth.");
            case "pairing":
                return qsTr("Tap the message that has just come up on it, choose Pair new device, then this PC. No message? Open Bluetooth settings there yourself.");
            case "first":
                return qsTr("See your phone's screen in this drawer, and use it with your mouse and keyboard. It needs Bluetooth on both, and you only pair once.");
            }
            return "";
        }
    }

    Rectangle {
        Layout.fillWidth: true
        Layout.topMargin: 14
        visible: card.step === "code"
        implicitHeight: 78
        radius: 14
        color: UI.Style.tone(0.084)
        Accessible.role: Accessible.StaticText
        Accessible.name: card.input.code.split("").join(" ")

        UI.Label {
            anchors.centerIn: parent
            text: card.input.code.slice(0, 3) + "  " + card.input.code.slice(3)
            size: 34
            font.letterSpacing: 4
        }
    }

    UI.Spinner {
        Layout.alignment: Qt.AlignHCenter
        Layout.topMargin: 16
        visible: card.step === "pairing" || card.step === "connecting" || card.step === "starting"
    }

    RowLayout {
        Layout.fillWidth: true
        Layout.topMargin: 16
        spacing: 8

        UI.Button {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            text: card.step === "first" ? qsTr("Not now") : card.step === "code" && !card.input.typed ? qsTr("No") : qsTr("Cancel")
            onClicked: card.step === "first" ? card.phone.setupLater() : card.phone.cancelSetup()
        }

        UI.Button {
            Layout.fillWidth: true
            Layout.preferredWidth: 1
            visible: card.step === "first" || card.step === "failed" || (card.step === "code" && !card.input.typed)
            kind: "primary"
            text: card.step === "first" ? qsTr("Set up") : card.step === "failed" ? qsTr("Try again") : qsTr("Yes, pair")
            onClicked: card.step === "code" ? card.input.answer(true) : card.phone.setUp()
        }
    }
}
