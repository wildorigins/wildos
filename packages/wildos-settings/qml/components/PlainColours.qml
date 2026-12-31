import QtQuick
import WildOS.Settings
import WildOS.UI as UI

// One colour instead of a picture for the desktop: a row of quiet ones that
// the names under desktop icons read well on, and any colour of your own.
Flow {
    id: picker

    // The wallpaper in use, which may be a plain colour already.
    property string current
    readonly property color chosen: System.plainColour(current)

    signal picked(string path)

    readonly property var colours: [
        { colour: "#0b0d12", name: qsTr("Black") },
        { colour: "#3a3f4a", name: qsTr("Grey") },
        { colour: "#1f3a5f", name: qsTr("Blue") },
        { colour: "#17494d", name: qsTr("Teal") },
        { colour: "#234a35", name: qsTr("Green") },
        { colour: "#3d2f5c", name: qsTr("Purple") },
        { colour: "#6b2f4a", name: qsTr("Pink") },
        { colour: "#5f2328", name: qsTr("Red") },
        { colour: "#7a4320", name: qsTr("Orange") },
        { colour: "#f2f3f5", name: qsTr("White") }
    ]
    readonly property bool own: chosen.valid && !colours.some(c => Qt.colorEqual(c.colour, chosen))

    function use(colour: color): void {
        const path = System.plainWallpaper(colour);
        if (path.length > 0) {
            picked(path);
        }
    }

    spacing: 14
    padding: 5
    Accessible.role: Accessible.Grouping
    Accessible.name: qsTr("Plain colours")

    Repeater {
        model: picker.colours

        UI.Swatch {
            required property var modelData
            size: 32
            colour: modelData.colour
            name: modelData.name
            selected: picker.chosen.valid && Qt.colorEqual(modelData.colour, picker.chosen)
            onClicked: picker.use(modelData.colour)
        }
    }

    CustomColourSwatch {
        size: 32
        colour: picker.own ? picker.chosen : "#1f3a5f"
        chosen: picker.own
        onClicked: chooser.show(picker.chosen.valid ? picker.chosen : "#1f3a5f")
    }

    UI.ColourPickerDialog {
        id: chooser
        title: qsTr("Your own colour")
        onPicked: colour => picker.use(colour)
    }
}
