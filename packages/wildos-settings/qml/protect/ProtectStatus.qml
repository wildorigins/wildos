pragma ComponentBehavior: Bound

import QtQuick
import WildOS.Settings
import WildOS.UI as UI

// A row's state at its right edge, in the set-up's three colours: green
// with a tick for done or ready, accent with a chevron for what this set-up
// will do, amber with a warning for a problem. "off" is muted with a
// cross (waiting, skipped) and "no" the danger red with one.
Row {
    id: status

    property string kind: "ready"
    property string text
    property bool working: false

    readonly property color tint: kind === "ready" ? UI.Style.success
        : kind === "todo" ? UI.Style.accentText
        : kind === "problem" ? UI.Style.warning
        : kind === "no" ? UI.Style.danger
        : UI.Style.inkSubtle

    spacing: 6

    UI.Spinner {
        visible: status.working
        anchors.verticalCenter: parent.verticalCenter
        size: 13
        color: status.tint
    }

    PathIcon {
        visible: !status.working
        anchors.verticalCenter: parent.verticalCenter
        name: status.kind === "ready" ? "check" : status.kind === "todo" ? "chevron-right" : status.kind === "problem" ? "warning" : "close"
        size: 14
        strokeWidth: 2.2
        color: status.tint
    }

    UI.Label {
        anchors.verticalCenter: parent.verticalCenter
        text: status.text
        size: 13
        color: status.tint
    }
}
