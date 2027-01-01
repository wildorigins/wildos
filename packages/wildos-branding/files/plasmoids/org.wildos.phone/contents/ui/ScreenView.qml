import QtQuick
import QtMultimedia

// The phone's screen itself. Whichever view was made last has the picture.
VideoOutput {
    id: view

    required property var session

    fillMode: VideoOutput.Stretch
    Component.onCompleted: session.sink = videoSink
    Component.onDestruction: {
        if (session && session.sink === videoSink) {
            session.sink = null;
        }
    }
}
