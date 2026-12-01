pragma Singleton
import QtQuick

// The faces, in the order the app offers them: the bold ones first, then
// the classic ones. The warning face is last and is never offered: the
// cooler switches to it by itself. A picture of the person's own is not
// here; its id is "picture:" and its file (FaceView).
QtObject {
    readonly property string warningFace: "limit"

    readonly property var all: [
        { id: "tide", name: qsTr("Tide"), component: "TideFace.qml", selectable: true, section: "bold" },
        { id: "dial", name: qsTr("Dial"), component: "DialFace.qml", selectable: true, section: "bold" },
        { id: "pair", name: qsTr("Pair"), component: "PairFace.qml", selectable: true, section: "bold" },
        { id: "trio", name: qsTr("Trio"), component: "TrioFace.qml", selectable: true, section: "bold" },
        { id: "plain", name: qsTr("Plain"), component: "PlainFace.qml", selectable: true, section: "bold" },
        { id: "pulse", name: qsTr("Pulse"), component: "PulseFace.qml", selectable: true, section: "bold" },
        { id: "bars", name: qsTr("Bars"), component: "BarsFace.qml", selectable: true, section: "bold" },
        { id: "big-clock", name: qsTr("Big clock"), component: "BigClockFace.qml", selectable: true, section: "bold" },
        { id: "hands", name: qsTr("Hands"), component: "HandsFace.qml", selectable: true, section: "bold" },
        { id: "stack", name: qsTr("Stack"), component: "StackFace.qml", selectable: true, section: "bold" },
        { id: "liquid", name: qsTr("Liquid"), component: "LiquidFace.qml", selectable: true, section: "classic" },
        { id: "clock", name: qsTr("Clock"), component: "ClockFace.qml", selectable: true, section: "classic" },
        { id: "last-minute", name: qsTr("Last minute"), component: "LastMinuteFace.qml", selectable: true, section: "classic" },
        { id: "both", name: qsTr("Both"), component: "BothFace.qml", selectable: true, section: "classic" },
        { id: "cores", name: qsTr("Cores"), component: "CoresFace.qml", selectable: true, section: "classic" },
        { id: "warp", name: qsTr("Warp"), component: "WarpFace.qml", selectable: true, section: "classic" },
        { id: "tunnel", name: qsTr("Tunnel"), component: "TunnelFace.qml", selectable: true, section: "classic" },
        { id: "reactor", name: qsTr("Reactor"), component: "ReactorFace.qml", selectable: true, section: "classic" },
        { id: "hive", name: qsTr("Hive"), component: "HiveFace.qml", selectable: true, section: "classic" },
        { id: "matrix", name: qsTr("Matrix"), component: "MatrixFace.qml", selectable: true, section: "classic" },
        { id: "neon", name: qsTr("Neon"), component: "NeonFace.qml", selectable: true, section: "classic" },
        { id: "rgb-ring", name: qsTr("RGB ring"), component: "RgbRingFace.qml", selectable: true, section: "classic" },
        { id: "limit", name: qsTr("At its limit"), component: "LimitFace.qml", selectable: false }
    ]

    readonly property var selectable: all.filter(entry => entry.selectable)
    readonly property var bold: all.filter(entry => entry.section === "bold")
    readonly property var classic: all.filter(entry => entry.section === "classic")

    // "Use my theme colours": what a face is given for the theme's accent.
    // The faces were drawn in Dawn's own colours (the Glacier accent), so
    // with that accent they stay as they are and this is null; any other
    // accent recolours them, with a second colour a sixth of the way round
    // the wheel, as Overclock's green runs to blue on board 10.14. The app's
    // previews and the cooler's own screen both ask here.
    function themeColours(accent, glacier) {
        if (glacier)
            return null
        return {
            accent: accent,
            accentDeep: Qt.hsla((accent.hslHue + 1 / 6) % 1, accent.hslSaturation, accent.hslLightness, 1),
            ink: "#ffffff"
        }
    }

    function find(id) {
        for (const entry of all) {
            if (entry.id === id)
                return entry
        }
        return null
    }

    function source(id) {
        const entry = find(id)
        return entry ? Qt.resolvedUrl(entry.component) : ""
    }
}
