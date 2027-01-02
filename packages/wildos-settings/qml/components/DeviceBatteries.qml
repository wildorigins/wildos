pragma ComponentBehavior: Bound

import QtQuick
import org.kde.plasma.private.battery
import WildOS.UI as UI

// The charge of wireless devices with a battery of their own, a row each.
// `types` narrows it to one page's kind ("Mouse", "Keyboard"); empty lists
// every one. The quick settings show the same (their PowerBackend.qml).
UI.Card {
    id: card

    property var types: []
    readonly property var devices: deviceRows.filter(d => d.percent > 0 && (types.length === 0 || types.includes(d.type)))
        .sort((a, b) => a.order - b.order || a.name.localeCompare(b.name))

    visible: devices.length > 0

    // The batteries of wireless devices (a mouse, a keyboard, a headset), from
    // Plasma's battery model. One whose level can't be read says 0, and is left out.
    property var deviceRows: []

    function collectDevices(): var {
        const list = [];
        for (let i = 0; i < batteries.count; ++i) {
            const row = batteries.objectAt(i);
            if (row && !row.supply) {
                list.push(row);
            }
        }
        return list;
    }

    Instantiator {
        id: batteries
        model: battery
        delegate: QtObject {
            required property var model
            readonly property bool supply: model.IsPowerSupply
            readonly property string name: model.PrettyName
            readonly property string type: model.Type
            readonly property int percent: model.Percent
            readonly property bool charging: model.ChargeState === BatteryControlModel.Charging
            readonly property bool low: percent <= 20 && !charging
            readonly property string icon: ({ Mouse: "mouse", Keyboard: "keyboard", KeyboardMouse: "keyboard", Headset: "headphones",
                Headphone: "headphones", GamingInput: "games", Touchpad: "touchpad", Phone: "phone", Bluetooth: "bluetooth" })[type] || "battery"
            readonly property int order: ["mouse", "keyboard", "touchpad", "headphones", "games"].indexOf(icon) + 1 || 9
        }
        onObjectAdded: card.deviceRows = card.collectDevices()
        onObjectRemoved: card.deviceRows = card.collectDevices()
    }

    BatteryControlModel {
        id: battery
    }

    Column {
        width: parent.width

        Repeater {
            model: card.devices.length

            UI.SettingRow {
                required property int index
                readonly property var device: card.devices[index] || ({ name: "", icon: "battery", percent: 0, charging: false, low: false })
                iconName: device.icon
                title: device.name
                description: device.charging ? qsTr("Battery %1%, charging").arg(device.percent) : qsTr("Battery %1%").arg(device.percent)
                descriptionColor: device.low ? UI.Style.warning : UI.Style.inkMuted
            }
        }
    }
}
