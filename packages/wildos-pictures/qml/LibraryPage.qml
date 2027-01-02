import QtQuick
import QtQuick.Layouts
import WildOS.Pictures
import WildOS.UI as UI

// The library, the favourites or a folder: a heading, the size of the rows,
// search and the slideshow over the pictures, and a bar for the ticked ones.
FocusScope {
    id: page

    property LibraryView source
    property string heading
    property bool narrow: false
    readonly property alias photos: photos

    signal opened(int index)
    signal menuRequested(int index, Item item, real x, real y)
    signal slideshowRequested()
    signal shareRequested(var paths, Item item)
    signal copyRequested(var paths)
    signal binRequested(var paths)

    function openSearch() {
        find.shown = true;
        search.forceActiveFocus();
        search.selectAll();
    }
    function leaveSearch() {
        find.shown = false;
        search.text = "";
        photos.forceActiveFocus();
    }

    PhotoPage {
        id: photos
        anchors.fill: parent
        focus: true
        source: page.source
        rowHeight: PicturesApp.rowHeight
        sides: page.narrow ? 18 : 28
        below: page.source.selectedCount > 0 ? 92 : 32
        onOpened: index => page.opened(index)
        onMenuRequested: (index, item, x, y) => page.menuRequested(index, item, x, y)
        onBinRequested: {
            if (page.source.selectedCount > 0) {
                page.binRequested(page.source.selectedPaths());
            } else if (current >= 0) {
                page.binRequested([page.source.at(current).path]);
            }
        }

        RowLayout {
            width: parent.width
            spacing: 10

            UI.Label {
                Layout.fillWidth: true
                text: page.heading
                size: 25
                font.weight: UI.Style.weightMedium
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignLeft
                Accessible.role: Accessible.Heading
            }
            RowLayout {
                visible: page.source.count > 0
                spacing: 8
                UI.Icon {
                    name: "pictures"
                    size: 18
                    color: UI.Style.iconMuted
                }
                UI.Slider {
                    Layout.preferredWidth: page.narrow ? 70 : 104
                    from: 110
                    to: 300
                    stepSize: 1
                    value: PicturesApp.rowHeight
                    valueText: ""
                    accessibleName: qsTr("Size of the pictures")
                    onMoved: PicturesApp.rowHeight = value
                }
            }
            Item {
                id: find
                property bool shown: false
                visible: page.source.count > 0 || page.source.words.length > 0
                Layout.preferredWidth: shown ? (page.narrow ? 170 : 220) : 34
                Layout.preferredHeight: shown ? search.implicitHeight : 34

                UI.IconButton {
                    visible: !find.shown
                    implicitWidth: 34
                    iconName: "search"
                    iconSize: 17
                    tip: qsTr("Search")
                    onClicked: page.openSearch()
                }
                UI.SearchField {
                    id: search
                    visible: find.shown
                    width: parent.width
                    placeholderText: qsTr("Name, folder or month")
                    onTextChanged: page.source.words = text
                    onEscapePressed: page.leaveSearch()
                    onDownPressed: photos.forceActiveFocus()
                    onActiveFocusChanged: {
                        if (!activeFocus && text.length === 0) {
                            find.shown = false;
                        }
                    }
                }
            }
            UI.Button {
                visible: page.source.count > 0
                text: page.narrow ? "" : qsTr("Slideshow")
                Accessible.name: qsTr("Slideshow")
                iconName: "play"
                onClicked: page.slideshowRequested()
            }
        }
    }

    // Nothing to show, and why.
    ColumnLayout {
        anchors.centerIn: parent
        width: Math.min(440, parent.width - 56)
        visible: page.source.count === 0
        spacing: 8

        UI.Spinner {
            visible: Library.scanning && page.source.words.length === 0
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 6
            size: 28
        }
        UI.Icon {
            visible: !Library.scanning && page.source.words.length === 0
            Layout.alignment: Qt.AlignHCenter
            Layout.bottomMargin: 6
            name: "pictures"
            size: 40
            strokeWidth: 1.4
            color: UI.Style.iconMuted
        }
        UI.Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            size: 16
            font.weight: UI.Style.weightMedium
            text: page.source.words.length > 0 ? qsTr("Nothing found for “%1”").arg(page.source.words)
                : Library.scanning ? qsTr("Looking for your pictures")
                : page.source.kind === "favourites" ? qsTr("No favourites yet")
                : qsTr("No pictures here yet")
        }
        UI.Label {
            visible: text.length > 0
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            color: UI.Style.inkMuted
            text: page.source.words.length > 0 || Library.scanning ? ""
                : page.source.kind === "favourites" ? qsTr("Press the heart on a picture and it shows up here.")
                : qsTr("Pictures you save in your Pictures folder show up here. Plug in a phone, a camera or a card to bring some over.")
        }
    }

    Rectangle {
        id: bar
        readonly property var paths: page.source.selectionRevision >= 0 ? page.source.selectedPaths() : []
        visible: page.source.selectedCount > 0
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 20
        width: Math.min(parent.width - 24, tools.implicitWidth + 24)
        height: 48
        radius: 12
        color: UI.Style.glassMenu
        border.width: 1
        border.color: UI.Style.borderMenu

        UI.BoxShadow {
            z: -1
            anchors.fill: parent
            radius: parent.radius
            blurMax: UI.Style.shadowPopupBlur
            verticalOffset: UI.Style.shadowPopupOffset
            color: UI.Style.shadowPopup
        }
        MouseArea {
            anchors.fill: parent
        }
        RowLayout {
            id: tools
            anchors.fill: parent
            anchors.leftMargin: 16
            anchors.rightMargin: 8
            spacing: 4

            UI.Label {
                Layout.fillWidth: true
                Layout.rightMargin: 10
                text: qsTr("%n selected", "", page.source.selectedCount)
                font.weight: UI.Style.weightMedium
                elide: Text.ElideRight
                horizontalAlignment: Text.AlignLeft
            }
            UI.IconButton {
                id: share
                iconName: "share"
                tip: qsTr("Share")
                onClicked: page.shareRequested(bar.paths, share)
            }
            UI.IconButton {
                glyph: PicturesIcons.heart
                tip: allLiked ? qsTr("Remove from favourites") : qsTr("Favourite")
                readonly property bool allLiked: page.source.revision >= 0 && bar.paths.every(path => page.source.at(page.source.indexOf(path)).favourite)
                iconColor: allLiked ? UI.Style.accent : UI.Style.iconInk
                onClicked: PicturesApp.setFavourite(bar.paths, !allLiked)
            }
            UI.IconButton {
                glyph: PicturesIcons.turn
                tip: qsTr("Rotate")
                enabled: !PicturesApp.working
                onClicked: PicturesApp.rotate(bar.paths)
            }
            UI.IconButton {
                iconName: "copy"
                tip: qsTr("Copy to")
                onClicked: page.copyRequested(bar.paths)
            }
            UI.IconButton {
                iconName: "delete"
                tip: qsTr("Move to the Recycle Bin")
                onClicked: page.binRequested(bar.paths)
            }
            UI.IconButton {
                iconName: "close"
                tip: qsTr("Clear selection")
                onClicked: {
                    page.source.clearSelection();
                    photos.forceActiveFocus();
                }
            }
        }
    }
}
