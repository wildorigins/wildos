import QtQuick
import QtQuick.Window
import WildOS.UI as UI
import org.wildos.edgewidgets

// The three apps using the most of the processor, each with all of its
// processes counted, named and drawn as in Start.
EdgeWidget {
    id: widget

    readonly property bool strip: shape === "strip"
    readonly property bool shown: visible && Window.window !== null && Window.window.visible
    readonly property real padX: strip ? 12 : 13
    readonly property real padY: strip ? 9 : 11

    title: qsTr("Using the most")
    iconName: "top-apps"
    stripWidth: 230
    implicitHeight: content.height + 2 * padY

    Uses {
        reading: TopApps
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

        // By count, so the rows stay put while their figures change. A
        // strip has room for two.
        Repeater {
            model: Math.min(TopApps.apps.length, widget.strip ? 2 : 3)

            Item {
                id: app

                required property int index
                readonly property var entry: TopApps.apps[index] || ({ name: "", icon: "", usage: 0 })

                width: content.width
                height: 18

                UI.ThemeIcon {
                    id: icon

                    anchors.verticalCenter: parent.verticalCenter
                    width: 18
                    height: 18
                    name: app.entry.icon.length > 0 ? app.entry.icon : "application-x-executable"
                    fallback: "application-x-executable"
                }

                Label {
                    anchors.left: icon.right
                    anchors.leftMargin: 8
                    anchors.right: usage.left
                    anchors.rightMargin: 8
                    anchors.verticalCenter: parent.verticalCenter
                    text: app.entry.name
                    font.weight: UI.Style.weightMedium
                }

                Label {
                    id: usage

                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    text: app.entry.usage < 1 ? qsTr("<1%") : qsTr("%1%").arg(Math.round(app.entry.usage))
                    color: UI.Style.inkMuted
                }
            }
        }

        Label {
            visible: TopApps.apps.length === 0
            width: parent.width
            text: qsTr("Nothing busy right now")
            font.pixelSize: 12
            color: UI.Style.inkMuted
        }
    }
}
