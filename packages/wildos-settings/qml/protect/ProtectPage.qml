pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.Settings
import WildOS.UI as UI

// One page of the set-up as every board lays it out: "Step N of 10" in
// the accent, the 28px heading, a 14px introduction, the page's own
// content, and the footer bar with Skip this step at the left and Back
// and the main action at the right. The content scrolls when larger text
// sizes make it taller than the window.
Item {
    id: page

    required property var wizard
    property string eyebrow: qsTr("Step %1 of 10").arg(wizard.pageRail[wizard.page] || 1)
    property string heading
    property string intro
    // The plan step Skip this step marks as skipped; empty hides the link.
    property string skipStep
    property bool showBack: true
    property string primaryText: qsTr("Continue")
    property string primaryIcon
    property bool showPrimary: true
    property bool primaryEnabled: true
    property bool primaryBusy: false
    property string footerNote
    property bool footerNoteWarning: false
    property alias extraButtons: extra.data
    default property alias content: body.data

    signal primaryClicked()

    Flickable {
        id: scroller
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: footerBar.top
        contentWidth: width
        contentHeight: column.implicitHeight
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        T.ScrollBar.vertical: UI.ScrollBar {}

        ColumnLayout {
            id: column
            x: 44
            width: scroller.width - 88
            spacing: 18

            Item {
                implicitHeight: 12
            }

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 8

                ProtectCaption {
                    accent: true
                    text: page.eyebrow
                }

                UI.Label {
                    Layout.fillWidth: true
                    text: page.heading
                    size: 28
                    font.weight: UI.Style.weightSemiBold
                    font.letterSpacing: -0.01 * UI.Style.px(28)
                    wrapMode: Text.Wrap
                }

                UI.Label {
                    visible: page.intro.length > 0
                    Layout.fillWidth: true
                    Layout.maximumWidth: 680
                    text: page.intro
                    size: 14
                    lineHeight: 1.5
                    wrapMode: Text.Wrap
                    color: UI.Style.inkMuted
                }
            }

            ColumnLayout {
                id: body
                Layout.fillWidth: true
                spacing: 18
            }

            Item {
                implicitHeight: 6
            }
        }
    }

    Rectangle {
        id: footerBar
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        implicitHeight: footer.implicitHeight + 32
        color: "transparent"

        Rectangle {
            width: parent.width
            height: 1
            color: UI.Style.borderSubtle
        }

        RowLayout {
            id: footer
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 44
            anchors.rightMargin: 44
            spacing: 10

            UI.LinkButton {
                visible: page.skipStep.length > 0
                text: qsTr("Skip this step")
                onClicked: page.wizard.skip(page.skipStep)
            }

            UI.Label {
                visible: page.footerNote.length > 0
                Layout.fillWidth: true
                text: page.footerNote
                size: 13
                wrapMode: Text.Wrap
                color: page.footerNoteWarning ? UI.Style.warning : UI.Style.inkMuted
            }

            Item {
                visible: page.footerNote.length === 0
                Layout.fillWidth: true
            }

            UI.Button {
                visible: page.showBack
                enabled: !ProtectPC.busy && !page.wizard.authorising
                text: qsTr("Back")
                onClicked: page.wizard.back()
            }

            Row {
                id: extra
                spacing: 10
            }

            UI.Button {
                visible: page.showPrimary
                kind: "primary"
                text: page.primaryText
                iconName: page.primaryIcon
                enabled: page.primaryEnabled && !page.primaryBusy
                busy: page.primaryBusy
                onClicked: page.primaryClicked()
            }
        }
    }
}
