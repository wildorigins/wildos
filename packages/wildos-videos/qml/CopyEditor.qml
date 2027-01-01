import QtQuick
import QtQuick.Layouts
import WildOS.Videos
import WildOS.UI as UI

// Trim and crop, over the same picture: the crop frame lies on the video,
// and a band at the foot has the trim bar, the shapes for the frame and
// Save a copy. The original is never changed.
FocusScope {
    id: editor

    property real cornerRadius: 0
    property bool roundBottomRight: true

    property real start: 0
    property real end: 0
    property string shape: "free"
    readonly property alias area: frame.area

    readonly property real pictureRatio: Player.videoWidth > 0 && Player.videoHeight > 0 ? Player.videoWidth / Player.videoHeight : 16 / 9
    // Where the picture goes: as large as fits above the band, with room
    // around it for the frame's handles.
    readonly property rect pictureRect: {
        const room = Qt.size(Math.max(40, width - 56), Math.max(40, height - band.height - 48));
        const w = Math.round(Math.min(room.width, room.height * pictureRatio));
        const h = Math.round(w / pictureRatio);
        return Qt.rect(Math.round((width - w) / 2), 24 + Math.round((room.height - h) / 2), w, h);
    }
    readonly property bool trimmed: start > 0.045 || end < Player.duration - 0.045
    readonly property bool cropped: !frame.whole
    readonly property size copySize: Qt.size(2 * Math.floor((frame.area.width * Player.videoWidth + 0.5) / 2),
        2 * Math.floor((frame.area.height * Player.videoHeight + 0.5) / 2))

    signal saveRequested()
    signal cancelRequested()

    // `kept` is what was chosen for this video before, when its copy came
    // to nothing.
    function begin(kept) {
        start = kept ? kept.start : 0;
        end = kept ? kept.end : Player.duration;
        shape = kept ? kept.shape : "free";
        frame.area = kept ? kept.area : Qt.rect(0, 0, 1, 1);
        forceActiveFocus();
    }
    function playPause() {
        if (!Player.playing && (Player.position < start - 0.05 || Player.position > end - 0.1)) {
            Player.seek(start);
        }
        Player.playPause();
    }

    // Shows a place while a handle is dragged: a few times a second, as each
    // takes the player a moment to find.
    function preview(seconds) {
        Player.pause();
        seeker.to = seconds;
        if (!seeker.running) {
            seeker.start();
        }
    }
    Timer {
        id: seeker
        property real to: 0
        interval: 60
        onTriggered: Player.seek(to)
    }
    Connections {
        target: Player
        function onPositionChanged() {
            if (Player.playing && Player.position >= editor.end) {
                Player.pause();
                Player.seek(editor.end);
            }
        }
    }

    Keys.onPressed: event => {
        if (event.key === Qt.Key_Space) {
            playPause();
        } else if (event.key === Qt.Key_Escape) {
            cancelRequested();
        } else if (event.key === Qt.Key_I) {
            bar.moveStart(Player.position);
        } else if (event.key === Qt.Key_O) {
            bar.moveEnd(Player.position);
        } else if (event.key === Qt.Key_Left) {
            Player.skip(event.modifiers & Qt.ShiftModifier ? -0.1 : -1);
        } else if (event.key === Qt.Key_Right) {
            Player.skip(event.modifiers & Qt.ShiftModifier ? 0.1 : 1);
        } else if (event.key === Qt.Key_Comma) {
            Player.stepFrame(-1);
        } else if (event.key === Qt.Key_Period) {
            Player.stepFrame(1);
        } else {
            return;
        }
        event.accepted = true;
    }

    CropFrame {
        id: frame
        x: editor.pictureRect.x
        y: editor.pictureRect.y
        width: editor.pictureRect.width
        height: editor.pictureRect.height
        pictureRatio: editor.pictureRatio
        ratio: ({ "original": editor.pictureRatio, "16:9": 16 / 9, "1:1": 1, "9:16": 9 / 16 })[editor.shape] ?? 0
    }

    Rectangle {
        id: band
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: foot.implicitHeight + 28
        bottomLeftRadius: editor.cornerRadius
        bottomRightRadius: editor.roundBottomRight ? editor.cornerRadius : 0
        color: UI.Style.windowOpaque

        Rectangle {
            width: parent.width
            height: 1
            color: UI.Style.borderSubtle
        }

        ColumnLayout {
            id: foot
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.leftMargin: 16
            anchors.rightMargin: 16
            y: 12
            spacing: 12

            TrimBar {
                id: bar
                Layout.fillWidth: true
                duration: Player.duration
                start: editor.start
                end: editor.end
                position: Player.position
                onStartMoved: seconds => {
                    editor.start = seconds;
                    editor.preview(seconds);
                }
                onEndMoved: seconds => {
                    editor.end = seconds;
                    editor.preview(seconds);
                }
                onSeekRequested: seconds => editor.preview(Math.max(editor.start, Math.min(editor.end, seconds)))
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 10

                UI.IconButton {
                    iconName: Player.playing ? "media-pause" : "play"
                    tip: Player.playing ? qsTr("Pause") : qsTr("Play")
                    onClicked: editor.playPause()
                }
                UI.Label {
                    Layout.fillWidth: true
                    elide: Text.ElideRight
                    color: UI.Style.inkMuted
                    text: [qsTr("Length %1").arg(VideosStyle.fine(editor.end - editor.start)),
                        editor.cropped ? "%1 × %2".arg(editor.copySize.width).arg(editor.copySize.height) : ""].filter(s => s.length > 0).join(" · ")
                }
                UI.ComboBox {
                    id: shapes
                    accessibleName: qsTr("Shape")
                    model: [
                        { value: "free", text: qsTr("Any shape") },
                        { value: "original", text: qsTr("Original") },
                        { value: "16:9", text: "16:9" },
                        { value: "1:1", text: "1:1" },
                        { value: "9:16", text: "9:16" }
                    ]
                    currentIndex: model.findIndex(o => o.value === editor.shape)
                    onActivated: index => {
                        editor.shape = model[index].value;
                        frame.fit();
                    }
                }
                UI.Button {
                    text: qsTr("Cancel")
                    onClicked: editor.cancelRequested()
                }
                UI.Button {
                    kind: "primary"
                    text: qsTr("Save a copy")
                    enabled: !Cutter.saving && (editor.trimmed || editor.cropped)
                    onClicked: editor.saveRequested()
                }
            }
        }
    }
}
