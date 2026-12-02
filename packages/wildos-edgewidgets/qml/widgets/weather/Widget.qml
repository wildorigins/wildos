pragma ComponentBehavior: Bound

import QtQuick
import WildOS.UI as UI
import org.wildos.edgewidgets

// Weather for the place the person typed, never one worked out from where
// the PC is: the sky, the temperature, the place and conditions, then the
// next four days (model .w-weather). The only widget that goes online, and
// the tray says so. Until a place is chosen it asks for one. A click opens
// the provider's full forecast, as the top bar's Weather does.
EdgeWidget {
    id: widget

    title: qsTr("Weather")
    iconName: "cloud"
    online: true
    stripWidth: 280
    implicitHeight: topPadding + bottomPadding + (hasPlace ? card.implicitHeight : prompt.implicitHeight)

    property string source: ""
    property string place: ""
    property string unit: ""
    readonly property bool hasPlace: source.length > 0

    AppsConfig {
        id: config
        widgetId: "weather"
        onChanged: widget.readConfig()
    }

    function readConfig(): void {
        source = config.text("Source");
        place = config.text("Place");
        unit = config.text("Unit");
    }

    Component.onCompleted: readConfig()

    WeatherData {
        id: forecast
        weatherSource: widget.source
        unit: widget.unit
    }

    readonly property string placeName: (forecast.place.length > 0 ? forecast.place : place).split(",")[0].trim()
    readonly property string line: {
        if (!forecast.ready) {
            return qsTr("%1, waiting for the forecast").arg(placeName);
        }
        // Providers write conditions as titles ("Light Rain Showers"); after
        // the place an English line reads as the model's "Lisbon, sunny
        // spells". Other languages keep the provider's capitals, which may
        // be nouns.
        const said = Qt.locale().name.startsWith("en") ? forecast.conditions.toLowerCase() : forecast.conditions;
        return said.length > 0 ? qsTr("%1, %2").arg(placeName).arg(said) : placeName;
    }

    HoverHandler {
        id: hover
        enabled: !widget.editing
    }

    // Before a place is chosen: what the widget needs, and the way to give it.
    Column {
        id: prompt
        visible: !widget.hasPlace
        y: widget.strip ? Math.round((parent.height - implicitHeight) / 2) : 0
        width: parent.width
        spacing: 8

        UI.Label {
            width: parent.width
            size: 13
            wrapMode: Text.WordWrap
            maximumLineCount: 2
            text: qsTr("Type a place to see its weather.")
        }

        UI.Button {
            size: "small"
            enabled: !widget.editing
            text: qsTr("Choose a place")
            onClicked: widget.openPicker()
        }
    }

    Item {
        id: card
        visible: widget.hasPlace
        width: parent.width
        height: widget.strip ? parent.height : implicitHeight
        implicitHeight: widget.strip ? 0 : now.height + (days.visible ? 6 + days.height : 0)

        // Under the content, so the place button stays clickable.
        MouseArea {
            x: -widget.leftPadding
            y: -widget.topPadding
            width: widget.width
            height: widget.height
            z: -1
            enabled: !widget.editing && forecast.creditUrl.length > 0
            cursorShape: Qt.PointingHandCursor
            onClicked: Qt.openUrlExternally(forecast.creditUrl)
        }

        Row {
            id: now
            y: widget.strip ? Math.round((card.height - height) / 2) : 0
            spacing: 10

            WeatherSky {
                id: sky
                anchors.verticalCenter: parent.verticalCenter
                condition: forecast.iconName
                animate: widget.animate
            }

            Column {
                anchors.verticalCenter: parent.verticalCenter
                // In the strip the days keep their room and the place gives way.
                width: Math.max(40, card.width - sky.width - now.spacing - (widget.strip && days.visible ? days.implicitWidth + 14 : 0))
                spacing: 1

                UI.Label {
                    visible: forecast.ready
                    size: widget.bigSize
                    font.weight: UI.Style.weightLight
                    font.features: { "tnum": 1 }
                    // The model shows the degrees alone, as the days below do.
                    text: forecast.temperature.replace(/[CF]$/, "")
                }

                UI.Label {
                    width: parent.width
                    size: widget.subSize
                    color: UI.Style.inkMuted
                    text: widget.line
                }
            }
        }

        Row {
            id: days
            visible: forecast.days.length > 0
            x: widget.strip ? card.width - width : 0
            y: widget.strip ? Math.round((card.height - height) / 2) : now.height + 6
            width: widget.strip ? implicitWidth : card.width
            spacing: widget.strip ? 9 : 0

            Repeater {
                model: forecast.days

                Column {
                    id: day
                    required property var modelData
                    // The card spreads the days across its width, as the
                    // model's space-between does; the strip packs them.
                    width: widget.strip ? implicitWidth : card.width / forecast.days.length
                    spacing: 0

                    UI.Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        size: 11.5
                        color: UI.Style.inkMuted
                        text: day.modelData.name
                    }
                    UI.Label {
                        anchors.horizontalCenter: parent.horizontalCenter
                        size: 12.5
                        font.weight: UI.Style.weightMedium
                        font.features: { "tnum": 1 }
                        text: day.modelData.high
                    }
                }
            }
        }
    }

    UI.IconButton {
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.rightMargin: -7
        anchors.topMargin: -5
        width: 26
        height: 26
        visible: widget.hasPlace && !widget.editing && (hover.hovered || activeFocus || pickerLoader.active)
        iconName: "location"
        iconSize: 14
        tip: qsTr("Change the place")
        onClicked: widget.openPicker()
    }

    function openPicker(): void {
        pickerLoader.active = true;
        pickerLoader.item.show();
        pickerLoader.item.raise();
        pickerLoader.item.requestActivate();
    }

    Loader {
        id: pickerLoader
        active: false
        sourceComponent: WeatherPlacePicker {
            onPicked: choice => {
                config.setText("Source", choice.source);
                config.setText("Place", choice.place);
            }
            onClosing: Qt.callLater(() => pickerLoader.active = false)
        }
    }
}
