import QtQuick
import QtQuick.Layouts
import WildOS.Mail
import WildOS.UI as UI

// The ribbon of People and Tasks (MailPeople.dc, MailTasks.dc), drawn as
// Mail's and Calendar's: Home, Send / Receive, View and Help over a 46px
// card. Each tab's commands are a row inside it, shown while `current` is
// that tab.
ColumnLayout {
    id: ribbon

    property var tabs: [{ id: "home", name: qsTr("Home") }, { id: "sendreceive", name: qsTr("Send / Receive") }, { id: "view", name: qsTr("View") }, { id: "help", name: qsTr("Help") }]
    property string current: "home"
    // In a small window the lists on the left open over the page from a
    // button before the tabs, as Mail's folders do.
    property bool narrow: false
    property bool paneOpen: false
    signal paneToggled()
    // The names go when they no longer all fit, leaving the icons.
    readonly property bool folded: {
        const row = Array.from(card.children).find(c => c.visible && c.spacing !== undefined);
        let needed = 16;
        for (const item of row ? row.children : []) {
            if (item.visible) {
                needed += (item.labelledWidth ?? item.implicitWidth) + (item.Layout.rightMargin || 0) + (item.Layout.leftMargin || 0) + row.spacing;
            }
        }
        return needed > card.width;
    }
    // Near the smallest window even the main button and Sync are icons.
    readonly property bool tight: width < 540
    default property alias content: card.data

    spacing: 2

    Row {
        leftPadding: 4
        spacing: 22

        CommandButton {
            visible: ribbon.narrow
            anchors.verticalCenter: parent.verticalCenter
            iconOnly: true
            iconName: "list"
            tip: ribbon.paneOpen ? qsTr("Hide the lists") : qsTr("Show the lists")
            onClicked: ribbon.paneToggled()
        }
        Repeater {
            model: ribbon.tabs
            delegate: Item {
                id: tab
                required property var modelData
                readonly property bool active: ribbon.current === modelData.id
                width: tabLabel.implicitWidth + 4
                height: 36
                Accessible.role: Accessible.PageTab
                Accessible.name: modelData.name

                UI.Label {
                    id: tabLabel
                    anchors.centerIn: parent
                    text: tab.modelData.name
                    size: 13
                    font.weight: tab.active ? UI.Style.weightSemiBold : UI.Style.weightRegular
                    color: tab.active ? UI.Style.ink : UI.Style.inkMuted
                }
                Rectangle {
                    visible: tab.active
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 4
                    height: 2
                    radius: 1
                    color: UI.Style.accent
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: ribbon.current = tab.modelData.id
                }
            }
        }
    }

    Rectangle {
        id: card
        Layout.fillWidth: true
        implicitHeight: 46
        radius: UI.Style.radiusPanel
        color: MailStyle.pane
        border.width: 1
        border.color: UI.Style.borderSubtle
        clip: true
    }
}
