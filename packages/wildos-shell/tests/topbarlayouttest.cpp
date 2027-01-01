#include "topbarsettings.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QStandardPaths>
#include <QTest>

// Who keeps the Tokyo clock the first default layout had.
class TopBarLayoutTest : public QObject
{
    Q_OBJECT

    KConfigGroup group() { return KSharedConfig::openConfig(QStringLiteral("wildosrc"))->group(QStringLiteral("TopBar")); }

private Q_SLOTS:
    void initTestCase() { QStandardPaths::setTestModeEnabled(true); }

    void init()
    {
        group().deleteGroup();
        group().sync();
    }

    void barInUseKeepsIt()
    {
        group().writeEntry("Enabled", true);
        group().sync();
        TopBarSettings bar;
        const QVariantMap layout = bar.layoutFor(QString()).toMap();
        const QVariantList right = layout.value(QStringLiteral("right")).toList();
        QCOMPARE(right.size(), 5);
        QCOMPARE(right.last().toMap().value(QStringLiteral("zone")).toString(), QStringLiteral("Asia/Tokyo"));
        QCOMPARE(layout.value(QStringLiteral("left")).toList().size(), 4);
    }

    void turnedOnLaterDoesNot()
    {
        {
            TopBarSettings bar;
        }
        group().writeEntry("Enabled", true);
        group().sync();
        TopBarSettings bar;
        QVERIFY(!bar.layoutFor(QString()).isValid());
    }

    void editedBarIsLeftAlone()
    {
        const QString own = QStringLiteral("{\"right\":[{\"type\":\"cpu\"}]}");
        group().writeEntry("Enabled", true);
        group().writeEntry("Layout", own);
        group().sync();
        TopBarSettings bar;
        QCOMPARE(group().readEntry("Layout", QString()), own);
    }
};

QTEST_GUILESS_MAIN(TopBarLayoutTest)
#include "topbarlayouttest.moc"
