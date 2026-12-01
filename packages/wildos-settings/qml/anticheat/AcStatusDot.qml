import QtQuick
import WildOS.Settings
import WildOS.UI as UI

// The 22 px mark at the start of each check's row: amber "!" for something
// to fix, green tick for a pass, an outlined ring with a turning arrow for
// lockdown (it follows Secure Boot), a grey cross for hardware the PC
// lacks, a ring while checking, and an accent ring for "after restart".
Item {
    id: dot

    // fix, ok, follows, missing, checking, waiting
    property string kind: "checking"
    property real size: 22

    implicitWidth: size
    implicitHeight: size

    AcPalette {
        id: colours
    }

    Rectangle {
        anchors.fill: parent
        radius: width / 2
        visible: dot.kind !== "checking"
        color: dot.kind === "fix" ? colours.amber
            : dot.kind === "ok" ? colours.green
            : dot.kind === "missing" ? colours.grey
            : "transparent"
        border.width: dot.kind === "follows" || dot.kind === "waiting" ? 2 : 0
        border.color: dot.kind === "waiting" ? UI.Style.accent : colours.ring

        UI.Label {
            anchors.centerIn: parent
            visible: dot.kind === "fix"
            text: "!"
            size: 14
            font.weight: Font.Bold
            color: colours.onFill
        }

        PathIcon {
            anchors.centerIn: parent
            visible: dot.kind !== "fix"
            name: dot.kind === "ok" ? "check"
                : dot.kind === "follows" ? "corner-down-right"
                : dot.kind === "waiting" ? "rotate-cw"
                : "x-mark"
            size: dot.kind === "ok" ? 14 : 11
            strokeWidth: dot.kind === "ok" ? 3 : dot.kind === "missing" ? 2.6 : dot.kind === "waiting" ? 2.8 : 2.6
            color: dot.kind === "ok" ? colours.onFill
                : dot.kind === "waiting" ? UI.Style.accent
                : UI.Style.inkMuted
        }
    }

    UI.Spinner {
        anchors.centerIn: parent
        visible: dot.kind === "checking"
        size: dot.size - 4
        color: UI.Style.ink
    }
}
