pragma Singleton

import QtQuick
import WildOS.Cooler

// How Cooler writes numbers and names the faces.
QtObject {
    // 2100 as "2,100", in the display language's own grouping.
    function count(value) {
        return Number(Math.round(value)).toLocaleString(Qt.locale(), "f", 0);
    }

    // A temperature that is not known (below nought) is written as nothing.
    function degrees(value) {
        return value >= 0 ? qsTr("%1°").arg(Math.round(value)) : "";
    }

    // The faces a person can choose, in the Screen page's order: the ten
    // bold ones, then the twelve classic ones. The red warning ("limit")
    // is shown by the cooler itself, and pictures of the person's own come
    // from CoolerApp.pictures.
    readonly property var bold: [
        { id: "tide", name: qsTr("Tide") },
        { id: "dial", name: qsTr("Dial") },
        { id: "pair", name: qsTr("Pair") },
        { id: "trio", name: qsTr("Trio") },
        { id: "plain", name: qsTr("Plain") },
        { id: "pulse", name: qsTr("Pulse") },
        { id: "bars", name: qsTr("Bars") },
        { id: "big-clock", name: qsTr("Big clock") },
        { id: "hands", name: qsTr("Hands") },
        { id: "stack", name: qsTr("Stack") }
    ]
    readonly property var classic: [
        { id: "liquid", name: qsTr("Liquid") },
        { id: "clock", name: qsTr("Clock") },
        { id: "last-minute", name: qsTr("Last minute") },
        { id: "both", name: qsTr("Both") },
        { id: "cores", name: qsTr("Cores") },
        { id: "warp", name: qsTr("Warp") },
        { id: "tunnel", name: qsTr("Tunnel") },
        { id: "reactor", name: qsTr("Reactor") },
        { id: "hive", name: qsTr("Hive") },
        { id: "matrix", name: qsTr("Matrix") },
        { id: "neon", name: qsTr("Neon") },
        { id: "rgb-ring", name: qsTr("RGB ring") }
    ]
    readonly property var faces: bold.concat(classic)

    function isPicture(id) {
        return id.startsWith("picture:");
    }

    function isBold(id) {
        return bold.some(f => f.id === id) || isPicture(id);
    }

    function faceName(id) {
        if (id === "limit") {
            return qsTr("At its limit");
        }
        const face = faces.find(f => f.id === id);
        if (face) {
            return face.name;
        }
        const picture = CoolerApp.pictures.find(p => p.id === id);
        return picture ? picture.name : "";
    }
}
