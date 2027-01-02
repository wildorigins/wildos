import QtQuick
import QtQuick.Layouts
import QtQuick.Templates as T
import WildOS.PDF
import WildOS.UI as UI

// Reader with nothing open: the last thing left part way through, then a
// shelf of what has been opened and the books and comics on this PC.
FocusScope {
    id: home

    // The shelf itself is not cut, or covers would lose their shadows.
    clip: true
    property bool narrow: false
    readonly property int sides: Math.max(narrow ? 18 : 28, (width - 1040) / 2)
    readonly property var carryOn: Library.carryOn
    readonly property bool searching: Library.search.length > 0

    signal openRequested()
    signal mergeRequested()
    signal chosen(url file)
    signal menuRequested(var entry, Item item, real x, real y)

    function openSearch() {
        shelf.headerItem.find();
    }

    Component.onCompleted: Library.refresh()
    onVisibleChanged: {
        if (visible) {
            Library.refresh();
        }
    }

    GridView {
        id: shelf
        readonly property int gap: 22
        readonly property int across: Math.max(2, Math.floor((width + gap) / (146 + gap)))

        anchors.fill: parent
        anchors.leftMargin: home.sides
        // The cells are a gap wider than the covers, the last one too.
        anchors.rightMargin: home.sides - gap
        visible: !Library.empty
        focus: true
        activeFocusOnTab: true
        boundsBehavior: Flickable.StopAtBounds
        keyNavigationEnabled: true
        currentIndex: -1
        cacheBuffer: 800
        cellWidth: Math.floor(width / Math.max(2, Math.floor(width / (146 + gap))))
        cellHeight: Math.round((cellWidth - gap) * 1.5) + 10 + metrics.words + 24
        bottomMargin: 16
        model: Library
        Accessible.role: Accessible.List
        Accessible.name: qsTr("Your files")

        Keys.onReturnPressed: currentItem?.open()
        Keys.onEnterPressed: currentItem?.open()
        Keys.onSpacePressed: currentItem?.open()
        Keys.onMenuPressed: currentItem?.menu(currentItem.width / 2, currentItem.height / 2)
        Keys.onPressed: event => {
            if (currentIndex < 0 && count > 0 && [Qt.Key_Down, Qt.Key_Right, Qt.Key_Left].includes(event.key)) {
                currentIndex = 0;
                event.accepted = true;
            }
        }

        // Two lines of a title and the line under it, at any text size.
        FontMetrics {
            id: titleLines
            font.family: UI.Style.fontFamily
            font.pixelSize: UI.Style.px(14)
        }
        FontMetrics {
            id: noteLine
            font.family: UI.Style.fontFamily
            font.pixelSize: UI.Style.px(12.5)
        }
        QtObject {
            id: metrics
            readonly property int words: Math.ceil(titleLines.height * 2 + noteLine.height + 6)
        }

        header: ColumnLayout {
            id: top
            width: shelf.width - shelf.gap
            spacing: 0
            // The view keeps its place when this grows, which would leave
            // the top of it out of sight.
            onHeightChanged: Qt.callLater(shelf.positionViewAtBeginning)

            function find() {
                finder.shown = true;
                search.forceActiveFocus();
                search.selectAll();
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.topMargin: 22
                Layout.bottomMargin: 12
                spacing: 10

                UI.Label {
                    Layout.fillWidth: true
                    text: qsTr("Reader")
                    size: 25
                    font.weight: UI.Style.weightMedium
                    horizontalAlignment: Text.AlignLeft
                    Accessible.role: Accessible.Heading
                }
                Item {
                    id: finder
                    property bool shown: false
                    Layout.preferredWidth: shown ? (home.narrow ? 190 : 240) : 34
                    Layout.preferredHeight: shown ? search.implicitHeight : 34

                    UI.IconButton {
                        visible: !finder.shown
                        implicitWidth: 34
                        iconName: "search"
                        iconSize: 17
                        tip: qsTr("Search")
                        onClicked: top.find()
                    }
                    UI.SearchField {
                        id: search
                        visible: finder.shown
                        width: parent.width
                        placeholderText: qsTr("Title, writer or file name")
                        onTextChanged: Library.search = text
                        onDownPressed: shelf.forceActiveFocus()
                        onEscapePressed: {
                            text = "";
                            finder.shown = false;
                            shelf.forceActiveFocus();
                        }
                        onActiveFocusChanged: {
                            if (!activeFocus && text.length === 0) {
                                finder.shown = false;
                            }
                        }
                    }
                }
                UI.Button {
                    visible: !(home.narrow && finder.shown)
                    text: qsTr("Merge PDFs")
                    onClicked: home.mergeRequested()
                }
                UI.Button {
                    kind: "primary"
                    text: qsTr("Open a file")
                    onClicked: home.openRequested()
                }
            }

            UI.Note {
                Layout.fillWidth: true
                Layout.bottomMargin: 12
                visible: Reader.error.length > 0
                kind: "warning"
                text: Reader.error
            }

            // Carry on reading.
            T.AbstractButton {
                id: card
                readonly property bool small: width < 520
                Layout.fillWidth: true
                Layout.bottomMargin: 22
                visible: home.carryOn.path !== undefined && !home.searching
                implicitHeight: inside.implicitHeight + (small ? 36 : 44)
                hoverEnabled: true
                focusPolicy: Qt.StrongFocus
                transform: UI.Press { pressed: card.pressed }
                Accessible.name: qsTr("Carry on reading %1").arg(home.carryOn.title ?? "")
                onClicked: home.chosen(home.carryOn.url)
                // Holding a finger on it opens its menu too.
                onPressAndHold: home.menuRequested(home.carryOn, card, pressX, pressY)
                TapHandler {
                    acceptedButtons: Qt.RightButton
                    acceptedDevices: PointerDevice.Mouse | PointerDevice.TouchPad | PointerDevice.Stylus
                    onTapped: point => home.menuRequested(home.carryOn, card, point.position.x, point.position.y)
                }

                background: Rectangle {
                    radius: UI.Style.radiusLg
                    color: card.down ? UI.Style.surfacePressed : card.hovered ? UI.Style.surfaceHover : UI.Style.surfaceRaised
                    UI.FocusRing {
                        visible: card.visualFocus
                        targetRadius: parent.radius
                    }
                }
                contentItem: Item {
                    RowLayout {
                        id: inside
                        anchors.verticalCenter: parent.verticalCenter
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.leftMargin: card.small ? 18 : 26
                        anchors.rightMargin: card.small ? 18 : 26
                        spacing: 26

                        Cover {
                            Layout.preferredWidth: card.small ? 80 : 118
                            Layout.preferredHeight: shape * Layout.preferredWidth
                            source: home.carryOn.cover ?? ""
                            title: home.carryOn.title ?? ""
                            author: home.carryOn.author ?? ""
                            kind: home.carryOn.kind ?? "book"
                        }
                        ColumnLayout {
                            Layout.fillWidth: true
                            spacing: 2

                            UI.Label {
                                Layout.fillWidth: true
                                text: qsTr("Carry on reading")
                                size: 13
                                color: UI.Style.inkMuted
                                horizontalAlignment: Text.AlignLeft
                            }
                            UI.Label {
                                Layout.fillWidth: true
                                text: home.carryOn.title ?? ""
                                size: 20
                                font.weight: UI.Style.weightMedium
                                wrapMode: Text.Wrap
                                maximumLineCount: 2
                                horizontalAlignment: Text.AlignLeft
                            }
                            UI.Label {
                                Layout.fillWidth: true
                                readonly property string where: home.carryOn.kind === "book" ? (home.carryOn.chapter ?? "")
                                    : qsTr("Page %1 of %2").arg((home.carryOn.page ?? 0) + 1).arg(home.carryOn.pages ?? 1)
                                text: home.carryOn.kind === "book" && home.carryOn.author.length > 0 && where.length > 0
                                    ? qsTr("%1. %2", "A book's writer, then its chapter").arg(home.carryOn.author).arg(where)
                                    : where.length > 0 ? where : (home.carryOn.author ?? "")
                                size: 14
                                color: UI.Style.inkMuted
                                wrapMode: Text.Wrap
                                maximumLineCount: 2
                                horizontalAlignment: Text.AlignLeft
                            }
                            Rectangle {
                                Layout.topMargin: 14
                                Layout.fillWidth: true
                                Layout.maximumWidth: 340
                                implicitHeight: 4
                                radius: 2
                                color: UI.Style.surfaceTrack
                                Rectangle {
                                    x: home.LayoutMirroring.enabled ? parent.width - width : 0
                                    width: Math.max(4, parent.width * (home.carryOn.fraction ?? 0))
                                    height: 4
                                    radius: 2
                                    color: UI.Style.accent
                                }
                            }
                        }
                    }
                }
            }

            Flow {
                Layout.fillWidth: true
                Layout.bottomMargin: 14
                spacing: 4
                Repeater {
                    model: [
                        { value: "all", text: qsTr("All") },
                        { value: "books", text: qsTr("Books") },
                        { value: "comics", text: qsTr("Comics") },
                        { value: "documents", text: qsTr("Documents") }
                    ]
                    delegate: UI.SegmentButton {
                        required property var modelData
                        required property int index
                        // Tab goes on to the first cover, and shows it.
                        Keys.onTabPressed: event => {
                            if (index === 3 && shelf.count > 0) {
                                shelf.currentIndex = Math.max(0, shelf.currentIndex);
                            }
                            event.accepted = false;
                        }
                        checkable: false
                        text: modelData.text
                        checked: Library.shelf === modelData.value
                        onClicked: Library.shelf = modelData.value
                    }
                }
            }
        }

        footer: UI.Label {
            width: shelf.width - shelf.gap
            visible: shelf.count === 0
            height: visible ? implicitHeight : 0
            topPadding: 28
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            color: UI.Style.inkMuted
            text: home.searching ? qsTr("Nothing here matches that.") : Library.shelf === "books" ? qsTr("No books yet. Open one, or put it in Documents or Downloads.")
                : Library.shelf === "comics" ? qsTr("No comics yet. Open one, or put it in Documents or Downloads.")
                : qsTr("No documents yet. The ones you open are kept here.")
        }

        delegate: Item {
            id: cell
            required property int index
            required property string path
            required property url url
            required property string title
            required property string author
            required property string note
            required property string cover
            required property string kind
            required property bool opened
            readonly property bool current: GridView.isCurrentItem && shelf.activeFocus

            function open() {
                home.chosen(url);
            }
            function menu(x: real, y: real) {
                home.menuRequested({ path: path, url: url, title: title, opened: opened }, cell, x, y);
            }

            width: shelf.cellWidth
            height: shelf.cellHeight
            Accessible.role: Accessible.Button
            Accessible.name: title
            Accessible.description: note
            Accessible.onPressAction: open()

            Cover {
                id: picture
                width: cell.width - shelf.gap
                height: Math.min(Math.round(width * 1.5), Math.round(width * shape))
                x: home.LayoutMirroring.enabled ? shelf.gap : 0
                y: Math.round(width * 1.5) - height + (mouse.containsMouse && !UI.Style.reducedMotion ? -4 : 0)
                Behavior on y {
                    NumberAnimation { duration: 180; easing.type: Easing.OutCubic }
                }
                source: cell.cover
                title: cell.title
                author: cell.author
                kind: cell.kind
                Rectangle {
                    visible: cell.current
                    anchors.fill: parent
                    anchors.margins: -4
                    radius: 8
                    color: "transparent"
                    border.width: 2
                    border.color: UI.Style.accent
                }
            }
            UI.Label {
                id: name
                x: picture.x
                y: Math.round(picture.width * 1.5) + 10
                width: picture.width
                text: cell.title
                size: 14
                font.weight: UI.Style.weightMedium
                wrapMode: Text.Wrap
                maximumLineCount: 2
                horizontalAlignment: Text.AlignLeft
            }
            UI.Label {
                anchors.top: name.bottom
                anchors.topMargin: 2
                x: picture.x
                width: picture.width
                text: cell.note
                size: 12.5
                color: UI.Style.inkSubtle
                horizontalAlignment: Text.AlignLeft
            }
            MouseArea {
                id: mouse
                width: picture.width
                x: picture.x
                height: parent.height - 24
                hoverEnabled: true
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                cursorShape: Qt.PointingHandCursor
                onClicked: event => {
                    shelf.currentIndex = cell.index;
                    if (event.button === Qt.RightButton) {
                        cell.menu(event.x, event.y);
                    } else {
                        cell.open();
                    }
                }
            }
        }

        T.ScrollBar.vertical: bar
    }
    // At the edge of the window, not of the shelf in the middle of it.
    UI.ScrollBar {
        id: bar
        visible: shelf.visible
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.bottom: parent.bottom
    }

    // The first time, or with everything taken off the list.
    ColumnLayout {
        anchors.centerIn: parent
        width: Math.min(420, parent.width - 48)
        visible: Library.empty
        spacing: 12

        Image {
            Layout.alignment: Qt.AlignHCenter
            Layout.preferredWidth: 72
            Layout.preferredHeight: 72
            source: "qrc:/qt/qml/WildOS/PDF/data/wildos-pdf.svg"
            sourceSize.width: 144
            sourceSize.height: 144
        }
        UI.Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: Reader.error.length > 0 ? qsTr("That file couldn't be opened") : qsTr("Open a PDF, a book or a comic")
            size: 18
            font.weight: UI.Style.weightSemiBold
        }
        UI.Label {
            Layout.fillWidth: true
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.Wrap
            text: Reader.error.length > 0 ? Reader.error : qsTr("Or drop one here.")
            color: UI.Style.inkMuted
        }
        UI.Button {
            Layout.alignment: Qt.AlignHCenter
            kind: "primary"
            text: qsTr("Open a file")
            onClicked: home.openRequested()
        }
        UI.Button {
            Layout.alignment: Qt.AlignHCenter
            kind: "text"
            text: qsTr("Merge PDFs")
            onClicked: home.mergeRequested()
        }
    }
}
