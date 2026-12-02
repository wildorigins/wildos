import QtQuick
import WildOS.UI as UI

// The model's little sky (.wx): a sun with a slow glow and a cloud that
// drifts, 46px square. The provider's condition icon decides what shows:
// sun alone when clear, cloud alone when overcast, rain or snow under the
// cloud, the moon in place of the sun at night. It only moves while
// `animate` is true.
Item {
    id: sky

    property string condition: ""
    property bool animate: false

    readonly property bool night: condition.indexOf("night") >= 0
    readonly property bool clear: condition.indexOf("clear") >= 0
    readonly property bool few: condition.indexOf("few-clouds") >= 0
    readonly property bool wet: /showers|rain|storm|drizzle/.test(condition)
    readonly property bool snowy: /snow|hail|freezing/.test(condition)
    // Sunny spells, with or without a shower ("-scattered", "-day"), keep
    // the sun behind the cloud, as the model draws them.
    readonly property bool spells: few || /scattered|-day$/.test(condition)
    readonly property bool showSun: condition.length === 0 || clear || spells
    readonly property bool showCloud: !clear

    implicitWidth: 46
    implicitHeight: 46

    Rectangle {
        id: sun
        visible: sky.showSun
        x: sky.showCloud ? 4 : 10
        y: sky.showCloud ? 2 : 10
        width: 26
        height: 26
        radius: 13
        // The model's sun, the same warm yellow in every theme.
        color: sky.night ? UI.Style.inkMuted : "#ffcf5a"

        // The glow around it, breathing out and back in.
        Rectangle {
            id: glow
            anchors.centerIn: parent
            property real spread: 4
            width: parent.width + spread * 2
            height: width
            radius: width / 2
            color: "transparent"
            border.width: spread
            border.color: Qt.alpha(sun.color, spread > 5 ? 0.12 : 0.25)
            z: -1

            SequentialAnimation on spread {
                running: sky.animate && sun.visible
                loops: Animation.Infinite
                onRunningChanged: {
                    if (!running) {
                        glow.spread = 4;
                    }
                }
                NumberAnimation { to: 7; duration: 1600; easing.type: Easing.InOutSine }
                NumberAnimation { to: 4; duration: 1600; easing.type: Easing.InOutSine }
            }
        }
    }

    Item {
        id: cloud
        visible: sky.showCloud
        property real rest: sky.showSun ? 12 : 7
        property real drift: 0
        x: rest + drift
        y: sky.showSun ? 20 : 14
        width: 32
        height: 16

        readonly property color fill: Qt.alpha(UI.Style.ink, 0.92)

        Rectangle {
            anchors.fill: parent
            radius: 9
            color: cloud.fill
        }
        Rectangle {
            x: 6
            y: -8
            width: 16
            height: 16
            radius: 8
            color: cloud.fill
        }

        SequentialAnimation on drift {
            running: sky.animate && cloud.visible
            loops: Animation.Infinite
            onRunningChanged: {
                if (!running) {
                    cloud.drift = 0;
                }
            }
            NumberAnimation { to: -5; duration: 2500; easing.type: Easing.InOutSine }
            NumberAnimation { to: 0; duration: 2500; easing.type: Easing.InOutSine }
        }

        Repeater {
            model: sky.wet || sky.snowy ? 3 : 0

            Rectangle {
                required property int index
                x: 7 + index * 8
                y: parent.height + 3
                width: sky.snowy ? 3 : 2
                height: sky.snowy ? 3 : 6
                radius: width / 2
                color: Qt.alpha(UI.Style.accent, 0.9)
            }
        }
    }
}
