import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.edgewidgets

// How busy the processor is now, the last minute as a scrolling graph and,
// in a card, a bar for each core. The heading carries its temperature.
EdgeWidget {
    id: widget

    readonly property bool strip: shape === "strip"
    readonly property bool shown: visible && Window.window !== null && Window.window.visible
    readonly property real padX: strip ? 12 : 13
    readonly property real padY: strip ? 9 : 11

    title: qsTr("Processor")
    iconName: "chip"
    stripWidth: 190
    implicitHeight: content.height + 2 * padY

    Uses {
        reading: Processor
        when: widget.shown
    }

    component Label: Text {
        font.family: UI.Style.fontFamily
        font.pixelSize: 13
        font.features: ({ "tnum": 1 })
        color: UI.Style.ink
        elide: Text.ElideRight
    }

    // The model's line graph: drawn once a second one step wider than the
    // widget, then slid left by that step over the second, so the motion
    // costs the GPU a move and not a repaint each frame.
    component Graph: Item {
        id: graph

        property var values: []
        property real ceiling: 100
        property color colour: UI.Style.accent
        // Without motion the graph still takes each new reading, it just
        // steps instead of sliding.
        property bool moving: true
        readonly property real step: width / Math.max(1, values.length - 2)

        function refresh() {
            canvas.requestPaint()
            if (moving) {
                slide.restart()
            } else {
                slide.stop()
                canvas.x = -step
            }
        }

        clip: true
        onValuesChanged: refresh()
        onColourChanged: canvas.requestPaint()
        onWidthChanged: canvas.requestPaint()

        Canvas {
            id: canvas

            width: graph.width + graph.step
            height: graph.height
            onPaint: {
                const ctx = getContext("2d")
                ctx.reset()
                const values = graph.values
                const h = height
                if (values.length < 2) {
                    return
                }
                ctx.beginPath()
                for (let i = 0; i < values.length; ++i) {
                    const px = i * graph.step
                    const py = h - 2 - Math.min(1, values[i] / graph.ceiling) * (h - 5)
                    if (i === 0) {
                        ctx.moveTo(px, py)
                    } else {
                        ctx.lineTo(px, py)
                    }
                }
                ctx.strokeStyle = graph.colour
                ctx.lineWidth = Math.max(1.5, h / 22)
                ctx.lineJoin = "round"
                ctx.stroke()
                ctx.lineTo((values.length - 1) * graph.step, h)
                ctx.lineTo(0, h)
                ctx.closePath()
                ctx.globalAlpha = 0.16
                ctx.fillStyle = graph.colour
                ctx.fill()
                ctx.globalAlpha = 1
            }
        }

        NumberAnimation {
            id: slide
            target: canvas
            property: "x"
            from: 0
            to: -graph.step
            duration: 1000
        }

        onMovingChanged: {
            if (!moving) {
                slide.stop()
                canvas.x = -step
            }
        }
    }

    Column {
        id: content

        x: 0
        y: 0
        width: widget.width - 2 * widget.padX
        spacing: widget.strip ? 4 : 6

        Item {
            width: parent.width
            height: 15

            Row {
                anchors.verticalCenter: parent.verticalCenter
                spacing: 6

                UI.Icon {
                    anchors.verticalCenter: parent.verticalCenter
                    name: widget.iconName
                    size: 13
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

            Label {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: Processor.temperature > 0
                text: qsTr("%1°").arg(Math.round(Processor.temperature))
                font.pixelSize: 12
                font.weight: UI.Style.weightMedium
                color: UI.Style.inkMuted
            }
        }

        Label {
            width: parent.width
            text: qsTr("%1%").arg(Math.round(Processor.usage))
            font.pixelSize: widget.strip ? 23 : 27
            font.weight: UI.Style.weightLight
        }

        Graph {
            width: parent.width
            height: widget.strip ? 26 : 34
            values: Processor.history
            moving: widget.animate
        }

        Row {
            id: cores

            visible: !widget.strip && Processor.cores.length > 0
            width: parent.width
            height: 22
            spacing: 3

            Repeater {
                model: Processor.cores.length

                Rectangle {
                    required property int index

                    anchors.bottom: parent.bottom
                    width: (cores.width - cores.spacing * (Processor.cores.length - 1)) / Processor.cores.length
                    height: cores.height * Math.max(8, Math.min(100, Processor.cores[index] || 0)) / 100
                    radius: 2
                    color: UI.Style.accent
                    opacity: 0.85

                    Behavior on height {
                        enabled: widget.animate
                        NumberAnimation { duration: 800; easing: UI.Style.easeOut }
                    }
                }
            }
        }
    }
}
