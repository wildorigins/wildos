import QtQuick
import WildOS.UI as UI

// The Capture toolbar at the top of the main screen (AppCapture.dc): 6px
// in, radius 12, on the panel glass with a 16px 40px shadow. Screenshot,
// Record or Scan (which opens the Scan window); area, window, full screen or freeform; the delay; options; the
// accent Capture button and Close. Nothing in it takes the keyboard, so
// Space, Enter and Escape always reach the overlay.
Item {
    id: bar

    // Given the keyboard back after a menu closes.
    property Item keyTarget

    implicitWidth: row.implicitWidth + 14
    implicitHeight: 46

    // Asked before the list is opened, so it opens with them in it.
    readonly property bool listening: CaptureApp.selecting && CaptureApp.recordMode
    onListeningChanged: if (listening) CaptureApp.audioInputs.refresh()

    readonly property var delays: [0, 3, 5, 10]
    function delayName(seconds: int): string {
        return seconds === 0 ? qsTr("No delay") : qsTr("%1 seconds").arg(seconds);
    }
    readonly property bool canCapture: CaptureApp.mode === "screen"
        || (CaptureApp.mode === "rectangle" && CaptureApp.pickedScreen.length > 0)
        || (CaptureApp.mode === "window" && CaptureApp.pickedWindow.id !== undefined)

    component Divider: Rectangle {
        anchors.verticalCenter: parent ? parent.verticalCenter : undefined
        width: 13
        height: 24
        color: "transparent"

        Rectangle {
            anchors.centerIn: parent
            width: 1
            height: 24
            color: UI.Style.divider
        }
    }

    component Mode: ToolButton {
        required property string mode
        tool: true
        focusPolicy: Qt.NoFocus
        anchors.verticalCenter: parent ? parent.verticalCenter : undefined
        active: CaptureApp.mode === mode
        onClicked: CaptureApp.mode = mode
    }

    UI.BoxShadow {
        id: glass
        anchors.fill: parent
        radius: UI.Style.radiusMd
        surfaceColor: UI.Style.glassPanel
        borderWidth: 1
        borderColor: UI.Style.borderContextMenu
        color: UI.Style.shadowMenu
        blur: 1
        verticalOffset: 16
    }

    // Clicks on the bar between its buttons stay on the bar instead of
    // starting a selection underneath.
    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        acceptedButtons: Qt.AllButtons
    }

    Row {
        id: row
        anchors.centerIn: parent
        spacing: 4

        // Another app asked for one screenshot or one recording, so
        // switching to something else would leave it waiting.
        Rectangle {
            anchors.verticalCenter: parent.verticalCenter
            visible: !CaptureApp.returning
            width: kinds.implicitWidth + 6
            height: 32
            radius: 7
            color: UI.Style.surfaceRest
            border.width: 1
            border.color: UI.Style.borderField

            UI.SegmentFill {
                id: kindFill
                chosen: CaptureApp.recordMode ? record : screenshot
                radius: UI.Style.radiusSm
                color: UI.Style.surfaceSelected
            }

            Row {
                id: kinds
                anchors.centerIn: parent

                ChoiceButton {
                    id: screenshot
                    height: 26
                    focusPolicy: Qt.NoFocus
                    text: qsTr("Screenshot")
                    checked: !CaptureApp.recordMode
                    onPressedChanged: kindFill.under = pressed ? screenshot : null
                    onClicked: CaptureApp.recordMode = false
                }
                ChoiceButton {
                    id: record
                    height: 26
                    focusPolicy: Qt.NoFocus
                    text: qsTr("Record")
                    enabled: CaptureApp.canRecord
                    checked: CaptureApp.recordMode
                    onPressedChanged: kindFill.under = pressed ? record : null
                    onClicked: CaptureApp.recordMode = true
                }
                // Paper rather than the screen: opens the Scan window.
                UI.SegmentButton {
                    height: 26
                    focusPolicy: Qt.NoFocus
                    checkable: false
                    text: qsTr("Scan")
                    checked: false
                    onClicked: {
                        CaptureApp.cancel();
                        CaptureApp.openScan();
                    }
                }
            }
        }

        Divider {
            visible: !CaptureApp.returning
        }

        Mode {
            mode: "rectangle"
            iconName: "area"
            tip: qsTr("Area")
        }
        Mode {
            mode: "window"
            iconName: "window"
            tip: qsTr("Window")
        }
        Mode {
            mode: "screen"
            iconName: "screen"
            tip: qsTr("Full screen")
        }
        Mode {
            mode: "freehand"
            iconName: "freeform"
            tip: CaptureApp.recordMode ? qsTr("A freeform shape can't be recorded") : qsTr("Freeform")
            enabled: !CaptureApp.recordMode
        }

        // What a recording hears, as Snipping Tool's record toolbar has it.
        Divider {
            visible: CaptureApp.recordMode
        }
        ToolButton {
            anchors.verticalCenter: parent.verticalCenter
            visible: CaptureApp.recordMode
            width: 32
            height: 32
            focusPolicy: Qt.NoFocus
            iconName: CaptureApp.systemAudio ? "sound" : "sound-off"
            active: CaptureApp.systemAudio
            tip: CaptureApp.systemAudio ? qsTr("Sound from this PC: on") : qsTr("Sound from this PC: off")
            Accessible.checkable: true
            Accessible.checked: CaptureApp.systemAudio
            onClicked: CaptureApp.systemAudio = !CaptureApp.systemAudio
        }
        ToolButton {
            anchors.verticalCenter: parent.verticalCenter
            visible: CaptureApp.recordMode
            width: 32
            height: 32
            focusPolicy: Qt.NoFocus
            iconName: CaptureApp.microphone ? "mic" : "mic-off"
            active: CaptureApp.microphone
            tip: CaptureApp.microphone ? qsTr("Microphone: on") : qsTr("Microphone: off")
            Accessible.checkable: true
            Accessible.checked: CaptureApp.microphone
            onClicked: CaptureApp.microphone = !CaptureApp.microphone

            TapHandler {
                acceptedButtons: Qt.RightButton
                onTapped: microphones.open()
            }
        }
        ToolButton {
            id: microphones
            anchors.verticalCenter: parent.verticalCenter
            visible: CaptureApp.recordMode
            width: 18
            height: 32
            focusPolicy: Qt.NoFocus
            iconName: "chevron-down"
            iconSize: 10
            tip: microphoneMenu.visible ? "" : qsTr("Choose a microphone")
            Accessible.name: qsTr("Choose a microphone")
            active: microphoneMenu.visible
            onClicked: open()

            function open(): void {
                CaptureApp.audioInputs.refresh();
                microphoneMenu.popup(microphones, 0, microphones.height + 6);
            }

            UI.Menu {
                id: microphoneMenu
                minimumWidth: 240
                entries: {
                    const inputs = CaptureApp.audioInputs;
                    const chosen = CaptureApp.microphoneDevice;
                    const rows = inputs.list.map(input => ({
                        text: input.name,
                        radio: true,
                        checked: chosen === input.id,
                        run: () => CaptureApp.chooseMicrophone(input.id, input.name)
                    }));
                    // Unplugged, it stays chosen for when it is back.
                    if (chosen.length > 0 && !inputs.list.some(input => input.id === chosen)) {
                        rows.push({ text: qsTr("%1 (not connected)").arg(CaptureApp.microphoneName), radio: true, checked: true, run: () => {} });
                    }
                    if (inputs.usual.length === 0) {
                        return [{ text: qsTr("No microphone found"), enabled: false }].concat(rows);
                    }
                    return [{
                        text: qsTr("Automatic (%1)").arg(inputs.usual),
                        radio: true,
                        checked: chosen.length === 0,
                        run: () => CaptureApp.chooseMicrophone("", "")
                    }, { separator: true }].concat(rows);
                }
                onClosed: if (bar.keyTarget) bar.keyTarget.forceActiveFocus()
            }
        }

        Divider {}

        ToolButton {
            id: delayButton
            anchors.verticalCenter: parent.verticalCenter
            focusPolicy: Qt.NoFocus
            iconName: "timer"
            dropDown: true
            text: bar.delayName(CaptureApp.delay)
            active: delayMenu.visible
            onClicked: delayMenu.popup(delayButton, 0, delayButton.height + 6)

            UI.Menu {
                id: delayMenu
                minimumWidth: 160
                entries: bar.delays.map(seconds => ({
                    text: bar.delayName(seconds),
                    radio: true,
                    checked: CaptureApp.delay === seconds,
                    run: () => CaptureApp.delay = seconds
                }))
                onClosed: if (bar.keyTarget) bar.keyTarget.forceActiveFocus()
            }
        }

        ToolButton {
            id: optionsButton
            anchors.verticalCenter: parent.verticalCenter
            width: 32
            height: 32
            focusPolicy: Qt.NoFocus
            iconName: "options"
            tip: optionsMenu.visible ? "" : qsTr("Options")
            Accessible.name: qsTr("Options")
            active: optionsMenu.visible
            onClicked: optionsMenu.popup(optionsButton, 0, optionsButton.height + 6)

            UI.Menu {
                id: optionsMenu
                minimumWidth: 280
                entries: [
                    { header: qsTr("After a screenshot") },
                    { text: qsTr("Show a notification"), radio: true, checked: !CaptureApp.openEditor, run: () => CaptureApp.openEditor = false },
                    { text: qsTr("Open the editor straight away"), radio: true, checked: CaptureApp.openEditor, run: () => CaptureApp.openEditor = true },
                    { separator: true },
                    { text: qsTr("Save screenshots to Pictures › Screenshots"), checked: CaptureApp.autoSave, run: () => CaptureApp.autoSave = !CaptureApp.autoSave },
                    { text: qsTr("Show the pointer"), checked: CaptureApp.includePointer, run: () => CaptureApp.includePointer = !CaptureApp.includePointer },
                    { separator: true },
                    { header: qsTr("While recording") },
                    { text: qsTr("Hide the recording bar"), checked: CaptureApp.hideBar, run: () => CaptureApp.hideBar = !CaptureApp.hideBar },
                    { separator: true },
                    // The overlay covers the whole screen and would hide Report a problem.
                    { text: qsTr("Report a problem"), run: () => {
                        Qt.openUrlExternally("wildos-report:capture");
                        CaptureApp.cancel();
                    } }
                ]
                onClosed: if (bar.keyTarget) bar.keyTarget.forceActiveFocus()
            }
        }

        Divider {}

        ToolButton {
            anchors.verticalCenter: parent.verticalCenter
            focusPolicy: Qt.NoFocus
            primary: true
            iconName: CaptureApp.recordMode ? "record" : "camera"
            text: CaptureApp.recordMode ? qsTr("Record") : qsTr("Capture")
            tip: CaptureApp.mode === "freehand" ? qsTr("Draw round what you want to capture it")
                : CaptureApp.mode === "window" && !bar.canCapture ? qsTr("Point at a window first")
                : CaptureApp.mode === "rectangle" && !bar.canCapture ? qsTr("Drag to pick an area first") : ""
            enabled: bar.canCapture
            onClicked: CaptureApp.capture(CaptureApp.primaryScreen)
        }

        ToolButton {
            anchors.verticalCenter: parent.verticalCenter
            width: 32
            height: 32
            focusPolicy: Qt.NoFocus
            iconName: "x"
            tip: qsTr("Close (Esc)")
            onClicked: CaptureApp.cancel()
        }
    }
}
