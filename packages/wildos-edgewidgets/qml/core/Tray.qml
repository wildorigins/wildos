import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI
import "../widgets/registry.js" as Registry
import org.wildos.edgewidgets

// The widgets not on this display (the model's "More widgets"): drag one
// onto an edge, or click it to add it to the edge used last. Widgets this
// PC can't have are left out, and Weather says it goes online.
UI.Glass {
    id: tray

    required property var owner
    required property var controller

    readonly property var unused: {
        const placed = owner.placed();
        return Registry.ids().filter(id => placed.indexOf(id) < 0);
    }
    readonly property int shownCount: {
        let n = 0;
        for (let i = 0; i < chips.count; ++i) {
            const chip = chips.itemAt(i);
            if (chip && chip.visible) {
                ++n;
            }
        }
        return n;
    }

    function hint(edge) {
        switch (edge) {
        case "left":
            return qsTr("Drag a widget onto any edge of the screen, or click it to add it to the left-hand edge.");
        case "top":
            return qsTr("Drag a widget onto any edge of the screen, or click it to add it to the top edge.");
        case "bottom":
            return qsTr("Drag a widget onto any edge of the screen, or click it to add it to the bottom edge.");
        default:
            return qsTr("Drag a widget onto any edge of the screen, or click it to add it to the right-hand edge.");
        }
    }

    level: "panel"
    implicitHeight: column.implicitHeight + 2 * 24

    ColumnLayout {
        id: column
        x: 24
        y: 24
        width: parent.width - 48
        spacing: 14

        UI.Label {
            Layout.fillWidth: true
            text: qsTr("Widgets")
            size: 18
            font.weight: UI.Style.weightSemiBold
            Accessible.role: Accessible.Heading
        }

        UI.Label {
            Layout.fillWidth: true
            text: tray.hint(tray.owner.lastEdge)
            size: 13
            color: UI.Style.inkMuted
            wrapMode: Text.Wrap
        }

        Flow {
            Layout.fillWidth: true
            spacing: 8

            Repeater {
                id: chips
                model: tray.unused

                Rectangle {
                    id: chip

                    required property string modelData

                    visible: probe.available
                    width: chipRow.implicitWidth + 24
                    height: chipRow.implicitHeight + 16
                    radius: 9
                    color: chipArea.pressed ? UI.Style.surfacePressed : chipArea.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceControl
                    readonly property string title: probe.title

                    Accessible.role: Accessible.Button
                    Accessible.name: probe.online ? qsTr("%1, goes online").arg(probe.title) : probe.title
                    Accessible.onPressAction: tray.owner.add(chip.modelData)

                    // Loaded unseen, only to learn its name, icon and
                    // whether this PC can have it.
                    WidgetHost {
                        id: probe
                        visible: false
                        widgetId: chip.modelData
                    }

                    RowLayout {
                        id: chipRow
                        anchors.centerIn: parent
                        spacing: 8

                        UI.Icon {
                            name: probe.iconName
                            size: 15
                            color: UI.Style.iconMuted
                        }

                        UI.Label {
                            text: probe.title
                            size: 13.5
                        }

                        UI.Label {
                            visible: probe.online
                            text: qsTr("Goes online")
                            size: 12
                            color: UI.Style.inkMuted
                        }
                    }

                    MouseArea {
                        id: chipArea
                        anchors.fill: parent
                        hoverEnabled: true
                        preventStealing: true
                        cursorShape: Qt.PointingHandCursor

                        property point pressedAt
                        property bool dragging: false

                        onPressed: (mouse) => {
                            pressedAt = Qt.point(mouse.x, mouse.y);
                            dragging = false;
                        }
                        onPositionChanged: (mouse) => {
                            if (!pressed) {
                                return;
                            }
                            if (!dragging && Math.hypot(mouse.x - pressedAt.x, mouse.y - pressedAt.y) > 4) {
                                dragging = true;
                                tray.controller.beginDrag(chip.modelData, "", chip, pressedAt, probe.title);
                            }
                            if (dragging) {
                                tray.controller.moveDrag(mapToItem(null, mouse.x, mouse.y));
                            }
                        }
                        onReleased: {
                            if (dragging) {
                                dragging = false;
                                tray.controller.endDrag();
                            }
                        }
                        onCanceled: {
                            if (dragging) {
                                dragging = false;
                                tray.controller.cancelDrag();
                            }
                        }
                        onClicked: {
                            if (!dragging) {
                                tray.owner.add(chip.modelData);
                            }
                        }
                    }
                }
            }
        }

        UI.Label {
            visible: tray.shownCount === 0
            Layout.fillWidth: true
            text: qsTr("Every widget is on the screen.")
            size: 13
            color: UI.Style.inkMuted
        }

        UI.Button {
            Layout.alignment: Qt.AlignRight
            kind: "primary"
            text: qsTr("Done")
            onClicked: EdgeApp.finishEditing()
        }
    }
}
