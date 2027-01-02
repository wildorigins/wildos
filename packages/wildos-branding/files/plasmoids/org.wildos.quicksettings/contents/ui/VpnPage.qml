pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI
import org.kde.plasma.networkmanagement as PlasmaNM

// VPN connections set up in Settings, WireGuard ones included. Choosing one
// shows Connect or Disconnect; adding one happens in Settings, where all its
// details can be entered.
FocusScope {
    id: page

    required property var quick
    readonly property var network: quick.network

    property int openRow: -1

    signal back()

    function focusFirst(): void {
        header.backButton.forceActiveFocus(Qt.TabFocusReason);
    }

    ColumnLayout {
        anchors.fill: parent
        spacing: 8

        PageHeader {
            id: header
            Layout.fillWidth: true
            title: "VPN"
            onBack: page.back()
        }

        Item {
            Layout.fillWidth: true
            Layout.fillHeight: true

            ListView {
                id: list
                anchors.fill: parent
                anchors.margins: -4
                leftMargin: 4
                rightMargin: 4
                topMargin: 4
                bottomMargin: 4
                clip: true
                spacing: 4
                visible: count > 0
                model: page.network ? page.network.vpnModel : null
                boundsBehavior: Flickable.StopAtBounds
                T.ScrollBar.vertical: UI.ScrollBar {}

                SmoothWheel {
                    view: list
                    rowHeight: 52 + list.spacing
                }

                delegate: ListRow {
                    id: row

                    required property int index
                    required property var model
                    readonly property int connState: model.ConnectionState

                    width: ListView.view.width - 8
                    title: model.ItemUniqueName
                    active: connState === PlasmaNM.Enums.Activated
                    expanded: page.openRow === index
                    subtitle: connState === PlasmaNM.Enums.Activated ? qsTr("Connected")
                        : connState === PlasmaNM.Enums.Activating ? qsTr("Connecting")
                        : connState === PlasmaNM.Enums.Deactivating ? qsTr("Disconnecting")
                        : qsTr("Not connected")
                    icon: Component {
                        UI.Glyph {
                            path: Icons.vpn
                            color: row.active ? UI.Style.accent : UI.Style.iconInk
                            strokeWidth: 1.9
                        }
                    }

                    // As on Windows, choosing a VPN opens it to show Connect
                    // or Disconnect rather than acting straight away.
                    onClicked: page.openRow = expanded ? -1 : index

                    UI.Button {
                        size: "small"
                        Layout.fillWidth: true
                        visible: row.connState === PlasmaNM.Enums.Deactivated
                        kind: "primary"
                        text: qsTr("Connect")
                        onClicked: {
                            page.network.activate(row.model.ConnectionPath, row.model.DevicePath, row.model.SpecificPath);
                            page.openRow = -1;
                        }
                    }

                    UI.Button {
                        size: "small"
                        Layout.fillWidth: true
                        visible: row.connState !== PlasmaNM.Enums.Deactivated
                        text: row.connState === PlasmaNM.Enums.Activating ? qsTr("Cancel") : qsTr("Disconnect")
                        onClicked: {
                            page.network.deactivate(row.model.ConnectionPath, row.model.DevicePath);
                            page.openRow = -1;
                        }
                    }
                }
            }

            Placeholder {
                anchors.centerIn: parent
                width: Math.min(parent.width - 24, 320)
                visible: !list.visible
                iconPath: Icons.vpn
                heading: qsTr("No VPN set up yet")
                explanation: qsTr("Your VPN provider gives you the details to add one in Settings.")
                actionText: qsTr("Add a VPN")
                onAction: page.quick.openSettings("networkadvanced")
            }
        }

        // Shrinks to fit rather than widening the page past the flyout.
        UI.LinkButton {
            Layout.fillWidth: true
            Layout.maximumWidth: implicitWidth
            Layout.alignment: Qt.AlignLeft
            Layout.leftMargin: -4
            visible: list.visible
            text: qsTr("VPN settings")
            onClicked: page.quick.openSettings("networkadvanced")
        }
    }
}
