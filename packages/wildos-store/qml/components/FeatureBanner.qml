import QtQuick
import QtQuick.Effects
import WildOS.Store
import WildOS.UI as UI

// The Wild OS page's banner (board 13.11): one of our apps at a time on a
// flat colour that stays dark in either scheme, with its words and button
// at the left and a picture of it running off the right and bottom edges.
// Clicking it opens the page of the app pictured, and each icon its own.
Item {
    id: banner

    // Each { keys, colour, title, body, shot }.
    property var features: []
    property int current: 0

    signal activated(string key)

    // Nothing to show until the catalogue is read.
    readonly property var feature: features[current] ?? { keys: [], colour: "transparent", title: "", body: "" }
    readonly property var keys: feature.keys

    readonly property var apps: Catalog.catalogRevision >= 0 ? keys.map(k => Catalog.app(k)).filter(a => !!a) : []
    // Whatever is missing comes first, so the button puts it back; with
    // everything here it opens the first of them.
    readonly property var missing: Catalog.stateRevision >= 0 ? apps.filter(a => !a.installed) : []
    readonly property var target: missing.length > 0 ? missing[0] : apps.length > 0 ? apps[0] : null
    readonly property real bytes: Catalog.stateRevision >= 0 ? keys.map(k => Catalog.appSize(k)).reduce((sum, b) => b < 0 ? sum : sum + b, 0) : 0

    readonly property real shotX: 468
    readonly property bool pictured: width >= shotX + 90

    implicitHeight: Math.max(352, words.implicitHeight + 40 + 22)

    onCurrentChanged: {
        if (UI.Style.reducedMotion) {
            return;
        }
        wordsIn.jump(0);
        wordsIn.to = 1;
        shotIn.jump(0);
        shotLater.restart();
    }

    UI.Spring {
        id: wordsIn
        motion: UI.Style.springArrive
        to: 1
        Component.onCompleted: jump(1)
    }

    UI.Spring {
        id: shotIn
        motion: UI.Style.springArrive
        to: 1
        Component.onCompleted: jump(1)
    }

    // The picture follows the words by a moment.
    Timer {
        id: shotLater
        interval: 60
        onTriggered: shotIn.to = 1
    }

    Item {
        id: art
        anchors.fill: parent
        visible: false
        layer.enabled: true

        Rectangle {
            anchors.fill: parent
            color: banner.feature.colour
        }

        Item {
            x: banner.shotX
            y: 48 + 10 * (1 - shotIn.value)
            width: 700
            height: shots.height
            // Opacity, here and on the pictures: inside a hidden layer a
            // change to visible never reaches the scene.
            opacity: banner.pictured ? Math.max(0, Math.min(1, shotIn.value)) : 0

            UI.BoxShadow {
                anchors.fill: parent
                radius: 12
                color: Qt.rgba(0, 0, 0, 0.45)
                blurMax: 60
                verticalOffset: 24
            }

            // All of them stay loaded, so switching never shows a gap.
            Item {
                id: shots
                width: parent.width
                height: Math.round(width * 0.6)
                visible: false
                layer.enabled: true

                Repeater {
                    model: banner.features

                    Image {
                        required property var modelData
                        required property int index
                        width: shots.width
                        height: implicitWidth > 0 ? width * implicitHeight / implicitWidth : 0
                        opacity: index === banner.current ? 1 : 0
                        source: modelData.shot
                        mipmap: true
                        asynchronous: true
                    }
                }
            }

            RoundedImage {
                anchors.fill: shots
                source: shots
                radius: 12
            }
        }
    }

    RoundedImage {
        anchors.fill: parent
        source: art
        radius: 18
    }

    AppPageArea {
        anchors.fill: parent
        appKey: banner.apps.length > 0 ? banner.apps[0].key : ""
        onActivated: key => banner.activated(key)
    }

    Column {
        id: words
        x: Math.min(40, Math.max(24, banner.width * 0.06))
        y: 40 + 10 * (1 - wordsIn.value)
        width: Math.min(380, banner.width - 2 * x)
        opacity: Math.max(0, Math.min(1, wordsIn.value))
        spacing: 16

        Row {
            spacing: 10

            Repeater {
                model: banner.apps

                AppIcon {
                    required property var modelData
                    size: 56
                    source: modelData.iconSource

                    AppPageArea {
                        anchors.fill: parent
                        appKey: parent.modelData.key
                        onActivated: key => banner.activated(key)
                    }
                }
            }
        }

        UI.Label {
            topPadding: 4
            width: parent.width
            text: banner.feature.title
            size: 30
            lineHeightMode: Text.FixedHeight
            lineHeight: UI.Style.px(36)
            font.weight: UI.Style.weightSemiBold
            font.letterSpacing: -0.3
            color: Metrics.onPhoto
            wrapMode: Text.Wrap
            elide: Text.ElideNone
            Accessible.role: Accessible.Heading
        }

        UI.Label {
            width: parent.width
            text: banner.feature.body
            size: 15
            lineHeightMode: Text.FixedHeight
            lineHeight: UI.Style.px(22)
            color: Metrics.onPhotoAlpha(0.78)
            wrapMode: Text.Wrap
            elide: Text.ElideNone
        }

        Item {
            // The size goes under the button when there is no room beside it.
            readonly property bool stacked: width < button.width + 14 + status.implicitWidth
            width: parent.width
            height: button.implicitHeight + 6 + (stacked ? status.height + 8 : 0)

            StoreButton {
                id: button
                y: 6
                look: "primary"
                app: banner.target
                openLabel: banner.target ? qsTr("Open %1").arg(banner.target.name) : ""
                getLabel: banner.target && Catalog.isOptional(banner.target.key) ? qsTr("Install") : qsTr("Reinstall")
                Accessible.name: label === openLabel || !banner.target ? label : label + " " + banner.target.name

                // The rest of what is missing comes back with the first.
                onClicked: {
                    if (asked) {
                        banner.missing.filter(a => a !== banner.target && !a.busy && !a.queued).forEach(a => a.install());
                    }
                }
            }

            UI.Label {
                id: status
                x: parent.stacked ? 0 : button.width + 14
                y: parent.stacked ? button.y + button.height + 8 : button.y + Math.round((button.height - height) / 2)
                width: parent.width - x
                readonly property string sizeText: banner.bytes > 0 ? Catalog.sizeText(banner.bytes) : ""
                text: banner.target && banner.target.statusLine.length > 0 ? banner.target.statusLine
                    : banner.keys.length > 1 && sizeText.length > 0 ? qsTr("%1 apps, %2").arg(banner.keys.length).arg(sizeText)
                    : sizeText
                size: 13
                color: Metrics.onPhotoAlpha(0.6)
            }
        }
    }
}
