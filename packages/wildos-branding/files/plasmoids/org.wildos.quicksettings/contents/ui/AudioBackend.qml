import QtQuick
import org.kde.plasma.private.volume
import org.kde.plasma.plasma5support as P5Support

// Output volume through plasma-pa, on whichever device Plasma treats as the
// preferred output, exactly as the stock volume applet does.
QtObject {
    id: audio

    readonly property var sink: PreferredDevice.sink
    // PipeWire's placeholder sink appears when there is no real output.
    readonly property bool available: sink !== null && sink.name !== "auto_null"
    readonly property bool muted: available && sink.muted
    readonly property int percent: available ? Math.round(sink.volume / PulseAudio.NormalVolume * 100) : 0

    // The keyboard's mute key mutes every output and saves that in
    // plasmaparc, and Plasma mutes them all again at each sign-in until the
    // key is pressed a second time. However the sound comes back (here,
    // Settings, the volume keys), that has to end too, or it is back for
    // this session only (#117). Plasma's own GlobalConfig copy is read once
    // and misses the key pressed later, so the file is read each time.
    readonly property Connections muteWatch: Connections {
        target: audio.sink
        function onMutedChanged() {
            if (audio.sink && !audio.sink.muted) {
                globalMuteCheck.connectSource("kreadconfig6 --file plasmaparc --group General --key GlobalMute");
            }
        }
    }

    readonly property P5Support.DataSource globalMuteCheck: P5Support.DataSource {
        engine: "executable"
        onNewData: (source, data) => {
            disconnectSource(source);
            if (String(data.stdout).trim() === "true") {
                GlobalService.globalMute();
            }
        }
    }

    function unmute(): void {
        sink.muted = false;
    }

    function setPercent(value: int): void {
        if (!available) {
            return;
        }
        sink.volume = Math.round(value / 100 * PulseAudio.NormalVolume);
        if (sink.muted && value > 0) {
            unmute();
        }
    }

    function toggleMute(): void {
        if (!available) {
            return;
        }
        if (sink.muted) {
            unmute();
        } else {
            sink.muted = true;
        }
    }

    // The output devices that are plugged in, for the flyout's Sound output
    // page and the tray menu's Output list.
    readonly property var outputModel: PulseObjectFilterModel {
        filterOutInactiveDevices: true
        filterVirtualDevices: true
        sourceModel: SinkModel {}
    }

    // The same devices as { name, current, device }; choosing one makes it
    // the default, as the stock volume applet does.
    readonly property Instantiator outputDevices: Instantiator {
        model: audio.outputModel
        delegate: QtObject {
            required property var model
            readonly property string name: model.Description
            readonly property bool current: model.Default
            readonly property var device: model.PulseObject
        }
    }

    function outputs(): var {
        const list = [];
        for (let i = 0; i < outputDevices.count; ++i) {
            const output = outputDevices.objectAt(i);
            if (output && output.device && output.device.name !== "auto_null") {
                list.push(output);
            }
        }
        return list;
    }
}
