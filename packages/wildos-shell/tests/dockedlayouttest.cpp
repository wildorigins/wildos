#include "layout.h"

#include <QJsonDocument>
#include <QTest>

using namespace WildOS::Docked;

// The working model's behaviour (D:/WildOS/design-latest/docked-windows-2026-12-01)
// on the layout alone: drops, closing up, groups and what is saved.
class DockedLayoutTest : public QObject
{
    Q_OBJECT

    const QRectF screen{0, 0, 1100, 608};

    static QString window(Model &m, const QString &root, const QString &app, const QString &title = QString())
    {
        Entry *e = m.addWindow(app, title.isEmpty() ? app : title);
        m.open(root, e->id);
        return e->id;
    }

    static QString stackOf(Model &m, const QString &id)
    {
        return m.locate(id).stack->id;
    }

private Q_SLOTS:
    void newWindowsOpenAsTabsInTheLastRow()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("files"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("mail"));
        QCOMPARE(stackOf(m, a), stackOf(m, b));
        QCOMPARE(m.locate(b).stack->active, b);
        const LevelLayout l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 1);
        QCOMPARE(l.stacks[0].rect, QRectF(8, 8, 1084, 592));
        QCOMPARE(l.stacks[0].body, QRectF(8, 40, 1084, 560));
    }

    void edgeDropSplitsAndLastWindowOutClosesUp()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("files"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("mail"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        QVERIFY(stackOf(m, a) != stackOf(m, b));
        LevelLayout l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 2);
        QCOMPARE(l.gutters.size(), 1);
        // 1084 wide less one 8 px gap, in two.
        QCOMPARE(l.stacks[0].rect.width(), 538.0);
        QCOMPARE(l.gutters[0].rect, QRectF(546, 8, 8, 592));
        QCOMPARE(l.stacks[1].rect.left(), 554.0);
        // The new row is the one used last: a new window opens beside b.
        const QString c = window(m, QStringLiteral("r"), QStringLiteral("notes"));
        QCOMPARE(stackOf(m, c), stackOf(m, b));
        // Moving b and c back as tabs empties the right row, which goes.
        QVERIFY(m.drop(b, Zone::Tab, stackOf(m, a)));
        QVERIFY(m.drop(c, Zone::Tab, stackOf(m, a)));
        m.clean();
        l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 1);
        QCOMPARE(l.gutters.size(), 0);
    }

    void sameWaySplitsShareOneSplit()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        const QString c = window(m, QStringLiteral("r"), QStringLiteral("c"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        QVERIFY(m.drop(c, Zone::Left, stackOf(m, b)));
        const Node *root = m.entry(QStringLiteral("r"))->root.get();
        QCOMPARE(int(root->kids.size()), 3);
        // b's half is shared with c, a keeps its half.
        QCOMPARE(root->sizes[0], 1.0);
        QCOMPARE(root->sizes[1], 0.5);
        QCOMPARE(root->sizes[2], 0.5);
        QCOMPARE(m.locate(c).stack, root->kids[1].get());
    }

    void hitZonesFollowTheModel()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        const LevelLayout l = m.layout(QStringLiteral("r"), screen, 8);
        const StackPlace left = l.stacks[0];
        // Dragging b over a: the left 27% splits left, the middle joins.
        Model::Hit hit = m.hit(QStringLiteral("r"), screen, 8, QPointF(left.body.left() + 20, left.body.center().y()), b);
        QCOMPARE(hit.zone, Zone::Left);
        // b leaves its own row, so a and b end up half the screen each.
        QCOMPARE(hit.preview.width(), 538.0);
        hit = m.hit(QStringLiteral("r"), screen, 8, left.body.center(), b);
        QCOMPARE(hit.zone, Zone::Tab);
        hit = m.hit(QStringLiteral("r"), screen, 8, QPointF(left.body.center().x(), left.body.bottom() - 10), b);
        QCOMPARE(hit.zone, Zone::Bottom);
        hit = m.hit(QStringLiteral("r"), screen, 8, QPointF(left.rect.left() + 40, left.rect.top() + 10), b);
        QCOMPARE(hit.zone, Zone::Tab);
        // Its own single-window row is never a target.
        hit = m.hit(QStringLiteral("r"), screen, 8, l.stacks[1].body.center(), b);
        QCOMPARE(hit.zone, Zone::None);
        hit = m.hit(QStringLiteral("r"), screen, 8, QPointF(l.stacks[1].body.left() + 5, l.stacks[1].body.center().y()), b);
        QCOMPARE(hit.zone, Zone::None);
    }

    void emptyDesktopDocksOnlyAtItsEdges()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString f = m.addWindow(QStringLiteral("files"), QStringLiteral("files"))->id;
        // Nothing docked: the middle of the screen is where windows float.
        QCOMPARE(m.hit(QStringLiteral("r"), screen, 8, screen.center(), f).zone, Zone::None);
        const Model::Hit edge = m.hit(QStringLiteral("r"), screen, 8, QPointF(3, 300), f);
        QCOMPARE(edge.zone, Zone::Left);
        QCOMPARE(edge.stackId, QString());
        // The first docked window takes the whole room.
        QCOMPARE(edge.preview, QRectF(8, 40, 1084, 560));
        QVERIFY(m.dropAtEdge(f, edge.zone, edge.levelId));
        QCOMPARE(m.layout(QStringLiteral("r"), screen, 8).stacks.size(), 1);
        QCOMPARE(m.locate(f).group->id, QStringLiteral("r"));
    }

    void screenEdgeDocksBesideEverything()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        // A floating window, new to the layout, along the right edge: a
        // third each.
        const QString f = m.addWindow(QStringLiteral("f"), QStringLiteral("f"))->id;
        const Model::Hit right = m.hit(QStringLiteral("r"), screen, 8, QPointF(1096, 300), f);
        QCOMPARE(right.zone, Zone::Right);
        QVERIFY(m.dropAtEdge(f, Zone::Right, QStringLiteral("r")));
        LevelLayout l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 3);
        QCOMPARE(l.stacks[2].body, right.preview);
        QVERIFY(std::abs(l.stacks[0].rect.width() - l.stacks[2].rect.width()) <= 1);
        // Along the top: one row over the three.
        const QString t = m.addWindow(QStringLiteral("t"), QStringLiteral("t"))->id;
        QVERIFY(m.dropAtEdge(t, Zone::Top, QStringLiteral("r")));
        l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 4);
        QCOMPARE(l.stacks[0].rect.width(), 1084.0);
        QCOMPARE(m.locate(t).stack->id, l.stacks[0].stackId);
    }

    void floatingWindowJoinsAStack()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString f = m.addWindow(QStringLiteral("f"), QStringLiteral("f"))->id;
        QVERIFY(m.drop(f, Zone::Tab, stackOf(m, a)));
        QCOMPARE(stackOf(m, f), stackOf(m, a));
        const QString g = m.addWindow(QStringLiteral("g"), QStringLiteral("g"))->id;
        QVERIFY(m.drop(g, Zone::Bottom, stackOf(m, a)));
        QCOMPARE(m.layout(QStringLiteral("r"), screen, 8).stacks.size(), 2);
    }

    void minimisedWindowLendsItsRoom()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        m.setAway(a, true);
        LevelLayout l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 1);
        QCOMPARE(l.stacks[0].stackId, stackOf(m, b));
        QCOMPARE(l.stacks[0].rect.width(), 1084.0);
        // Back in the same spot.
        m.setAway(a, false);
        l = m.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 2);
        QCOMPARE(l.stacks[0].stackId, stackOf(m, a));
    }

    void cloneIsSeparate()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        std::unique_ptr<Model> copy = m.clone();
        QVERIFY(copy->drop(b, Zone::Right, stackOf(*copy, a)));
        QCOMPARE(copy->layout(QStringLiteral("r"), screen, 8).stacks.size(), 2);
        QCOMPARE(m.layout(QStringLiteral("r"), screen, 8).stacks.size(), 1);
        QCOMPARE(stackOf(m, a), stackOf(m, b));
    }

    void groupsNestAndUngroup()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        const QString c = window(m, QStringLiteral("r"), QStringLiteral("c"));
        QVERIFY(m.drop(c, Zone::Bottom, stackOf(m, a)));
        // Group the a+b row: one group tab takes their place.
        const QString row = stackOf(m, a);
        const QString g = m.makeGroup(row, QStringLiteral("Group 1"));
        QVERIFY(!g.isEmpty());
        QCOMPARE(m.node(row)->tabs, QStringList{g});
        QCOMPARE(m.levelPath(a), (QStringList{QStringLiteral("r"), g}));
        // A group inside the group.
        const QString inner = m.makeGroup(stackOf(m, a), QStringLiteral("Group 2"));
        QCOMPARE(m.levelPath(b), (QStringList{QStringLiteral("r"), g, inner}));
        // Hit over the group's pane goes into it.
        const LevelLayout l = m.layout(QStringLiteral("r"), screen, 8);
        const Model::Hit into = m.hit(QStringLiteral("r"), screen, 8, l.stacks[0].body.center(), c);
        QCOMPARE(into.zone, Zone::Into);
        QCOMPARE(into.groupId, g);
        QVERIFY(m.drop(c, Zone::Into, into.stackId));
        m.clean();
        QCOMPARE(m.levelPath(c), (QStringList{QStringLiteral("r"), g}));
        // A group can't go into itself.
        QVERIFY(!m.drop(g, Zone::Tab, stackOf(m, c)));
        // Ungroup the outer group, alone in its row: its layout takes the
        // row's place.
        QVERIFY(m.ungroup(row));
        QCOMPARE(m.levelPath(c), QStringList{QStringLiteral("r")});
        QCOMPARE(m.levelPath(a), (QStringList{QStringLiteral("r"), inner}));
        // Ungroup a group that shares its row: its windows become tabs.
        const QString innerRow = stackOf(m, inner);
        QCOMPARE(m.node(innerRow)->tabs, (QStringList{inner, c}));
        m.node(innerRow)->active = inner;
        QVERIFY(m.ungroup(innerRow));
        QCOMPARE(m.node(innerRow)->tabs, (QStringList{a, b, c}));
        QCOMPARE(m.node(innerRow)->active, a);
    }

    void resizeKeepsATenth()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        Node *root = m.entry(QStringLiteral("r"))->root.get();
        m.resize(root->id, 0, 1, 1, 1, -0.9);
        QCOMPARE(root->sizes[0], 0.2);
        QCOMPARE(root->sizes[1], 1.8);
        m.resize(root->id, 0, 1, 1, 1, 0.25);
        QCOMPARE(root->sizes[0], 1.5);
        QCOMPARE(root->sizes[1], 0.5);
    }

    void savedLayoutComesBackAsWindowsReturn()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("files"), QStringLiteral("Home"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("files"), QStringLiteral("Downloads"));
        const QString c = window(m, QStringLiteral("r"), QStringLiteral("mail"));
        QVERIFY(m.drop(c, Zone::Right, stackOf(m, a)));
        const QString g = m.makeGroup(stackOf(m, c), QStringLiteral("Group 1"));
        const QByteArray saved = QJsonDocument(m.save()).toJson();

        Model n;
        n.load(QJsonDocument::fromJson(saved).object());
        QCOMPARE(n.placeholders().size(), 3);
        QVERIFY(!n.present(g));
        // Downloads comes back first and still finds its own slot by title.
        QCOMPARE(n.claim(QStringLiteral("r"), QStringLiteral("files"), QStringLiteral("Downloads")), b);
        n.entry(b)->placeholder = false;
        // A files window with another title takes the first files slot left.
        QCOMPARE(n.claim(QStringLiteral("r"), QStringLiteral("files"), QStringLiteral("Pictures")), a);
        QCOMPARE(n.claim(QStringLiteral("r"), QStringLiteral("mail"), QString()), c);
        n.entry(c)->placeholder = false;
        QVERIFY(n.present(g));
        QCOMPARE(n.levelPath(c), (QStringList{QStringLiteral("r"), g}));
        // What never comes back is dropped and the layout closes up.
        n.dropPlaceholders();
        n.clean();
        QCOMPARE(n.locate(a).stack, nullptr);
        QCOMPARE(n.levelPath(b), QStringList{QStringLiteral("r")});
    }

    void placesWaitingTakeNoRoom()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        const QString c = window(m, QStringLiteral("r"), QStringLiteral("c"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        QVERIFY(m.drop(c, Zone::Right, stackOf(m, b)));
        Model n;
        n.load(m.save());
        // Only b is back: it has the whole screen until the others return.
        n.entry(b)->placeholder = false;
        LevelLayout l = n.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 1);
        QCOMPARE(l.stacks[0].rect, QRectF(8, 8, 1084, 592));
        QCOMPARE(l.gutters.size(), 0);
        // c comes back on b's right, a still waits on the left.
        n.entry(c)->placeholder = false;
        l = n.layout(QStringLiteral("r"), screen, 8);
        QCOMPARE(l.stacks.size(), 2);
        QCOMPARE(l.gutters.size(), 1);
        QCOMPARE(l.gutters[0].before, 1);
        QCOMPARE(l.gutters[0].after, 2);
        QCOMPARE(l.stacks[1].stackId, n.locate(c).stack->id);
    }

    void emptyGroupsGoUnlessLookedAt()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        const QString a = window(m, QStringLiteral("r"), QStringLiteral("a"));
        const QString b = window(m, QStringLiteral("r"), QStringLiteral("b"));
        QVERIFY(m.drop(b, Zone::Right, stackOf(m, a)));
        const QString g = m.makeGroup(stackOf(m, b), QStringLiteral("Group 1"));
        QVERIFY(m.drop(b, Zone::Tab, stackOf(m, a)));
        m.clean({g});
        QVERIFY(m.entry(g));
        m.clean();
        QVERIFY(!m.entry(g));
        QCOMPARE(m.layout(QStringLiteral("r"), screen, 2).stacks.size(), 1);
    }

    void groupNamesCountUp()
    {
        Model m;
        m.addRoot(QStringLiteral("r"), QStringLiteral("Desktop"));
        window(m, QStringLiteral("r"), QStringLiteral("a"));
        QCOMPARE(m.nextGroupName(), QStringLiteral("Group 1"));
        m.makeGroup(m.firstStack(m.entry(QStringLiteral("r"))->root.get())->id, m.nextGroupName());
        QCOMPARE(m.nextGroupName(), QStringLiteral("Group 2"));
    }
};

QTEST_GUILESS_MAIN(DockedLayoutTest)
#include "dockedlayouttest.moc"
