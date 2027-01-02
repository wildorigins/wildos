#include "searchengine.h"

#include <QSignalSpy>
#include <QTemporaryDir>
#include <QtTest>

// The walk through folders no index covers.
class SearchWalkTest : public QObject
{
    Q_OBJECT

    QStringList search(const QString &folder, const QString &text, bool contents = false, int limit = 110000)
    {
        QStringList out;
        SearchJob job(QUrl::fromLocalFile(folder), text, contents, false);
        connect(&job, &SearchJob::found, this, [&out](const QList<SearchHit> &hits) {
            for (const SearchHit &hit : hits) {
                out.append(hit.item.localPath());
            }
        });
        QSignalSpy done(&job, &SearchJob::finished);
        job.start();
        if (done.isEmpty() && !done.wait(limit)) {
            return {QStringLiteral("never finished")};
        }
        out.sort();
        return out;
    }

private Q_SLOTS:
    void madeUpFolders()
    {
        QVERIFY(isMadeUpFolder(QStringLiteral("/proc")));
        QVERIFY(isMadeUpFolder(QStringLiteral("/sys/kernel")));
        QVERIFY(isMadeUpFolder(QStringLiteral("/run/user/1000")));
        QVERIFY(!isMadeUpFolder(QStringLiteral("/run/media/alex/Stick")));
        QVERIFY(!isMadeUpFolder(QStringLiteral("/process")));
        QVERIFY(!isMadeUpFolder(QStringLiteral("/home/alex/dev")));
        QVERIFY(!isMadeUpFolder(QStringLiteral("/")));
    }

    void wholeDisk()
    {
        const QStringList hits = search(QStringLiteral("/"), QStringLiteral("hostname"));
        QVERIFY2(hits.contains(QStringLiteral("/etc/hostname")), qPrintable(hits.join(QLatin1Char('\n'))));
        for (const QString &hit : hits) {
            QVERIFY2(!isMadeUpFolder(hit), qPrintable(hit));
        }
        QCOMPARE(hits.size(), QSet<QString>(hits.cbegin(), hits.cend()).size());
        // The folders left out are still found by their own names.
        QVERIFY(search(QStringLiteral("/"), QStringLiteral("proc")).contains(QStringLiteral("/proc")));
    }

    void insideFiles()
    {
        QTemporaryDir dir;
        const auto put = [&dir](const QString &name, const QByteArray &text) {
            QDir().mkpath(QFileInfo(dir.filePath(name)).path());
            QFile f(dir.filePath(name));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(text);
        };
        put(QStringLiteral("a/readme"), "the word walrus is here");
        put(QStringLiteral("a/b/walrus"), "nothing");
        put(QStringLiteral("picture"), QByteArray::fromHex("89504e470d0a1a0a0000000d49484452"));
        QCOMPARE(search(dir.path(), QStringLiteral("walrus")), QStringList{dir.filePath(QStringLiteral("a/b/walrus"))});
        QCOMPARE(search(dir.path(), QStringLiteral("walrus"), true), (QStringList{dir.filePath(QStringLiteral("a/b/walrus")), dir.filePath(QStringLiteral("a/readme"))}));
        // No extension, so only the file itself says it is a picture.
        QCOMPARE(search(dir.path(), QStringLiteral("kind:picture")), QStringList{dir.filePath(QStringLiteral("picture"))});
    }
};

QTEST_MAIN(SearchWalkTest)
#include "searchwalk_test.moc"
