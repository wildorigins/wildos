import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.overlays

// While recording: a small bar at the top of the screen in use with the time
// so far, how loud the sound going into it is, and Stop, in the Capture
// toolbar's glass. Print Screen, Win+Shift+R or Win+Shift+S again also stops
// it. Hidden in Options, it only shows once the filming is over, if putting
// the video together takes a moment.
Window {
    id: bar

    readonly property var recorder: CaptureApp.recorder

    width: row.implicitWidth + 24
    height: 46
    color: "transparent"
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.WindowDoesNotAcceptFocus
    visible: recorder.recording && (!CaptureApp.barHidden || (recorder.finishing && !recorder.filming))
    title: qsTr("Recording")

    // On the screen in use, given while the window is hidden: a layer
    // surface takes its screen as it is made.
    function placeOnUserScreen(): void {
        for (const s of Qt.application.screens) {
            if (s.name === CaptureApp.primaryScreen) {
                bar.screen = s;
                return;
            }
        }
    }
    Component.onCompleted: placeOnUserScreen()
    Connections {
        target: CaptureApp
        function onPrimaryScreenChanged() {
            if (!bar.visible) {
                bar.placeOnUserScreen();
            }
        }
    }

    OverlayPlacement {
        window: bar
        edges: OverlayPlacement.Top
        marginTop: 24
        layer: OverlayPlacement.Overlay
        scope: "wildos-capture-recording"
    }

    UI.WindowFrame {
        window: bar
        radius: UI.Style.radiusMd
        shadowColor: UI.Style.shadowWindow
    }

    // A sound's icon and four bars that fill as it gets louder.
    component Level: Item {
        id: level
        property string iconName
        property int value: -1
        property string tip
        readonly property bool off: value < 0

        anchors.verticalCenter: parent ? parent.verticalCenter : undefined
        implicitWidth: levelRow.implicitWidth
        implicitHeight: 24
        Accessible.role: Accessible.Indicator
        Accessible.name: tip

        Row {
            id: levelRow
            anchors.verticalCenter: parent.verticalCenter
            spacing: 6

            CaptureIcon {
                anchors.verticalCenter: parent.verticalCenter
                name: level.iconName
                size: 15
                color: level.off ? UI.Style.inkSubtle : UI.Style.iconInk
            }
            Row {
                anchors.verticalCenter: parent.verticalCenter
                visible: !level.off
                spacing: 2

                Repeater {
                    model: 4
                    Rectangle {
                        required property int index
                        anchors.bottom: parent.bottom
                        width: 3
                        height: 5 + index * 3
                        radius: 1
                        color: index < level.value ? UI.Style.success : UI.Style.divider
                    }
                }
            }
        }

        HoverHandler {
            id: over
        }
        UI.Tooltip {
            ownWindow: true
            text: level.tip
            visible: over.hovered
        }
    }

    function clock(seconds: int): string {
        const m = Math.floor(seconds / 60);
        const s = seconds % 60;
        return m + ":" + (s < 10 ? "0" : "") + s;
    }

    Rectangle {
        anchors.fill: parent
        radius: UI.Style.radiusMd
        color: UI.Style.glassPanel
        border.width: 1
        border.color: UI.Style.borderContextMenu

        Row {
            id: row
            anchors.centerIn: parent
            spacing: 12

            Rectangle {
                anchors.verticalCenter: parent.verticalCenter
                width: 10
                height: 10
                radius: 5
                color: UI.Style.danger
                visible: !bar.recorder.finishing
                // Changes with the clock and never fades. The bar is on the
                // screen being recorded, where a fade makes 60 new frames a
                // second to compress even when nothing else moves.
                opacity: bar.recorder.seconds % 2 === 0 || UI.Style.reducedMotion ? 1 : 0.35
            }

            UI.Spinner {
                anchors.verticalCenter: parent.verticalCenter
                visible: bar.recorder.finishing
                size: 14
            }

            UI.Label {
                anchors.verticalCenter: parent.verticalCenter
                size: 13
                font.features: { "tnum": 1 }
                // A report's recording stops by itself, so the bar says when.
                text: bar.recorder.finishing ? qsTr("Saving")
                    : bar.recorder.limit > 0 ? qsTr("%1 of %2").arg(bar.clock(bar.recorder.seconds)).arg(bar.clock(bar.recorder.limit))
                    : bar.clock(bar.recorder.seconds)
            }

            Level {
                visible: !bar.recorder.finishing && value >= 0
                iconName: "sound"
                value: bar.recorder.systemLevel
                tip: bar.recorder.systemSilent ? qsTr("Sound from this PC: silent") : qsTr("Sound from this PC: on")
            }
            // Shown when it is off as well: a voice that isn't being recorded
            // is found out too late.
            Level {
                visible: !bar.recorder.finishing
                iconName: value >= 0 ? "mic" : "mic-off"
                value: bar.recorder.microphoneLevel
                tip: value < 0 ? qsTr("Microphone: off") : bar.recorder.microphoneSilent ? qsTr("Microphone: silent") : qsTr("Microphone: on")
            }

            UI.Button {
                anchors.verticalCenter: parent.verticalCenter
                size: "small"
                kind: "primary"
                text: qsTr("Stop")
                enabled: !bar.recorder.finishing
                onClicked: bar.recorder.stop()
            }
        }
    }
}
