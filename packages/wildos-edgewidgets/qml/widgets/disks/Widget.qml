import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.edgewidgets

// Free space on each disk the person would recognise, with a bar of how
// full it is: the system disk first, then a separate home and any drives
// they mounted.
EdgeWidget {
    id: widget

    readonly property bool strip: shape === "strip"
    readonly property bool shown: visible && Window.window !== null && Window.window.visible
    readonly property real padX: strip ? 12 : 13
    readonly property real padY: strip ? 9 : 11
    readonly property real gib: 1024 * 1024 * 1024
    // A strip has room for two.
    readonly property int count: Math.min(Disks.disks.length, strip ? 2 : 4)

    function free(bytes) {
        const gigabytes = bytes / gib
        if (gigabytes >= 1000) {
            return qsTr("%1 TB free").arg((gigabytes / 1024).toLocaleString(Qt.locale(), "f", 1))
        }
        return qsTr("%1 GB free").arg(gigabytes.toLocaleString(Qt.locale(), "f", gigabytes < 10 ? 1 : 0))
    }

    title: qsTr("Disks")
    iconName: "drive"
    stripWidth: 220
    implicitHeight: content.height + 2 * padY

    Uses {
        reading: Disks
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

        // By count, so new figures update the rows in place.
        Repeater {
            model: widget.count

            Column {
                id: disk

                required property int index
                readonly property var entry: Disks.disks[index] || ({ name: "", total: 0, free: 0 })

                width: content.width
                spacing: widget.strip ? 4 : 6

                Item {
                    width: parent.width
                    height: 17

                    Label {
                        anchors.left: parent.left
                        anchors.right: free.left
                        anchors.rightMargin: 8
                        anchors.verticalCenter: parent.verticalCenter
                        text: disk.entry.name
                        font.weight: UI.Style.weightMedium
                    }

                    Label {
                        id: free

                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        text: widget.free(disk.entry.free)
                        color: UI.Style.inkMuted
                    }
                }

                Rectangle {
                    width: parent.width
                    height: 5
                    radius: 3
                    color: UI.Style.surfaceTrack
                    clip: true

                    Rectangle {
                        height: parent.height
                        width: disk.entry.total > 0 ? parent.width * (1 - disk.entry.free / disk.entry.total) : 0
                        radius: 3
                        color: UI.Style.accent

                        Behavior on width {
                            enabled: widget.animate
                            NumberAnimation { duration: 800; easing: UI.Style.easeOut }
                        }
                    }
                }
            }
        }
    }
}
