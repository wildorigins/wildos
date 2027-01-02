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

    implicitHeight: Math.max(72, words.implicitHeight, button.implicitHeight) + 44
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
        anchors.right: button.left
        anchors.rightMargin: 18
        anchors.verticalCenter: parent.verticalCenter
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
        anchors.right: parent.right
        anchors.rightMargin: 22
        anchors.verticalCenter: parent.verticalCenter
        look: "small"
        onDark: true
        app: own.app
        getLabel: own.getLabel
    }
}
