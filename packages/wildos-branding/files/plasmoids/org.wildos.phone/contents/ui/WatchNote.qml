pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// Under the phone while its screen can be seen but not used.
RowLayout {
    id: note

    required property var phone
    readonly property string state_: phone.input.state
    readonly property bool busy: state_ === "connecting" || state_ === ""

    spacing: 10

    UI.Icon {
        name: "bluetooth"
        size: 18
        color: UI.Style.inkMuted
    }

    UI.Label {
        Layout.fillWidth: true
        size: 12
        color: UI.Style.inkMuted
        wrapMode: Text.WordWrap
        elide: Text.ElideNone
        text: {
            switch (note.state_) {
            case "off":
                return qsTr("Bluetooth is off, so you can only watch.");
            case "none":
                return qsTr("This PC has no Bluetooth, so you can only watch.");
            case "unpaired":
                return qsTr("Pair over Bluetooth to use it from here.");
            case "lost":
                return qsTr("Your phone isn't answering over Bluetooth, so you can only watch.");
            case "failed":
                return qsTr("Bluetooth didn't start, so you can only watch.");
            }
            return qsTr("Connecting your mouse and keyboard");
        }
    }

    UI.Button {
        visible: text.length > 0
        size: "small"
        text: note.state_ === "off" ? qsTr("Turn on") : note.state_ === "unpaired" ? qsTr("Set up") : note.state_ === "lost" ? qsTr("Pair again") : ""
        onClicked: note.state_ === "off" ? note.phone.input.turnOn() : note.phone.setUp()
    }
}
