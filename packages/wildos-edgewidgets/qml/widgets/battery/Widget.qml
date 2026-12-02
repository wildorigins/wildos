import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.edgewidgets

// The battery's level, whether it is charging, and the time left. Only
// offered on a PC that has a battery.
EdgeWidget {
    id: widget

    readonly property bool strip: shape === "strip"
    readonly property bool shown: visible && Window.window !== null && Window.window.visible
    readonly property real padX: strip ? 12 : 13
    readonly property real padY: strip ? 9 : 11

    function duration(minutes) {
        const hours = Math.floor(minutes / 60)
        return hours > 0 ? qsTr("%1 h %2 min").arg(hours).arg(minutes % 60) : qsTr("%1 min").arg(minutes)
    }

    readonly property string status: {
        switch (Battery.state) {
        case "charging":
            return Battery.minutesLeft >= 0 ? qsTr("Charging, full in %1").arg(duration(Battery.minutesLeft)) : qsTr("Charging")
        case "discharging":
            return Battery.minutesLeft >= 0 ? qsTr("%1 left").arg(duration(Battery.minutesLeft)) : qsTr("On battery")
        case "full":
            return qsTr("Fully charged")
        case "plugged":
            return qsTr("Plugged in, not charging")
        }
        return ""
    }

    title: qsTr("Battery")
    iconName: "battery"
    stripWidth: 170
    available: Battery.available
    implicitHeight: content.height + 2 * padY

    Uses {
        reading: Battery
        when: widget.shown
    }

    component Label: Text {
        font.family: UI.Style.fontFamily
        font.pixelSize: 13
        font.features: ({ "tnum": 1 })
        color: UI.Style.ink
        elide: Text.ElideRight
    }

    Column {
        id: content

        x: 0
        y: 0
        width: widget.width - 2 * widget.padX
        spacing: widget.strip ? 4 : 6

        Row {
            height: 15
            spacing: 6

            // The model's plain battery outline; the level is drawn below.
            UI.Glyph {
                anchors.verticalCenter: parent.verticalCenter
                width: 13
                height: 13
                path: "M4 7h13a2 2 0 0 1 2 2v6a2 2 0 0 1 -2 2h-13a2 2 0 0 1 -2 -2v-6a2 2 0 0 1 2 -2zM22 10.5v3"
                color: UI.Style.inkMuted
            }

            Label {
                anchors.verticalCenter: parent.verticalCenter
                text: widget.title
                font.pixelSize: 12
                font.weight: UI.Style.weightMedium
                color: UI.Style.inkMuted
            }
        }

        Row {
            spacing: 10

            Label {
                anchors.verticalCenter: parent.verticalCenter
                text: qsTr("%1%").arg(Math.round(Battery.level))
                font.pixelSize: widget.strip ? 23 : 27
                font.weight: UI.Style.weightLight
            }

            // The model's battery: an outline with a nub, filled to the
            // level.
            Item {
                anchors.verticalCenter: parent.verticalCenter
                width: 48
                height: 21

                Rectangle {
                    id: shell

                    width: 44
                    height: 21
                    radius: 5
                    color: "transparent"
                    border.width: 1.5
                    border.color: UI.Style.inkMuted

                    Rectangle {
                        x: 3
                        y: 3
                        height: parent.height - 6
                        width: (parent.width - 6) * Math.max(0, Math.min(1, Battery.level / 100))
                        radius: 2
                        color: UI.Style.accent

                        Behavior on width {
                            enabled: widget.animate
                            NumberAnimation { duration: 800; easing: UI.Style.easeOut }
                        }
                    }
                }

                Rectangle {
                    x: shell.width + 1
                    y: 6
                    width: 3
                    height: 9
                    topRightRadius: 2
                    bottomRightRadius: 2
                    color: UI.Style.inkMuted
                }
            }
        }

        Label {
            width: parent.width
            visible: text.length > 0
            text: widget.status
            font.pixelSize: 12
            color: UI.Style.inkMuted
        }
    }
}
