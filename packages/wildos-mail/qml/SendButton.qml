import QtQuick
import QtQuick.Templates as T
import WildOS.Mail
import WildOS.UI as UI

// Send with its arrow, as Outlook's: the left part sends, the arrow opens
// Schedule send. One accent shape split by a 1px gap, drawn like the
// primary button (UI.Button) at the small size.
Row {
    id: split

    property bool busy: false
    property UI.Menu menu: null

    signal send()

    spacing: 1

    component Half: T.AbstractButton {
        id: half

        property bool leading: true

        // Templates leave sizing to the style: the content and its padding.
        implicitWidth: implicitContentWidth + leftPadding + rightPadding
        implicitHeight: UI.Style.controlHeightSmall
        hoverEnabled: true
        focusPolicy: Qt.StrongFocus
        Accessible.role: Accessible.Button

        background: Item {
            // Rounded on the outside only: a plain rectangle covers the
            // corners on the side that meets the other half.
            Rectangle {
                anchors.fill: parent
                radius: UI.Style.radiusSm
                color: fill.color
            }
            Rectangle {
                id: fill
                width: parent.width / 2
                height: parent.height
                x: half.leading ? parent.width / 2 : 0
                color: half.down ? UI.Style.accentPressed : half.hovered ? UI.Style.accentHover : UI.Style.accent
                Behavior on color {
                    ColorAnimation { duration: UI.Style.hoverDuration }
                }
            }
            UI.FocusRing {
                visible: half.visualFocus
                targetRadius: UI.Style.radiusSm
            }
        }
    }

    Half {
        id: sendPart
        leftPadding: 14
        rightPadding: 12
        Accessible.name: qsTr("Send")
        onClicked: split.send()

        contentItem: Item {
            implicitWidth: sendRow.implicitWidth
            implicitHeight: sendRow.implicitHeight

            Row {
                id: sendRow
                anchors.centerIn: parent
                spacing: 8
                opacity: split.busy ? 0 : 1

                MailIcon {
                    anchors.verticalCenter: parent.verticalCenter
                    name: "sent"
                    size: 15
                    color: UI.Style.textOnAccent
                }
                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Send")
                    size: 12
                    font.weight: UI.Style.weightSemiBold
                    color: UI.Style.textOnAccent
                }
            }
            UI.Spinner {
                visible: split.busy
                anchors.centerIn: parent
                size: 16
                color: UI.Style.textOnAccent
            }
        }
    }

    Half {
        id: arrowPart
        leading: false
        implicitWidth: 28
        Accessible.name: qsTr("Schedule send")
        onClicked: if (split.menu) split.menu.popup(sendPart, 0, sendPart.height + 4)
        Keys.onDownPressed: clicked()

        contentItem: Item {
            MailIcon {
                anchors.centerIn: parent
                name: "chevron-down"
                size: 13
                color: UI.Style.textOnAccent
            }
        }

        UI.Tooltip {
            visible: arrowPart.hovered && !(split.menu && split.menu.visible)
            text: qsTr("Schedule send")
        }
    }
}
