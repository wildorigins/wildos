#include "windowspath.h"

#include <QTemporaryDir>
#include <QTest>

// Paths typed as Windows writes them, in a made-up home folder.
class WindowsPathTest : public QObject
{
    Q_OBJECT

    QTemporaryDir m_home;

private Q_SLOTS:
    void initTestCase()
    {
        qputenv("HOME", m_home.path().toLocal8Bit());
        qputenv("XDG_CONFIG_HOME", (m_home.path() + QStringLiteral("/.config")).toLocal8Bit());
        QDir home(m_home.path());
        QVERIFY(home.mkpath(QStringLiteral(".config")));
        QVERIFY(home.mkpath(QStringLiteral("Dokumente/Work")));
        QVERIFY(home.mkpath(QStringLiteral("Projects/New One")));
        QFile dirs(m_home.path() + QStringLiteral("/.config/user-dirs.dirs"));
        QVERIFY(dirs.open(QIODevice::WriteOnly));
        dirs.write("XDG_DOCUMENTS_DIR=\"$HOME/Dokumente\"\n");
        QFile odd(m_home.path() + QStringLiteral("/a\\b"));
        QVERIFY(odd.open(QIODevice::WriteOnly));
    }
    void paths_data()
    {
        QTest::addColumn<QString>("typed");
        QTest::addColumn<QString>("meant");
        const QString home = m_home.path();
        QTest::newRow("this folder") << QStringLiteral("Projects\\New One") << QStringLiteral("Projects/New One");
        QTest::newRow("share") << QStringLiteral("\\\\nas\\Media\\Films") << QStringLiteral("smb://nas/Media/Films");
        QTest::newRow("documents") << QStringLiteral("C:\\Users\\Anna\\Documents\\Work") << home + QStringLiteral("/Dokumente/Work");
        QTest::newRow("other case") << QStringLiteral("c:\\users\\anna\\projects\\new one") << home + QStringLiteral("/Projects/New One");
        QTest::newRow("quoted") << QStringLiteral("\"C:\\Users\\Anna\\Projects\\New One\"") << home + QStringLiteral("/Projects/New One");
        QTest::newRow("home") << QStringLiteral("C:\\Users\\Anna\\") << home;
        QTest::newRow("profile") << QStringLiteral("%USERPROFILE%\\Documents") << home + QStringLiteral("/Dokumente");
        QTest::newRow("drive") << QStringLiteral("C:\\") << QStringLiteral("/");
        QTest::newRow("drive alone") << QStringLiteral("C:") << QStringLiteral("/");
        QTest::newRow("top") << QStringLiteral("\\") << QStringLiteral("/");
        QTest::newRow("usr") << QStringLiteral("C:\\usr\\bin") << QStringLiteral("/usr/bin");
        QTest::newRow("nowhere") << QStringLiteral("C:\\Nope\\x") << QStringLiteral("/Nope/x");
        QTest::newRow("a name with one") << home + QStringLiteral("/a\\b") << home + QStringLiteral("/a\\b");
        QTest::newRow("ours") << QStringLiteral("/usr/bin") << QStringLiteral("/usr/bin");
        QTest::newRow("web") << QStringLiteral("https://wildos.io") << QStringLiteral("https://wildos.io");
        QTest::newRow("words") << QStringLiteral("notes") << QStringLiteral("notes");
    }
    void paths()
    {
        QFETCH(QString, typed);
        QFETCH(QString, meant);
        QCOMPARE(WindowsPath::translated(typed), meant);
    }
};

QTEST_GUILESS_MAIN(WindowsPathTest)
#include "windowspath_test.moc"
