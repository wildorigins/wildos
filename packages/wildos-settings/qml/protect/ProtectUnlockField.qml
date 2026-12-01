pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The disk's current password, which wildos-protectd needs before it can
// add a new way in. It goes straight to the service with the step and is
// kept nowhere else; the page that holds it is gone once it is left.
ColumnLayout {
    id: unlock

    property alias text: field.text
    property string label: qsTr("Your disk password")
    property string hint: qsTr("The password you type when this PC starts")

    signal accepted()

    spacing: 6

    UI.Label {
        Layout.fillWidth: true
        text: unlock.label
        size: 13
        font.weight: UI.Style.weightMedium
    }

    UI.TextField {
        id: field
        Layout.fillWidth: true
        revealable: true
        accessibleName: unlock.label
        onAccepted: unlock.accepted()
    }

    UI.Label {
        Layout.fillWidth: true
        text: unlock.hint
        size: 12
        wrapMode: Text.Wrap
        color: UI.Style.inkSubtle
    }
}
