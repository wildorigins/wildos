pragma Singleton

import QtQuick

// The phone drawer as drawn: 380 wide, 18 px inside a 1 px glass border and
// 16 px between its parts. The phone in it is 300 by 650 before scaling.
QtObject {
    readonly property int flyoutWidth: 380
    readonly property int glassBorder: 1
    readonly property int pad: 18
    readonly property int sectionGap: 16

    readonly property int phoneWidth: 300
    readonly property int phoneHeight: 650
    readonly property real smallScale: 0.455
    readonly property real liveScale: 0.84
    // What of a screen's height the drawer cannot give the phone: the
    // taskbar, the gaps and the rows above and below it.
    readonly property int besidePhone: 264
}
