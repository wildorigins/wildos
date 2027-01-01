pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Effects
import QtQuick.Layouts
import org.kde.ksvg as KSvg
import WildOS.UI as UI

// The phone drawer: the phone with its battery and a way to its settings, its
// screen to use from here, Ring and Hotspot, and what it sent lately. Plasma's
// theme draws the glass; sizes are the design's outer edge less the theme's
// frame.
FocusScope {
    id: flyout

    required property var phone
    readonly property var link: phone.link
    readonly property var session: phone.session
    readonly property bool asking: session !== null && session.state === "asking"
    // In its own window the drawer goes back to the small phone.
    readonly property bool live: session !== null && session.state === "showing" && !phone.ownWindow && !phone.setupCard
    readonly property string reason: session ? session.reason : ""
    property bool saved: false
    readonly property bool allPictures: link.recentFiles.length > 0 && link.recentFiles.every(file => file.picture)

    readonly property bool sideways: session !== null && session.size.width > session.size.height
    readonly property real zoom: Math.min(Metrics.liveScale, (Screen.height - Metrics.besidePhone) / (Metrics.phoneHeight + 16))
    // The phone's own shape inside the room there is for it.
    readonly property size fitted: {
        if (!session || session.size.width <= 0) {
            return Qt.size(Metrics.phoneWidth * zoom, Metrics.phoneHeight * zoom);
        }
        const across = sideways ? innerWidth - 16 * zoom : Metrics.phoneWidth * zoom;
        const scale = Math.min(across / session.size.width, Metrics.phoneHeight * zoom / session.size.height);
        return Qt.size(Math.round(session.size.width * scale), Math.round(session.size.height * scale));
    }

    readonly property var said: {
        switch (reason) {
        case "locked":
            return { title: qsTr("Your phone locked"), detail: qsTr("Unlock it to carry on"), action: qsTr("Show again") };
        case "declined":
            return { title: qsTr("Your phone said not now"), detail: "", action: qsTr("Ask again") };
        case "unanswered":
            return { title: qsTr("No answer on your phone"), detail: "", action: qsTr("Ask again") };
        case "idle":
            return { title: qsTr("Stopped after 5 minutes"), detail: qsTr("Nobody was using it"), action: qsTr("Show again") };
        case "busy":
            return { title: qsTr("Already showing on another PC"), detail: "", action: qsTr("Try again") };
        case "no-notifications":
            return { title: qsTr("Your phone can't ask you"), detail: qsTr("Allow notifications for Wild OS Link on it"), action: qsTr("Try again") };
        case "failed":
        case "unreachable":
            return { title: qsTr("That didn't work"), detail: "", action: qsTr("Try again") };
        }
        return { title: phone.ownWindow ? qsTr("In its own window") : qsTr("Use your phone from here"), detail: "", action: phone.ownWindow ? "" : qsTr("Show screen") };
    }

    KSvg.FrameSvgItem {
        id: frame
        imagePath: "dialogs/background"
        visible: false
    }

    readonly property real edgeLeft: frame.margins.left
    readonly property real edgeRight: frame.margins.right
    readonly property real edgeTop: frame.margins.top
    readonly property real edgeBottom: frame.margins.bottom
    readonly property real innerWidth: Metrics.flyoutWidth - 2 * (Metrics.glassBorder + Metrics.pad)
    readonly property real glassHeight: 2 * (Metrics.glassBorder + Metrics.pad) + body.implicitHeight
    readonly property real contentWidth: Metrics.flyoutWidth - edgeLeft - edgeRight
    readonly property real contentHeight: glassHeight - edgeTop - edgeBottom

    Layout.minimumWidth: contentWidth
    Layout.preferredWidth: contentWidth
    Layout.maximumWidth: contentWidth
    Layout.minimumHeight: contentHeight
    Layout.preferredHeight: contentHeight
    Layout.maximumHeight: contentHeight
    UI.NoPopupResize {}

    focus: true

    Keys.onPressed: event => {
        if (event.key === Qt.Key_Escape) {
            flyout.phone.expanded = false;
            event.accepted = true;
        }
    }

    function ago(ms: real): string {
        const minutes = Math.floor((Date.now() - ms) / 60000);
        if (minutes < 1) {
            return qsTr("just now");
        }
        if (minutes < 60) {
            return minutes === 1 ? qsTr("1 min ago") : qsTr("%1 min ago").arg(minutes);
        }
        const hours = Math.floor(minutes / 60);
        if (hours < 24) {
            return hours === 1 ? qsTr("1 hr ago") : qsTr("%1 hr ago").arg(hours);
        }
        const days = Math.floor(hours / 24);
        return days === 1 ? qsTr("yesterday") : qsTr("%1 days ago").arg(days);
    }

    ColumnLayout {
        id: body
        x: Metrics.glassBorder + Metrics.pad - flyout.edgeLeft
        y: Metrics.glassBorder + Metrics.pad - flyout.edgeTop
        width: flyout.innerWidth
        spacing: Metrics.sectionGap

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            ColumnLayout {
                Layout.fillWidth: true
                spacing: 1

                UI.Label {
                    Layout.fillWidth: true
                    text: flyout.link.name
                    size: 14
                    font.weight: UI.Style.weightSemiBold
                }

                RowLayout {
                    spacing: 5

                    // The battery, filled to its level.
                    Item {
                        visible: flyout.link.reachable && flyout.link.battery >= 0
                        implicitWidth: 20
                        implicitHeight: 10

                        Rectangle {
                            width: 18
                            height: 10
                            radius: 2.6
                            color: "transparent"
                            border.width: 1.1
                            border.color: UI.Style.inkMuted

                            Rectangle {
                                x: 1.8
                                y: 1.8
                                height: parent.height - 3.6
                                width: Math.max(1, (parent.width - 3.6) * Math.min(100, flyout.link.battery) / 100)
                                radius: 1.4
                                color: flyout.link.charging ? UI.Style.accent : UI.Style.ink
                            }
                        }

                        Rectangle {
                            x: 18.6
                            y: 3
                            width: 1.4
                            height: 4
                            radius: 0.7
                            color: UI.Style.inkMuted
                        }
                    }

                    UI.Label {
                        text: !flyout.link.reachable ? qsTr("Not connected")
                            : flyout.link.battery >= 0 ? (flyout.link.charging ? qsTr("%1%, charging").arg(flyout.link.battery) : qsTr("%1%").arg(flyout.link.battery))
                            : qsTr("Connected")
                        size: 12
                        color: UI.Style.inkMuted
                    }
                }
            }

            UI.IconButton {
                iconName: "cog"
                Accessible.name: qsTr("Phone settings")
                onClicked: flyout.phone.openSettings()
            }
        }

        Loader {
            Layout.fillWidth: true
            active: flyout.phone.setupCard
            visible: active
            sourceComponent: SetupCard {
                phone: flyout.phone
            }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: !flyout.live && !flyout.phone.setupCard
            spacing: Metrics.sectionGap

            PhoneFrame {
                id: smallPhone
                Layout.alignment: Qt.AlignTop
                visible: flyout.link.canShow || flyout.asking

                PhoneMessage {
                    anchors.centerIn: parent
                    width: parent.width - 16
                    waiting: flyout.asking
                    iconName: flyout.reason === "locked" ? "lock" : "phone"
                    title: flyout.asking ? qsTr("Tap Show on your phone") : flyout.said.title
                    detail: flyout.asking ? "" : flyout.said.detail
                    action: flyout.asking ? qsTr("Cancel") : flyout.said.action
                    onTriggered: flyout.asking ? flyout.phone.stopScreen() : flyout.phone.showScreen()
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                spacing: 8

                Tile {
                    iconName: "ring"
                    text: qsTr("Ring")
                    enabled: flyout.link.canRing
                    onClicked: flyout.link.ring()
                }

                Tile {
                    iconName: "hotspot"
                    text: qsTr("Hotspot")
                    enabled: flyout.link.canHotspot
                    onClicked: {
                        flyout.link.hotspot();
                        flyout.phone.expanded = false;
                    }
                }

                GridLayout {
                    id: heading
                    columns: words.implicitWidth + openFiles.implicitWidth + columnSpacing > width ? 1 : 2
                    rowSpacing: 2
                    Layout.fillWidth: true
                    Layout.topMargin: 6
                    visible: flyout.link.recentFiles.length > 0

                    UI.Label {
                        id: words
                        Layout.fillWidth: true
                        text: flyout.allPictures ? qsTr("Pictures") : smallPhone.visible ? qsTr("Files") : qsTr("From your phone")
                        size: 13
                        font.weight: UI.Style.weightSemiBold
                    }

                    UI.LinkButton {
                        id: openFiles
                        text: qsTr("Open in Files")
                        onClicked: flyout.phone.openDownloads()
                    }
                }

                GridLayout {
                    Layout.fillWidth: true
                    visible: flyout.allPictures
                    columns: 2
                    columnSpacing: 6
                    rowSpacing: 6

                    Repeater {
                        model: flyout.allPictures ? flyout.link.recentFiles : []
                        delegate: Thumbnail {}
                    }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    visible: !flyout.allPictures
                    spacing: 2
                    property bool rowGroup: true
                    property int tightRows: 0

                    Repeater {
                        model: flyout.allPictures ? [] : flyout.link.recentFiles.slice(0, 3)

                        delegate: UI.ListRow {
                            required property var modelData

                            Layout.fillWidth: true
                            iconName: modelData.picture ? "image" : "document"
                            title: modelData.name
                            status: smallPhone.visible ? "" : flyout.ago(modelData.when)
                            minHeight: 40
                            radius: 8
                            divider: false
                            interactive: true
                            onClicked: flyout.phone.openFile(modelData.path)
                        }
                    }
                }
            }
        }

        // The phone at full size once its picture is here.
        GridLayout {
            id: liveRow
            Layout.fillWidth: true
            visible: flyout.live
            columns: flyout.sideways ? 1 : 2
            columnSpacing: 4
            rowSpacing: 8

            PhoneFrame {
                id: bigPhone
                Layout.row: 0
                Layout.column: 0
                cut: true
                zoom: flyout.zoom
                screenWidth: flyout.fitted.width
                screenHeight: flyout.fitted.height
                transformOrigin: Item.BottomLeft

                Loader {
                    anchors.fill: parent
                    active: flyout.live
                    focus: true
                    sourceComponent: LiveScreen {
                        focus: true
                        session: flyout.session
                        input: flyout.phone.input
                    }
                }
            }

            Item {
                id: under
                Layout.row: 1
                Layout.column: 0
                Layout.columnSpan: usable ? 1 : liveRow.columns
                Layout.fillWidth: true
                Layout.topMargin: 2
                implicitHeight: usable ? nav.implicitHeight : note.implicitHeight
                readonly property bool usable: flyout.phone.input.state === "ready"

                NavRow {
                    id: nav
                    visible: under.usable
                    width: bigPhone.width
                    input: flyout.phone.input
                }

                WatchNote {
                    id: note
                    visible: !under.usable
                    width: parent.width
                    phone: flyout.phone
                }
            }

            GridLayout {
                Layout.row: flyout.sideways ? 2 : 0
                Layout.column: flyout.sideways ? 0 : 1
                Layout.fillWidth: true
                Layout.fillHeight: !flyout.sideways
                flow: flyout.sideways ? GridLayout.LeftToRight : GridLayout.TopToBottom
                columns: flyout.sideways ? 5 : 1
                rows: flyout.sideways ? 1 : 5
                columnSpacing: 2
                rowSpacing: 6

                RailButton {
                    Layout.fillWidth: true
                    iconName: "external"
                    text: qsTr("Own window")
                    onClicked: {
                        flyout.phone.ownWindow = true;
                        flyout.phone.expanded = false;
                    }
                }

                RailButton {
                    Layout.fillWidth: true
                    iconName: flyout.saved ? "checkmark" : "photo-camera"
                    text: flyout.saved ? qsTr("Saved") : qsTr("Screenshot")
                    onClicked: {
                        flyout.saved = flyout.session.screenshot().length > 0;
                        savedFor.restart();
                    }
                }

                RailButton {
                    Layout.fillWidth: true
                    iconName: "ring"
                    text: qsTr("Ring")
                    enabled: flyout.link.canRing
                    onClicked: flyout.link.ring()
                }

                Item {
                    Layout.fillHeight: !flyout.sideways
                    visible: !flyout.sideways
                }

                RailButton {
                    Layout.fillWidth: true
                    iconName: "close"
                    text: qsTr("Stop")
                    onClicked: flyout.phone.stopScreen()
                }
            }
        }
    }

    Timer {
        id: savedFor
        interval: 2000
        onTriggered: flyout.saved = false
    }

    NumberAnimation {
        id: grow
        target: bigPhone
        property: "scale"
        from: 0.52
        to: 1
        duration: UI.Style.reducedMotion ? 0 : 460
        easing.type: Easing.BezierSpline
        easing.bezierCurve: [0.2, 0.85, 0.25, 1, 1, 1]
    }

    onLiveChanged: if (live && visible) grow.restart()

    component Thumbnail: Item {
        id: thumb

        required property var modelData

        Layout.fillWidth: true
        Layout.preferredWidth: 1
        implicitHeight: 78
        activeFocusOnTab: true
        Accessible.role: Accessible.Button
        Accessible.name: modelData.name
        Accessible.onPressAction: flyout.phone.openFile(modelData.path)
        Keys.onReturnPressed: flyout.phone.openFile(modelData.path)

        Rectangle {
            anchors.fill: parent
            radius: 10
            color: UI.Style.tone(0.084)
        }

        Rectangle {
            id: shape
            anchors.fill: parent
            radius: 10
            visible: false
            layer.enabled: true
        }

        Image {
            id: picture
            anchors.fill: parent
            visible: false
            asynchronous: true
            autoTransform: true
            fillMode: Image.PreserveAspectCrop
            sourceSize.width: 256
            source: "file://" + thumb.modelData.path.split("/").map(encodeURIComponent).join("/")
        }

        MultiEffect {
            anchors.fill: parent
            visible: picture.status === Image.Ready
            source: picture
            maskEnabled: true
            maskSource: shape
            maskThresholdMin: 0.5
            maskSpreadAtMin: 1
            brightness: thumbArea.containsMouse ? 0.06 : 0
        }

        UI.Icon {
            anchors.centerIn: parent
            visible: picture.status === Image.Error
            name: "image"
            size: 20
        }

        Rectangle {
            anchors.fill: parent
            radius: 10
            color: "transparent"
            visible: thumb.activeFocus
            border.width: 2
            border.color: UI.Style.accent
        }

        MouseArea {
            id: thumbArea
            anchors.fill: parent
            hoverEnabled: true
            onClicked: flyout.phone.openFile(thumb.modelData.path)
        }
    }

    component Tile: Rectangle {
        id: tile

        property string iconName
        property string text
        signal clicked

        Layout.fillWidth: true
        Layout.preferredWidth: 1
        implicitHeight: 46
        radius: 12
        color: tileArea.pressed ? UI.Style.surfacePressed : tileArea.containsMouse && enabled ? UI.Style.surfaceHover : UI.Style.tone(0.084)
        opacity: enabled ? 1 : 0.5

        Accessible.role: Accessible.Button
        Accessible.name: text

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 14
            anchors.rightMargin: 10
            spacing: 12

            UI.Icon {
                name: tile.iconName
                size: 20
                strokeWidth: 1.8
                color: UI.Style.ink
            }

            UI.Label {
                Layout.fillWidth: true
                text: tile.text
                size: 13
            }
        }

        MouseArea {
            id: tileArea
            anchors.fill: parent
            hoverEnabled: true
            enabled: tile.enabled
            onClicked: tile.clicked()
        }
    }
}
