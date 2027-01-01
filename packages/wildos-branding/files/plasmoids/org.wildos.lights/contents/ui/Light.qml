import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI
import org.wildos.shell as WildOS

// The taskbar light: a 36 px tall pill, 10 px padding, its device's colour
// at 20% behind a 17 px icon and a 7 px dot, amber for the microphone and
// green for the camera; both pills when both are in use. A device switched
// off for every app, and not in use, shows its struck-through icon in a
// plain 32 px cell with the shield's 32 by 40 hover, so the switch can be
// found again. On a rail at the left or right the pills stack in a column,
// and the off cell turns on its side to 40 by 32 as the shield's does.
MouseArea {
    id: light

    required property var lights

    property bool wasExpanded: false

    readonly property var pills: [
        { name: "microphone", on: lights.micInUse, off: lights.microphone.blocked, color: lights.barAmber, path: Glyphs.mic, offPath: Glyphs.micOff },
        { name: "camera", on: lights.cameraInUse, off: lights.camera.blocked, color: lights.barGreen, path: Glyphs.camera, offPath: Glyphs.cameraOff }
    ].filter(p => p.on || p.off)

    // The taskbar's size: 1 at Standard, the lights in proportion.
    readonly property real s: WildOS.TaskbarStyle.scale
    readonly property bool vertical: WildOS.TaskbarStyle.vertical

    Layout.minimumWidth: !lights.shown ? 0 : vertical ? column.implicitWidth : row.implicitWidth
    Layout.preferredWidth: Layout.minimumWidth
    Layout.maximumWidth: Layout.minimumWidth
    Layout.minimumHeight: !vertical ? Math.round(44 * s) : lights.shown ? column.implicitHeight : 0
    Layout.preferredHeight: vertical ? Layout.minimumHeight : -1
    Layout.maximumHeight: vertical ? Layout.minimumHeight : Number.POSITIVE_INFINITY

    hoverEnabled: true
    acceptedButtons: Qt.LeftButton | Qt.RightButton
    Accessible.role: Accessible.Button
    Accessible.name: lights.summary
    Accessible.description: lights.toolTipSubText

    // Remembering the state at press time stops a click that closes the popup
    // (it loses focus first) from opening it again straight away.
    onPressed: mouse => {
        if (mouse.button === Qt.LeftButton) {
            wasExpanded = lights.expanded;
        }
    }
    onClicked: mouse => {
        if (mouse.button === Qt.RightButton) {
            openMenu(mouse.x, mouse.y);
        } else {
            lights.expanded = !wasExpanded;
        }
    }

    // A right click leads to the week's use in History. It opens in a
    // window of its own, above the taskbar, as the taskbar is too short to
    // hold it, or beside a rail at the left or right.
    function openMenu(px: real, py: real): void {
        menu.entries = [
            { text: qsTr("Camera and microphone history"), icon: "clock", run: () => lights.openHistory() }
        ];
        if (light.vertical) {
            const at = WildOS.TaskbarStyle.popupPosition(light, menu.implicitWidth, menu.implicitHeight, px, py);
            menu.x = Math.round(at.x);
            menu.y = Math.round(at.y);
        } else {
            const scene = light.mapToItem(null, 0, 0);
            menu.x = Math.round(px - menu.implicitWidth / 2);
            menu.y = Math.round(-scene.y - 12 - menu.implicitHeight);
        }
        menu.open();
    }

    UI.Menu {
        id: menu
        popupType: T.Popup.Window
        minimumWidth: 220
    }

    Row {
        id: row
        anchors.verticalCenter: parent.verticalCenter
        spacing: Math.round(4 * light.s)
        visible: light.lights.shown && !light.vertical

        Repeater {
            model: light.vertical ? [] : light.pills
            delegate: pillDelegate
        }
    }

    // The rail's own stack. A positioner of its own rather than a Grid in
    // place of the row, so the row keeps centring each pill as it always has.
    Column {
        id: column
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: Math.round(4 * light.s)
        visible: light.lights.shown && light.vertical

        Repeater {
            model: light.vertical ? light.pills : []
            delegate: pillDelegate
        }
    }

    Component {
        id: pillDelegate

        Rectangle {
            id: pill
            required property var modelData
            readonly property bool lit: modelData.on
            anchors.verticalCenter: light.vertical ? undefined : parent.verticalCenter
            anchors.horizontalCenter: light.vertical ? parent.horizontalCenter : undefined
            readonly property bool spaced: WildOS.TaskbarStyle.spaced && !light.vertical
            width: Math.round((lit ? 10 + 17 + 7 + 7 + 10 : light.vertical ? 40 : 32) * light.s)
            height: spaced ? WildOS.TaskbarStyle.highlightHeight : Math.round((lit ? 36 : light.vertical ? 32 : 40) * light.s)
            radius: spaced ? WildOS.TaskbarStyle.highlightRadius : (lit ? 10 : UI.Style.radiusSm) * light.s
            color: {
                const c = modelData.color;
                const base = lit ? Qt.rgba(c.r, c.g, c.b, 0.20) : UI.BarStyle.surfaceHoverClear;
                if (light.pressed) {
                    return lit ? Qt.rgba(c.r, c.g, c.b, 0.34) : UI.BarStyle.surfacePressed;
                }
                if (light.lights.expanded || light.containsMouse) {
                    return lit ? Qt.rgba(c.r, c.g, c.b, 0.28) : light.lights.expanded ? UI.BarStyle.surfaceSelected : UI.BarStyle.surfaceHover;
                }
                return base;
            }
            Behavior on color {
                ColorAnimation { duration: UI.Style.hoverDuration }
            }

            UI.Glyph {
                visible: pill.lit
                x: Math.round(10 * light.s)
                anchors.verticalCenter: parent.verticalCenter
                width: Math.round(17 * light.s)
                height: width
                path: pill.modelData.path
                strokeWidth: 2.2
                color: pill.modelData.color
            }

            Rectangle {
                visible: pill.lit
                x: Math.round((10 + 17 + 7) * light.s)
                anchors.verticalCenter: parent.verticalCenter
                width: Math.round(7 * light.s)
                height: width
                radius: width / 2
                color: pill.modelData.color
            }

            UI.Glyph {
                visible: !pill.lit
                anchors.centerIn: parent
                width: Math.round(16 * light.s)
                height: width
                path: pill.modelData.offPath
                strokeWidth: 2
                color: UI.BarStyle.iconInk
            }
        }
    }
}
