import QtQuick
import QtQuick.Layouts
import WildOS.Settings
import WildOS.UI as UI

// The card at the top of Anti-cheat (AcNeeds.dc, AcReady.dc, AcCant.dc,
// AcChecking.dc, AcWaiting.dc): a neutral card with a solid 56 px circle
// that carries the state, a 17 px line, the sentence under it, and the
// buttons for what to do next.
UI.Card {
    id: banner

    // fix, ok, cant, checking, waiting
    property string kind: "checking"
    property string title
    property string description
    default property alias actions: actionRow.data

    Layout.fillWidth: true
    topPadding: 16
    bottomPadding: 16
    leftPadding: 20
    rightPadding: 20

    AcPalette {
        id: colours
    }

    GridLayout {
        width: parent.width
        // The buttons go under the words in a narrow window.
        readonly property bool narrow: width < actionRow.implicitWidth + 74 + 260 * UI.Style.textScale
        columns: narrow ? 2 : 3
        columnSpacing: 18
        rowSpacing: 12

        Rectangle {
            Layout.preferredWidth: 56
            Layout.preferredHeight: 56
            Layout.alignment: Qt.AlignVCenter
            radius: 28
            color: banner.kind === "fix" ? colours.amber
                : banner.kind === "ok" ? colours.green
                : banner.kind === "cant" ? colours.grey
                : colours.blue

            PathIcon {
                anchors.centerIn: parent
                visible: banner.kind !== "checking"
                name: banner.kind === "fix" ? "triangle-alert"
                    : banner.kind === "ok" ? "check"
                    : banner.kind === "cant" ? "ban"
                    : "rotate-cw"
                size: 28
                strokeWidth: banner.kind === "ok" ? 2.6 : 2.2
                color: banner.kind === "fix" || banner.kind === "ok" ? colours.onFill
                    : banner.kind === "cant" ? UI.Style.ink
                    : "#ffffff"
            }

            UI.Spinner {
                anchors.centerIn: parent
                visible: banner.kind === "checking"
                size: 26
                color: "#ffffff"
            }
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.alignment: Qt.AlignVCenter
            spacing: 3

            UI.Label {
                Layout.fillWidth: true
                text: banner.title
                size: 17
                font.weight: UI.Style.weightSemiBold
                wrapMode: Text.Wrap
                elide: Text.ElideNone
                Accessible.role: Accessible.Heading
            }

            UI.Label {
                Layout.fillWidth: true
                visible: text.length > 0
                text: banner.description
                size: 13
                color: UI.Style.inkStatus
                wrapMode: Text.Wrap
                elide: Text.ElideNone
            }
        }

        Row {
            id: actionRow
            Layout.column: parent.narrow ? 1 : 2
            Layout.row: parent.narrow ? 1 : 0
            Layout.alignment: Qt.AlignVCenter
            visible: children.length > 0
            spacing: 8
        }
    }
}
