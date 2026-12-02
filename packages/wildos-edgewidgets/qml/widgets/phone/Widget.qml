import QtQuick
import QtQuick.Layouts
import WildOS.UI as UI
import org.wildos.edgewidgets

// The linked phone, short (model .w-phone): a small picture of the phone,
// its battery, the newest text and the last missed call. Only offered once
// a phone is paired. A click opens the phone's page in Settings, until the
// phone can open full size in a window of its own.
//
// The model's signal bars show only while the phone reports a mobile
// network, never drawn made up.
EdgeWidget {
    id: widget

    title: qsTr("Phone")
    iconName: "phone"
    stripWidth: 270
    available: phone.available
    implicitHeight: topPadding + bottomPadding + Math.max(frame.height + 6, column.implicitHeight)

    PhoneState {
        id: phone
    }

    // Who, in medium weight, then what (the model's .msg).
    component Line: RowLayout {
        id: line
        property string lead
        property string rest
        property color color: UI.Style.ink
        spacing: 4

        UI.Label {
            visible: line.lead.length > 0
            Layout.maximumWidth: line.width * 0.6
            size: 12.5
            color: line.color
            font.weight: UI.Style.weightMedium
            elide: Text.ElideRight
            text: line.lead
        }

        UI.Label {
            Layout.fillWidth: true
            size: 12.5
            color: line.color
            font.features: ({ "tnum": 1 })
            elide: Text.ElideRight
            text: line.rest
        }
    }

    MouseArea {
        x: -widget.leftPadding
        y: -widget.topPadding
        width: widget.width
        height: widget.height
        enabled: !widget.editing
        cursorShape: Qt.PointingHandCursor
        onClicked: phone.open()
    }

    // The model's .pf at 34px: a screen in two rings, the phone's edge and
    // its bezel.
    Rectangle {
        id: frame
        x: 3
        y: 3
        width: 34
        height: Math.round(width * 1688 / 780)
        radius: 6
        color: "#0b0c10"
        opacity: phone.reachable ? 1 : 0.55

        Rectangle {
            anchors.fill: parent
            anchors.margins: -1.5
            radius: 7.5
            color: "transparent"
            border.width: 1.5
            border.color: Qt.alpha(UI.Style.ink, 0.22)
        }

        Rectangle {
            anchors.fill: parent
            anchors.margins: 3
            radius: 4
            gradient: Gradient {
                GradientStop { position: 0; color: widget.accent }
                GradientStop { position: 1; color: widget.accentDeep }
            }
        }
    }

    ColumnLayout {
        id: column
        anchors.left: frame.right
        anchors.leftMargin: 13
        anchors.right: parent.right
        anchors.verticalCenter: frame.verticalCenter
        spacing: 4

        EdgeHeading {
            Layout.fillWidth: true
            text: widget.title
            iconName: widget.iconName

            Row {
                visible: phone.signal >= 0
                spacing: 1.5
                Accessible.role: Accessible.Indicator
                Accessible.name: qsTr("Signal %1 of 4").arg(phone.signal)
                Repeater {
                    model: 4
                    Rectangle {
                        required property int index
                        anchors.bottom: parent.bottom
                        width: 2.5
                        height: 4 + index * 2
                        radius: 1
                        color: index < phone.signal ? UI.Style.inkMuted : Qt.alpha(UI.Style.inkMuted, 0.3)
                    }
                }
            }

            UI.Label {
                visible: phone.battery >= 0
                size: 11.5
                color: UI.Style.inkMuted
                font.weight: UI.Style.weightMedium
                font.features: ({ "tnum": 1 })
                text: qsTr("%1%").arg(phone.battery)
            }
        }

        Line {
            Layout.fillWidth: true
            lead: phone.messageFrom
            rest: phone.messageFrom.length > 0 ? phone.messageText : qsTr("No new texts")
            color: phone.messageFrom.length > 0 ? UI.Style.ink : UI.Style.inkMuted
        }

        Line {
            Layout.fillWidth: true
            visible: phone.callFrom.length > 0 || !phone.reachable
            color: UI.Style.inkMuted
            lead: phone.callFrom.length > 0 ? qsTr("Missed call") : ""
            rest: phone.callFrom.length > 0 ? Qt.formatTime(phone.callWhen, Qt.locale().timeFormat(Locale.ShortFormat)) : qsTr("Not connected")
        }
    }
}
