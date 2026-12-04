pragma Singleton

import QtQuick
import WildOS.UI as UI

// The install card's own colours, from its board (Install and starting
// cards): the sand of an install waiting for you, the green of a finished
// step, and the quieter text, each in both schemes. Everything else is the
// shared prompt card's.
QtObject {
    readonly property bool dark: UI.Style.dark
    readonly property color sand: dark ? "#e6c07b" : "#8a6a1c"
    readonly property color done: dark ? "#8fd3a8" : "#2f7a4f"
    readonly property color muted: dark ? Qt.rgba(1, 1, 1, 0.78) : Qt.rgba(0, 0, 0, 0.66)
    readonly property color faint: dark ? Qt.rgba(1, 1, 1, 0.56) : Qt.rgba(0, 0, 0, 0.48)
    readonly property color track: dark ? Qt.rgba(1, 1, 1, 0.10) : Qt.rgba(0, 0, 0, 0.10)
    readonly property color well: dark ? Qt.rgba(9 / 255, 11 / 255, 15 / 255, 0.45) : Qt.rgba(0, 0, 0, 0.05)
    readonly property color wellEdge: dark ? Qt.rgba(1, 1, 1, 0.06) : Qt.rgba(0, 0, 0, 0.06)
}
