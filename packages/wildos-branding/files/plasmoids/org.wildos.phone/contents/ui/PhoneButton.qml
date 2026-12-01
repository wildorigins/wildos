import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// The taskbar's phone icon: the outline phone in white, dimmed while the
// phone is out of reach. The same 32 by 40 hover as the tray's icons.
MouseArea {
    id: button

    required property var phone

    property bool wasExpanded: false

    Layout.minimumWidth: visible ? 27 : 0
    Layout.preferredWidth: Layout.minimumWidth
    Layout.maximumWidth: Layout.minimumWidth
    Layout.minimumHeight: 44
    visible: phone.link.paired

    hoverEnabled: true
    Accessible.role: Accessible.Button
    Accessible.name: phone.summary

    onPressed: wasExpanded = phone.expanded
    onClicked: phone.expanded = !wasExpanded

    Rectangle {
        anchors.centerIn: parent
        width: 32
        height: 40
        radius: 8
        Behavior on color {
            enabled: button.containsMouse
            ColorAnimation { duration: UI.Style.hoverDuration }
        }
        color: button.pressed ? UI.Style.surfacePressed : button.phone.expanded ? UI.Style.surfaceSelected : button.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceHoverClear
    }

    UI.Icon {
        anchors.centerIn: parent
        name: "phone"
        size: 17
        strokeWidth: 1.9
        color: UI.Style.dark ? "#ffffff" : UI.Style.iconInk
        opacity: button.phone.link.reachable ? 1 : 0.55
    }
}
