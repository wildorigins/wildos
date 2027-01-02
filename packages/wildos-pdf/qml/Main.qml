import QtCore
import QtQuick
import QtQuick.Dialogs
import QtQuick.Layouts
import QtQuick.Window
import WildOS.PDF
import WildOS.UI as UI

// Reader's window. With nothing open it is the home page; a book and a comic
// have views of their own. A PDF, or anything else with fixed pages, is shown
// as it was when this was the PDF app (AppPdf.dc): the title bar with the file's name, the toolbar
// (pages, zoom, page number; Select, Highlight, Draw, Text, Sign and Fill
// in; find, print, share and more), the page thumbnails, the pages, and the
// Sign pane while signing.
UI.AppWindow {
    id: window
    mirrorPopups: rightToLeft && kind !== "pages"

    // What is open: "" for the home page, "pages", "book" or "comic".
    readonly property string kind: Reader.kind
    // From main.cpp: the tool to start with, "sign" for --sign.
    property string startTool
    property string tool: "select"
    property alias showThumbnails: settings.showThumbnails
    // Under 760px (half a small screen) the tools show only their icons,
    // Print and Share wait in More, and the pages pane and the signing pane
    // open over the page instead of squeezing it. The pages pane then
    // starts closed and closes again once a page is picked.
    readonly property bool narrow: width < 760
    property bool thumbsOver: false
    readonly property bool thumbsShown: narrow ? thumbsOver : showThumbnails
    onNarrowChanged: thumbsOver = false
    // The zoom last chosen, for PDFs not opened before; 0 until one is.
    readonly property real keptZoom: settings.zoom
    // Set while a save opens the saved file again, so the view stays put.
    property bool keepPlace: false

    property int selectionPage: -1
    property var selectionRects: []
    property string selectionText: ""
    // The first and last word selected, for Read aloud.
    property int selectionFirst: -1
    property int selectionLast: -1

    property string findText: ""
    property bool finding: false
    property var hits: []
    property int hitIndex: -1

    // Signatures, dates and initials put on pages, waiting for Save a
    // signed copy: { uid, page, kind, x, y, width, height, signature, text,
    // pointSize }, x to height in fractions of the page.
    property var placements: []
    property string selectedPlacement: ""
    property string signatureId: ""
    property bool addDate: true
    property bool addInitials: false
    property int placementCount: 0
    readonly property bool hasSignaturePlaced: placements.some(p => p.kind === "signature")

    readonly property bool ready: PdfDocument.loaded
    // Arrange pages is over the page view.
    property bool arranging: false
    readonly property var sizes: PdfDocument.pageSizes

    // Typing in a form field or on the page is put into the document
    // before anything reads or saves it.
    signal commitEdits()

    width: 1384
    height: 802
    minimumWidth: 500
    minimumHeight: 600
    visible: true
    title: Reader.fileName.length > 0 ? Reader.fileName : qsTr("Reader")

    function keepZoom(zoom) {
        settings.zoom = zoom;
    }
    // A link on a page or a line of the contents: a place in this file,
    // or a web or mail address.
    function followLink(link) {
        if (link.page >= 0) {
            pages.showSpot(link.page, link.top);
            focusPages();
        } else if (link.url) {
            Qt.openUrlExternally(link.url);
        }
    }
    // A file can be open before there is a window to show it in, so this is
    // run then too.
    onKindChanged: Qt.callLater(focusView)
    function focusView() {
        if (kind === "book") {
            book.focusPages();
        } else if (kind === "comic") {
            comic.focusPages();
        } else if (kind === "pages") {
            focusPages();
        } else {
            home.forceActiveFocus();
        }
    }
    function focusPages() {
        pagesArea.forceActiveFocus();
    }
    function say(message, action) {
        toast.show(message, action);
    }
    function setTool(name) {
        commitEdits();
        clearSelection();
        selectedPlacement = "";
        tool = name;
        if (name === "fill" && ready && !PdfDocument.hasForm) {
            say(qsTr("This PDF has no form to fill in. Use Text to type on it instead."));
        }
        if (name === "sign" && signatureId.length === 0 && Signatures.items.length > 0) {
            signatureId = Signatures.items[0].id;
        }
        focusPages();
    }

    function clearSelection() {
        selectionPage = -1;
        selectionRects = [];
        selectionText = "";
        selectionFirst = -1;
        selectionLast = -1;
    }
    function setSelection(page, result) {
        selectionPage = page;
        selectionRects = result.rects ?? [];
        selectionText = result.text ?? "";
        selectionFirst = result.first ?? -1;
        selectionLast = result.last ?? -1;
    }
    // Read aloud, as in Edge: the selection if there is one, otherwise from
    // the top of what shows of the current page on to the end.
    function readAloud() {
        if (!ready) {
            return;
        }
        if (selectionText.length > 0 && selectionFirst >= 0) {
            ReadAloud.readWords(selectionPage, selectionFirst, selectionLast);
            return;
        }
        const page = pages.currentPage;
        const h = pages.pageHeight(page);
        const down = pages.turns === 0 && h > 0 ? Math.max(0, (pages.contentY - pages.tops[page]) / h) : 0;
        ReadAloud.readFrom(page, Qt.point(0, down));
    }
    function toggleReadAloud() {
        if (ReadAloud.active) {
            ReadAloud.close();
        } else {
            readAloud();
        }
    }
    function copySelection() {
        if (selectionText.length > 0) {
            PdfDocument.copyText(selectionText);
        }
    }
    function highlightSelection() {
        if (selectionPage >= 0 && selectionRects.length > 0) {
            PdfDocument.addHighlight(selectionPage, selectionRects);
            clearSelection();
        }
    }

    function find(text) {
        findText = text;
        hits = [];
        hitIndex = -1;
        finding = text.trim().length > 0;
        PdfDocument.find(text);
    }
    function clearFind() {
        findText = "";
        finding = false;
        hits = [];
        hitIndex = -1;
        PdfDocument.find("");
    }
    function stepHit(step) {
        if (hits.length === 0) {
            return;
        }
        hitIndex = (hitIndex + step + hits.length) % hits.length;
        const h = hits[hitIndex];
        pages.showArea(h.page, h);
    }
    function isCurrentHit(h) {
        const c = hits[hitIndex];
        return c !== undefined && c.page === h.page && c.x === h.x && c.y === h.y;
    }
    Connections {
        target: PdfDocument
        function onFound(text, found) {
            if (text !== window.findText) {
                return;
            }
            window.finding = false;
            window.hits = found;
            // The first match from the page in view onwards.
            let first = found.findIndex(h => h.page >= pages.currentPage);
            window.hitIndex = found.length === 0 ? -1 : first < 0 ? 0 : first;
            if (window.hitIndex >= 0) {
                pages.showArea(found[window.hitIndex].page, found[window.hitIndex]);
            }
        }
        function onLoadedChanged() {
            window.clearSelection();
            if (!window.keepPlace) {
                window.placements = [];
                window.selectedPlacement = "";
                if (window.addInitials) {
                    window.placeInitials();
                }
            }
            if (window.findText.length > 0) {
                window.find(window.findText);
            }
            if (PdfDocument.locked) {
                passwordDialog.ask();
            }
        }
    }

    // Placing: a signature goes where it was clicked, a third of the page
    // across, and the date (if asked for) beside it on the same line.
    function placeSignature(page, point) {
        if (signatureId.length === 0) {
            say(qsTr("Make a signature first: Draw, Type or Image."));
            return;
        }
        const size = sizes[page];
        const aspect = Signatures.aspect(signatureId);
        let w = 0.3;
        let h = w * size.width / (aspect * size.height);
        if (h > 0.1) {
            h = 0.1;
            w = h * aspect * size.height / size.width;
        }
        const x = Math.max(0, Math.min(1 - w, point.x - w / 2));
        const y = Math.max(0, Math.min(1 - h, point.y - h / 2));
        const uid = "p" + (++placementCount);
        const added = [{ uid: uid, page: page, kind: "signature", signature: signatureId, x: x, y: y, width: w, height: h }];
        if (addDate) {
            // The regional long date without its weekday: "9 November 2026",
            // "November 9, 2026".
            const text = new Date().toLocaleDateString(Qt.locale(UI.RegionFormat.time), UI.RegionFormat.dayMonthYear);
            dateMetrics.text = text;
            const pointSize = 10.5;
            const dw = (dateMetrics.advanceWidth / 100 * pointSize + 6) / size.width;
            const dh = pointSize * 1.6 / size.height;
            let dx = x + w + 24 / size.width;
            let dy = y + h - dh;
            if (dx + dw > 1) {
                dx = x;
                dy = Math.min(1 - dh, y + h + 6 / size.height);
            }
            added.push({ uid: "p" + (++placementCount), page: page, kind: "date", text: text, pointSize: pointSize, x: dx, y: dy, width: dw, height: dh });
        }
        placements = placements.concat(added);
        selectedPlacement = uid;
    }
    // Initials go at the foot of every page, at the right, small.
    function placeInitials() {
        const kept = placements.filter(p => p.kind !== "initials");
        if (!addInitials || Signatures.initials.length === 0) {
            placements = kept;
            return;
        }
        const aspect = Signatures.initialsAspect();
        const added = [];
        for (let i = 0; i < sizes.length; ++i) {
            const size = sizes[i];
            const h = 22 / size.height;
            const w = Math.min(0.2, h * aspect * size.height / size.width);
            added.push({ uid: "p" + (++placementCount), page: i, kind: "initials", x: 1 - w - 36 / size.width, y: 1 - h - 30 / size.height, width: w, height: h });
        }
        placements = kept.concat(added);
    }
    function setAddInitials(on) {
        addInitials = on;
        placeInitials();
    }
    function updatePlacement(uid, rect) {
        placements = placements.map(p => p.uid === uid ? Object.assign({}, p, rect) : p);
    }
    function removePlacement(uid) {
        placements = placements.filter(p => p.uid !== uid);
        if (selectedPlacement === uid) {
            selectedPlacement = "";
        }
    }
    function askRemoveSignature(id) {
        removeSignatureDialog.signature = id;
        removeSignatureDialog.open();
    }
    Connections {
        target: Signatures
        function onChanged() {
            const ids = Signatures.items.map(s => s.id);
            if (window.signatureId.length > 0 && ids.indexOf(window.signatureId) < 0) {
                window.signatureId = ids.length > 0 ? ids[0] : "";
            } else if (window.signatureId.length === 0 && ids.length > 0) {
                window.signatureId = ids[0];
            }
            if (window.addInitials) {
                window.placeInitials();
            }
        }
    }

    function save() {
        if (!ready) {
            return;
        }
        commitEdits();
        keepPlace = true;
        const ok = PdfDocument.save();
        keepPlace = false;
        if (ok) {
            say(qsTr("Saved"));
        } else {
            say(PdfDocument.lastError(), qsTr("Save as"));
        }
    }
    function saveAs() {
        if (!ready) {
            return;
        }
        commitEdits();
        saveAsDialog.currentFolder = PdfDocument.folderUrl();
        saveAsDialog.selectedFile = PdfDocument.fileUrl();
        saveAsDialog.open();
    }
    function saveSigned() {
        if (!hasSignaturePlaced) {
            say(qsTr("Click on a page to place your signature first."));
            return;
        }
        commitEdits();
        signedDialog.currentFolder = PdfDocument.folderUrl();
        signedDialog.selectedFile = PdfDocument.signedCopyUrl();
        signedDialog.open();
    }
    function openFile() {
        openDialog.currentFolder = kind === "pages" ? PdfDocument.folderUrl() : StandardPaths.writableLocation(StandardPaths.DocumentsLocation);
        openDialog.open();
    }
    // One PDF to a window: another file opens in a window of its own.
    function openUrl(url) {
        if (kind.length > 0) {
            Reader.openInNewWindow(url);
            return;
        }
        Reader.open(url);
    }
    // Arrange pages, with other PDFs' pages after the open one's to merge
    // them.
    function arrange(files) {
        commitEdits();
        if (!PdfDocument.canArrange) {
            say(qsTr("Whoever made %1 has set it so its pages can't be changed.").arg(PdfDocument.fileName));
            return;
        }
        if (hasSignaturePlaced) {
            say(qsTr("The signature you placed isn't saved anywhere yet."));
            return;
        }
        setTool("select");
        findBar.stop();
        ReadAloud.close();
        const problem = Arranger.begin();
        if (problem.length > 0) {
            say(problem);
            return;
        }
        arranging = true;
        arrangeView.forceActiveFocus();
        if (files.length > 0) {
            arrangeView.addAt(files, -1);
        }
    }
    function stopArranging() {
        arranging = false;
        Arranger.end();
        focusPages();
    }
    // The first file opens and the rest go after it.
    function merge(files) {
        Reader.open(files[0]);
        if (ready) {
            arrange(files.slice(1));
        }
    }
    Connections {
        target: Arranger
        function onSaved(error) {
            if (error.length > 0) {
                window.say(error);
                return;
            }
            window.stopArranging();
            window.say(qsTr("Saved"), qsTr("Show in Files"));
        }
    }
    // Back to the home page, asking first if there is something to save.
    property bool goingHome: false
    function goHome() {
        leaveFullScreen();
        goingHome = true;
        window.close();
    }
    function showMore(button, entries) {
        const at = button.mapToItem(window.contentItem, 0, button.height + 4);
        viewMenu.entries = entries.concat([
            { separator: true },
            { text: qsTr("Open"), shortcut: "Ctrl+O", run: () => window.openFile() },
            { text: qsTr("Show in Files"), icon: "folder", run: () => Reader.showInFolder(Reader.path) },
            { text: qsTr("Copy the file"), run: () => {
                Reader.copyFile();
                window.say(qsTr("Copied. Paste it into a folder to make a copy there."));
            } },
            { separator: true },
            { text: qsTr("Close"), shortcut: "Ctrl+W", run: () => window.close() },
            { separator: true },
            { text: qsTr("Report a problem"), run: () => Qt.openUrlExternally("wildos-report:pdf") }
        ]);
        viewMenu.popup(window.contentItem, home.LayoutMirroring.enabled ? at.x : at.x + button.width - viewMenu.width, at.y);
    }

    readonly property bool fullScreen: visibility === Window.FullScreen
    property bool wasMaximised: false
    function toggleFullScreen() {
        if (fullScreen) {
            leaveFullScreen();
        } else if (kind === "comic") {
            wasMaximised = visibility === Window.Maximized;
            showFullScreen();
        }
    }
    function leaveFullScreen() {
        if (fullScreen) {
            wasMaximised ? showMaximized() : showNormal();
        }
    }
    function printDocument() {
        if (!ready) {
            return;
        }
        if (!PdfDocument.canPrint) {
            say(qsTr("Whoever made this PDF has set it so it can't be printed."));
            return;
        }
        commitEdits();
        PdfDocument.print();
    }

    property bool closingNow: false
    onClosing: close => {
        if (arranging) {
            if (Arranger.busy) {
                close.accepted = false;
                return;
            }
            if (Arranger.changed && !closingNow) {
                close.accepted = false;
                arrangedDialog.closing = true;
                arrangedDialog.open();
                return;
            }
            stopArranging();
        }
        pages.rememberPlace();
        Book.remember();
        Comic.remember();
        if (closingNow) {
            return;
        }
        commitEdits();
        if (PdfDocument.modified) {
            close.accepted = false;
            unsavedDialog.open();
        } else if (hasSignaturePlaced) {
            close.accepted = false;
            unsignedDialog.open();
        } else if (goingHome) {
            close.accepted = false;
            closeNow();
        }
    }
    function closeNow() {
        if (goingHome) {
            goingHome = false;
            setTool("select");
            findBar.stop();
            ReadAloud.close();
            Reader.close();
            return;
        }
        closingNow = true;
        window.close();
    }

    Settings {
        id: settings
        category: "View"
        property bool showThumbnails: true
        property bool showContents: false
        property real zoom: 0
        property bool darkPages: false
    }
    readonly property bool darkPages: settings.darkPages

    TextMetrics {
        id: dateMetrics
        font.family: "Liberation Sans"
        font.pixelSize: 100
    }

    Shortcut { sequence: StandardKey.Open; enabled: !window.arranging; onActivated: window.openFile() }
    Shortcut { sequences: [StandardKey.Save]; enabled: !window.arranging && window.ready && PdfDocument.modified; onActivated: window.save() }
    Shortcut { sequence: "Ctrl+Shift+S"; enabled: !window.arranging && PdfDocument.canSave; onActivated: window.saveAs() }
    Shortcut { sequences: [StandardKey.Print]; enabled: !window.arranging && window.ready; onActivated: window.printDocument() }
    Shortcut { sequences: [StandardKey.Find]; enabled: !window.arranging && (window.ready || window.kind === ""); onActivated: window.ready ? findBar.start() : home.openSearch() }
    Shortcut { sequences: [StandardKey.Undo]; enabled: !window.arranging && PdfDocument.canUndo; onActivated: PdfDocument.undo() }
    Shortcut { sequences: [StandardKey.Redo, "Ctrl+Y"]; enabled: !window.arranging && PdfDocument.canRedo; onActivated: PdfDocument.redo() }
    Shortcut { sequences: [StandardKey.Copy]; enabled: !window.arranging && window.selectionText.length > 0; onActivated: window.copySelection() }
    // Edge's key for Read aloud.
    Shortcut { sequence: "Ctrl+Shift+U"; enabled: !window.arranging && window.ready; onActivated: window.toggleReadAloud() }
    Shortcut { sequence: "F11"; enabled: !window.arranging && window.kind === "comic"; onActivated: window.toggleFullScreen() }
    Shortcut { sequences: [StandardKey.ZoomIn, "Ctrl+="]; enabled: !window.arranging && window.ready; onActivated: pages.setZoom(pages.zoom * 1.25) }
    Shortcut { sequences: [StandardKey.ZoomOut]; enabled: !window.arranging && window.ready; onActivated: pages.setZoom(pages.zoom / 1.25) }
    Shortcut { sequence: "Ctrl+0"; enabled: !window.arranging && window.ready; onActivated: pages.setZoom(1) }
    Shortcut { sequence: "Ctrl+Shift+D"; enabled: !window.arranging && window.kind === "pages"; onActivated: settings.darkPages = !settings.darkPages }
    Shortcut { sequence: "Ctrl+]"; enabled: !window.arranging && window.ready; onActivated: pages.turn(1) }
    Shortcut { sequence: "Ctrl+["; enabled: !window.arranging && window.ready; onActivated: pages.turn(-1) }
    Shortcut { sequences: [StandardKey.Close]; onActivated: window.close() }
    Shortcut {
        sequences: [StandardKey.Delete]
        enabled: !window.arranging && window.selectedPlacement.length > 0
        onActivated: window.removePlacement(window.selectedPlacement)
    }
    Shortcut {
        sequence: "Escape"
        enabled: window.kind === "pages" && !window.arranging
        onActivated: {
            if (window.selectedPlacement.length > 0) {
                window.selectedPlacement = "";
            } else if (window.selectionText.length > 0) {
                window.clearSelection();
            } else if (findBar.visible) {
                findBar.stop();
            } else if (window.tool !== "select") {
                window.setTool("select");
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: window.maximised ? 0 : 1
        spacing: 0

        UI.TitleBar {
            Layout.fillWidth: true
            visible: !window.fullScreen
            frame: window.frame
            showTitle: false

            // The title bar puts its content 16px in; the board's icon is 14.
            Row {
                anchors.left: parent.left
                anchors.leftMargin: -2
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                spacing: 10

                Image {
                    anchors.verticalCenter: parent.verticalCenter
                    width: 20
                    height: 20
                    source: "qrc:/qt/qml/WildOS/PDF/data/wildos-pdf.svg"
                    sourceSize.width: 40
                    sourceSize.height: 40
                }
                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    // Room kept for the icon and the word after the name.
                    width: Math.min(implicitWidth, parent.width - 150)
                    visible: Reader.fileName.length > 0
                    text: Reader.fileName
                    font.weight: UI.Style.weightMedium
                    color: window.active ? UI.Style.ink : UI.Style.inkMuted
                }
                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    text: PdfDocument.modified ? qsTr("Not saved") : qsTr("Reader")
                    color: window.kind.length > 0 ? UI.Style.inkSubtle : window.active ? UI.Style.ink : UI.Style.inkMuted
                }
            }
        }

        // The toolbar: 46px on a slightly deeper band, a hairline under it.
        Rectangle {
            visible: window.kind === "pages" && !window.arranging
            Layout.fillWidth: true
            Layout.preferredHeight: 46
            color: UI.Style.shade(0.2, 0.02)

            Rectangle {
                anchors.bottom: parent.bottom
                width: parent.width
                height: 1
                color: UI.Style.divider
            }

            Row {
                id: leftTools
                anchors.left: parent.left
                anchors.leftMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                spacing: 4

                ToolButton {
                    iconName: "pages"
                    iconSize: 17
                    tip: window.thumbsShown ? qsTr("Hide pages") : qsTr("Show pages")
                    onClicked: {
                        if (window.narrow) {
                            window.thumbsOver = !window.thumbsOver;
                        } else {
                            window.showThumbnails = !window.showThumbnails;
                        }
                    }
                }
                Rectangle { width: 1; height: 22; anchors.verticalCenter: parent.verticalCenter; color: UI.Style.divider }
                ToolButton {
                    visible: !window.narrow
                    iconName: "zoom-out"
                    tip: qsTr("Zoom out")
                    enabled: window.ready && pages.zoom > 0.25
                    onClicked: pages.setZoom(pages.zoom / 1.25)
                }
                Rectangle {
                    id: zoomChip
                    anchors.verticalCenter: parent.verticalCenter
                    width: zoomLabel.implicitWidth + 20
                    transform: UI.Press { pressed: zoomMouse.pressed }
                    height: 28
                    radius: UI.Style.radiusXs
                    color: zoomMouse.containsMouse ? UI.Style.surfaceHover : UI.Style.surfaceRaised
                    opacity: window.ready ? 1 : 0.45

                    UI.Label {
                        id: zoomLabel
                        anchors.centerIn: parent
                        text: Math.round(pages.zoom * 100) + "%"
                        size: 12.5
                    }
                    MouseArea {
                        id: zoomMouse
                        anchors.fill: parent
                        enabled: window.ready
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        Accessible.role: Accessible.ButtonMenu
                        Accessible.name: qsTr("Zoom, %1").arg(zoomLabel.text)
                        onClicked: zoomMenu.popup(zoomChip, 0, zoomChip.height + 4)
                    }
                    UI.Menu {
                        id: zoomMenu
                        entries: [
                            { text: qsTr("Fit width"), run: () => pages.fitWidth() },
                            { text: qsTr("Fit page"), run: () => pages.fitPage() },
                            { separator: true }
                        ].concat([50, 75, 100, 125, 150, 200, 300, 400].map(z => ({
                            text: z + "%",
                            radio: true,
                            checked: Math.round(pages.zoom * 100) === z,
                            run: () => pages.setZoom(z / 100)
                        })))
                    }
                }
                ToolButton {
                    visible: !window.narrow
                    iconName: "zoom-in"
                    tip: qsTr("Zoom in")
                    enabled: window.ready && pages.zoom < 4
                    onClicked: pages.setZoom(pages.zoom * 1.25)
                }
                Rectangle { width: 1; height: 22; anchors.verticalCenter: parent.verticalCenter; color: UI.Style.divider }
                Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    width: Math.max(28, pageInput.contentWidth + 20)
                    height: 28
                    radius: UI.Style.radiusXs
                    color: UI.Style.surfaceRaised
                    border.width: pageInput.activeFocus ? 1 : 0
                    border.color: UI.Style.accent
                    opacity: window.ready ? 1 : 0.45

                    TextInput {
                        id: pageInput
                        anchors.centerIn: parent
                        enabled: window.ready
                        text: window.ready ? String(pages.currentPage + 1) : "0"
                        font.family: UI.Style.fontFamily
                        font.pixelSize: UI.Style.px(12.5)
                        color: UI.Style.ink
                        selectionColor: UI.Style.textSelection
                        selectedTextColor: UI.Style.ink
                        selectByMouse: true
                        validator: IntValidator { bottom: 1; top: Math.max(1, PdfDocument.pageCount) }
                        Accessible.name: qsTr("Page number")
                        // Typing replaces the binding; it goes back to following
                        // the page in view once the number is used or left.
                        function follow() {
                            text = Qt.binding(() => window.ready ? String(pages.currentPage + 1) : "0");
                        }
                        onAccepted: {
                            pages.goToPage(parseInt(text) - 1);
                            follow();
                            window.focusPages();
                        }
                        // The text menu holds focus while it is open, and coming
                        // back from it keeps the selection it worked on.
                        property bool inMenu: false
                        onActiveFocusChanged: {
                            if (pageMenu.opened) {
                                inMenu = true;
                            } else if (activeFocus) {
                                if (!inMenu) {
                                    selectAll();
                                }
                                inMenu = false;
                            } else {
                                follow();
                            }
                        }
                        Keys.onPressed: event => {
                            if (pageMenu.isMenuKey(event)) {
                                pageMenu.openAtCaret();
                                event.accepted = true;
                            }
                        }

                        UI.TextMenu {
                            id: pageMenu
                            onFocusLeft: {
                                pageInput.inMenu = false;
                                pageInput.follow();
                            }
                        }
                    }
                }
                UI.Label {
                    anchors.verticalCenter: parent.verticalCenter
                    leftPadding: 6
                    rightPadding: 6
                    text: qsTr("of %1").arg(PdfDocument.pageCount)
                    size: 12.5
                    color: UI.Style.inkMuted
                }
            }

            // The tools sit in the middle of the bar, moved aside only if
            // the window is too narrow to leave them there.
            FontMetrics {
                id: toolLetters
                font.family: UI.Style.fontFamily
                font.pixelSize: UI.Style.px(13)
            }
            Row {
                id: toolRow
                readonly property var names: [qsTr("Select"), qsTr("Highlight"), qsTr("Draw"), qsTr("Text"), qsTr("Sign"), qsTr("Fill in")]
                // Their names, while all six fit between the other buttons.
                readonly property bool named: !window.narrow
                    && names.reduce((sum, name) => sum + toolLetters.advanceWidth(name) + 50, 0) < rightTools.x - leftTools.x - leftTools.width - 24
                x: Math.max(leftTools.x + leftTools.width + 12, Math.min((parent.width - width) / 2, rightTools.x - 12 - width))
                anchors.verticalCenter: parent.verticalCenter
                spacing: 4

                Repeater {
                    model: [
                        { id: "select", icon: "select", name: qsTr("Select") },
                        { id: "highlight", icon: "highlight", name: qsTr("Highlight") },
                        { id: "draw", icon: "draw", name: qsTr("Draw") },
                        { id: "text", icon: "text", name: qsTr("Text") },
                        { id: "sign", icon: "sign", name: qsTr("Sign") },
                        { id: "fill", icon: "fill-in", name: qsTr("Fill in") }
                    ]
                    delegate: ToolButton {
                        required property var modelData
                        iconName: modelData.icon
                        text: toolRow.named ? modelData.name : ""
                        tip: modelData.name
                        active: window.tool === modelData.id
                        enabled: window.ready && (modelData.id === "select" || (modelData.id === "fill" ? PdfDocument.canFill : PdfDocument.canAnnotate))
                        onClicked: window.setTool(modelData.id)
                    }
                }
            }

            Row {
                id: rightTools
                anchors.right: parent.right
                anchors.rightMargin: 12
                anchors.verticalCenter: parent.verticalCenter
                spacing: 4

                ToolButton {
                    iconName: "read-aloud"
                    tip: ReadAloud.active ? qsTr("Stop reading") : qsTr("Read aloud")
                    enabled: window.ready
                    active: ReadAloud.active
                    onClicked: window.toggleReadAloud()
                }
                ToolButton {
                    iconName: "search"
                    tip: qsTr("Find")
                    enabled: window.ready
                    active: findBar.visible
                    onClicked: findBar.visible ? findBar.stop() : findBar.start()
                }
                ToolButton {
                    visible: !window.narrow
                    iconName: "print"
                    tip: qsTr("Print")
                    enabled: window.ready
                    onClicked: window.printDocument()
                }
                ToolButton {
                    id: shareButton
                    visible: !window.narrow
                    iconName: "share"
                    tip: qsTr("Share")
                    enabled: window.ready
                    onClicked: shareMenu.popup(shareButton, 0, shareButton.height + 4)
                }
                ToolButton {
                    id: moreButton
                    iconName: "more"
                    iconSize: 17
                    tip: qsTr("More")
                    onClicked: moreMenu.popup(moreButton, moreButton.width - moreMenu.width, moreButton.height + 4)
                }
            }

            UI.Menu {
                id: shareMenu
                entries: [
                    { text: qsTr("Show in Files"), icon: "folder", run: () => PdfDocument.showInFolder() },
                    { text: qsTr("Copy the file"), icon: "copy", run: () => {
                        PdfDocument.copyFile();
                        window.say(qsTr("Copied. Paste it into a folder to make a copy there."));
                    } }
                ]
            }

            UI.Menu {
                id: moreMenu
                entries: [
                    { text: qsTr("Back to Reader"), icon: "back", run: () => window.goHome() },
                    { separator: true },
                    { text: qsTr("Open"), shortcut: "Ctrl+O", run: () => window.openFile() },
                    { text: qsTr("Save"), shortcut: "Ctrl+S", enabled: window.ready && PdfDocument.modified, run: () => window.save() },
                    { text: qsTr("Save as"), shortcut: "Ctrl+Shift+S", enabled: PdfDocument.canSave, run: () => window.saveAs() },
                    { text: qsTr("Save a signed copy"), enabled: window.hasSignaturePlaced, run: () => window.saveSigned() },
                    { separator: true },
                    { text: qsTr("Undo"), icon: "undo", shortcut: "Ctrl+Z", enabled: PdfDocument.canUndo, run: () => PdfDocument.undo() },
                    { text: qsTr("Redo"), shortcut: "Ctrl+Y", enabled: PdfDocument.canRedo, run: () => PdfDocument.redo() },
                    { text: qsTr("Copy"), icon: "copy", shortcut: "Ctrl+C", enabled: window.selectionText.length > 0, run: () => window.copySelection() },
                    { separator: true },
                    { text: ReadAloud.active ? qsTr("Stop reading") : qsTr("Read aloud"), shortcut: "Ctrl+Shift+U", enabled: window.ready, run: () => window.toggleReadAloud() },
                    { separator: true },
                    { text: qsTr("Dark pages"), shortcut: "Ctrl+Shift+D", checked: window.darkPages, run: () => settings.darkPages = !settings.darkPages },
                    { text: qsTr("Arrange pages"), icon: "pages", enabled: window.ready && PdfDocument.canSave, run: () => window.arrange([]) },
                    { text: qsTr("Rotate right"), icon: "rotate", shortcut: "Ctrl+]", enabled: window.ready, run: () => pages.turn(1) },
                    { text: qsTr("Rotate left"), shortcut: "Ctrl+[", enabled: window.ready, run: () => pages.turn(-1) },
                    { separator: true },
                    { text: qsTr("Print"), shortcut: "Ctrl+P", enabled: window.ready, run: () => window.printDocument() },
                    { text: qsTr("Show in Files"), enabled: window.ready, run: () => PdfDocument.showInFolder() },
                    { separator: true },
                    { text: qsTr("Close"), shortcut: "Ctrl+W", run: () => window.close() },
                    { separator: true },
                    { text: qsTr("Report a problem"), run: () => Qt.openUrlExternally("wildos-report:pdf") }
                ]
            }
        }

        HomePage {
            id: home
            LayoutMirroring.enabled: window.rightToLeft
            LayoutMirroring.childrenInherit: true
            visible: window.kind === ""
            Layout.fillWidth: true
            Layout.fillHeight: true
            narrow: window.width < 900
            onOpenRequested: window.openFile()
            onMergeRequested: {
                mergeDialog.adding = false;
                mergeDialog.currentFolder = StandardPaths.writableLocation(StandardPaths.DocumentsLocation);
                mergeDialog.open();
            }
            onChosen: file => window.openUrl(file)
            onMenuRequested: (entry, item, x, y) => {
                viewMenu.entries = [
                    { text: qsTr("Open"), run: () => window.openUrl(entry.url) },
                    { text: qsTr("Open in a new window"), icon: "new-window", run: () => Reader.openInNewWindow(entry.url) },
                    { separator: true },
                    { text: qsTr("Show in Files"), icon: "folder", run: () => Reader.showInFolder(entry.path) },
                    { text: qsTr("Remove from the list"), run: () => Library.remove(entry.path) }
                ];
                viewMenu.popup(item, x, y);
            }
        }
        BookView {
            id: book
            LayoutMirroring.enabled: window.rightToLeft
            LayoutMirroring.childrenInherit: true
            visible: window.kind === "book"
            Layout.fillWidth: true
            Layout.fillHeight: true
            maximised: window.maximised
            onCloseRequested: window.goHome()
            onMoreRequested: (button, entries) => window.showMore(button, entries)
            onSaid: message => window.say(message)
        }
        ComicView {
            id: comic
            LayoutMirroring.enabled: window.rightToLeft
            LayoutMirroring.childrenInherit: true
            visible: window.kind === "comic"
            Layout.fillWidth: true
            Layout.fillHeight: true
            maximised: window.maximised
            fullScreen: window.fullScreen
            onCloseRequested: window.goHome()
            onFullScreenRequested: window.toggleFullScreen()
            onMoreRequested: (button, entries) => window.showMore(button, entries)
        }

        ArrangeView {
            id: arrangeView
            visible: window.arranging
            Layout.fillWidth: true
            Layout.fillHeight: true
            maximised: window.maximised
            onSaid: message => window.say(message)
            onAddRequested: {
                mergeDialog.adding = true;
                mergeDialog.currentFolder = PdfDocument.folderUrl();
                mergeDialog.open();
            }
            onSaveRequested: {
                arrangedSaveDialog.currentFolder = PdfDocument.folderUrl();
                arrangedSaveDialog.selectedFile = Arranger.suggestedUrl();
                arrangedSaveDialog.open();
            }
            onLeaveRequested: {
                if (Arranger.busy) {
                    return;
                }
                if (Arranger.changed) {
                    arrangedDialog.closing = false;
                    arrangedDialog.open();
                } else {
                    window.stopArranging();
                }
            }
        }

        RowLayout {
            visible: window.kind === "pages" && !window.arranging
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 0

            Item {
                Layout.preferredWidth: window.narrow ? 0 : thumbs.width
                Layout.fillHeight: true
                visible: window.thumbsShown && window.ready
                z: 2

                NavSheet {
                    visible: window.narrow
                    width: thumbs.width
                    height: parent.height
                    maximised: window.maximised
                }

                // Clicking the page closes the pages pane opened over it.
                MouseArea {
                    visible: window.narrow
                    x: thumbs.width
                    width: window.width
                    height: parent.height
                    onClicked: window.thumbsOver = false
                }

                Thumbnails {
                    id: thumbs
                    width: contents ? 260 : Math.max(170, tabsWidth)
                    height: parent.height
                    maximised: window.maximised
                    current: pages.currentPage
                    darkPages: window.darkPages
                    wantContents: settings.showContents
                    onArrangeRequested: {
                        window.thumbsOver = false;
                        window.arrange([]);
                    }
                    onContentsChosen: shown => settings.showContents = shown
                    onPageChosen: index => {
                        pages.goToPage(index);
                        window.thumbsOver = false;
                    }
                    onSpotChosen: (index, top) => {
                        pages.showSpot(index, top);
                        window.thumbsOver = false;
                    }
                }
            }

            // The pages, on the darker canvas.
            FocusScope {
                id: pagesArea
                Layout.fillWidth: true
                Layout.fillHeight: true
                activeFocusOnTab: true

                Keys.onPressed: event => {
                    const step = event.key === Qt.Key_Down ? 60 : event.key === Qt.Key_Up ? -60
                        : event.key === Qt.Key_PageDown || event.key === Qt.Key_Space ? pages.height * 0.9
                        : event.key === Qt.Key_PageUp ? -pages.height * 0.9 : 0;
                    if (step !== 0) {
                        pages.contentY = Math.max(0, Math.min(pages.contentHeight - pages.height, pages.contentY + step));
                        event.accepted = true;
                    } else if (event.key === Qt.Key_Home) {
                        pages.goToPage(0);
                        event.accepted = true;
                    } else if (event.key === Qt.Key_End) {
                        pages.goToPage(PdfDocument.pageCount - 1);
                        event.accepted = true;
                    }
                }

                Rectangle {
                    anchors.fill: parent
                    // The window's own corners, where no pane stands beside.
                    readonly property real corner: window.maximised ? 0 : UI.Style.windowRadius - 1
                    bottomLeftRadius: window.thumbsShown && window.ready && !window.narrow ? 0 : corner
                    bottomRightRadius: window.tool === "sign" && window.ready && !window.narrow ? 0 : corner
                    color: UI.Style.shade(0.55, 0.035)
                }

                PageView {
                    id: pages
                    anchors.fill: parent
                    app: window
                    visible: window.ready
                }

                FindBar {
                    id: findBar
                    app: window
                    anchors.top: parent.top
                    anchors.right: parent.right
                    anchors.margins: 12
                    z: 5
                }

                // Read aloud's bar, at the top in the middle as in Edge, or
                // under the find bar where the window is too narrow for both.
                ReadBar {
                    maximumWidth: parent.width - 24
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.top: parent.top
                    anchors.topMargin: findBar.visible && (parent.width + width) / 2 > findBar.x - 8 ? findBar.height + 20 : 12
                    visible: ReadAloud.active && window.ready
                    z: 5
                }

                Connections {
                    target: ReadAloud
                    function onPieceChanged() {
                        if (ReadAloud.page >= 0) {
                            pages.showArea(ReadAloud.page, ReadAloud.area);
                        }
                    }
                    function onNothingToRead() {
                        window.say(qsTr("There's no text to read aloud here. A scanned PDF is a picture of its pages."));
                    }
                    function onCannotSpeak() {
                        window.say(qsTr("Read aloud couldn't start speech on this PC."));
                    }
                }

                Column {
                    anchors.centerIn: parent
                    width: Math.min(420, parent.width - 48)
                    spacing: 12
                    visible: PdfDocument.locked

                    Image {
                        anchors.horizontalCenter: parent.horizontalCenter
                        width: 72
                        height: 72
                        source: "qrc:/qt/qml/WildOS/PDF/data/wildos-pdf.svg"
                        sourceSize.width: 144
                        sourceSize.height: 144
                    }
                    UI.Label {
                        width: parent.width
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.Wrap
                        text: qsTr("This PDF has a password")
                        size: 18
                        font.weight: UI.Style.weightSemiBold
                    }
                    UI.Label {
                        width: parent.width
                        horizontalAlignment: Text.AlignHCenter
                        wrapMode: Text.WordWrap
                        text: qsTr("Type it to see the pages.")
                        color: UI.Style.inkMuted
                    }
                    UI.Button {
                        anchors.horizontalCenter: parent.horizontalCenter
                        kind: "primary"
                        text: qsTr("Type the password")
                        onClicked: passwordDialog.ask()
                    }
                }

            }

            // Over the right of the page in a narrow window, so the page
            // keeps its width to place the signature on.
            Item {
                Layout.preferredWidth: window.narrow ? 0 : 300
                Layout.fillHeight: true
                visible: window.tool === "sign" && window.ready
                z: 2

                NavSheet {
                    visible: window.narrow
                    anchors.fill: sign
                    onRight: true
                    maximised: window.maximised
                }

                SignPane {
                    id: sign
                    x: window.narrow ? -width : 0
                    width: window.narrow ? Math.min(300, window.width - 120) : 300
                    height: parent.height
                    app: window
                    onCloseRequested: window.setTool("select")
                    onDrawRequested: signatureDialog.start("draw")
                    onTypeRequested: signatureDialog.start("type")
                    onImageRequested: pictureDialog.open()
                    onSaveRequested: window.saveSigned()
                }
            }
        }
    }

    DropArea {
        anchors.fill: parent
        enabled: !window.arranging
        keys: ["text/uri-list"]
        onDropped: drop => {
            const file = drop.urls.find(u => Reader.opens(u));
            if (file) {
                window.openUrl(file);
                drop.accept();
            }
        }
    }

    // Books, comics and files made into pages take a moment; anything quick
    // is there before this would show.
    Rectangle {
        anchors.centerIn: parent
        width: 88
        height: 88
        radius: UI.Style.radiusLg
        color: UI.Style.windowOpaque
        border.width: 1
        border.color: UI.Style.borderMenu
        visible: slow.shown
        Accessible.role: Accessible.Indicator
        Accessible.name: qsTr("Opening")
        UI.Spinner {
            anchors.centerIn: parent
            large: true
        }
        Timer {
            id: slow
            property bool shown: false
            interval: 300
            readonly property bool busy: Reader.busy || Arranger.busy
            running: busy
            onRunningChanged: {
                if (!running && !busy) {
                    shown = false;
                }
            }
            onTriggered: shown = busy
            onBusyChanged: {
                if (!busy) {
                    shown = false;
                }
            }
        }
    }

    UI.Menu {
        id: viewMenu
    }
    UI.Toast {
        id: toast
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        // Clear of the line of help under the pages being arranged.
        anchors.bottomMargin: window.arranging ? 48 : 24
        z: 10
        onActionClicked: {
            if (actionText === qsTr("Show in Files")) {
                PdfDocument.showInFolder();
            } else if (actionText === qsTr("Save as")) {
                window.saveAs();
            }
        }
    }

    SignatureDialog {
        id: signatureDialog
        onAdded: id => window.signatureId = id
    }

    FileDialog {
        id: pictureDialog
        title: qsTr("Choose a picture of your signature")
        fileMode: FileDialog.OpenFile
        currentFolder: StandardPaths.writableLocation(StandardPaths.PicturesLocation)
        nameFilters: [qsTr("Pictures (*.png *.jpg *.jpeg *.webp *.bmp)")]
        onAccepted: {
            const id = Signatures.addImage(selectedFile);
            if (id.length > 0) {
                window.signatureId = id;
                window.say(qsTr("Signature added. The paper around it is made see-through."));
            } else {
                window.say(qsTr("That picture couldn't be used. Try a photo or scan of your signature on white paper."));
            }
        }
    }

    FileDialog {
        id: openDialog
        title: qsTr("Open a file")
        fileMode: FileDialog.OpenFile
        nameFilters: Reader.filters
        onAccepted: window.openUrl(selectedFile)
    }

    FileDialog {
        id: mergeDialog
        // To the pages being arranged, rather than from the home page.
        property bool adding: false
        title: adding ? qsTr("Add PDFs") : qsTr("Merge PDFs")
        fileMode: FileDialog.OpenFiles
        nameFilters: [qsTr("PDF files (*.pdf)")]
        onAccepted: adding ? arrangeView.addAt(selectedFiles, -1) : window.merge(selectedFiles)
    }

    FileDialog {
        id: arrangedSaveDialog
        title: qsTr("Save as")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "pdf"
        nameFilters: [qsTr("PDF files (*.pdf)")]
        onAccepted: Arranger.save(selectedFile)
    }

    FileDialog {
        id: saveAsDialog
        title: qsTr("Save as")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "pdf"
        nameFilters: [qsTr("PDF files (*.pdf)")]
        onAccepted: {
            window.keepPlace = true;
            const ok = PdfDocument.saveAs(selectedFile);
            window.keepPlace = false;
            window.say(ok ? qsTr("Saved") : PdfDocument.lastError());
        }
    }

    FileDialog {
        id: signedDialog
        title: qsTr("Save a signed copy")
        fileMode: FileDialog.SaveFile
        defaultSuffix: "pdf"
        nameFilters: [qsTr("PDF files (*.pdf)")]
        onAccepted: {
            // Off before the signed copy opens, or its pages would be given
            // initials again; back on if the copy couldn't be written.
            const initials = window.addInitials;
            window.addInitials = false;
            window.keepPlace = true;
            const ok = PdfDocument.saveSignedCopy(selectedFile, window.placements);
            window.keepPlace = false;
            if (ok) {
                window.placements = [];
                window.selectedPlacement = "";
                window.setTool("select");
                window.say(qsTr("Signed copy saved. The original hasn't changed."), qsTr("Show in Files"));
            } else {
                window.addInitials = initials;
                window.say(PdfDocument.lastError());
            }
        }
    }

    UI.Dialog {
        id: passwordDialog
        function ask() {
            passwordField.text = "";
            passwordField.error = false;
            open();
            passwordField.forceActiveFocus();
        }
        title: qsTr("This PDF has a password")
        text: qsTr("Type the password to open %1.").arg(PdfDocument.fileName)
        UI.TextField {
            id: passwordField
            Layout.fillWidth: true
            revealable: true
            placeholderText: qsTr("Password")
            onAccepted: unlockButton.clicked()
        }
        buttons: [
            UI.Button {
                text: qsTr("Cancel")
                onClicked: passwordDialog.close()
            },
            UI.Button {
                id: unlockButton
                kind: "primary"
                text: qsTr("Open")
                onClicked: {
                    if (PdfDocument.unlock(passwordField.text)) {
                        passwordDialog.close();
                    } else {
                        passwordField.error = true;
                        passwordField.selectAll();
                    }
                }
            }
        ]
    }

    UI.Dialog {
        id: removeSignatureDialog
        property string signature
        title: qsTr("Remove this signature?")
        text: qsTr("It is taken out of your keyring. PDFs you've already signed keep it.")
        buttons: [
            UI.Button {
                text: qsTr("Cancel")
                onClicked: removeSignatureDialog.close()
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Remove")
                onClicked: {
                    const id = removeSignatureDialog.signature;
                    window.placements = window.placements.filter(p => p.signature !== id);
                    Signatures.remove(id);
                    removeSignatureDialog.close();
                }
            }
        ]
    }

    UI.Dialog {
        id: unsavedDialog
        title: qsTr("Save changes to %1?").arg(PdfDocument.fileName)
        text: qsTr("Your notes and what you filled in are lost if you don't save them.")
        buttons: [
            UI.Button {
                text: qsTr("Don't save")
                onClicked: {
                    unsavedDialog.close();
                    window.closeNow();
                }
            },
            UI.Button {
                text: qsTr("Cancel")
                onClicked: {
                    window.goingHome = false;
                    unsavedDialog.close();
                }
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Save")
                onClicked: {
                    unsavedDialog.close();
                    window.commitEdits();
                    if (PdfDocument.save()) {
                        window.closeNow();
                    } else {
                        window.say(PdfDocument.lastError(), qsTr("Save as"));
                    }
                }
            }
        ]
    }

    UI.Dialog {
        id: arrangedDialog
        // The window was being closed, not only this view.
        property bool closing: false
        title: qsTr("Close without saving the pages?")
        text: qsTr("The pages as you arranged them aren't saved anywhere yet.")
        primaryLast: true
        buttons: [
            UI.Button {
                text: qsTr("Close anyway")
                onClicked: {
                    arrangedDialog.close();
                    window.stopArranging();
                    if (arrangedDialog.closing) {
                        window.close();
                    }
                }
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Keep working")
                onClicked: {
                    window.goingHome = false;
                    arrangedDialog.close();
                }
            }
        ]
    }

    UI.Dialog {
        id: unsignedDialog
        title: qsTr("Close without saving a signed copy?")
        text: qsTr("The signature you placed isn't saved anywhere yet.")
        // Keep working closes it, so it stays at the right-hand end, as Close does
        // on Windows.
        primaryLast: true
        buttons: [
            UI.Button {
                text: qsTr("Close anyway")
                onClicked: {
                    unsignedDialog.close();
                    window.closeNow();
                }
            },
            UI.Button {
                kind: "primary"
                text: qsTr("Keep working")
                onClicked: {
                    window.goingHome = false;
                    unsignedDialog.close();
                }
            }
        ]
    }

    Component.onCompleted: {
        if (PdfDocument.locked) {
            passwordDialog.ask();
        } else if (startTool.length > 0) {
            setTool(startTool);
        } else {
            focusView();
        }
    }
}
