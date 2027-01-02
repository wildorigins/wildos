import QtQuick
import QtQuick.Templates as T
import WildOS.Pictures
import WildOS.UI as UI

// All pictures, the favourites, the folders with pictures in, and what is
// plugged in. Folds to its icons in a narrow window.
Rectangle {
    id: sidebar

    property string kind
    property string key
    property bool compact: false
    property int total: 0
    property int favourites: 0

    signal navigate(string kind, string key)
    signal addFolder()
    signal folderMenu(var folder, Item row, real x, real y)

    implicitWidth: compact ? Look.sideFolded : Look.sideWidth
    color: Look.sideShade

    function number(value) {
        return Number(value).toLocaleString(Qt.locale(), "f", 0);
    }

    Rectangle {
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: UI.Style.divider
    }

    component Heading: UI.Label {
        width: parent ? parent.width : 0
        height: sidebar.compact ? 17 : Math.ceil(implicitHeight)
        leftPadding: 18
        rightPadding: 18
        topPadding: 12
        bottomPadding: 4
        size: 12
        font.weight: UI.Style.weightMedium
        horizontalAlignment: Text.AlignLeft
        color: sidebar.compact ? "transparent" : UI.Style.inkSubtle
        Accessible.role: Accessible.Heading

        Rectangle {
            visible: sidebar.compact
            x: 16
            y: 7
            width: parent.width - 32
            height: 1
            color: UI.Style.divider
        }
    }

    Flickable {
        id: flick
        anchors.fill: parent
        anchors.rightMargin: 1
        contentHeight: column.implicitHeight + 22
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        T.ScrollBar.vertical: UI.ScrollBar {}

        // Tab can reach a row that is scrolled out of sight.
        Connections {
            target: sidebar.Window.window
            function onActiveFocusItemChanged() {
                const row = sidebar.Window.window.activeFocusItem;
                if (!row || row.parent !== column) {
                    return;
                }
                if (row.y < flick.contentY) {
                    flick.contentY = row.y;
                } else if (row.y + row.height > flick.contentY + flick.height) {
                    flick.contentY = row.y + row.height - flick.height;
                }
            }
        }

        Column {
            id: column
            y: 8
            width: flick.width

            SideRow {
                width: parent.width
                compact: sidebar.compact
                iconName: "pictures"
                text: qsTr("All pictures")
                note: sidebar.number(sidebar.total)
                current: sidebar.kind === "all"
                onClicked: sidebar.navigate("all", "")
            }
            SideRow {
                width: parent.width
                compact: sidebar.compact
                glyph: PicturesIcons.heart
                text: qsTr("Favourites")
                note: sidebar.favourites > 0 ? sidebar.number(sidebar.favourites) : ""
                current: sidebar.kind === "favourites"
                onClicked: sidebar.navigate("favourites", "")
            }

            Heading { text: qsTr("Folders") }
            Repeater {
                model: Library.folders
                delegate: SideRow {
                    id: folderRow
                    required property var modelData
                    width: column.width
                    compact: sidebar.compact
                    iconName: "folder"
                    text: modelData.name
                    tip: modelData.place.length > 0 ? modelData.place + " › " + modelData.name : modelData.name
                    note: sidebar.number(modelData.count)
                    current: sidebar.kind === "folder" && sidebar.key === modelData.path
                    onClicked: sidebar.navigate("folder", modelData.path)
                    onMenuRequested: (x, y) => sidebar.folderMenu(modelData, folderRow, x, y)
                }
            }
            SideRow {
                width: parent.width
                compact: sidebar.compact
                iconName: "plus"
                text: qsTr("Add a folder")
                onClicked: sidebar.addFolder()
            }

            Heading {
                visible: PluggedIn.devices.length > 0
                text: qsTr("Plugged in")
            }
            Repeater {
                model: PluggedIn.devices
                delegate: SideRow {
                    id: deviceRow
                    required property var modelData
                    readonly property Importer found: modelData.kind === "stick" ? null : PicturesApp.importer(modelData.id)
                    width: column.width
                    compact: sidebar.compact
                    iconName: modelData.kind === "phone" ? "phone" : "usb"
                    glyph: modelData.kind === "camera" || modelData.kind === "card" ? PicturesIcons.camera : ""
                    text: modelData.name
                    note: found && found.stage === "ready" && found.count > 0 ? qsTr("%1 new").arg(sidebar.number(found.count)) : ""
                    current: sidebar.kind === "import" && sidebar.key === modelData.id
                    onClicked: sidebar.navigate("import", modelData.id)
                }
            }
        }
    }
}
