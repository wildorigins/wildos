pragma Singleton

import WildOS.UI

// The design tokens for what is drawn straight on the taskbar: its icons,
// text, marks and highlights, not the flyouts and menus it opens. They are
// Style's own while the taskbar has its background. Without one (Settings >
// Personalisation > Taskbar) only the wallpaper is behind them, so they are
// the light tokens on a pale picture and the dark ones on any other.
StyleTokens {
    // High contrast keeps the taskbar solid whatever was chosen.
    readonly property bool bare: !Theme.taskbarBackground && !Theme.highContrast

    dark: bare ? !Theme.taskbarOnPale : Theme.dark
}
