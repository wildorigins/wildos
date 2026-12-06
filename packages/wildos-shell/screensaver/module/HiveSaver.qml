import QtQuick
import WildOS.UI as UI
import WildOS.ScreenSavers

// Hive: the Cooler face at full screen, with the PC's temperatures in the
// middle of the honeycomb: the processor large, the graphics card and the
// liquid (when a liquid cooler is connected) under it. A sensor this PC
// does not have is left out.
SaverBase {
    id: saver

    readonly property bool rainbow: option("colour", "rainbow") !== "theme"
    readonly property bool showTemperatures: option("temperatures", true) && !small

    Temperatures {
        id: temps
        active: saver.showTemperatures && saver.visible
    }

    ShaderEffect {
        anchors.fill: parent
        property size size: Qt.size(width, height)
        property real time: saver.time
        property real hue: saver.rainbow ? -1 : Math.max(UI.Style.systemAccent.hslHue, 0) * 360
        property real saturation: Math.max(UI.Style.systemAccent.hslSaturation, 0.5)
        fragmentShader: "qrc:/qt/qml/WildOS/ScreenSavers/shaders/hive.frag.qsb"
    }

    component Line: Text {
        property real lineY: 0
        property real textSize: 0
        anchors.horizontalCenter: parent.horizontalCenter
        y: lineY - baselineOffset
        color: "white"
        font.family: UI.Style.fontFamily
        font.pixelSize: Math.max(1, textSize)
        font.weight: 500
    }

    Item {
        id: middle
        visible: saver.showTemperatures && lead >= 0
        width: saver.width
        height: saver.height

        readonly property real unit: saver.height
        readonly property real cy: saver.height / 2
        // The processor leads; without its sensor, the graphics card does.
        readonly property bool cpuKnown: temps.cpu >= 0
        readonly property real lead: cpuKnown ? temps.cpu : temps.gpu

        Line {
            lineY: middle.cy - middle.unit * 0.085
            textSize: middle.unit * 0.03
            text: middle.cpuKnown ? qsTr("CPU") : qsTr("GPU")
        }

        Line {
            lineY: middle.cy + middle.unit * 0.045
            textSize: middle.unit * 0.15
            font.weight: 300
            anchors.horizontalCenterOffset: middle.unit * 0.012
            text: qsTr("%1°").arg(Math.round(middle.lead))
        }

        Line {
            lineY: middle.cy + middle.unit * 0.095
            textSize: middle.unit * 0.03
            visible: middle.cpuKnown && temps.gpu >= 0
            text: qsTr("GPU %1°").arg(Math.round(temps.gpu))
        }

        Line {
            lineY: middle.cy + middle.unit * (middle.cpuKnown && temps.gpu >= 0 ? 0.135 : 0.095)
            textSize: middle.unit * 0.03
            visible: temps.liquid >= 0
            text: qsTr("LIQ %1°").arg(Math.round(temps.liquid))
        }
    }
}
