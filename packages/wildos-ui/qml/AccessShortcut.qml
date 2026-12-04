import QtQuick

// Alt and a button's access key letter (Button.accessKey) press it. Made
// by the button only once it has a letter. A key marked with "&" in the
// text needs none of this: Qt Quick's buttons take that one themselves.
Shortcut {
    required property Item button

    sequence: "Alt+" + button.accessKey
    enabled: button.accessKey.length > 0 && button.enabled && button.visible
    onActivated: button.clicked()
}
