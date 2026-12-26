import QtQuick
import QtTest
import WildOS.Mail

// A message in the list stays highlighted, with its quick actions showing,
// wherever on it the pointer is: a label that is cut short takes the pointer
// for its tooltip, and once the row lost its highlight to it.
TestCase {
    name: "hover"
    when: windowShown
    width: 420
    height: 300
    visible: true

    MessageRowItem {
        id: row
        y: 100
        width: parent.width
        index: 0
        key: "one"
        from: "Ann"
        fromAddress: "ann@good.test"
        initials: "A"
        avatar: 1
        subject: "A subject far too long to be shown in full in a list as narrow as this one"
        preview: "The first words of a message, which are far too long to be shown in full as well"
        time: "Yesterday"
        unread: false
        flagged: false
        pinned: false
        attachment: false
        draft: false
        folderName: "Inbox"
        threadCount: 1
        threadLevel: 0
        threadOpen: false
        otherFolder: false
        categories: []
        isSelected: false
        muted: false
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
    // The row's own fill, which carries the highlight.
    readonly property Item fill: find(row, i => i.hoverFill !== undefined)
    function label(start) {
        return find(row, i => i.truncated !== undefined && String(i.text).startsWith(start));
    }
    function over(item) {
        mouseMove(item, item.width / 2 - 1, item.height / 2);
        mouseMove(item, item.width / 2, item.height / 2);
        wait(400);
    }

    function test_hover_data() {
        return [{ tag: "sender", text: "Ann" }, { tag: "subject", text: "A subject" }, { tag: "preview", text: "The first" }, { tag: "time", text: "Yesterday" }];
    }
    function test_hover(data) {
        mouseMove(row, 60, -50);
        tryCompare(row, "hovered", false);
        const target = label(data.text);
        verify(target);
        if (data.tag === "subject" || data.tag === "preview") {
            verify(target.truncated);
        }
        over(target);
        verify(row.hovered);
        verify(Qt.colorEqual(fill.color, fill.hoverFill));
    }
    function test_actions() {
        over(label("Yesterday"));
        const button = find(row, i => i.iconOnly === true && i.visible);
        verify(button);
        over(button);
        verify(row.hovered);
        verify(button.visible);
        verify(Qt.colorEqual(fill.color, fill.hoverFill));
        mouseMove(row, 60, -50);
        tryCompare(row, "hovered", false);
        verify(!button.visible);
    }
}
