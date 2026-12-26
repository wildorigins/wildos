import QtQuick
import QtTest
import WildOS.Mail

// Going to another folder and back: nothing stays selected behind the list,
// so a click opens the message and Delete never reaches one off the screen.
TestCase {
    name: "folders"
    when: windowShown
    width: 420
    height: 700
    visible: true

    MessageList {
        id: messages
        anchors.fill: parent
        keysEnabled: true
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
    function topRow() {
        const key = MailEngine.messages.keyAt(0);
        let row = null;
        tryVerify(() => (row = find(messages, i => i.isSelected !== undefined && i.key === key && i.visible)) !== null);
        return row;
    }
    function away() {
        MailEngine.openFolder(MailEngine.accounts[0].id, "Sent");
        tryCompare(MailEngine.messages, "count", 0);
        wait(500);
    }
    function back() {
        MailEngine.openFolder(MailEngine.accounts[0].id, "INBOX");
        tryCompare(MailEngine.messages, "count", 3, 30000);
        wait(500);
    }

    // Each starts in the Inbox, whatever the one before left.
    function init() {
        if (MailEngine.accounts.length > 0) {
            back();
        }
    }
    function test_1account() {
        MailEngine.saveAccount({
            email: "me@good.test", user: "me@good.test", provider: "other", fullName: "Me", name: "Post",
            imapHost: "imap.good.test", imapPort: 993, imapSecurity: "ssl",
            smtpHost: "smtp.good.test", smtpPort: 465, smtpSecurity: "ssl"
        }, "right");
        tryCompare(MailEngine.messages, "count", 3, 30000);
        wait(2000);
    }
    function test_2opensWithOneClick() {
        const key = MailEngine.messages.keyAt(0);
        mouseClick(topRow(), 200, 20);
        compare(MailEngine.selected, key);
        away();
        compare(MailEngine.selected, "");
        compare(MailEngine.selection.length, 0);
        back();
        verify(!topRow().isSelected);
        mouseClick(topRow(), 200, 20);
        compare(MailEngine.selected, key);
        verify(topRow().isSelected);
    }
    function test_3deleteStaysInTheFolder() {
        mouseClick(topRow(), 200, 20);
        away();
        keyClick(Qt.Key_Delete);
        wait(1500);
        back();
        compare(MailEngine.messages.count, 3);
    }
}
