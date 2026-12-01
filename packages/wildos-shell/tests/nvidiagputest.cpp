#include <QTest>

#include "nvidiagpu.h"

class NvidiaGpuTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void appId_data()
    {
        QTest::addColumn<QByteArray>("cgroup");
        QTest::addColumn<QString>("id");
        const QByteArray slice = "0::/user.slice/user-1000.slice/user@1000.service/app.slice/";
        QTest::newRow("service") << slice + "app-org.kde.dolphin@0a1b2c.service\n" << QStringLiteral("org.kde.dolphin");
        QTest::newRow("service without random") << slice + "app-steam.service" << QStringLiteral("steam");
        QTest::newRow("flatpak scope") << slice + "app-flatpak-com.brave.Browser-4321.scope" << QStringLiteral("flatpak-com.brave.Browser");
        QTest::newRow("escaped dash") << slice + "app-brave\\x2dbrowser@9.service" << QStringLiteral("brave-browser");
        QTest::newRow("background") << slice + "dbus.service" << QString();
        QTest::newRow("session") << QByteArray("0::/user.slice/user-1000.slice/session-2.scope") << QString();
        QTest::newRow("system") << QByteArray("0::/system.slice/wildos-coolerd.service") << QString();
        QTest::newRow("empty") << QByteArray() << QString();
    }

    void appId()
    {
        QFETCH(QByteArray, cgroup);
        QFETCH(QString, id);
        QCOMPARE(NvidiaGpu::appIdFromCgroup(cgroup), id);
    }

    // Where there is no NVIDIA driver the bar must hear so, not wait.
    void noLibrary()
    {
        NvidiaGpu gpu;
        gpu.setLive(true);
        QTRY_VERIFY_WITH_TIMEOUT(gpu.checked(), 5000);
        QVERIFY(!gpu.available());
        gpu.setLive(false);
    }
};

QTEST_GUILESS_MAIN(NvidiaGpuTest)
#include "nvidiagputest.moc"
