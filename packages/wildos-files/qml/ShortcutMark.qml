import QtQuick
import WildOS.UI as UI

// The small arrow on a shortcut to a file or folder, where Windows puts it.
// The same file is in wildos-files and wildos-desktop-view.
Rectangle {
    id: mark

    property real iconSize: 48
    readonly property real side: Math.min(20, Math.max(10, Math.round(iconSize * 0.36)))

    width: side
    height: side
    radius: Math.max(2, Math.round(side * 0.22))
    color: UI.Style.windowOpaque
    border.width: 1
    border.color: UI.Style.tone(0.16)

    Accessible.role: Accessible.Indicator
    Accessible.name: qsTr("Shortcut")

    UI.Icon {
        anchors.centerIn: parent
        size: Math.round(mark.side * 0.74)
        strokeWidth: mark.side <= 12 ? 2.8 : 2.4
        name: "arrow"
        rotation: -45
        color: UI.Style.accent
    }
}
