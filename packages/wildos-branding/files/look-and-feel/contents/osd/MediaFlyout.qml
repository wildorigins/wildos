pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Window
import org.kde.kirigami as Kirigami
import org.kde.plasma.private.mpris as Mpris
import WildOS.UI as UI
import org.wildos.overlays
import org.wildos.shell as WildOS

// What is playing, as Windows shows it when a media key is pressed: the
// app, the track and who it is by beside the cover, and previous, play or
// pause, and next. It takes the volume pill's place, or sits just above the
// pill when the volume keys are pressed while something plays. It follows
// the player Plasma treats as the current one, the same one the media keys,
// quick settings and the lock screen control.
//
// A window of its own, apart from the pill: Plasma hides the pill on its
// own clock, and this one stays while the pointer is on it, and takes
// clicks.
Window {
    id: flyout

    // The player shown, or null when nothing is open that plays.
    property Item player: null
    readonly property bool available: player !== null
    readonly property bool playing: player !== null && player.playing
    property bool abovePill: false
    readonly property int pillMargin: (WildOS.TaskbarStyle.floating ? 76 : 52) + 28

    function show(overPill: bool): void {
        if (!available) {
            return;
        }
        abovePill = overPill;
        if (!visible) {
            card.opacity = 0;
            visible = true;
        }
        wake();
    }

    function wake(): void {
        fade.stop();
        if (card.opacity < 1 && !appear.running) {
            appear.restart();
        }
        frame.blur = true;
        hold.restart();
    }

    width: 300
    height: card.implicitHeight
    color: "transparent"
    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint | Qt.WindowDoesNotAcceptFocus
        | (placement.wayland ? 0 : Qt.ToolTip)
    title: qsTr("Now playing")
    visible: false
    // Its own surface, not one tied to the pill's: Plasma hides the pill
    // while this may stay.
    transientParent: null

    onAvailableChanged: {
        if (!available) {
            visible = false;
        }
    }

    OverlayPlacement {
        id: placement
        window: flyout
        edges: OverlayPlacement.Bottom
        fromScreenEdge: true
        marginBottom: flyout.pillMargin + (flyout.abovePill ? 52 + 8 : 0)
        layer: OverlayPlacement.Overlay
        keyboard: OverlayPlacement.NoKeyboard
        slideFrom: UI.Style.reducedMotion ? OverlayPlacement.NoEdge : OverlayPlacement.Bottom
        scope: "wildos-osd-media"
    }

    UI.WindowFrame {
        id: frame
        window: flyout
        radius: UI.Style.radiusXl
        shadowColor: UI.Style.shadowWindow
    }

    Timer {
        id: hold
        interval: 1500
        onTriggered: {
            if (hover.hovered) {
                return;
            }
            if (UI.Style.reducedMotion) {
                flyout.visible = false;
                return;
            }
            // The compositor's blur cannot fade, so it goes first.
            frame.blur = false;
            fade.restart();
        }
    }

    NumberAnimation {
        id: appear
        target: card
        property: "opacity"
        to: 1
        duration: UI.Style.motionFast
        easing: UI.Style.easeOut
    }

    NumberAnimation {
        id: fade
        target: card
        property: "opacity"
        to: 0
        duration: UI.Style.motionNormal
        easing.type: UI.Style.easeExit
        onFinished: flyout.visible = false
    }

    Rectangle {
        id: card
        width: parent.width
        implicitHeight: 148
        height: parent.height
        radius: UI.Style.radiusXl
        color: UI.Style.glassFloat
        border.width: 1
        border.color: UI.Style.borderGlass

        HoverHandler {
            id: hover
            onHoveredChanged: {
                if (hovered) {
                    flyout.wake();
                } else {
                    hold.restart();
                }
            }
        }

        Repeater {
            model: Mpris.MultiplexerModel {}

            Item {
                id: player

                required property var model
                readonly property bool playing: model.playbackStatus === Mpris.PlaybackStatus.Playing

                anchors.fill: parent
                Accessible.role: Accessible.Grouping
                Accessible.name: qsTr("Now playing")

                Component.onCompleted: flyout.player = player
                Component.onDestruction: {
                    if (flyout.player === player) {
                        flyout.player = null;
                    }
                }

                Row {
                    id: app
                    x: 16
                    y: 14
                    width: parent.width - 32
                    spacing: 8

                    Kirigami.Icon {
                        id: appIcon
                        anchors.verticalCenter: parent.verticalCenter
                        width: 16
                        height: 16
                        visible: valid
                        source: player.model.iconName || player.model.desktopEntry || ""
                    }

                    UI.Label {
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width - (appIcon.visible ? appIcon.width + parent.spacing : 0)
                        text: player.model.identity || ""
                        size: 12
                        color: UI.Style.inkMuted
                    }
                }

                Image {
                    id: art
                    anchors.right: parent.right
                    anchors.rightMargin: 16
                    y: 40
                    width: 56
                    height: 56
                    visible: status === Image.Ready
                    asynchronous: true
                    fillMode: Image.PreserveAspectCrop
                    source: player.model.artUrl
                    sourceSize: Qt.size(112, 112)
                }

                Column {
                    anchors.left: parent.left
                    anchors.leftMargin: 16
                    anchors.right: art.visible ? art.left : parent.right
                    anchors.rightMargin: 16
                    anchors.verticalCenter: art.verticalCenter
                    spacing: 2

                    UI.Label {
                        width: parent.width
                        text: player.model.track.length > 0 ? player.model.track
                            : player.model.playbackStatus > Mpris.PlaybackStatus.Stopped ? qsTr("Untitled") : qsTr("Nothing playing")
                        size: 14
                        font.weight: UI.Style.weightSemiBold
                    }

                    UI.Label {
                        width: parent.width
                        visible: text.length > 0
                        text: player.model.artist || ""
                        size: 12
                        color: UI.Style.inkMuted
                    }
                }

                Row {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    anchors.bottomMargin: 10
                    spacing: 8
                    enabled: player.model.canControl
                    LayoutMirroring.enabled: false

                    UI.IconButton {
                        enabled: player.model.canGoPrevious
                        width: 36
                        height: 36
                        glyph: "M18 6l-9 6 9 6zM6 6v12"
                        tip: qsTr("Previous track")
                        onClicked: {
                            player.model.container.Previous();
                            flyout.wake();
                        }
                    }

                    UI.IconButton {
                        width: 36
                        height: 36
                        glyph: player.playing ? "M9 6v12M15 6v12" : "M8 5.5v13l10.5-6.5z"
                        tip: player.playing ? qsTr("Pause") : qsTr("Play")
                        onClicked: {
                            player.model.container.PlayPause();
                            flyout.wake();
                        }
                    }

                    UI.IconButton {
                        enabled: player.model.canGoNext
                        width: 36
                        height: 36
                        glyph: "M6 6l9 6-9 6zM18 6v12"
                        tip: qsTr("Next track")
                        onClicked: {
                            player.model.container.Next();
                            flyout.wake();
                        }
                    }
                }
            }
        }
    }
}
