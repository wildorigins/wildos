import QtQuick
import QtQuick.Templates as T
import WildOS.Music
import WildOS.UI as UI

// The left column (AppMusic.dc): Search and Home, the library by songs,
// albums, artists and folders with the song count, then Liked songs, the
// playlists and New playlist.
Rectangle {
    id: sidebar

    property string kind
    property string key

    signal navigate(string kind, string key)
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

    Flickable {
        id: flick
        anchors.top: parent.top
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
                iconName: "search"
                text: qsTr("Search")
                current: sidebar.kind === "search"
                onClicked: sidebar.navigate("search", "")
            }
            SideRow {
                width: parent.width
                iconName: "home"
                text: qsTr("Home")
                current: sidebar.kind === "home"
                onClicked: sidebar.navigate("home", "")
            }

            SideHeading {
                width: parent.width
                text: qsTr("Library")
            }
            SideRow {
                width: parent.width
                iconName: "song"
                text: qsTr("Songs")
                count: Library.songCount
                current: sidebar.kind === "songs"
                onClicked: sidebar.navigate("songs", "")
            }
            SideRow {
                width: parent.width
                iconName: "album"
                text: qsTr("Albums")
                current: sidebar.kind === "albums" || sidebar.kind === "album"
                onClicked: sidebar.navigate("albums", "")
            }
            SideRow {
                width: parent.width
                iconName: "artist"
                text: qsTr("Artists")
                current: sidebar.kind === "artists" || sidebar.kind === "artist"
                onClicked: sidebar.navigate("artists", "")
            }
            SideRow {
                width: parent.width
                iconName: "folder"
                text: qsTr("Folders")
                current: sidebar.kind === "folders"
                onClicked: sidebar.navigate("folders", "")
            }

            SideHeading {
                width: parent.width
                text: qsTr("Playlists")
            }
            SideRow {
                width: parent.width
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
                    iconName: "playlist"
                    text: modelData.name
                    current: sidebar.kind === "playlist" && sidebar.key === modelData.name
                    onClicked: sidebar.navigate("playlist", modelData.name)
                    onMenuRequested: (x, y) => sidebar.playlistMenu(modelData.name, playlistRow, x, y)
                }
            }
            SideRow {
                width: parent.width
                iconName: "plus"
                text: qsTr("New playlist")
                onClicked: sidebar.newPlaylist()
            }
        }
    }
}
