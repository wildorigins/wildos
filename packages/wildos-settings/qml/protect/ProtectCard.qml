pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI

// The set-up's raised card: 12px corners, a hairline edge, 16 by 18
// padding. `sunken` is the darker panel that holds "What this protects
// you from".
Rectangle {
    id: card

    property bool sunken: false
    property real padV: sunken ? 18 : 16
    property real padH: sunken ? 20 : 18
    default property alias content: inner.data

    implicitWidth: inner.implicitWidth + padH * 2
    implicitHeight: inner.childrenRect.height + padV * 2
    radius: 12
    color: sunken ? (UI.Style.dark ? Qt.rgba(0, 0, 0, 0.18) : Qt.rgba(0, 0, 0, 0.03)) : UI.Style.surfaceRaised
    border.width: 1
    border.color: UI.Style.borderSubtle

    Item {
        id: inner
        x: card.padH
        y: card.padV
        width: card.width - card.padH * 2
        height: childrenRect.height
    }
}
