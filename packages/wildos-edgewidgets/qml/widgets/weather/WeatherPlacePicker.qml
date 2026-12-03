pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.UI as UI

// Choosing the Weather widget's place: typed in, searched for by name
// through Plasma's weather providers (and, for Vietnam, its own list of
// provinces, districts and wards), picked from the results. Nothing
// about where the PC is is looked up or sent; the window says that the
// widget goes online for the place chosen.
UI.AppWindow {
    id: picker

    // { source, place } once picked.
    signal picked(var choice)

    // Plasma names a result "Place, region (Provider)".
    function parts(name: string): var {
        const open = name.lastIndexOf(" (");
        const where = open > 0 ? name.slice(0, open) : name;
        const provider = open > 0 ? name.slice(open + 2, name.length - 1) : "";
        const comma = where.indexOf(",");
        return {
            title: comma > 0 ? where.slice(0, comma).trim() : where,
            subtitle: [comma > 0 ? where.slice(comma + 1).trim() : "", provider].filter(s => s.length > 0).join(", ")
        };
    }

    function pick(place: var): void {
        if (place.vn) {
            // Put on the map first; only the place picked is looked up.
            resolving = true;
            unresolved = false;
            places.resolve(place, source => {
                picker.resolving = false;
                if (source.length === 0) {
                    picker.unresolved = true;
                    return;
                }
                picker.picked({ source: source, place: place.title });
                picker.close();
            });
            return;
        }
        // A source is "provider|weather|place, region|id".
        const name = String(place.source).split("|")[2] || place.name;
        picked({ source: place.source, place: name.split(",")[0].trim() });
        close();
    }

    property int current: 0
    property bool resolving: false
    property bool unresolved: false

    width: 400
    height: 480
    minimumWidth: 320
    minimumHeight: 340
    rememberSize: false
    deep: true
    title: qsTr("Weather place")

    Shortcut {
        sequence: "Escape"
        onActivated: picker.close()
    }

    WeatherPlaces {
        id: places
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: picker.maximised ? 0 : 1
        spacing: 0

        UI.TitleBar {
            Layout.fillWidth: true
            frame: picker.frame
            title: picker.title
            buttons.showMaximise: false
            buttons.showMinimise: false
        }

        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.margins: 16
            Layout.topMargin: 4
            spacing: 12

            UI.Label {
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                color: UI.Style.inkMuted
                text: qsTr("Weather is the only widget that goes online. It asks the weather service for the place you type here, and nothing else about where you are.")
            }

            UI.SearchField {
                id: field
                Layout.fillWidth: true
                placeholderText: qsTr("Find a place")
                Component.onCompleted: forceActiveFocus()
                onTextChanged: {
                    picker.current = 0;
                    picker.unresolved = false;
                    delay.restart();
                }
                onAccepted: {
                    if (places.results.length > 0) {
                        picker.pick(places.results[Math.min(picker.current, places.results.length - 1)]);
                    }
                }
                onDownPressed: picker.current = Math.min(list.count - 1, picker.current + 1)
                Keys.onUpPressed: picker.current = Math.max(0, picker.current - 1)

                // Each provider is asked over the network; a pause in typing
                // asks once instead of on every letter.
                Timer {
                    id: delay
                    interval: 500
                    onTriggered: places.search(field.text)
                }
            }

            UI.Label {
                Layout.fillWidth: true
                visible: text.length > 0
                size: 12.5
                wrapMode: Text.WordWrap
                color: UI.Style.inkMuted
                text: {
                    if (picker.resolving) {
                        return qsTr("Finding it on the map");
                    }
                    if (picker.unresolved) {
                        return qsTr("That place isn't on the map yet. Try its district or province.");
                    }
                    if (field.text.trim().length === 0) {
                        return "";
                    }
                    if (places.searching) {
                        return qsTr("Searching");
                    }
                    return places.searchedFor === field.text.trim() && places.results.length === 0
                        ? qsTr("No places found. Check the spelling, or try a larger town nearby.") : "";
                }
            }

            ListView {
                id: list
                Layout.fillWidth: true
                Layout.fillHeight: true
                clip: true
                spacing: 2
                boundsBehavior: Flickable.StopAtBounds
                model: places.results

                T.ScrollBar.vertical: UI.ScrollBar {}

                delegate: Rectangle {
                    id: row
                    required property var modelData
                    required property int index
                    readonly property var named: picker.parts(String(modelData.name))
                    width: list.width
                    height: 46
                    radius: UI.Style.radiusXs
                    color: rowMouse.pressed ? UI.Style.surfacePressed
                         : rowMouse.containsMouse || picker.current === index ? UI.Style.surfaceHover : "transparent"

                    Column {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.leftMargin: 10
                        anchors.rightMargin: 10
                        anchors.verticalCenter: parent.verticalCenter
                        spacing: 1

                        UI.Label {
                            width: parent.width
                            size: 13
                            text: row.named.title
                        }
                        UI.Label {
                            width: parent.width
                            visible: text.length > 0
                            size: 12
                            color: UI.Style.inkMuted
                            text: row.named.subtitle
                        }
                    }

                    MouseArea {
                        id: rowMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: picker.pick(row.modelData)
                    }
                }
            }
        }
    }
}
