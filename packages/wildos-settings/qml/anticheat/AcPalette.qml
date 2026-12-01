import QtQuick
import WildOS.UI as UI

// The Anti-cheat boards' own status colours (AcNeeds.dc and the rest): a
// warm amber and a green that fill the 22 and 56 px circles in both
// schemes with dark ink on them, amber words that darken on a light page,
// and the blue of the checking and waiting circles.
QtObject {
    readonly property color amber: "#ffc46a"
    readonly property color green: "#7ddc9a"
    readonly property color blue: "#4c7df0"
    readonly property color onFill: "#10131c"
    readonly property color amberText: UI.Style.dark ? "#ffc46a" : "#8c6b3a"
    readonly property color amberIcon: UI.Style.dark ? "#ffc46a" : "#9e7941"
    readonly property color ring: UI.Style.dark ? Qt.rgba(1, 1, 1, 0.42) : Qt.rgba(0, 0, 0, 0.328)
    readonly property color grey: UI.Style.dark ? Qt.rgba(1, 1, 1, 0.16) : Qt.rgba(0, 0, 0, 0.112)
}
