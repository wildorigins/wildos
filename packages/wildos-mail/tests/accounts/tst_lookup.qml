import QtQuick
import QtTest
import WildOS.Mail

TestCase {
    name: "lookup"
    property var answer: null
    AutoConfig {
        id: config
        onFound: (settings, guessed) => answer = { settings: settings, guessed: guessed }
    }
    // A domain nothing is known about, mail server record included, ends in
    // a guess the person can correct.
    function test_unknownDomain() {
        config.lookup("me@nowhere.test");
        verify(config.busy);
        tryVerify(() => answer !== null, 40000);
        verify(!config.busy);
        verify(answer.guessed);
        compare(answer.settings.imapHost, "imap.nowhere.test");
    }
}
