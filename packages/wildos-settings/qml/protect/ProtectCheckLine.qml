pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// One line of a "Done for you" or "Set up for you" list: an icon, what it
// is, and its state at the right.
RowLayout {
    id: line

    property string text
    property string kind: "ready"
    property string statusText
    property bool working: false

    // A layout works out its own implicit height, so the board's 36 px row
    // has to be asked of the parent layout instead.
    Layout.fillWidth: true
    Layout.minimumHeight: Math.max(36, label.implicitHeight + 8)
    spacing: 12

    PathIcon {
        name: line.kind === "ready" ? "check" : "info"
        size: 15
        color: line.kind === "ready" ? UI.Style.success : UI.Style.iconMuted
    }

    UI.Label {
        id: label
        Layout.fillWidth: true
        text: line.text
        size: 13
        wrapMode: Text.Wrap
    }

    ProtectStatus {
        kind: line.kind
        text: line.statusText
        working: line.working
    }
}
