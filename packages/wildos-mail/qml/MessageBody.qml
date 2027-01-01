import QtQuick
import WildOS.Mail

// The words of a message. Formatted mail is a page drawn by the browser
// engine; plain text, which needs none of that, is drawn by Mail itself, and
// so is everything if the engine is missing or fails. It is a viewport onto
// the message: the pane scrolls it by setting contentY.
FocusScope {
    id: body

    property string html
    property MessageView message: null
    property bool allowRemote: false
    property bool paper: false
    property bool darken: false
    property color surfaceColor: "#21232a"
    property color textColor: "#eef1f8"
    property color linkColor: "#8fb4ff"
    property color quoteColor: "#9eeef1f8"
    property color selectionColor: "#5a8fb4ff"
    property real fontSize: 14.5
    property real contentY: 0

    property string findText
    property int findCurrent: -1
    property color findColor
    property color findCurrentColor
    property color findCurrentInk

    readonly property bool formatted: html.length > 0 && !html.startsWith("<div class=\"plain\">")
    // The engine's process went away while it drew this one.
    property bool broken: false
    onHtmlChanged: broken = false
    readonly property bool viaPage: formatted && !broken && engine !== null
    readonly property Item page: viaPage ? web.item : null
    property Component engine: null
    onFormattedChanged: {
        if (formatted && !engine) {
            const made = Qt.createComponent("WildOS.MailWeb", "WebBody");
            if (made.status === Component.Ready) {
                engine = made;
            } else {
                console.warn("The page engine didn't load:", made.errorString());
            }
        }
    }

    readonly property real contentHeight: viaPage ? page?.contentHeight ?? 0 : plain.contentHeight
    readonly property string hoveredLink: page ? page.hoveredLink : plain.hoveredLink
    readonly property string hoveredLinkText: page ? page.hoveredLinkText : plain.hoveredLinkText
    readonly property int findCount: page ? page.findRects.length : plain.findCount
    readonly property bool hasSelection: page ? page.selectedText.length > 0 : plain.hasSelection
    readonly property real dragScroll: page ? page.dragScroll : plain.dragScroll
    // Where the pictures of the message shown can be had from.
    readonly property QtObject pictureSource: page ? source : plain

    signal linkActivated(string url, string text)
    signal contextRequested(string link, real x, real y)
    // A link to another part of the same message.
    signal jumpRequested(real y)

    function findRect(index: int): rect {
        if (!page) {
            return plain.findRect(index);
        }
        const r = page.findRects[index];
        return r ? Qt.rect(r[0] * page.zoom, r[1] * page.zoom, r[2] * page.zoom, r[3] * page.zoom) : Qt.rect(0, 0, 0, 0);
    }
    function selectedText(): string {
        return page ? page.selectedText : plain.selectedText();
    }
    function copy(): void {
        page ? page.copy() : plain.copy();
    }
    function selectAll(): void {
        page ? page.selectAll() : plain.selectAll();
    }
    function clearSelection(): void {
        page ? page.clearSelection() : plain.clearSelection();
    }
    function printMessage(): bool {
        return page ? source.print() : plain.print();
    }

    HtmlView {
        id: plain
        anchors.fill: parent
        visible: !body.viaPage
        focus: !body.viaPage
        html: body.viaPage ? "" : body.html
        message: body.message
        allowRemote: body.allowRemote
        paper: body.paper
        darken: body.darken
        surfaceColor: body.surfaceColor
        textColor: body.textColor
        linkColor: body.linkColor
        quoteColor: body.quoteColor
        selectionColor: body.selectionColor
        fontSize: body.fontSize
        contentY: body.contentY
        findText: body.findText
        findCurrent: body.findCurrent
        findColor: body.findColor
        findCurrentColor: body.findCurrentColor
        findCurrentInk: body.findCurrentInk
        onLinkActivated: (url, text) => body.linkActivated(url, text)
        onContextRequested: (link, x, y) => body.contextRequested(link, x, y)
    }

    MailPage {
        id: source
        html: body.viaPage ? body.html : ""
        message: body.message
        allowRemote: body.allowRemote
        designed: body.paper || body.darken
        textColor: body.textColor
        linkColor: body.linkColor
        quoteColor: body.quoteColor
    }

    Loader {
        id: web
        active: body.viaPage
        sourceComponent: body.engine
        focus: body.page !== null
        onLoaded: {
            item.backgroundColor = Qt.binding(() => body.paper ? "#ffffff" : "transparent");
            item.darkSurface = Qt.binding(() => body.darken ? body.surfaceColor : "transparent");
            for (const name of ["selectionColor", "findColor", "findCurrentColor", "findCurrentInk", "findText", "findCurrent", "contentY", "width", "height"]) {
                item[name] = Qt.binding(() => body[name]);
            }
            item.textScale = Qt.binding(() => body.fontSize / 14.5);
            item.leftMargin = Qt.binding(() => Math.max(0, body.x));
            item.rightMargin = Qt.binding(() => Math.max(0, (body.parent?.width ?? 0) - body.x - body.width));
            item.page = source;
        }
    }
    Connections {
        target: web.item
        function onLinkActivated(url, text) {
            body.linkActivated(url, text);
        }
        function onContextRequested(link, text, x, y) {
            body.contextRequested(link, x, y);
        }
        function onJumpRequested(y) {
            body.jumpRequested(y);
        }
        function onBrokenChanged() {
            body.broken = true;
        }
    }
}
