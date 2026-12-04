import QtQuick
import QtQuick.Templates as T
import WildOS.Music
import WildOS.UI as UI

// The left column (AppMusic.dc): Search and Home, the library by songs,
// albums, artists and folders with the song count, then Liked songs, the
// playlists and New playlist. `compact` folds it to its icons under a menu
// button; `open` is the folded column opened over the page from it.
Rectangle {
    id: sidebar

    property string kind
    property string key
    property bool compact: false
    property bool open: false
    readonly property bool iconsOnly: compact && !open

    signal navigate(string kind, string key)
    signal toggle()
    signal newPlaylist()
    signal playlistMenu(string name, Item row, real x, real y)

    color: MusicStyle.sideShade

    Rectangle {
        anchors.right: parent.right
        width: 1
        height: parent.height
        color: UI.Style.borderSubtle
    }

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

    UI.IconButton {
        id: menuButton
        visible: sidebar.compact
        x: 8
        y: 4
        iconName: "list"
        tip: sidebar.open ? qsTr("Close navigation") : qsTr("Open navigation")
        onClicked: sidebar.toggle()
    }

    Flickable {
        id: flick
        anchors.top: sidebar.compact ? menuButton.bottom : parent.top
        anchors.topMargin: 4
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 8
        width: parent.width - 1
        contentHeight: column.implicitHeight
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        T.ScrollBar.vertical: UI.ScrollBar {}

        Column {
            id: column
            width: flick.width

            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "search"
                text: qsTr("Search")
                current: sidebar.kind === "search"
                onClicked: sidebar.navigate("search", "")
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "home"
                text: qsTr("Home")
                current: sidebar.kind === "home"
                onClicked: sidebar.navigate("home", "")
            }

            SideHeading {
                width: parent.width
                compact: sidebar.iconsOnly
                text: qsTr("Library")
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "song"
                text: qsTr("Songs")
                count: Library.songCount
                current: sidebar.kind === "songs"
                onClicked: sidebar.navigate("songs", "")
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "album"
                text: qsTr("Albums")
                current: sidebar.kind === "albums" || sidebar.kind === "album"
                onClicked: sidebar.navigate("albums", "")
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "artist"
                text: qsTr("Artists")
                current: sidebar.kind === "artists" || sidebar.kind === "artist"
                onClicked: sidebar.navigate("artists", "")
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "folder"
                text: qsTr("Folders")
                current: sidebar.kind === "folders"
                onClicked: sidebar.navigate("folders", "")
            }

            SideHeading {
                width: parent.width
                compact: sidebar.iconsOnly
                text: qsTr("Playlists")
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "heart"
                text: qsTr("Liked songs")
                count: Playlists.likedCount
                current: sidebar.kind === "liked"
                onClicked: sidebar.navigate("liked", "")
            }
            Repeater {
                model: Playlists.all
                delegate: SideRow {
                    id: playlistRow
                    required property var modelData
                    width: column.width
                    compact: sidebar.iconsOnly
                    iconName: "playlist"
                    text: modelData.name
                    current: sidebar.kind === "playlist" && sidebar.key === modelData.name
                    onClicked: sidebar.navigate("playlist", modelData.name)
                    onMenuRequested: (x, y) => sidebar.playlistMenu(modelData.name, playlistRow, x, y)
                }
            }
            SideRow {
                width: parent.width
                compact: sidebar.iconsOnly
                iconName: "plus"
                text: qsTr("New playlist")
                onClicked: sidebar.newPlaylist()
            }
        }
    }
}
