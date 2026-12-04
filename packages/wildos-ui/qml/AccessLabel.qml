import QtQuick

// The label of a control that can have an access key (Button, CheckBox,
// RadioButton, Toggle). `source` is the control's text, which may mark its
// key with "&" ("&Save", see AccessKeys for the rule); `key` is a letter
// given instead (Button.accessKey). The key is underlined while Alt is held.
// Text with no "&" and no key is drawn exactly as given, and never asks
// whether Alt is down.
Label {
    id: label

    property string source
    property string key
    property bool keys: true

    readonly property bool marked: keys && source.indexOf("&") >= 0
    readonly property string plainText: marked ? AccessKeys.plain(source) : source
    readonly property int ownKey: marked ? AccessKeys.index(source) : -1
    readonly property int givenKey: keys && ownKey < 0 && key.length > 0 ? plainText.toLowerCase().indexOf(key.toLowerCase()) : -1
    readonly property bool underlined: (ownKey >= 0 || givenKey >= 0) && AccessKeys.shown

    text: underlined ? AccessKeys.marked(source, givenKey) : plainText
    textFormat: underlined ? Text.StyledText : Text.PlainText
    tipText: plainText
}
