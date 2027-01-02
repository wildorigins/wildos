import QtQuick
import QtQuick.Templates as T
import WildOS.UI as UI

// The 300x46 glass pill with the round accent arrow (Lock.dc). Used for the
// password and, when the user list is hidden, for the username too. It is a
// sign-in control of its own rather than a UI.TextField because it sits on
// the photograph; its colours are the shared tokens. While `busy` the arrow
// turns into a spinner and typing waits. Once something is typed an eye
// shows it for as long as the eye is held down, as on Windows; nothing can
// be copied or selected with the pointer meanwhile, and it never takes
// paste.
FocusScope {
    id: pill

    property Item backdrop: null
    property alias field: field
    property alias text: field.text
    property string placeholder: qsTr("Password")
    property bool secret: true
    // A PIN: digits only, and the number pad on an on-screen keyboard.
    property bool digits: false
    property bool showSubmit: true
    property bool busy: false
    property string submitLabel: qsTr("Sign in")

    // Faded out with nothing typed yet. Space is what people press to wake a
    // screen, so then it only wakes it, however long it is held; any other
    // character is still the first of the password.
    property bool asleep: false
    property bool waking: false
    // A monitor can take seconds to come on, and people tap Space again until
    // it does. Those taps aren't the start of a password either (#998).
    Timer {
        id: stillWaking
        interval: 4000
    }

    // The password is readable only while the eye is held.
    readonly property bool revealing: reveal.visible && reveal.pressed

    signal submitted()
    signal woken()

    implicitWidth: 300
    implicitHeight: 46
    opacity: enabled || busy ? 1 : 0.5

    // With reduced motion the pill stays still; the notice under it says
    // what went wrong.
    function shake() {
        if (!UI.Style.reducedMotion) {
            shakeAnimation.restart();
        }
    }

    transform: Translate { id: nudge }

    // Each swing smaller and quicker than the last, the whole shake one slow
    // motion long, so it keeps pace with KDE's animation speed.
    SequentialAnimation {
        id: shakeAnimation
        readonly property int whole: UI.Style.motionSlow
        NumberAnimation { target: nudge; property: "x"; to: -7; duration: Math.round(shakeAnimation.whole * 0.18); easing: UI.Style.easeOut }
        NumberAnimation { target: nudge; property: "x"; to: 6; duration: Math.round(shakeAnimation.whole * 0.25); easing: UI.Style.easeOut }
        NumberAnimation { target: nudge; property: "x"; to: -4; duration: Math.round(shakeAnimation.whole * 0.22); easing: UI.Style.easeOut }
        NumberAnimation { target: nudge; property: "x"; to: 2; duration: Math.round(shakeAnimation.whole * 0.19); easing: UI.Style.easeOut }
        NumberAnimation { target: nudge; property: "x"; to: 0; duration: Math.round(shakeAnimation.whole * 0.16); easing: UI.Style.easeOut }
    }

    Glass {
        anchors.fill: parent
        backdrop: pill.backdrop
        tint: UI.Style.glassOnWallpaperField
        borderColor: field.activeFocus && !pill.busy ? UI.Style.accentBorderStrong : UI.Style.borderOnWallpaperField
        radius: height / 2
        blurRadius: 64
    }

    T.TextField {
        id: field

        anchors.left: parent.left
        anchors.leftMargin: 18
        anchors.right: reveal.visible ? reveal.left : submit.visible ? submit.left : parent.right
        anchors.rightMargin: reveal.visible ? 4 : submit.visible ? 8 : 18
        anchors.verticalCenter: parent.verticalCenter
        height: 40
        focus: true
        readOnly: pill.busy
        padding: 0
        background: null
        color: UI.Style.inkOnWallpaper
        selectionColor: UI.Style.accentBorderStrong
        selectedTextColor: UI.Style.inkOnWallpaper
        font.family: UI.Style.fontFamily
        font.pixelSize: UI.Style.px(14)
        font.letterSpacing: pill.secret && !pill.revealing && text.length > 0 ? 1.5 : 0
        echoMode: pill.secret && !pill.revealing ? TextInput.Password : TextInput.Normal
        passwordCharacter: "•"
        UI.NoPaste { enabled: pill.secret }
        placeholderText: pill.placeholder
        placeholderTextColor: UI.Style.inkOnWallpaperMuted
        inputMethodHints: (pill.digits ? Qt.ImhDigitsOnly : 0)
            | (pill.secret ? (Qt.ImhHiddenText | Qt.ImhSensitiveData | Qt.ImhNoAutoUppercase | Qt.ImhNoPredictiveText)
                           : (Qt.ImhNoAutoUppercase | Qt.ImhNoPredictiveText))
        validator: pill.digits ? pinDigits : null
        maximumLength: pill.digits ? 12 : 32767

        RegularExpressionValidator {
            id: pinDigits
            regularExpression: /[0-9]*/
        }
        verticalAlignment: TextInput.AlignVCenter
        Accessible.name: pill.placeholder

        // T.TextField draws no placeholder of its own.
        Text {
            anchors.fill: parent
            verticalAlignment: Text.AlignVCenter
            visible: field.text.length === 0 && field.preeditText.length === 0
            text: field.placeholderText
            color: field.placeholderTextColor
            font.family: UI.Style.fontFamily
            font.letterSpacing: UI.Style.tracking(field.font.pixelSize)
            font.pixelSize: field.font.pixelSize
            elide: Text.ElideRight
        }

        onAccepted: if (!pill.busy) pill.submitted()

        Keys.onReleased: event => {
            if (!event.isAutoRepeat) {
                pill.waking = false;
            }
            event.accepted = false;
        }
        Keys.onPressed: event => {
            if (event.key === Qt.Key_Space && (event.isAutoRepeat ? pill.waking : pill.asleep || (stillWaking.running && field.text.length === 0))) {
                pill.waking = true;
                stillWaking.restart();
                event.accepted = true;
                pill.woken();
                return;
            }
            // A shortcut with the Windows key is never part of a password, and
            // this field would type its letter. RustDesk sends Win+L to lock
            // the PC as it disconnects.
            if (event.modifiers & Qt.MetaModifier) {
                event.accepted = true;
                return;
            }
            // A password shown as text could otherwise be copied or cut.
            if (pill.revealing && (event.matches(StandardKey.Copy) || event.matches(StandardKey.Cut))) {
                event.accepted = true;
            }
        }
    }

    // A click in shown text would put a selection where a middle click
    // pastes from, so the field takes no pointer while the eye is held.
    MouseArea {
        anchors.fill: field
        visible: pill.revealing
        acceptedButtons: Qt.AllButtons
    }

    T.AbstractButton {
        id: reveal

        visible: pill.secret && !pill.busy && field.text.length > 0
        anchors.right: submit.visible ? submit.left : parent.right
        anchors.rightMargin: submit.visible ? 4 : 8
        anchors.verticalCenter: parent.verticalCenter
        width: 30
        height: 30
        hoverEnabled: true
        // Typing stays in the field, and only a held pointer shows it.
        focusPolicy: Qt.NoFocus
        Accessible.name: qsTr("Show password")
        Accessible.role: Accessible.Button

        background: Rectangle {
            radius: height / 2
            color: reveal.down ? UI.Style.glassOnWallpaperPressed : reveal.hovered ? UI.Style.glassOnWallpaperHover : Qt.alpha(UI.Style.glassOnWallpaperHover, 0)
            Behavior on color { ColorAnimation { duration: UI.Style.quickDuration } }
        }

        contentItem: Item {
            UI.Icon {
                anchors.centerIn: parent
                name: "eye"
                size: 16
                color: UI.Style.inkOnWallpaperMuted
            }
        }
    }

    T.AbstractButton {
        id: submit

        visible: pill.showSubmit
        anchors.right: parent.right
        anchors.rightMargin: 5
        anchors.verticalCenter: parent.verticalCenter
        width: 36
        height: 36
        enabled: !pill.busy
        hoverEnabled: true
        focusPolicy: Qt.TabFocus
        Accessible.name: pill.busy ? qsTr("Signing in") : pill.submitLabel
        Accessible.role: Accessible.Button

        background: Rectangle {
            radius: height / 2
            color: submit.down ? UI.Style.accentPressed : submit.hovered ? UI.Style.accentHover : UI.Style.accent
            Behavior on color { ColorAnimation { duration: UI.Style.quickDuration } }

            UI.FocusRing {
                visible: submit.visualFocus
                targetRadius: parent.radius
            }
        }

        contentItem: Item {
            UI.Icon {
                anchors.centerIn: parent
                visible: !pill.busy
                name: "arrow"
                size: 16
                strokeWidth: 2.4
                color: UI.Style.textOnAccent
                rotation: Qt.application.layoutDirection === Qt.RightToLeft ? 180 : 0
            }

            UI.Spinner {
                anchors.centerIn: parent
                visible: pill.busy
                size: 16
                color: UI.Style.textOnAccent
            }
        }

        onClicked: pill.submitted()
    }
}
