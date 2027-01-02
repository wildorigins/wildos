import QtQuick
import WildOS.Store
import WildOS.UI as UI

// A wide card under "For downtime" on the Wild OS page, on a colour of its
// own that stays dark in either scheme. Clicking it opens the app's page.
Rectangle {
    id: card

    property string appKey
    property string body

    signal activated(string key)

    // The button goes under the words where it would squeeze them.
    readonly property bool stacked: width < 148 + button.width + 200 * UI.Style.textScale
    implicitHeight: Math.max(72, words.implicitHeight + (stacked ? button.height + 12 : 0), button.implicitHeight) + 44
    radius: Metrics.radiusCard

    // Lightens under the pointer, as the list's rows do.
    Rectangle {
        anchors.fill: parent
        radius: card.radius
        color: Metrics.onPhotoAlpha(0.08)
        opacity: area.pressed ? 1 : area.containsMouse ? 0.6 : 0
    }

    OwnAppState {
        id: own
        appKey: card.appKey
    }

    AppPageArea {
        id: area
        anchors.fill: parent
        appKey: card.appKey
        onActivated: key => card.activated(key)
    }

    AppMenuArea {
        appKey: card.appKey
    }

    AppHover {
        appKey: card.appKey
    }

    AppIcon {
        id: icon
        x: 22
        anchors.verticalCenter: parent.verticalCenter
        size: 72
        source: own.app ? own.app.iconSource : ""
    }

    Column {
        id: words
        anchors.left: icon.right
        anchors.leftMargin: 18
        anchors.right: card.stacked ? parent.right : button.left
        anchors.rightMargin: card.stacked ? 22 : 18
        y: Math.round((parent.height - height - (card.stacked ? button.height + 12 : 0)) / 2)
        spacing: 4

        UI.Label {
            width: parent.width
            text: own.app ? own.app.name : ""
            size: 18
            font.weight: UI.Style.weightSemiBold
            color: Metrics.onPhoto
        }

        UI.Label {
            width: parent.width
            text: card.body
            size: 14
            lineHeightMode: Text.FixedHeight
            lineHeight: UI.Style.px(20)
            color: Metrics.onPhotoAlpha(0.72)
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }
    }

    StoreButton {
        id: button
        x: card.stacked ? words.x : parent.width - width - 22
        y: card.stacked ? words.y + words.height + 12 : Math.round((parent.height - height) / 2)
        look: "small"
        onDark: true
        app: own.app
        getLabel: own.getLabel
    }
}
