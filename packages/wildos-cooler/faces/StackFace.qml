import QtQuick
import "FaceMath.js" as FaceMath

// The time as two heavy lines, hours over minutes, the minutes in the
// ring's colours, and the temperature small beneath.
FaceBase {
    id: face

    property string timeFormat: "HH:mm"

    readonly property date now: reading("now", new Date(2026, 11, 1, 14, 32, 20)) ?? new Date()
    readonly property real lead: number("cpuTemp", 54)
    readonly property bool twelveHour: timeFormat.indexOf("h") >= 0

    readonly property string tempLine: paired
        ? qsTr("CPU  %1°   GPU  %2°").arg(FaceMath.digits(lead)).arg(pairValue)
        : has(lead) ? qsTr("%1  %2°").arg(leadName).arg(FaceMath.digits(lead)) : ""

    MidText {
        midY: 238
        size: 210
        font.weight: 700
        text: Qt.locale().toString(face.now, face.twelveHour ? "h" : "HH")
    }

    Tinted {
        from: face.ringFrom
        to: face.ringTo
        first: 200
        last: 440

        MidText {
            midY: 418
            size: 210
            font.weight: 300
            text: Qt.locale().toString(face.now, "mm")
        }
    }

    MidText {
        midY: 540
        size: 30
        font.weight: 600
        color: Qt.rgba(1, 1, 1, 0.62)
        text: face.tempLine
    }
}
