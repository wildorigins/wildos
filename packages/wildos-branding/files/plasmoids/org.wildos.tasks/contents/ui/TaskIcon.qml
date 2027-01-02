/*
    SPDX-FileCopyrightText: 2026 Wild OS <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

import QtQuick
import WildOS.UI as UI

// An app's icon on its taskbar button, sized by the artwork's visible shape
// so every app sits at the same height whatever padding its icon file has.
//
// ThemeIcon lets a wide icon (Mail, Terminal, Slides) run up to a quarter
// wider than it is tall, but it cannot draw past its own box: a box only
// the icon's height cut the sides off those. So the box is a quarter wider
// and the icon takes Style.icon of it, the same size as before.
//
// The box is also a whole number of screen pixels at 125% and 150%, so
// BarIcon has nothing to round and the icon keeps its exact size. Box and
// icon both leave an even number of pixels of the button over, half for each
// side: a 21 px icon on a 48 px button always sat to the right (#912).
UI.BarIcon {
    // The button the icon sits in the middle of.
    required property Item button

    // The button as it is, which on a full bar is narrower than Style.button.
    readonly property int room: Math.round(button.width * dpr)
    readonly property real drawn: {
        const side = Math.round(Style.icon * dpr);
        return (side + (room - side) % 2) / dpr;
    }
    readonly property int box: {
        let side = Math.ceil(drawn * 1.25);
        for (let tries = 0; tries < 16 && (Math.abs(side * dpr - Math.round(side * dpr)) > 0.01
                                           || (room - Math.round(side * dpr)) % 2 !== 0); ++tries) {
            ++side;
        }
        return side;
    }
    within: button
    iconSize: box
    trim: true
    contentScale: drawn / box
}
