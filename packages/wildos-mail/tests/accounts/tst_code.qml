import QtQuick
import QtTest
import WildOS.Mail

// Copy code, in a new message's notification (desktop.py presses it) and
// above the message itself.
TestCase {
    id: test
    name: "code"
    when: windowShown
    width: 900
    height: 700
    visible: true

    Rectangle {
        anchors.fill: parent
        color: "#202124"
    }
    ReadingPane {
        id: reading
        anchors.fill: parent
        visible: false
    }
    function find(item, wanted) {
        if (wanted(item)) {
            return item;
        }
        for (const c of item.children) {
            const f = find(c, wanted);
            if (f) {
                return f;
            }
        }
        return null;
    }
    function shown(words) {
        return find(test, i => i.visible && i.text === words && i.width > 0);
    }
    function open(subject) {
        const list = MailEngine.messages;
        for (let i = 0; i < list.count; i++) {
            if (MailEngine.messageInfo(list.keyAt(i)).subject === subject) {
                reading.messageKey = list.keyAt(i);
                return;
            }
        }
        fail("no message " + subject);
    }

    function test_1arrive() {
        Notifier.enabled = true;
        MailEngine.saveAccount({
            email: "me@good.test", user: "me@good.test", provider: "other", fullName: "Me", name: "Post",
            imapHost: "imap.good.test", imapPort: 993, imapSecurity: "ssl",
            smtpHost: "smtp.good.test", smtpPort: 465, smtpSecurity: "ssl"
        }, "right");
        tryVerify(() => MailEngine.messages.count >= 3, 20000);
        wait(3000);
        for (const name of ["short", "deep", "lunch"]) {
            console.log("POST " + name);
            wait(1500);
            MailEngine.refresh();
            wait(4000);
        }
        tryVerify(() => MailEngine.messages.count >= 6, 30000);
        wait(6000);
    }
    function test_2reading() {
        reading.visible = true;
        open("Finish signing in");
        tryVerify(() => shown("90417362") !== null, 15000);
        grabImage(test).save("/out/code.png");
        mouseClick(shown("Copy code"));
        wait(500);
        open("Lunch");
        tryVerify(() => shown("Copy code") === null, 15000);
    }
}
