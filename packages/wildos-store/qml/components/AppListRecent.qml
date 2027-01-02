import QtQuick
import QtQuick.Templates as T
import WildOS.Store
import WildOS.UI as UI

// A row under "Updated recently": the 40px icon, the name and the version
// it is on now, when it was updated and the app's button.
T.AbstractButton {
    id: row

    property string appKey
    readonly property var app: Catalog.app(appKey)

    signal activated(string key)

    implicitHeight: Math.max(40, Math.ceil(texts.implicitHeight), button.implicitHeight) + 22
    hoverEnabled: true
    focusPolicy: Qt.TabFocus
    Accessible.role: Accessible.Button
    Accessible.name: app ? (app.version.length > 0 ? qsTr("%1, version %2, updated %3").arg(app.name).arg(app.version).arg(app.updatedText)
                                                   : qsTr("%1, updated %2").arg(app.name).arg(app.updatedText)) : ""
    onClicked: activated(appKey)

    AppMenuArea {
        appKey: row.appKey
    }

    AppHover {
        appKey: row.appKey
    }

    background: Item {
        Rectangle {
            anchors.fill: parent
            anchors.leftMargin: -8
            anchors.rightMargin: -8
            anchors.topMargin: 1
            radius: UI.Style.radiusSm
            // Fades in on hover and clears at once, so moving along a list
            // never lights two items. It comes before the colour so it sees
            // the change in hover first.
            Behavior on color {
                enabled: row.hovered
                ColorAnimation { duration: UI.Style.hoverDuration }
            }
            color: row.down ? Metrics.pill : row.hovered ? Metrics.rowHover : Qt.alpha(Metrics.rowHover, 0)

            UI.FocusRing {
                visible: row.visualFocus
                targetRadius: UI.Style.radiusSm
            }
        }

        Rectangle {
            width: parent.width
            height: 1
            color: Metrics.divider
        }
    }

    contentItem: Item {
        AppIcon {
            id: icon
            anchors.verticalCenter: parent.verticalCenter
            size: 40
            source: row.app ? row.app.iconSource : ""
        }

        Column {
            id: texts
            anchors.left: icon.right
            anchors.leftMargin: 14
            anchors.right: when.left
            anchors.rightMargin: 14
            anchors.verticalCenter: parent.verticalCenter
            spacing: 2

            UI.Label {
                width: parent.width
                text: row.app ? row.app.name : ""
                size: 14
                font.weight: UI.Style.weightSemiBold
            }

            UI.Label {
                width: parent.width
                visible: text.length > 0
                text: row.app && row.app.version.length > 0 ? qsTr("Version %1").arg(row.app.version) : ""
                size: 12.5
                color: Metrics.inkTertiary
            }
        }

        UI.Label {
            id: when
            anchors.right: button.left
            anchors.rightMargin: 14
            anchors.verticalCenter: parent.verticalCenter
            // The name needs the room more in a narrow window.
            visible: parent.width > 380 * UI.Style.textScale
            width: visible ? 110 * UI.Style.textScale : 0
            text: row.app ? row.app.updatedText : ""
            size: 13
            color: Metrics.inkTertiary
        }

        StoreButton {
            id: button
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            app: row.app
        }
    }
}
