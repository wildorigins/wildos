#include "renamemany.h"

#include <QSet>
#include <QTest>

using namespace RenameMany;

class RenameManyTest : public QObject
{
    Q_OBJECT

private:
    static QUrl at(const QString &name) { return QUrl::fromLocalFile(QStringLiteral("/d/") + name); }

    static QStringList named(const QStringList &names, const QString &edited, const QString &visible, const QString &typed, const QSet<QString> &others = {})
    {
        QList<Item> items;
        for (const QString &name : names) {
            const bool dir = name.endsWith(QLatin1Char('/'));
            const QString plain = dir ? name.chopped(1) : name;
            items.append({at(plain), plain, dir});
        }
        QStringList result;
        for (const auto &rename : plan(items, at(edited), visible, typed, others)) {
            result.append(rename.first.fileName() + QLatin1Char('>') + rename.second.fileName());
        }
        return result;
    }

    // Carries the renames out on a set of names, refusing any that would
    // land on a name in use.
    static bool works(const Renames &renames)
    {
        QSet<QString> there;
        for (const auto &rename : renames) {
            there.insert(folded(rename.first.toString()));
        }
        for (const auto &step : ordered(renames)) {
            if (!there.remove(folded(step.first.toString())) || there.contains(folded(step.second.toString()))) {
                return false;
            }
            there.insert(folded(step.second.toString()));
        }
        for (const auto &rename : renames) {
            if (!there.remove(folded(rename.second.toString()))) {
                return false;
            }
        }
        return there.isEmpty();
    }

private Q_SLOTS:
    void keepsExtensions()
    {
        const QStringList want{QStringLiteral("a.jpg>Trip (1).jpg"), QStringLiteral("b.png>Trip (2).png"), QStringLiteral("c.tar.gz>Trip (3).tar.gz")};
        const QStringList files{QStringLiteral("a.jpg"), QStringLiteral("b.png"), QStringLiteral("c.tar.gz")};
        QCOMPARE(named(files, files[1], QStringLiteral("b.png"), QStringLiteral("Trip.png")), want);
        QCOMPARE(named(files, files[1], QStringLiteral("b"), QStringLiteral("Trip")), want);
        QCOMPARE(named(files, files[1], QStringLiteral("b.png"), QStringLiteral("Trip")), want);
    }
    void typedExtensionIsForTheEditedOne()
    {
        QCOMPARE(named({QStringLiteral("a.jpg"), QStringLiteral("b.jpg")}, QStringLiteral("a.jpg"), QStringLiteral("a.jpg"), QStringLiteral("Trip.jpeg")),
                 (QStringList{QStringLiteral("a.jpg>Trip (1).jpeg"), QStringLiteral("b.jpg>Trip (2).jpg")}));
    }
    void foldersAndDots()
    {
        QCOMPARE(named({QStringLiteral("v1.2/"), QStringLiteral("Mr. Smith"), QStringLiteral(".hidden")}, QStringLiteral("v1.2"), QStringLiteral("v1.2"), QStringLiteral("v1.3")),
                 (QStringList{QStringLiteral("v1.2>v1.3 (1)"), QStringLiteral("Mr. Smith>v1.3 (2)"), QStringLiteral(".hidden>v1.3 (3)")}));
    }
    void passesOverTakenNumbers()
    {
        QCOMPARE(named({QStringLiteral("a.txt"), QStringLiteral("b.txt")}, QStringLiteral("a.txt"), QStringLiteral("a"), QStringLiteral("Trip"), {QStringLiteral("trip (1).PNG")}),
                 (QStringList{QStringLiteral("a.txt>Trip (2).txt"), QStringLiteral("b.txt>Trip (3).txt")}));
    }
    void leavesOutTheUnchanged()
    {
        QCOMPARE(named({QStringLiteral("Trip (1).txt"), QStringLiteral("b.txt")}, QStringLiteral("b.txt"), QStringLiteral("b"), QStringLiteral("Trip")),
                 (QStringList{QStringLiteral("b.txt>Trip (2).txt")}));
    }
    void neverLandsOnAnother()
    {
        const auto a = at(QStringLiteral("a")), b = at(QStringLiteral("b")), c = at(QStringLiteral("c")), d = at(QStringLiteral("d"));
        QVERIFY(works({{a, b}, {b, c}, {c, d}}));
        QVERIFY(works({{c, d}, {b, c}, {a, b}}));
        QVERIFY(works({{a, b}, {b, a}}));
        QVERIFY(works({{b, c}, {a, b}, {c, a}, {d, at(QStringLiteral("e"))}}));
        QVERIFY(works({{a, at(QStringLiteral("A"))}, {b, c}}));
        QCOMPARE(ordered({{a, b}, {b, c}}).size(), 2);
    }
};

QTEST_APPLESS_MAIN(RenameManyTest)
#include "renamemany_test.moc"
