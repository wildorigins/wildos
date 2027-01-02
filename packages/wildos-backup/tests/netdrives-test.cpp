#include "netdrives.h"

#include <QTcpServer>
#include <QTest>

class NetDrivesTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void readsTheMounts()
    {
        const auto mounts = NetDrives::parse(
            "36 28 0:31 / / rw,relatime shared:1 - btrfs /dev/nvme0n1p3 rw,subvol=/@\n"
            "90 36 0:60 / /home/alex/Network/My\\040Films\\040(nas) rw,nosuid shared:9 - cifs //NAS/Media/My\\040Films rw,vers=3.1.1\n"
            "91 36 0:61 / /mnt/nas ro,relatime shared:10 - nfs4 nas.local:/volume1/Backups rw,vers=4.2\n"
            "93 36 0:63 / /home/alex/pi rw - fuse.sshfs pi:/ rw\n"
            "a line that isn't one\n");
        QCOMPARE(mounts.size(), 3);
        QCOMPARE(mounts[0].point, QStringLiteral("/home/alex/Network/My Films (nas)"));
        QCOMPARE(mounts[0].id(), QStringLiteral("net://nas/media/my films"));
        QCOMPARE(mounts[0].name(), QStringLiteral("My Films"));
        QVERIFY(!mounts[0].readOnly && mounts[0].shares());
        QCOMPARE(mounts[1].id(), QStringLiteral("net:nas.local:/volume1/Backups"));
        QCOMPARE(mounts[1].name(), QStringLiteral("Backups"));
        QVERIFY(mounts[1].readOnly);
        QVERIFY(!mounts[2].shares());
        QVERIFY(NetDrives::isId(mounts[0].id()));
        QVERIFY(!NetDrives::isId(QStringLiteral("1234-ABCD")));
    }

    void aServerThatIsGoneDoesNotAnswer()
    {
        NetDrives::Mount mount;
        mount.type = QStringLiteral("cifs");
        mount.source = QStringLiteral("//127.0.0.1/media"); // nothing on port 445
        QVERIFY(!NetDrives::answers(mount));
    }
};

QTEST_GUILESS_MAIN(NetDrivesTest)
#include "netdrives-test.moc"
