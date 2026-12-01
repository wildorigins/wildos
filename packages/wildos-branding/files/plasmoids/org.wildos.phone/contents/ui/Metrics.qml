pragma Singleton

import QtQuick

// The phone flyout as the Tray board draws it: 380 wide, 18 px inside a
// 1 px glass border and 18 px between sections.
QtObject {
    readonly property int flyoutWidth: 380
    readonly property int glassBorder: 1
    readonly property int pad: 18
    readonly property int sectionGap: 18
}
