#include "netshared.h"

#include <QTest>

// Which networks count as still on Mullvad's closed DNS servers (#538).
class NetSharedTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void mullvadOnly_data()
    {
        QTest::addColumn<QStringList>("servers");
        QTest::addColumn<bool>("moves");
        QTest::newRow("none") << QStringList() << false;
        QTest::newRow("picked in Settings") << QStringList{QStringLiteral("194.242.2.2#dns.mullvad.net"), QStringLiteral("2a07:e340::2#dns.mullvad.net")} << true;
        QTest::newRow("typed by hand") << QStringList{QStringLiteral("194.242.2.4")} << true;
        QTest::newRow("another server too") << QStringList{QStringLiteral("194.242.2.2"), QStringLiteral("192.168.1.1")} << false;
        QTest::newRow("Quad9") << QStringList{QStringLiteral("9.9.9.9#dns.quad9.net")} << false;
    }
    void mullvadOnly()
    {
        QFETCH(QStringList, servers);
        QFETCH(bool, moves);
        QCOMPARE(NetShared::onlyMullvadDns(servers), moves);
    }
    void openKey()
    {
        const QString file = QStringLiteral("client\nauth-user-pass\n<key>\n%1\nMIIE\n-----END PRIVATE KEY-----\n</key>\n");
        QVERIFY(NetShared::openKey(file.arg(QStringLiteral("-----BEGIN PRIVATE KEY-----"))));
        QVERIFY(!NetShared::openKey(file.arg(QStringLiteral("-----BEGIN ENCRYPTED PRIVATE KEY-----"))));
        QVERIFY(!NetShared::openKey(file.arg(QStringLiteral("-----BEGIN RSA PRIVATE KEY-----\nProc-Type: 4,ENCRYPTED"))));
        QVERIFY(!NetShared::openKey(QStringLiteral("client\nkey client.key\n")));
    }
    void vpnPasswords()
    {
        const auto profile = [](const QString &service, const QMap<QString, QString> &data) {
            return NetShared::Profile{{QStringLiteral("vpn"),
                                       {{QStringLiteral("service-type"), service}, {QStringLiteral("data"), QVariant::fromValue(data)}}}};
        };
        const QString openvpn = QStringLiteral("org.freedesktop.NetworkManager.openvpn");
        const QString flags = QStringLiteral("password-flags");
        QCOMPARE(NetShared::forgottenPasswords(profile(openvpn, {{flags, QStringLiteral("1")}})), QStringList{flags});
        QVERIFY(NetShared::forgottenPasswords(profile(openvpn, {{flags, QStringLiteral("2")}})).isEmpty());
        QVERIFY(NetShared::forgottenPasswords(profile(openvpn, {})).isEmpty());
        QVERIFY(NetShared::forgottenPasswords(profile(QStringLiteral("org.example.other"), {{flags, QStringLiteral("1")}})).isEmpty());
    }
    void startsItself()
    {
        QVERIFY(NetShared::startsItself({}));
        QVERIFY(!NetShared::startsItself({{QStringLiteral("connection"), {{QStringLiteral("autoconnect"), false}}}}));
    }
    // Never plain text on a network Wild OS looks after, and never a change
    // to one the person set themselves.
    void dnsPlan_data()
    {
        QTest::addColumn<QString>("mode");
        QTest::addColumn<QString>("note");
        QTest::addColumn<QString>("now");
        QTest::addColumn<int>("tls");
        QTest::addColumn<bool>("ignoreAuto");
        QTest::addColumn<QString>("target");
        QTest::addColumn<QString>("after");
        const auto row = [](const char *name, const char *mode, const char *note, const char *now, int tls, bool ignoreAuto, const char *target, const char *after) {
            QTest::newRow(name) << QString::fromLatin1(mode) << QString::fromLatin1(note) << QString::fromLatin1(now) << tls << ignoreAuto
                                << QString::fromLatin1(target) << QString::fromLatin1(after);
        };
        row("old default", "on", "", "quad9", 1, false, "quad9", "default:quad9");
        row("old default, other provider", "on", "", "cloudflare", 1, false, "quad9", "default:quad9");
        row("already right", "on", "default:quad9", "quad9", 2, true, "", "default:quad9");
        row("provider changed in Settings", "on", "default:cloudflare", "cloudflare", 2, true, "quad9", "default:quad9");
        row("picked by the person", "on", "", "cloudflare", 2, true, "", "");
        row("AdGuard picked by the person", "on", "", "adguard", 2, true, "", "");
        row("picked by the person since", "on", "default:quad9", "cloudflare", 2, true, "", "");
        row("typed in since", "on", "default:quad9", "custom", 0, true, "", "");
        row("set to Automatic by the person", "on", "", "automatic", -1, false, "", "");
        row("set to Automatic since", "on", "default:quad9", "automatic", -1, false, "", "");
        row("switched off", "off", "default:quad9", "quad9", 2, true, "automatic", "off:quad9");
        row("old default switched off", "off", "", "quad9", 1, false, "automatic", "off:quad9");
        row("stays off", "off", "off:quad9", "automatic", -1, false, "", "off:quad9");
        row("picked by the person, switched off", "off", "", "quad9", 2, true, "", "");
        row("switched on again", "on", "off:quad9", "automatic", -1, false, "quad9", "default:quad9");
        row("off before the update, on again", "on", "default", "automatic", -1, false, "quad9", "default:quad9");
        row("Maximum before the update", "strict", "default", "quad9", 2, true, "", "default:quad9");
        row("Maximum takes Automatic too", "strict", "", "automatic", -1, false, "quad9", "automatic:quad9");
        row("back from Maximum", "on", "automatic:quad9", "quad9", 2, true, "automatic", "");
        row("back from Maximum, old note", "on", "automatic", "quad9", 2, true, "automatic", "");
        row("Maximum leaves typed servers", "strict", "", "custom", 2, true, "", "");
    }
    void dnsPlan()
    {
        QFETCH(QString, mode);
        QFETCH(QString, note);
        QFETCH(QString, now);
        QFETCH(int, tls);
        QFETCH(bool, ignoreAuto);
        const NetShared::DnsPlan plan = NetShared::dnsPlan(mode, QStringLiteral("quad9"), note, now, tls, ignoreAuto);
        QTEST(plan.target, "target");
        QTEST(plan.note, "after");
        // Going through it again changes nothing more.
        const QString then = plan.target.isEmpty() ? now : plan.target;
        const bool automatic = then == QLatin1String("automatic");
        const NetShared::DnsPlan again = NetShared::dnsPlan(mode, QStringLiteral("quad9"), plan.note, then, plan.target.isEmpty() ? tls : automatic ? -1 : 2,
                                                            plan.target.isEmpty() ? ignoreAuto : !automatic);
        QCOMPARE(again.target, QString());
        QCOMPARE(again.note, plan.note);
    }
    void providersAreEncryptedOnly()
    {
        const QStringList args = NetShared::dnsModifyArgs(QStringLiteral("quad9"), {}, true, true);
        QCOMPARE(args.value(args.indexOf(QStringLiteral("connection.dns-over-tls")) + 1), QStringLiteral("yes"));
        QCOMPARE(args.value(args.indexOf(QStringLiteral("ipv4.ignore-auto-dns")) + 1), QStringLiteral("yes"));
        QCOMPARE(args.value(args.indexOf(QStringLiteral("ipv6.ignore-auto-dns")) + 1), QStringLiteral("yes"));
    }
    void lostNotes()
    {
        const auto lost = [](const char *mode, const char *wanted, const char *now, int tls, bool ignoreAuto) {
            return NetShared::lostNote(QString::fromLatin1(mode), QString::fromLatin1(wanted), QString::fromLatin1(now), tls, ignoreAuto);
        };
        QCOMPARE(lost("on", "quad9", "quad9", 2, true), QStringLiteral("default:quad9"));
        // Another provider was chosen after the note was lost, and did nothing.
        QCOMPARE(lost("on", "adguard", "quad9", 2, true), QStringLiteral("default:quad9"));
        QCOMPARE(NetShared::dnsPlan(QStringLiteral("on"), QStringLiteral("adguard"), lost("on", "adguard", "quad9", 2, true), QStringLiteral("quad9"), 2, true).target,
                 QStringLiteral("adguard"));
        // The person's own choices stay theirs.
        QCOMPARE(lost("on", "quad9", "cloudflare", 2, true), QString());
        QCOMPARE(lost("on", "quad9", "custom", 2, true), QString());
        QCOMPARE(lost("on", "quad9", "automatic", -1, false), QString());
        QCOMPARE(lost("off", "quad9", "quad9", 2, true), QString());
    }

    void mullvadIsNoLongerOffered()
    {
        QVERIFY(!NetShared::provider(QStringLiteral("mullvad")));
        QVERIFY(NetShared::provider(QStringLiteral("quad9")));
        QVERIFY(NetShared::provider(QStringLiteral("adguard")));
    }
};

QTEST_GUILESS_MAIN(NetSharedTest)
#include "netshared_test.moc"
