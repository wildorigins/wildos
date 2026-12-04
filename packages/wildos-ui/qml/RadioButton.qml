import QtQuick
import QtQuick.Templates as T

// The design's radio (Settings.dc protection cards): a 16px ring, 1.5px in
// radio-ring ink when off; on, a 5px accent ring round an on-accent centre.
// From wildos-settings RadioCard. The radio sits left of its label, as on
// Windows (TaskbarPage drew it on the right with the toggle's ring colour).
// As WinUI's, the centre grows a little under the pointer and shrinks
// while pressed. Text may give an access key ("&Never", see Button).
T.RadioButton {
    id: control

    property int size: 13
    property bool accessKeys: true
    property bool previewHover: false
    property bool previewFocus: false

    readonly property bool lit: (hovered || previewHover) && enabled

    implicitWidth: indicator.width + (text.length > 0 ? spacing + label.implicitWidth : 0)
    implicitHeight: Math.max(28, label.implicitHeight)
    spacing: 10
    padding: 0
    focusPolicy: Qt.StrongFocus
    hoverEnabled: true
    opacity: enabled ? 1 : Style.disabledOpacity
    Accessible.name: label.plainText

    // Qt Quick's buttons take Alt and the key marked in their text, but on
    // a check box, radio button or switch they only report a click, so the
    // control changes here, as it does on Windows. A click from the pointer
    // or Space comes after a press and is left alone.
    property bool pressedFirst: false
    onPressed: pressedFirst = true
    onCanceled: pressedFirst = false
    onClicked: {
        if (!pressedFirst && checkable && accessKeys && text.indexOf("&") >= 0 && AccessKeys.index(text) >= 0) {
            forceActiveFocus(Qt.ShortcutFocusReason);
            toggle();
            toggled();
        }
        pressedFirst = false;
    }

    indicator: Rectangle {
        anchors.verticalCenter: parent.verticalCenter
        width: 16
        height: 16
        radius: 8
        color: control.checked ? Style.accentDot : control.lit ? Style.surfaceHover : "transparent"
        // The accent ring's width sets the centre's size: 6px at rest, 8
        // under the pointer, 4 while pressed.
        border.width: control.checked ? (control.down ? 6 : control.lit ? 4 : 5) : 1.5
        border.color: control.checked ? (control.lit ? Style.accentHover : Style.accent) : Style.radioRing
        Behavior on border.width {
            NumberAnimation { duration: Style.motionFast; easing: Style.easeOut }
        }

        FocusRing {
            visible: control.visualFocus || control.previewFocus
            targetRadius: 8
        }
    }

    contentItem: AccessLabel {
        id: label
        visible: control.text.length > 0
        leftPadding: control.indicator.width + control.spacing
        source: control.text
        keys: control.accessKeys
        size: control.size
    }
}
