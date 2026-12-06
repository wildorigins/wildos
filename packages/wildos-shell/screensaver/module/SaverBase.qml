import QtQuick

// What every saver is given: the time in seconds, which only ever goes up
// and moves by the frame rate the screen saver chose, and its own choices
// from Settings. small is set for the little previews in Settings.
Item {
    id: saver

    property real time: 0
    property var options: ({})
    property bool small: false

    function option(key: string, fallback: var): var {
        return options && options[key] !== undefined ? options[key] : fallback;
    }

    readonly property real speed: {
        const choice = option("speed", "normal");
        return choice === "slow" ? 0.55 : choice === "fast" ? 1.8 : 1;
    }
}
