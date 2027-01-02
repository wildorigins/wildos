import QtQuick
import org.kde.plasma.private.volume
import WildOS.UI as UI
import org.wildos.shell as WildOS

// Output volume through plasma-pa, on whichever device Plasma treats as the
// preferred output, exactly as the stock volume applet does.
QtObject {
    id: audio

    readonly property var sink: PreferredDevice.sink
    // PipeWire's placeholder sink appears when there is no real output.
    readonly property bool available: sink !== null && sink.name !== "auto_null"
    readonly property bool muted: available && sink.muted
    readonly property int percent: available ? Math.round(sink.volume / PulseAudio.NormalVolume * 100) : 0
    // The level the slider is heading to while the output catches up.
    property int targetPercent: -1
    readonly property int shownPercent: targetPercent >= 0 ? targetPercent : percent

    function clearTarget(): void {
        targetPercent = -1;
        targetTimer.stop();
    }

    readonly property Timer targetTimer: Timer {
        interval: 1000
        onTriggered: audio.clearTarget()
    }

    readonly property Connections volumeWatch: Connections {
        target: audio.sink
        function onVolumeChanged() {
            if (audio.targetPercent >= 0 && audio.percent === audio.targetPercent) {
                audio.clearTarget();
            }
        }
    }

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

    // The output that is playing now is not always the one picked: with the
    // picked one unplugged, PipeWire plays through the next best until it
    // is back. plasma-pa does nothing when asked to make the current output
    // the default, so picking it again would not keep it (#355); wpctl
    // records it as the one picked.
    readonly property WildOS.CommandSource pinner: WildOS.CommandSource {
        onNewData: source => disconnectSource(source)
    }

    function pin(device: var): void {
        const id = parseInt((device.properties || {})["object.id"]);
        if (id >= 0) {
            pinner.connectSource("wpctl set-default " + id);
        }
    }

    readonly property WildOS.CommandSource globalMuteCheck: WildOS.CommandSource {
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
        clearTarget();
        if (!available) {
            return;
        }
        sink.volume = Math.round(value / 100 * PulseAudio.NormalVolume);
        if (sink.muted && value > 0) {
            unmute();
        }
    }

    function stepPercent(steps: int): void {
        if (!available || steps === 0) {
            return;
        }
        const next = Math.max(0, Math.min(100, shownPercent + steps));
        targetPercent = next;
        targetTimer.restart();
        sink.volume = Math.round(next / 100 * PulseAudio.NormalVolume);
        if (sink.muted && next > 0) {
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

    // The output devices that are plugged in.
    readonly property var outputModel: PulseObjectFilterModel {
        filterOutInactiveDevices: true
        filterVirtualDevices: true
        sourceModel: SinkModel {}
    }

    readonly property Instantiator outputDevices: Instantiator {
        model: audio.outputModel
        delegate: QtObject {
            required property var model
            readonly property var device: model.PulseObject
        }
        onObjectAdded: audio.collectOutputs()
        onObjectRemoved: audio.collectOutputs()
    }

    property var sinks: []

    function collectOutputs(): void {
        const list = [];
        for (let i = 0; i < outputDevices.count; ++i) {
            const output = outputDevices.objectAt(i);
            if (output && output.device && output.device.name !== "auto_null") {
                list.push(output.device);
            }
        }
        sinks = list;
        if (UI.SoundOutputs.followSwitch(pendingSwitch, sinks)) {
            pendingSwitch = null;
        }
    }

    // The sound cards, for the outputs they have on another profile.
    readonly property Instantiator cardObjects: Instantiator {
        model: CardModel {}
        delegate: QtObject {
            required property var model
            readonly property var card: model.PulseObject
        }
        onObjectAdded: audio.collectCards()
        onObjectRemoved: audio.collectCards()
    }

    property var cards: []

    function collectCards(): void {
        const list = [];
        for (let i = 0; i < cardObjects.count; ++i) {
            const o = cardObjects.objectAt(i);
            if (o && o.card) {
                list.push(o.card);
            }
        }
        cards = list;
    }

    // Every output as { name, device, card, position }: the ones playing
    // or ready to, then the ones on another profile of a sound card (a
    // screen's HDMI beside the line out), named as they will be once they
    // play, as Windows lists every output device and Settings > Sound does.
    // device is null for those until they are picked.
    readonly property var outputList: sinks.map(device => ({ name: device.description, device: device, card: null, position: -1 }))
        .concat(UI.SoundOutputs.idleOutputs(cards).map(o => ({ name: o.name, device: null, card: o.card, position: o.position })))

    // Where a profile switch is heading, so the output it brings becomes
    // the default once PipeWire has made it.
    property var pendingSwitch: null

    // Plays through an output; one on another profile switches its card
    // over first, keeping the microphone and preferring stereo.
    function choose(output: var): void {
        if (output.device && output.device.default) {
            pin(output.device);
            return;
        }
        if (output.device) {
            output.device.default = true;
            return;
        }
        const pending = UI.SoundOutputs.switchProfile(output.card, output.position, sinks);
        if (pending) {
            pendingSwitch = pending;
        }
    }
}
