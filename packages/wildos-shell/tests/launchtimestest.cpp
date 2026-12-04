#include "launchtimes.h"

#include <QFile>
#include <QTemporaryDir>
#include <QTest>

using namespace LaunchTiming;

class LaunchTimesTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void medianOfOddAndEven()
    {
        QCOMPARE(median({}), -1);
        QCOMPARE(median({700}), 700);
        QCOMPARE(median({3000, 100, 900}), 900);
        QCOMPARE(median({100, 900, 3000, 400}), 650);
    }

    void unknownAppWaitsFourSeconds()
    {
        QCOMPARE(delayFor({}), 4000);
    }

    void slowAppWaitsFourSeconds()
    {
        QCOMPARE(delayFor({5000, 6000, 7000}), 4000);
        QCOMPARE(delayFor({4000}), 4000);
    }

    void quickAppWaitsHalfAgainItsUsualTime()
    {
        QCOMPARE(delayFor({2000}), 3000);
        QCOMPARE(delayFor({1000, 1200, 30000, 1100, 900}), 1650);
        // Usually just under four seconds: half as long again, past four.
        QCOMPARE(delayFor({3900}), 5850);
    }

    void neverSoonerThanASecond()
    {
        QCOMPARE(delayFor({300, 250, 280}), 1000);
    }

    void keepsTheLastFive()
    {
        QList<int> samples;
        for (int ms : {100, 200, 300, 400, 500, 600, 700}) {
            samples = withSample(samples, ms);
        }
        QCOMPARE(samples, QList<int>({300, 400, 500, 600, 700}));
    }

    void ignoresImpossibleTimes()
    {
        QCOMPARE(withSample({}, 0), QList<int>());
        QCOMPARE(withSample({}, -5), QList<int>());
        QCOMPARE(withSample({}, 200000), QList<int>());
    }

    void normalisesIds()
    {
        QCOMPARE(normalise(QStringLiteral("org.kde.KWrite.desktop")), QStringLiteral("org.kde.kwrite"));
        QCOMPARE(normalise(QStringLiteral("applications:steam.desktop")), QStringLiteral("steam"));
        QCOMPARE(normalise(QStringLiteral("file:///usr/share/applications/firefox-esr.desktop")), QStringLiteral("firefox-esr"));
    }

    void parsesAndSkipsJunk()
    {
        const auto times = parse(R"({"Steam": [1000, 2000, "x", -1, 3000, 4000, 5000, 6000], "empty": [], "bad": 5})");
        QCOMPARE(times.value(QStringLiteral("steam")), QList<int>({2000, 3000, 4000, 5000, 6000}));
        QVERIFY(!times.contains(QStringLiteral("empty")));
        QVERIFY(!times.contains(QStringLiteral("bad")));
        QVERIFY(parse("not json").isEmpty());
    }

    void learnsAndRemembers()
    {
        QTemporaryDir dir;
        const QString path = dir.filePath(QStringLiteral("wildos/launch-times.json"));
        {
            LaunchTimes times(path);
            QCOMPARE(times.delayFor(QStringLiteral("org.kde.kwrite")), 4000);
            times.record(QStringLiteral("org.kde.KWrite.desktop"), 1200);
            QCOMPARE(times.delayFor(QStringLiteral("org.kde.kwrite")), 1800);
            // The taskbar on a second screen reports the same window.
            times.record(QStringLiteral("org.kde.kwrite"), 1250);
            QCOMPARE(times.samples(QStringLiteral("org.kde.kwrite")), QList<int>({1200}));
        }
        QVERIFY(QFile::exists(path));
        LaunchTimes again(path);
        QCOMPARE(again.samples(QStringLiteral("org.kde.kwrite")), QList<int>({1200}));
        QCOMPARE(again.delayFor(QStringLiteral("ORG.KDE.KWRITE")), 1800);
    }
};

QTEST_GUILESS_MAIN(LaunchTimesTest)
#include "launchtimestest.moc"
