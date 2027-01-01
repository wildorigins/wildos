pragma Singleton

import QtQuick
import org.kde.kirigami as Kirigami
import WildOS.UI as UI
import org.wildos.shell as WildOS

// Values from the Wild OS design tokens and the Taskbar artboard, kept in one
// place so the taskbar cannot drift from Start and the flyouts.
QtObject {
    // The system font chosen in Settings, as Start and the flyouts use it.
    readonly property string fontFamily: UI.Style.fontFamily
    // Settings > Personalisation > Text size sets the system font; 10 pt is
    // the Wild OS default, so 10 pt draws text at the design's sizes.
    readonly property real textScale: Math.max(0.75, Kirigami.Theme.defaultFont.pointSize / 10)

    function px(size: real): int {
        return Math.round(size * textScale);
    }
    function tracking(pixelSize: real): real {
        return UI.Style.tracking(pixelSize);
    }

    // Colours come from the shared tokens, so the buttons follow light and
    // dark mode, the accent and high contrast like Start beside them.
    readonly property color ink: UI.BarStyle.iconInk
    readonly property color accent: UI.BarStyle.accent
    readonly property color textOnAccent: UI.BarStyle.textOnAccent
    readonly property color warning: UI.BarStyle.warning

    readonly property color hover: UI.BarStyle.surfaceHover
    readonly property color pressed: UI.BarStyle.surfacePressed
    // The app in front sits on a soft highlight (LaunchStates, focused).
    readonly property color focused: UI.BarStyle.tone(0.10)
    readonly property color focusedHover: UI.BarStyle.tone(0.14)
    // Starting: a pale line in the accent and a faint glow that pulses
    // with it.
    readonly property color startingMark: UI.BarStyle.accentText
    readonly property color startingGlow: UI.BarStyle.tone(0.07)
    readonly property color attention: Qt.rgba(UI.BarStyle.warning.r, UI.BarStyle.warning.g, UI.BarStyle.warning.b, 0.22)
    // The speaker badge is a solid disc, lighter than the bar in dark mode
    // so it stands out from it.
    readonly property color badge: UI.BarStyle.contrast ? UI.BarStyle.windowOpaque : UI.BarStyle.dark ? "#41444f" : "#ffffff"
    readonly property color badgeHover: Qt.tint(badge, UI.BarStyle.surfacePressed)
    readonly property color badgeBorder: UI.BarStyle.borderControl
    readonly property color progressTrack: UI.BarStyle.tone(0.22)

    // The artboard's app buttons: 48 px square, 12 px corners, 4 px apart.
    // Icons are trimmed to their visible shape and drawn as tall as the Start
    // glyph's dots (16.6 of 24 units in a 30 px box), not the artboard's
    // 34 px, which towered over Start and Task view on the docked bar. The
    // running mark is 6 by 3 px, 2 px off the bottom; the focused one 18 px
    // (LaunchStates).
    // Settings > Personalisation > Taskbar > Size: these are the Standard
    // sizes, and the buttons scale with the bar (1 at Standard).
    readonly property real s: WildOS.TaskbarStyle.scale
    // On the left or right the taskbar is a rail and the buttons run down
    // it. The running mark then stands upright on the screen edge side of
    // the icon, and popups open beside the bar.
    readonly property bool vertical: WildOS.TaskbarStyle.vertical
    readonly property bool leftEdge: WildOS.TaskbarStyle.edge === "left"
    readonly property bool topEdge: WildOS.TaskbarStyle.edge === "top"
    // Floating, a button is as long as its highlight, a square as tall as
    // every other on the bar, and as deep as the pill, so a click above or
    // below the highlight counts too (TaskbarStyle has the measurements).
    readonly property bool spaced: WildOS.TaskbarStyle.spaced
    readonly property int button: spaced ? WildOS.TaskbarStyle.highlightHeight : Math.round(48 * s)
    readonly property int across: spaced ? WildOS.TaskbarStyle.pillHeight : button
    // Kept before the first button, where the panel leaves too little.
    readonly property int lead: WildOS.TaskbarStyle.buttonLead
    // With more apps open than the taskbar has room for, the buttons
    // narrow to this before anything is pushed off the bar: the 21 px icon
    // with a little shading either side.
    readonly property int buttonNarrow: Math.round(32 * s)
    // With the window's name beside the icon, and the least that still
    // leaves a few letters of it.
    readonly property int named: Math.round(160 * s)
    readonly property int namedNarrow: button + Math.round(40 * s)
    readonly property int buttonRadius: Math.round(12 * s)
    // The shading behind an active, hovered or pressed button sits 4 px in
    // from the button, a 40 px square with 8 px corners, so it keeps clear
    // of the top and bottom of the 52 px bar.
    readonly property int insetAlong: spaced ? 0 : Math.round(4 * s)
    readonly property int insetAcross: spaced ? WildOS.TaskbarStyle.pillGap : Math.round(4 * s)
    readonly property int highlightRadius: spaced ? WildOS.TaskbarStyle.highlightRadius : Math.round(8 * s)
    readonly property int icon: Math.round(21 * s)
    readonly property int gap: spaced ? WildOS.TaskbarStyle.buttonGap : Math.round(4 * s)
    readonly property int markWidth: Math.round(6 * s)
    readonly property int markFocusedWidth: Math.round(18 * s)
    readonly property int startingWidth: Math.round(22 * s)
    readonly property int startingCycle: 1600
    readonly property int markHeight: 3
    readonly property int markBottom: spaced ? WildOS.TaskbarStyle.pillGap + Math.round(3 * s) : Math.round(2 * s)
    readonly property color mark: UI.BarStyle.tone(0.7)

    // The press dip: down to 0.86 and back to full size.
    readonly property real dipScale: 0.86
    // The dip is a third down and two thirds back up, inside one quick
    // motion, so it keeps pace with KDE's animation speed and stops with
    // reduced motion.
    readonly property int dipDown: Math.round(UI.Style.motionFast / 3)
    readonly property int dipUp: UI.Style.motionFast - dipDown

    readonly property int hoverDuration: UI.Style.hoverDuration
    readonly property int menuWidth: 280
}
