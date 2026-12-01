pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// The right-hand panel of most steps: what the step protects you from,
// how it works, and its honest limit, so nobody turns something on
// believing it does more than it does.
ProtectCard {
    id: panel

    property var protects: []
    property string how
    property string limit

    sunken: true

    ColumnLayout {
        width: parent.width
        spacing: 14

        ProtectCaption {
            text: qsTr("What this protects you from")
        }

        ColumnLayout {
            Layout.fillWidth: true
            spacing: 8

            Repeater {
                model: panel.protects

                RowLayout {
                    id: protectRow
                    required property string modelData
                    Layout.fillWidth: true
                    spacing: 10

                    PathIcon {
                        Layout.alignment: Qt.AlignTop
                        Layout.topMargin: 2
                        name: "check"
                        size: 15
                        color: UI.Style.success
                    }

                    UI.Label {
                        Layout.fillWidth: true
                        text: protectRow.modelData
                        size: 13
                        lineHeight: 1.3
                        wrapMode: Text.Wrap
                    }
                }
            }
        }

        ProtectCaption {
            visible: panel.how.length > 0
            Layout.topMargin: 4
            text: qsTr("How it works")
        }

        UI.Label {
            visible: panel.how.length > 0
            Layout.fillWidth: true
            text: panel.how
            size: 13
            lineHeight: 1.3
            wrapMode: Text.Wrap
            color: UI.Style.inkMuted
        }

        RowLayout {
            visible: panel.limit.length > 0
            Layout.fillWidth: true
            Layout.topMargin: 2
            spacing: 10

            PathIcon {
                Layout.alignment: Qt.AlignTop
                Layout.topMargin: 2
                name: "info"
                size: 15
                color: UI.Style.iconMuted
            }

            UI.Label {
                Layout.fillWidth: true
                text: panel.limit
                size: 13
                lineHeight: 1.3
                wrapMode: Text.Wrap
                color: UI.Style.inkMuted
            }
        }
    }
}
