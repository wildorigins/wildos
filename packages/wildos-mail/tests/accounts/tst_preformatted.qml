import QtQuick
import QtTest
import WildOS.Mail

// A long command in a code block can be read and copied whole, and choosing
// text can start in the margin beside it. The message is made up like the
// ones GitHub sends.
TestCase {
    id: test
    name: "preformatted"
    when: windowShown
    width: 700
    height: 520
    visible: true

    readonly property string command: "gdbus call --session --dest org.freedesktop.Notifications --object-path /org/freedesktop/Notifications --method org.freedesktop.Notifications.CloseNotification 42"
    readonly property string key: "ssh-ed25519 " + "AAAAC3NzaC1lZDI1NTE5".repeat(12)
    readonly property string code: "if true; then\n\techo  \"two  spaces\"\n\n    exit 0\nfi"
    readonly property string words: "Thanks for the log. This paragraph is long enough to be laid out over several lines here, as most paragraphs in a message are, and none of those line ends are its own."

    Rectangle {
        id: page
        anchors.fill: parent
        color: "#ffffff"
        HtmlView {
            id: view
            x: 60
            y: 20
            width: test.width - 120
            height: test.height - 40
            paper: true
            html: "<html><body><p>" + test.words + "</p><p>One<br>Two</p><div class=\"snippet\"><pre class=\"notranslate\"><code class=\"notranslate\">"
                + test.command + "\n</code></pre></div><pre style=\"white-space: pre\"><span>" + test.key + "</span></pre><pre>"
                + test.code.replace(/"/g, "&quot;") + "</pre><table width=\"300\"><tr><td>Left</td><td>Right</td></tr></table></body></html>"
        }
    }

    Rectangle {
        anchors.fill: pane
        visible: pane.visible
        color: MailStyle.paneSolid
    }
    ReadingPane {
        id: pane
        anchors.fill: parent
        visible: false
    }

    function find(item, test) {
        if (test(item)) {
            return item;
        }
        for (const c of item.children) {
            const f = find(c, test);
            if (f) {
                return f;
            }
        }
        return null;
    }
    function picture(name, of) {
        let done = false;
        verify((of || page).grabToImage(r => { r.saveToFile("/out/" + name + ".png"); done = true; }));
        tryVerify(() => done);
    }
    // Drags over the whole page, from its left margin to its right one.
    function drag(x1, y1, x2, y2) {
        view.clearSelection();
        mousePress(page, x1, y1);
        mouseMove(page, (x1 + x2) / 2, (y1 + y2) / 2);
        mouseMove(page, x2, y2);
        mouseRelease(page, x2, y2);
        return view.selectedText();
    }
    // Where in the page a word is.
    function place(text) {
        view.findText = text;
        tryVerify(() => view.findCount > 0);
        const r = view.findRect(0);
        view.findText = "";
        return Qt.rect(r.x + view.x, r.y + view.y, r.width, r.height);
    }

    function test_1fits() {
        tryVerify(() => view.contentHeight > 0);
        picture("preformatted");
        verify(view.contentWidth <= view.width, view.contentWidth + " in " + view.width);
    }
    function test_2copy() {
        view.selectAll();
        const all = view.selectedText();
        picture("preformatted-all");
        verify(all.indexOf(test.command) >= 0, all);
        verify(all.indexOf(test.key) >= 0, all);
        verify(all.indexOf(test.code) >= 0, all);
        verify(all.indexOf(test.words) >= 0, all);
        verify(all.indexOf("One\nTwo") >= 0, all);
        verify(all.indexOf("Left Right") >= 0, all);
        verify(all.indexOf("\uf8f0") < 0);
    }
    function test_3margins() {
        const first = place("gdbus");
        const last = place("42");
        const y1 = first.y + first.height / 2;
        const y2 = last.y + last.height / 2;
        verify(y2 > y1);
        compare(drag(5, y1, test.width - 5, y2), test.command);
        picture("preformatted-margins");
        compare(drag(test.width - 5, y2, 5, y1), test.command);
        // One line of an ordinary paragraph.
        const top = place("Thanks");
        const line = drag(5, top.y + top.height / 2, test.width - 5, top.y + top.height / 2);
        verify(line.startsWith("Thanks for the log.") && line.length > 40 && test.words.startsWith(line), line);
    }
    function test_4clicks() {
        view.clearSelection();
        const at = place("gdbus");
        mouseDoubleClickSequence(page, at.x + 10, at.y + at.height / 2);
        compare(view.selectedText(), "gdbus");
        mouseClick(page, at.x + 10, at.y + at.height / 2);
        compare(view.selectedText(), test.command);
    }
    // Only what is beside the message counts as its margin.
    function test_5edges() {
        verify(view.contains(Qt.point(-59, 5)));
        verify(view.contains(Qt.point(view.width + 59, 5)));
        verify(!view.contains(Qt.point(view.width + 61, 5)));
        verify(!view.contains(Qt.point(-59, -1)));
    }
    // The same from the edges of the real reading pane, clear of its text.
    function test_6pane() {
        page.visible = false;
        pane.visible = true;
        MailEngine.saveAccount({
            email: "me@good.test", user: "me@good.test", provider: "other", fullName: "Me", name: "Post",
            imapHost: "imap.good.test", imapPort: 993, imapSecurity: "ssl",
            smtpHost: "smtp.good.test", smtpPort: 465, smtpSecurity: "ssl"
        }, "right");
        tryVerify(() => MailEngine.messages.count >= 4, 15000);
        pane.messageKey = MailEngine.messages.keyAt(0);
        tryVerify(() => pane.view.ready && pane.view.subject === "A command", 15000);
        wait(500);
        const body = find(pane, i => i.selectedText !== undefined && i.visible && i.contentHeight > 0);
        verify(body !== null);
        const place = words => {
            body.findText = words;
            tryCompare(body, "findCount", 1);
            const at = body.mapToItem(pane, 0, body.findRect(0).y + 5);
            body.findText = "";
            tryCompare(body, "findCount", 0);
            return at;
        };
        const first = place("gdbus");
        const last = place("CloseNotification 42");
        verify(first.x > 10);
        mousePress(pane, 4, first.y);
        mouseMove(pane, 200, first.y + 5);
        mouseMove(pane, pane.width - 20, last.y);
        mouseRelease(pane, pane.width - 20, last.y);
        tryVerify(() => body.hasSelection);
        wait(150);
        compare(body.selectedText().trim(), test.command);
        picture("preformatted-pane", pane.parent);
        mousePress(pane, pane.width - 20, last.y);
        mouseMove(pane, 200, first.y + 5);
        mouseMove(pane, 4, first.y);
        mouseRelease(pane, 4, first.y);
        tryVerify(() => body.hasSelection);
        wait(150);
        compare(body.selectedText().trim(), test.command);
    }
}
