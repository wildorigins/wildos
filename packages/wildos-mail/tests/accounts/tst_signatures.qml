import QtQuick
import QtTest
import WildOS.Mail

// Writing and signatures in a small window: nothing lies over anything
// else, and the first signature made opens with its name.
TestCase {
    name: "signatures"
    when: windowShown
    width: 1100
    height: 700
    visible: true

    SettingsPage {
        id: page
        width: 818
        height: parent.height
        section: "writing"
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
    function apart(a, b) {
        const p = a.mapToItem(page, 0, 0);
        const q = b.mapToItem(page, 0, 0);
        return p.x + a.width <= q.x || q.x + b.width <= p.x || p.y + a.height <= q.y || q.y + b.height <= p.y;
    }

    function test_fits_data() {
        return [{ tag: "small", w: 640 }, { tag: "reported", w: 818 }, { tag: "wide", w: 1080 }];
    }
    function test_fits(data) {
        page.width = data.w;
        wait(200);
        const button = find(page, i => i.text === "New signature" && i.clicked !== undefined);
        const name = find(page, i => i.text === "Name" && i.truncated !== undefined);
        verify(button && name);
        verify(button.width >= button.implicitWidth);
        verify(apart(button, name));
    }
    function test_nameOfTheFirst() {
        compare(MailEngine.signatures.length, 0);
        find(page, i => i.text === "New signature" && i.clicked !== undefined).clicked();
        compare(MailEngine.signatures.length, 1);
        verify(find(page, i => i.text === MailEngine.signatures[0].name && i.selectAll !== undefined) !== null);
    }
}
