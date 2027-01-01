import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import WildOS.UI as UI

Item {
    id: pane

    property bool slim: false
    property int waiting: 0
    signal back()
    signal serviceWanted(string service)

    component Heading: UI.Label {
        leftPadding: 2
        topPadding: 16
        bottomPadding: 7
        size: 13
        font.weight: UI.Style.weightMedium
        color: UI.Style.inkMuted
    }
    component Card: Rectangle {
        id: card
        property string title
        property string detail
        property string iconName
        property string service
        default property alias control: slot.data
        // The control goes under the words where there is no room beside.
        readonly property bool tight: width < 240 + slot.childrenRect.width
        width: parent.width
        height: Math.max(58, (tight ? words.height + 12 + slot.childrenRect.height : Math.max(words.height, slot.childrenRect.height)) + 24)
        radius: 10
        color: UI.Style.surfaceRaised
        border.width: 1
        border.color: UI.Style.borderSubtle
        UI.Icon {
            id: icon
            visible: card.iconName.length > 0
            x: 14
            y: words.y + (words.height - height) / 2
            name: card.iconName
            size: 18
            strokeWidth: 1.7
            color: UI.Style.inkMuted
        }
        ServiceLogo {
            id: logo
            x: 12
            y: words.y + (words.height - height) / 2
            service: card.service
        }
        Column {
            id: words
            x: icon.visible || logo.visible ? 44 : 14
            y: card.tight ? 12 : (card.height - height) / 2
            width: card.width - x - 14 - (card.tight ? 0 : slot.childrenRect.width + 12)
            UI.Label {
                width: parent.width
                wrapMode: Text.Wrap
                text: card.title
            }
            UI.Label {
                visible: card.detail.length > 0
                width: parent.width
                wrapMode: Text.Wrap
                text: card.detail
                size: 12.5
                color: Look.sub
            }
        }
        Item {
            id: slot
            x: card.tight ? 14 : card.width - childrenRect.width - 14
            y: card.tight ? words.y + words.height + 12 : (card.height - childrenRect.height) / 2
        }
    }

    // Side by side, or a drop-down where a language's words need more room.
    component Choice: Item {
        id: choice
        property string accessibleName
        property var model
        property string current
        signal picked(string value)
        readonly property bool fits: segments.implicitWidth <= parent.parent.width - 28
        width: fits ? segments.implicitWidth : Math.min(box.implicitWidth, parent.parent.width - 28)
        height: fits ? segments.implicitHeight : box.implicitHeight
        UI.Segments {
            id: segments
            visible: choice.fits
            accessibleName: choice.accessibleName
            model: choice.model
            current: choice.current
            onPicked: value => choice.picked(value)
        }
        UI.ComboBox {
            id: box
            visible: !choice.fits
            width: choice.width
            accessibleName: choice.accessibleName
            model: choice.model
            currentIndex: choice.model.findIndex(o => o.value === choice.current)
            onActivated: choice.picked(currentValue)
        }
    }

    PaneHead {
        id: head
        width: parent.width
        slim: pane.slim
        waiting: pane.waiting
        title: qsTr("Settings")
        onBack: pane.back()
    }

    Flickable {
        id: scroll
        anchors.top: head.bottom
        anchors.bottom: parent.bottom
        width: parent.width
        clip: true
        contentHeight: all.height + 26
        boundsBehavior: Flickable.StopAtBounds
        ScrollBar.vertical: UI.ScrollBar {}

        Column {
            id: all
            x: 16
            y: 6
            width: parent.width - 32
            spacing: 4

            Heading { text: qsTr("Accounts") }
            Card {
                readonly property bool linked: Phone.phones.length > 0
                iconName: "phone"
                title: linked ? Phone.phone.name ?? "" : qsTr("No phone linked")
                detail: !linked ? "" : Phone.phone.through ? qsTr("Linked to %1").arg(Phone.phone.through)
                    : Phone.phone.connected ? qsTr("Linked") : qsTr("Out of reach")
                UI.Button {
                    visible: !Phone.phone.through
                    size: "small"
                    text: qsTr("Phone settings")
                    onClicked: Phone.openPhoneSettings()
                }
            }
            UI.Label {
                visible: Phone.phone.android === true
                width: parent.width
                leftPadding: 2
                topPadding: 4
                wrapMode: Text.Wrap
                size: 12.5
                color: Look.sub
                text: Phone.phone.connected && !Phone.phone.history
                    ? qsTr("Earlier texts need the newest Wild OS Link on the phone, with permission to read them.")
                    : qsTr("RCS chats in Google Messages stay on the phone, as Android keeps them from other apps. You can still answer them from their notification.")
            }
            Repeater {
                model: Phone.services
                delegate: Card {
                    id: account
                    required property var modelData
                    service: modelData.id
                    title: modelData.title
                    detail: !modelData.connected ? qsTr("Not connected") : modelData.web === true ? qsTr("In its own tab") : modelData.state !== "ready" ? qsTr("Connecting")
                        : modelData.online ? qsTr("Signed in") : qsTr("Waiting for the internet")
                    UI.Button {
                        size: "small"
                        text: account.modelData.connected ? qsTr("Manage") : qsTr("Connect")
                        Accessible.name: text + " " + account.modelData.title
                        onClicked: pane.serviceWanted(account.modelData.id)
                    }
                }
            }

            Heading {
                visible: Phone.computers.length > 0
                text: qsTr("Your other PCs")
            }
            Repeater {
                // Only the PC a phone is linked to has its texts to give.
                model: Phone.phones.some(p => !p.through) ? Phone.computers : []
                delegate: Card {
                    required property var modelData
                    iconName: "monitor"
                    title: qsTr("Texts on %1 too").arg(modelData.name)
                    detail: qsTr("Read and answer them there. What you read on one is read on the other")
                    UI.Toggle {
                        accessibleName: parent.parent.title
                        checked: modelData.shared === true
                        onToggled: Phone.shareWith(modelData.id, checked)
                    }
                }
            }
            UI.Label {
                visible: Phone.computers.length > 0 && !Phone.phones.some(p => !p.through)
                width: parent.width
                leftPadding: 2
                wrapMode: Text.Wrap
                size: 12.5
                color: Look.sub
                text: Phone.phones.length > 0 ? qsTr("These texts come from %1. You can stop them there, in the settings of Messages.").arg(Phone.phone.through ?? "")
                    : qsTr("Is your phone linked to another of your PCs? Open Messages there, then Settings, and turn on its texts for this PC.")
            }

            Heading { text: qsTr("Notifications") }
            Card {
                title: qsTr("Pop-ups show")
                Choice {
                    accessibleName: qsTr("Pop-ups show")
                    model: [{ value: "all", text: qsTr("Name and message") }, { value: "name", text: qsTr("Name only") }, { value: "none", text: qsTr("Nothing") }]
                    current: Phone.show
                    onPicked: value => Phone.setSetting("show", value)
                }
            }
            Card {
                title: qsTr("Hide sign-in codes")
                detail: qsTr("You can still copy them")
                UI.Toggle {
                    accessibleName: qsTr("Hide sign-in codes")
                    checked: Phone.hideCodes
                    onToggled: Phone.setSetting("hide", checked ? "true" : "false")
                }
            }

            Card {
                title: qsTr("Fill in sign-in codes")
                detail: Phone.fillWaits ? qsTr("Sign out and back in to finish the update, then turn this on") : qsTr("A code that arrives goes straight into the empty box you're in, and Enter is pressed for you. Brave needs closing and opening once after you turn this on")
                UI.Toggle {
                    accessibleName: qsTr("Fill in sign-in codes")
                    checked: Phone.fillCodes
                    locked: Phone.fillWaits
                    lockedReason: qsTr("Sign out and back in to finish the update, then turn this on")
                    onToggled: Phone.setSetting("fill", checked ? "true" : "false")
                }
            }

            Heading { text: qsTr("Messages") }
            Card {
                title: qsTr("The taskbar opens")
                Choice {
                    accessibleName: qsTr("The taskbar opens")
                    model: [{ value: "slide", text: qsTr("Slide out") }, { value: "window", text: qsTr("Window") }, { value: "last", text: qsTr("Last used") }]
                    current: Phone.opens
                    onPicked: value => Phone.opens = value
                }
            }
            Card {
                title: qsTr("Keep a copy on this PC")
                detail: qsTr("Read and search with the phone away")
                UI.Toggle {
                    accessibleName: qsTr("Keep a copy on this PC")
                    checked: Phone.keep
                    onToggled: Phone.setSetting("keep", checked ? "true" : "false")
                }
            }
        }
    }
}
