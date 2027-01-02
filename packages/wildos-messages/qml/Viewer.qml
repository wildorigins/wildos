import QtQuick
import WildOS.UI as UI

// A picture or a video over the whole of Messages.
Rectangle {
    id: viewer

    property var message
    property var part
    readonly property bool open: part !== undefined && part !== null

    readonly property bool film: open && (part.mime ?? "").startsWith("video/")
    property string conversation
    property url source
    property bool lost: false
    // Which opening an answer is for. Two readings of the same part are not ===.
    property int opening: 0

    function show(from: var, which: var): void {
        conversation = Phone.open;
        source = "";
        lost = false;
        Look.loud = "";
        message = from;
        part = which;
        forceActiveFocus();
        const mine = ++opening;
        if (film) {
            Phone.film(conversation, from.id, which.id, address => {
                if (viewer.open && viewer.opening === mine) {
                    viewer.source = address;
                    viewer.lost = address.toString().length === 0;
                }
            });
        }
    }
    Keys.onSpacePressed: theatre.item?.toggle()
    Keys.onUpPressed: theatre.item?.louder(0.05)
    Keys.onDownPressed: theatre.item?.louder(-0.05)
    Keys.onPressed: event => {
        if (event.key === Qt.Key_M && theatre.item) {
            theatre.item.mute();
            event.accepted = true;
        }
    }
    function close(): void {
        part = null;
    }

    color: Qt.rgba(10 / 255, 11 / 255, 15 / 255, 0.95)
    visible: opacity > 0
    opacity: open ? 1 : 0
    Behavior on opacity {
        NumberAnimation { duration: UI.Style.motionFast }
    }

    component Action: UI.Button {
        size: "small"
        textColor: "#ffffff"
        background: Rectangle {
            radius: 8
            color: parent.down ? "#282b33" : parent.hovered ? "#3a3e49" : "#30333c"
        }
    }

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.AllButtons
        onClicked: viewer.close()
    }

    Column {
        anchors.centerIn: parent
        width: parent.width
        spacing: 16
        Image {
            id: picture
            readonly property real fit: implicitWidth > 0 ? Math.min(1, viewer.width * 0.88 / implicitWidth, viewer.height * 0.74 / implicitHeight) : 1
            anchors.horizontalCenter: parent.horizontalCenter
            width: implicitWidth * fit
            height: implicitHeight * fit
            asynchronous: true
            mipmap: true
            visible: !viewer.film
            source: viewer.open && !viewer.film ? Phone.picture(viewer.conversation, viewer.message.id, viewer.part.id) : ""
            layer.enabled: status === Image.Ready
            layer.smooth: true
            layer.effect: Rounded { radius: 8 }
        }
        Loader {
            id: theatre
            anchors.horizontalCenter: parent.horizontalCenter
            readonly property bool on: viewer.film && viewer.source.toString().length > 0
            onOnChanged: {
                if (on) {
                    setSource("Theatre.qml", { source: viewer.source, roomWidth: viewer.width * 0.88, roomHeight: viewer.height * 0.8 });
                } else {
                    source = "";
                }
            }
        }
        UI.Label {
            visible: viewer.film ? !theatre.on : picture.status === Image.Error || picture.status === Image.Loading
            anchors.horizontalCenter: parent.horizontalCenter
            color: "#ffffff"
            text: viewer.film ? (viewer.lost ? qsTr("Could not get this video") : qsTr("Getting it")) : Phone.conversation.service ? (picture.status === Image.Error ? qsTr("Could not get this picture") : qsTr("Getting it")) : picture.status === Image.Error ? qsTr("This picture is still on your phone, and the phone is out of reach.") : qsTr("Getting it from your phone")
        }
        Row {
            anchors.horizontalCenter: parent.horizontalCenter
            spacing: 8
            Action {
                text: viewer.film ? qsTr("Save") : qsTr("Save to Pictures")
                onClicked: Phone.attachment(viewer.message.id, viewer.part, "save")
            }
            Action {
                visible: !viewer.film
                text: qsTr("Copy")
                onClicked: Phone.attachment(viewer.message.id, viewer.part, "copy")
            }
            Action {
                text: qsTr("Close")
                onClicked: viewer.close()
            }
        }
    }
}
