pragma Singleton

import QtCore
import QtQuick

// Settings > Appearance's layout choices, read by the list and the reading
// pane alike, so a change shows everywhere at once.
Settings {
    category: "Layout"
    // "roomy", "cosy" or "compact", Outlook's names for the list's spacing.
    property string density: "cosy"
    // The list's and the reading pane's text, 85% to 130%.
    property real textScale: 1
    // The buttons a message shows while the pointer is on it, up to four,
    // in this order.
    property var quickActions: ["archive", "delete", "flag", "read"]
}
