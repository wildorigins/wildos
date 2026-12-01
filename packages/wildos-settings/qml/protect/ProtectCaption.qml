pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI

// The small label over a card's list ("Done for you", "How it works")
// and, in the accent, the "Step 4 of 10" over each page's heading.
UI.Label {
    property bool accent: false

    size: 12
    font.weight: UI.Style.weightSemiBold
    color: accent ? UI.Style.accentText : UI.Style.inkSubtle
}
