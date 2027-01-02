import QtQuick
import QtQuick.Templates as T
import WildOS.Store
import WildOS.UI as UI

// One app in the Wild OS page's list of them all: its icon, name and what
// it takes up, or "Removed". Clicking it opens the app's page.
T.AbstractButton {
    id: row

    property string appKey

    signal activated(string key)

    implicitHeight: Math.max(36, words.implicitHeight) + 20
    hoverEnabled: true
    focusPolicy: Qt.TabFocus
    Accessible.role: Accessible.Button
    Accessible.name: own.app ? qsTr("%1, %2").arg(own.app.name).arg(own.listLine) : ""
    onClicked: activated(appKey)
    Keys.onReturnPressed: row.click()
    Keys.onEnterPressed: row.click()

    OwnAppState {
        id: own
        appKey: row.appKey
    }

    AppMenuArea {
        appKey: row.appKey
    }

    AppHover {
        appKey: row.appKey
    }

    background: Rectangle {
        radius: 10
        // Fades in on hover and clears at once, so moving along the list
        // never lights two items. It comes before the colour so it sees
        // the change in hover first.
        Behavior on color {
            enabled: row.hovered
            ColorAnimation { duration: UI.Style.hoverDuration }
        }
        color: row.down ? Metrics.buttonFill : row.hovered ? Metrics.pill : Qt.alpha(Metrics.pill, 0)

        UI.FocusRing {
            visible: row.visualFocus
            targetRadius: 10
        }
    }

    contentItem: Item {
        AppIcon {
            id: icon
            x: 10
            anchors.verticalCenter: parent.verticalCenter
            size: 36
            source: own.app ? own.app.iconSource : ""
            opacity: own.installed || own.working ? 1 : 0.45
        }

        Column {
            id: words
            anchors.left: icon.right
            anchors.leftMargin: 12
            anchors.right: parent.right
            anchors.rightMargin: 10
            anchors.verticalCenter: parent.verticalCenter

            UI.Label {
                width: parent.width
                text: own.app ? own.app.name : ""
                size: 14
                font.weight: UI.Style.weightSemiBold
            }

            UI.Label {
                width: parent.width
                visible: text.length > 0
                text: own.listLine
                size: 12
                color: UI.Style.inkAlpha(0.50, 0.58)
            }
        }
    }
}
