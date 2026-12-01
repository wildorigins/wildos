import QtQuick
import QtQuick.Window
import org.wildos.edgewidgets

// The widgets on every display. A display plugged in later gets its own
// stacks, empty until widgets are put on it.
QtObject {
    id: root

    property Instantiator screens: Instantiator {
        model: Qt.application.screens
        delegate: ScreenWidgets {
            required property int index
            // The screen from the list itself: the model's copy of it is not
            // taken as a window's screen (as Capture found).
            screen: Qt.application.screens[index]
        }
    }
}
