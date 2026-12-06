import QtQuick
import WildOS.UI as UI
import "Palettes.js" as Palettes

// Aurora (light: false) and Mist (light: true), as on the board: six discs
// of colour wandering on their own slow sine paths, each growing and
// shrinking a little.
SaverBase {
    id: saver

    property bool light: false

    readonly property var colours: Palettes.colours(option("colours", "theme"), UI.Style.systemAccent, light)
    readonly property real t: time * speed

    function disc(i: int): vector4d {
        const w = width, h = height, m = Math.max(w, h);
        if (light) {
            return Qt.vector4d(w * (0.5 + 0.44 * Math.sin(t * (0.06 + i * 0.011) + i * 1.9)),
                               h * (0.5 + 0.42 * Math.sin(t * (0.045 + i * 0.014) + i * 2.7)),
                               m * (0.4 + 0.09 * Math.sin(t * 0.08 + i)), 0);
        }
        return Qt.vector4d(w * (0.5 + 0.42 * Math.sin(t * (0.07 + i * 0.013) + i * 1.7)),
                           h * (0.5 + 0.4 * Math.sin(t * (0.05 + i * 0.017) + i * 2.9)),
                           m * (0.42 + 0.1 * Math.sin(t * 0.09 + i)), 0);
    }

    function colour(i: int): vector4d {
        const c = colours[i];
        return Qt.vector4d(c[0] / 255, c[1] / 255, c[2] / 255, light ? 0.62 : 0.42);
    }

    ShaderEffect {
        anchors.fill: parent
        property size size: Qt.size(width, height)
        property color ground: saver.light ? "#f3f5fa" : "#060a16"
        property real additive: saver.light ? 0 : 1
        property vector4d disc0: saver.disc(0)
        property vector4d disc1: saver.disc(1)
        property vector4d disc2: saver.disc(2)
        property vector4d disc3: saver.disc(3)
        property vector4d disc4: saver.disc(4)
        property vector4d disc5: saver.disc(5)
        property vector4d colour0: saver.colour(0)
        property vector4d colour1: saver.colour(1)
        property vector4d colour2: saver.colour(2)
        property vector4d colour3: saver.colour(3)
        property vector4d colour4: saver.colour(4)
        property vector4d colour5: saver.colour(5)
        fragmentShader: "qrc:/qt/qml/WildOS/ScreenSavers/shaders/blobs.frag.qsb"
    }
}
