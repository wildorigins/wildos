import QtQuick
import QtTest
import WildOS.Mail
import WildOS.MailWeb

// Formatted mail, which the browser engine draws: laid out as its sender
// made it, with nothing of the message's own running and nothing fetched,
// and chosen, searched, scrolled and followed like the rest of Mail.
TestCase {
    id: test
    name: "page"
    when: windowShown
    width: 760
    height: 600
    visible: true

    readonly property string rows: Array.from({ length: 220 }, (x, i) => `<tr><td bgcolor="#ffffff" style="height:40px;padding:0 20px">Row number ${i + 1}</td></tr>`).join("")
    readonly property string letter: `<html><head><title>No</title><style>.hide{display:none}@media (prefers-color-scheme: dark){td{background:#000;color:#fff}}</style></head>
        <body bgcolor="#eeeeee" onload="document.body.innerHTML='ran'"><script>document.title='ran'</scr` + `ipt>
        <table width="600" align="center" id="t"><tr><td bgcolor="#ffffff"><h1 style="margin:0">Caf\u00e9 news</h1>
        <p>Read the <a href="https://example.test/offer?a=1&amp;b=2">whole <b>story</b></a> or go to the <a href="#end">end</a>.</p>
        <p class="hide">Secret caf\u00e9</p><p>The <b>ca</b>fe is open.</p></td></tr>${rows}
        <tr><td><a name="end"></a>The last line</td></tr></table></body></html>`

    Rectangle {
        id: page
        anchors.fill: parent
        color: "#ffffff"
        Flickable {
            id: flick
            anchors.fill: parent
            contentWidth: width
            contentHeight: view.contentHeight + 100
            MessageBody {
                id: view
                readonly property real bodyTop: 60
                readonly property real shownTop: Math.min(Math.max(bodyTop, flick.contentY), bodyTop + contentHeight)
                y: shownTop
                width: flick.width
                height: Math.max(0, Math.min(bodyTop + contentHeight, flick.contentY + flick.height) - shownTop)
                contentY: Math.max(0, flick.contentY - bodyTop)
                paper: true
                findColor: "#ffe08a"
                findCurrentColor: "#ff8800"
                findCurrentInk: "#000000"
                selectionColor: "#8fb4ff"
                onJumpRequested: y => test.jumped = y
            }
            Timer {
                interval: 16
                repeat: true
                running: view.dragScroll !== 0
                onTriggered: flick.contentY = Math.max(0, Math.min(flick.contentHeight - flick.height, flick.contentY + view.dragScroll))
            }
        }
    }
    property real jumped: -1
    SignalSpy {
        id: links
        target: view
        signalName: "linkActivated"
    }
    SignalSpy {
        id: menus
        target: view
        signalName: "contextRequested"
    }

    function show(html) {
        view.html = html;
        tryVerify(() => view.page?.ready ?? false, 20000);
        wait(150);
    }
    function picture(name) {
        let done = false;
        verify(page.grabToImage(r => { r.saveToFile("/out/page-" + name + ".png"); done = true; }));
        tryVerify(() => done);
    }
    function pixel(x, y) {
        const shot = grabImage(page);
        return shot.pixel(x, y);
    }
    // The page's own view of itself.
    function ask(code, kind) {
        let answer;
        const hear = (said, values) => {
            if (said === kind) {
                answer = values[0];
            }
        };
        view.page.said.connect(hear);
        view.page.run(code);
        tryVerify(() => answer !== undefined);
        view.page.said.disconnect(hear);
        return answer;
    }

    function init() {
        flick.contentY = 0;
        view.findText = "";
        view.darken = false;
        view.paper = true;
        show(letter);
    }

    function test_1layout() {
        verify(view.contentHeight > 220 * 40);
        compare(view.page.fit, 1);
        picture("top");
        // The sender's dark design isn't used on a light sheet.
        compare(pixel(120, 300).toString(), "#ffffff");
        compare(pixel(20, 300).toString(), "#eeeeee");
        // Nothing of the message's own ran.
        compare(ask("find('whole story')", "found").length, 1);
        compare(ask("find('ran')", "found").length, 0);
    }
    function test_2wide() {
        show("<html><body><table width=\"1500\"><tr><td bgcolor=\"#00ff00\" width=\"750\">Left</td><td bgcolor=\"#ff0000\">Right</td></tr></table></body></html>");
        tryVerify(() => view.page.fit < 0.55);
        wait(150);
        picture("wide");
        verify(pixel(700, 66).r > 0.9);
        show(letter);
        compare(view.page.fit, 1);
    }
    function test_3dark() {
        view.paper = false;
        view.darken = true;
        view.surfaceColor = "#21232a";
        wait(50);
        tryVerify(() => view.page.ready);
        wait(150);
        picture("dark");
        verify(pixel(120, 300).hslLightness < 0.2);
        // The sun and moon above a message, with the page staying where it is.
        view.darken = false;
        view.paper = true;
        tryVerify(() => pixel(120, 300).toString() === "#ffffff", 5000);
        view.darken = true;
        view.paper = false;
        tryVerify(() => pixel(120, 300).hslLightness < 0.2, 5000);
    }
    function test_4find() {
        view.findText = "CAFE";
        tryCompare(view, "findCount", 2);
        view.findCurrent = 1;
        verify(view.findRect(1).y > view.findRect(0).y);
        verify(view.findRect(0).width > 20);
        wait(100);
        picture("find");
        view.findText = "row number 220";
        tryCompare(view, "findCount", 1);
        verify(view.findRect(0).y > 8000);
        view.findText = "";
        tryCompare(view, "findCount", 0);
    }
    function test_5scroll() {
        // A long message: the page draws part of it and moves along.
        verify(view.contentHeight > view.page.drawnHeight);
        for (const y of [500, 2000, 3500, 5200, view.contentHeight - 560, 4000, 0]) {
            flick.contentY = y;
            tryVerify(() => !view.page.moving, 3000);
            wait(120);
            verify(view.page.drawnTop <= view.contentY + 1, `${y}: ${view.page.drawnTop} ${view.contentY}`);
            verify(view.page.drawnTop + view.page.drawnHeight >= view.contentY + view.height - 1);
            // What is drawn is the part of the message that belongs there.
            let row = ask(`at(300, ${view.contentY + 300 - view.page.drawnTop})`, "at");
            if (row.length > 20) {
                // Between two rows.
                row = ask(`at(300, ${view.contentY + 306 - view.page.drawnTop})`, "at");
            }
            view.findText = row;
            tryVerify(() => view.findCount > 0, 2000, row);
            const place = view.findRect(0);
            verify(Math.abs(place.y - view.contentY - 300) < 45, `${y}: ${row} at ${place.y - view.contentY}`);
            picture("scroll-" + Math.round(y));
            view.findText = "";
            wait(50);
        }
    }
    function test_6wheel() {
        mouseWheel(page, 300, 300, 0, -240);
        tryVerify(() => flick.contentY > 20);
    }
    function test_7links() {
        view.findText = "whole story";
        tryCompare(view, "findCount", 1);
        const r = view.findRect(0);
        view.findText = "";
        const x = r.x + r.width / 2;
        const y = 60 + r.y + r.height / 2;
        mouseMove(page, x, y);
        mouseMove(page, x + 1, y);
        tryCompare(view, "hoveredLink", "https://example.test/offer?a=1&b=2");
        compare(view.hoveredLinkText, "whole story");
        links.clear();
        mouseClick(page, x, y);
        tryCompare(links, "count", 1);
        compare(links.signalArguments[0][0], "https://example.test/offer?a=1&b=2");
        menus.clear();
        mouseClick(page, x, y, Qt.RightButton);
        tryCompare(menus, "count", 1);
        verify(Math.abs(menus.signalArguments[0][1] - x) < 2);
        verify(Math.abs(menus.signalArguments[0][2] + 60 - y) < 2);
        // Still the same page.
        compare(view.page.ready, true);
        view.findText = " end.";
        wait(50);
        view.findText = "to the end";
        tryCompare(view, "findCount", 1);
        const e = view.findRect(0);
        mouseClick(page, e.x + e.width - 8, 60 + e.y + e.height / 2);
        tryVerify(() => test.jumped > 8000);
    }
    function test_8choose() {
        mousePress(page, 110, 75);
        mouseMove(page, 200, 120);
        mouseMove(page, 420, 130);
        mouseRelease(page, 420, 130);
        tryVerify(() => view.hasSelection);
        verify(view.selectedText().indexOf("news") >= 0, view.selectedText());
        compare(flick.contentY, 0);
        keySequence(StandardKey.Copy);
        wait(50);
        view.clearSelection();
        tryVerify(() => !view.hasSelection);
        keySequence(StandardKey.SelectAll);
        tryVerify(() => view.selectedText().indexOf("The last line") > 0);
        verify(view.selectedText().indexOf("Secret") < 0);
        view.clearSelection();
        tryVerify(() => !view.hasSelection);
        // Past the bottom the message follows.
        mousePress(page, 120, 300);
        mouseMove(page, 130, 400);
        mouseMove(page, 130, 598);
        tryVerify(() => flick.contentY > 300, 5000);
        mouseRelease(page, 130, 598);
        tryCompare(view, "dragScroll", 0);
        verify(view.selectedText().split("Row number").length > 12, view.selectedText().length);
    }
    // Gone while the page still has things to say.
    Component {
        id: brief
        MessageBody {
            width: 400
            height: 300
            html: test.letter
            findText: "row"
        }
    }
    function test_9gone() {
        for (const after of [0, 20, 60, 100, 140, 200, 300]) {
            const one = brief.createObject(page);
            wait(after);
            one.findText = "number";
            one.findCurrent = 2;
            one.selectAll();
            one.destroy();
            wait(30);
        }
        wait(300);
    }
    function test_9plain() {
        view.html = "<div class=\"plain\">Only words<br></div>";
        compare(view.page, null);
        tryVerify(() => view.contentHeight > 10 && view.contentHeight < 60);
        compare(view.formatted, false);
    }

    // Pictures of the web come through Mail, and only when asked for.
    readonly property string web: "http://127.0.0.1:8791"
    readonly property string pictures: `<html><head><link rel="stylesheet" href="${web}/style.css"><style>@import "${web}/import.css";@font-face{font-family:x;src:url(${web}/font.woff)}p{font-family:x}</style></head>
        <body style="margin:0;background:url(${web}/back.png)"><img src="${web}/red.png" width="200" height="100"><br>
        <img src="data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNk+M/wHwAEBgIApD5fRAAAAABJRU5ErkJggg==" width="200" height="100">
        <p>Words</p><iframe src="${web}/frame.html"></iframe><object data="${web}/object.html"></object>
        <video src="${web}/video.mp4" autoplay></video><form action="${web}/form"><button>Go</button></form></body></html>`
    property int seen: 0
    function asked() {
        const x = new XMLHttpRequest();
        x.open("GET", "file:///tmp/asked", false);
        x.send();
        const all = x.responseText.split("\n").filter(l => l.length > 0);
        const since = all.slice(seen);
        seen = all.length;
        return since.sort();
    }
    function test_apictures() {
        asked();
        view.allowRemote = false;
        show(pictures);
        wait(500);
        picture("nopictures");
        compare(asked().join(), "");
        view.allowRemote = true;
        wait(50);
        tryVerify(() => view.page.ready);
        wait(700);
        picture("pictures");
        verify(pixel(100, 110).r > 0.9 && pixel(100, 110).g < 0.1);
        compare(asked().join(), "/back.png,/red.png");
        view.allowRemote = false;
    }
    // For paper the message is laid out afresh, on white and with no end of
    // the window in it.
    property var pdf: null
    MailPage {
        id: paper
        html: test.letter
    }
    QtObject {
        id: printer
        readonly property url address: paper.address
        readonly property url paperAddress: paper.paperAddress
        signal plateWanted(string address)
        signal pdfWanted(int size, bool landscape)
        function takePdf(made) {
            test.pdf = made;
        }
    }
    function test_bprint() {
        const sheet = view.engine.createObject(page, { page: printer, width: 400, visible: false });
        MailWeb.attach(paper, paper.address.toString().split("/")[2]);
        printer.pdfWanted(0, false);
        tryVerify(() => test.pdf !== null, 15000);
        verify(test.pdf.byteLength > 5000);
        verify(FileTest.keep("/out/page.pdf", test.pdf));
        test.pdf = null;
        printer.pdfWanted(8, true);
        tryVerify(() => test.pdf !== null, 15000);
        verify(FileTest.keep("/out/page-a5.pdf", test.pdf));
        sheet.destroy();
    }
}
