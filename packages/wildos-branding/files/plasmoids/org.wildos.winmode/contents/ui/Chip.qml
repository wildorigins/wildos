import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI
import org.wildos.shell as WildOS

// The taskbar item from board 4.13: the window-with-shield mark that
// Settings uses for Windows apps, its status dot, and two lines, "Windows
// mode" and the state. It sits at the left end of the bar in both styles,
// unless Settings puts it by the clock, and carries its own gap from the
// screen edge, so the bar needs no spacer before it. Docked it is a 40 px button with 8 px corners, 8 px in.
// Floating, its pill is the button and starts 17 px in, as far as the status
// pill is from the right. It takes no room at all until Windows mode is set
// up or when it is turned off. On a rail at the left or right the two lines
// are too wide for the bar, so it is the mark alone in a square, and the
// state is left to its tooltip.
MouseArea {
    id: chip

    required property var winmode

    // The taskbar's size: 1 at Standard, the button in proportion and its
    // two lines a little, as the clock's are.
    readonly property real s: WildOS.TaskbarStyle.scale
    readonly property real textScale: (11 + 0.03 * WildOS.TaskbarStyle.height) / (11 + 0.03 * 52)
    readonly property bool spaced: WildOS.TaskbarStyle.spaced
    // Set by the panel when no other button shares the pill, which is then
    // the button: it lights up whole, with nothing drawn inside.
    property alias barHighlight: button
    property bool barAlone: false
    readonly property bool whole: spaced && barAlone
    // A larger floating bar has a wider gap inside its pill, and the pill
    // stays 17 px from the screen's edge.
    readonly property bool byClock: WildOS.TaskbarStyle.winModePlace === "clock"
    readonly property int edge: byClock ? (spaced ? WildOS.TaskbarStyle.buttonLead : Math.round(4 * s)) : whole ? Math.max(13, 5 + WildOS.TaskbarStyle.pillGap) : spaced ? WildOS.TaskbarStyle.buttonLead
        : Math.round((WildOS.TaskbarStyle.floating ? 13 : 8) * s)
    // The words are 16 px from the pill's left end and 18 from its right.
    readonly property int padLeft: whole ? Math.round(16 * s) - WildOS.TaskbarStyle.pillGap : Math.round(10 * s)
    readonly property int padBoth: whole ? Math.round(34 * s) - 2 * WildOS.TaskbarStyle.pillGap : Math.round(22 * s)
    readonly property real boxAlong: vertical ? boxAcross : (spaced ? Math.ceil(row.implicitWidth) : row.implicitWidth) + padBoth
    readonly property int boxAcross: spaced ? WildOS.TaskbarStyle.highlightHeight : Math.round(40 * s)
    property bool wasExpanded: false

    readonly property bool vertical: WildOS.TaskbarStyle.vertical
    readonly property real fullWidth: edge + boxAlong
    readonly property real fullHeight: edge + boxAlong
    Layout.minimumWidth: !winmode.shown ? 0 : vertical ? boxAcross : fullWidth
    Layout.preferredWidth: Layout.minimumWidth
    Layout.maximumWidth: Layout.minimumWidth
    Layout.minimumHeight: !winmode.shown ? 0 : vertical ? fullHeight : boxAcross
    Layout.preferredHeight: vertical ? Layout.minimumHeight : -1
    Layout.maximumHeight: vertical ? Layout.minimumHeight : Number.POSITIVE_INFINITY
    // Plasma shows the compact representation itself whatever it says, so
    // hiding is no width and nothing drawn.
    enabled: winmode.shown

    hoverEnabled: true
    acceptedButtons: Qt.LeftButton | Qt.RightButton
    Accessible.role: Accessible.Button
    Accessible.name: qsTr("Windows mode: %1").arg(winmode.stateText)
    Accessible.description: winmode.toolTipSubText

    // Remembering the state at press time stops a click that closes the popup
    // (it loses focus first) from opening it again straight away.
    onPressed: mouse => {
        if (mouse.button === Qt.LeftButton) {
            wasExpanded = winmode.expanded;
        }
    }
    onClicked: mouse => {
        if (mouse.button === Qt.RightButton) {
            openMenu(mouse.x, mouse.y);
        } else {
            winmode.expanded = !wasExpanded;
        }
    }

    // A right click gives the one thing the state calls for and the way to
    // its settings; everything else stays in the panel a left click opens.
    // It opens in a window of its own, above the taskbar, as the taskbar is
    // too short to hold it, or beside a rail at the left or right.
    function openMenu(px: real, py: real): void {
        const entries = [];
        const base = winmode.settingUp ? "" : winmode.baseLevel;
        const free = !winmode.busyAction;
        if (base === "off") {
            entries.push({ text: qsTr("Start Windows mode"), icon: "play", enabled: free, run: () => winmode.power("start") });
        } else if (base === "paused" || base === "saved") {
            entries.push({ text: qsTr("Resume"), icon: "play", enabled: free, run: () => winmode.power("resume") });
        } else if (base === "running" && winmode.system !== null && winmode.system.vm === "running") {
            entries.push({ text: qsTr("Pause"), icon: "media-pause", enabled: free, run: () => winmode.power("pause") });
        }
        if (entries.length > 0) {
            entries.push({ separator: true });
        }
        entries.push({ text: qsTr("Windows mode settings"), icon: "menu-settings", run: () => winmode.openSettings() });
        menu.entries = entries;
        if (chip.vertical || chip.byClock) {
            const at = WildOS.TaskbarStyle.popupPosition(chip, menu.implicitWidth, menu.implicitHeight, px, py);
            menu.x = Math.round(at.x);
            menu.y = Math.round(at.y);
        } else {
            const scene = chip.mapToItem(null, 0, 0);
            menu.x = Math.round(Math.max(chip.edge, px - menu.implicitWidth / 2));
            menu.y = Math.round(-scene.y - 12 - menu.implicitHeight);
        }
        menu.open();
    }

    UI.Menu {
        id: menu
        popupType: T.Popup.Window
        minimumWidth: 220
    }

    Item {
        id: box
        visible: chip.winmode.shown
        x: chip.vertical ? Math.round((chip.width - width) / 2) : chip.edge
        y: chip.vertical ? chip.edge : Math.round((chip.height - height) / 2)
        width: chip.vertical ? chip.boxAcross : chip.boxAlong
        height: chip.vertical ? chip.boxAlong : chip.boxAcross

        // Docked, the item has a faint box of its own at rest. A floating
        // pill is box enough.
        WildOS.BarHighlight {
            id: button
            alone: chip.barAlone
            along: chip.boxAlong
            dockedAcross: chip.boxAcross
            dockedRadius: UI.Style.radiusSm * chip.s
            color: chip.pressed ? UI.BarStyle.surfacePressed
                : chip.spaced ? (chip.winmode.expanded ? UI.BarStyle.surfaceSelected : chip.containsMouse ? UI.BarStyle.surfaceHover : UI.BarStyle.surfaceHoverClear)
                : chip.winmode.expanded || chip.containsMouse ? UI.BarStyle.tone(0.12) : UI.BarStyle.tone(0.07)
            border.width: chip.spaced ? 0 : 1
            border.color: chip.winmode.expanded ? UI.BarStyle.tone(0.10) : "transparent"
            Behavior on color {
                ColorAnimation { duration: UI.Style.hoverDuration }
            }
        }

        RowLayout {
            id: row
            x: chip.vertical ? Math.round((box.width - implicitWidth) / 2) : chip.padLeft
            anchors.verticalCenter: parent.verticalCenter
            spacing: Math.round(10 * chip.s)

            Item {
                id: mark
                readonly property real m: Math.round(20 * chip.s)
                Layout.preferredWidth: m
                Layout.preferredHeight: m

                UI.Icon {
                    anchors.fill: parent
                    name: "windowsapps"
                    size: mark.m
                    strokeWidth: 1.8
                    color: UI.BarStyle.ink
                }

                // A ring of the bar's colour around the dot keeps it apart
                // from the mark's stroke underneath.
                Rectangle {
                    visible: chip.winmode.level !== "settingup"
                    x: mark.m + 3 - width
                    y: mark.m + 2 - height
                    width: 12
                    height: 12
                    radius: 6
                    color: Tones.bar

                    StatusDot {
                        anchors.centerIn: parent
                        level: chip.winmode.level
                        dark: UI.BarStyle.dark
                    }
                }

                // Setting up (board 9.11): a 14 px ring that fills with
                // setup's progress, on a disc of the bar's colour 1.5 px
                // wider, 4 px out from the mark's corner.
                Rectangle {
                    visible: chip.winmode.level === "settingup"
                    x: mark.m + 4 - width
                    y: mark.m + 3 - height
                    width: 17
                    height: 17
                    radius: width / 2
                    color: Tones.bar

                    ProgressRing {
                        anchors.centerIn: parent
                        size: 14
                        thickness: 2.4
                        value: chip.winmode.setupPercent / 100
                    }
                }
            }

            ColumnLayout {
                visible: !chip.vertical
                spacing: 1

                UI.Label {
                    text: qsTr("Windows mode")
                    size: 12 * chip.textScale
                    font.weight: UI.Style.weightSemiBold
                    lineHeight: 1.2
                    color: UI.BarStyle.ink
                }

                UI.Label {
                    text: chip.winmode.stateText
                    size: 11 * chip.textScale
                    lineHeight: 1.2
                    color: chip.winmode.level === "attention" ? Tones.dot("attention", UI.BarStyle.dark) : UI.BarStyle.inkMuted
                }
            }
        }
    }
}
