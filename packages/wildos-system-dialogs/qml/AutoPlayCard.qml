import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI

// AutoPlay's chooser, opened from its toast when a drive, memory card or
// phone is plugged in: what to do with it, as Windows 11 lists it, and
// whether to do the same every time for that kind of device (Settings >
// AutoPlay changes it later). Importing is offered when there are photos,
// a DCIM folder, to import.
PromptCard {
    id: card

    property string deviceName
    // removable, card or phone
    property string kind: "removable"
    property bool canImport: false

    signal chosen(string choice, bool always)
    signal dismissed()

    width: 440
    title: deviceName
    text: kind === "card" ? qsTr("Choose what to do with memory cards.")
        : kind === "phone" ? qsTr("Choose what to do with this device.")
        : qsTr("Choose what to do with removable drives.")

    picture: Rectangle {
        width: 40
        height: 40
        radius: 20
        color: UI.Style.accentSoft

        UI.Icon {
            anchors.centerIn: parent
            name: card.kind === "phone" ? "phone" : card.kind === "card" ? "storage" : "usb"
            size: 22
            color: UI.Style.accentText
        }
    }

    extra: [
        UI.ListRow {
            id: importRow
            Layout.fillWidth: true
            visible: card.canImport
            interactive: true
            divider: false
            radius: UI.Style.radiusMd
            iconName: "pictures"
            iconTile: true
            title: qsTr("Import photos and videos")
            description: qsTr("Copy them to your Pictures folder")
            onClicked: card.chosen("import", always.checked)
        },
        UI.ListRow {
            id: openRow
            Layout.fillWidth: true
            interactive: true
            divider: false
            radius: UI.Style.radiusMd
            iconName: "open-folder"
            iconTile: true
            title: card.kind === "phone" ? qsTr("Open device to view files") : qsTr("Open folder to view files")
            description: qsTr("Files")
            onClicked: card.chosen("open", always.checked)
        },
        UI.ListRow {
            Layout.fillWidth: true
            interactive: true
            divider: false
            radius: UI.Style.radiusMd
            iconName: "close"
            iconTile: true
            title: qsTr("Take no action")
            onClicked: card.chosen("none", always.checked)
        },
        UI.CheckBox {
            id: always
            Layout.topMargin: 6
            text: card.kind === "card" ? qsTr("Always do this for memory cards")
                : card.kind === "phone" ? qsTr("Always do this for phones and cameras")
                : qsTr("Always do this for removable drives")
        }
    ]

    buttons: [
        UI.Button {
            text: qsTr("Cancel")
            onClicked: card.dismissed()
        }
    ]

    Keys.onEscapePressed: card.dismissed()
    function takeFocus() {
        (card.canImport ? importRow : openRow).forceActiveFocus();
    }
}
