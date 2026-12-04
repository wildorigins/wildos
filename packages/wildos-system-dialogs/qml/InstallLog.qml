import QtQuick
import WildOS.UI as UI

// The installer's own text under the bar, newest line at the bottom. It
// follows new lines as they come unless it has been scrolled back to read
// something. While the installer waits for an answer a caret sits after
// its question.
Rectangle {
    id: well

    property string text
    property bool caret: false

    radius: UI.Style.radiusSm
    color: InstallInk.well
    border.width: 1
    border.color: InstallInk.wellEdge
    clip: true

    // Only the end is drawn: a long install writes thousands of lines.
    readonly property string tail: {
        let t = text.endsWith("\n") ? text.slice(0, -1) : text;
        const lines = t.split("\n");
        return lines.length > 200 ? lines.slice(lines.length - 200).join("\n") : t;
    }

    Flickable {
        id: flick
        anchors.fill: parent
        anchors.leftMargin: 14
        anchors.rightMargin: 14
        anchors.topMargin: 12
        anchors.bottomMargin: 12
        contentWidth: width
        contentHeight: Math.max(height, words.implicitHeight)
        boundsBehavior: Flickable.StopAtBounds
        interactive: contentHeight > height

        property bool following: true
        onMovementEnded: following = contentY >= contentHeight - height - 2
        onContentHeightChanged: if (following) contentY = Math.max(0, contentHeight - height)
        onHeightChanged: if (following) contentY = Math.max(0, contentHeight - height)

        Text {
            id: words
            width: flick.width
            y: flick.contentHeight - implicitHeight
            text: well.tail
            textFormat: Text.PlainText
            wrapMode: Text.WrapAnywhere
            color: InstallInk.muted
            font.family: "Cascadia Mono"
            font.pixelSize: 12
            lineHeightMode: Text.FixedHeight
            lineHeight: 17

            TextMetrics {
                id: lastLine
                font: words.font
                text: well.tail.slice(well.tail.lastIndexOf("\n") + 1)
            }

            Rectangle {
                visible: well.caret && well.text.length > 0
                x: Math.min(words.width - width, lastLine.advanceWidth + (lastLine.text.endsWith(" ") ? 0 : 7))
                y: words.height - 16
                width: 7
                height: 14
                color: UI.Style.ink
            }
        }
    }
}
