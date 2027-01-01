// Drives the real window: getting about, the command line, search with and
// without the service, finding, copying, the keyboard, and what Home shows.
// Run by tests/window.sh, which gives it a bus and a home folder of its own.
//
//   WHAT=search|alone   with the stand-in for the search service, or without

#include "guides.h"

#include <QAccessible>
#include <QClipboard>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QGuiApplication>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QTest>

namespace
{
QStringList complaints;

void listen(QtMsgType type, const QMessageLogContext &context, const QString &text)
{
    const QString file = QString::fromUtf8(context.file ? context.file : "");
    if (type == QtWarningMsg && (text.contains(QLatin1String("qml")) || file.contains(QLatin1String("qml")))) {
        complaints << text;
    }
    fprintf(stderr, "%s\n", qPrintable(text));
}
}

class WindowTest : public QObject
{
    Q_OBJECT

    QQmlEngine m_engine;
    QQuickWindow *m_window = nullptr;
    const bool m_service = qEnvironmentVariable("WHAT") != QLatin1String("alone");

    QObject *page() const { return m_window->property("page").value<QObject *>(); }
    QString kind() const { return view().value(QStringLiteral("kind")).toString(); }
    QVariantMap view() const
    {
        const QVariant v = m_window->property("view");
        return v.canConvert<QJSValue>() ? v.value<QJSValue>().toVariant().toMap() : v.toMap();
    }
    QString level() const { return page()->property("level").toString(); }
    static QVariantList list(const QObject *of, const char *name)
    {
        const QVariant v = of->property(name);
        return v.canConvert<QJSValue>() ? v.value<QJSValue>().toVariant().toList() : v.toList();
    }
    void handle(const QString &address, const QString &words = {}, const QString &topic = {})
    {
        QVERIFY(QMetaObject::invokeMethod(m_window, "handle", address, words, topic));
        QTest::qWait(50);
    }
    void type(const QString &text)
    {
        for (const QChar c : text) {
            QTest::keyClick(m_window, c.toLatin1());
        }
    }
    static QList<QQuickItem *> all(QQuickItem *under)
    {
        QList<QQuickItem *> out;
        for (QQuickItem *i : under->childItems()) {
            if (i->isVisible()) {
                out << i << all(i);
            }
        }
        return out;
    }
    QQuickItem *named(const QString &name, QAccessible::Role role) const
    {
        for (QQuickItem *i : all(m_window->contentItem())) {
            QAccessibleInterface *a = QAccessible::queryAccessibleInterface(i);
            if (a && a->text(QAccessible::Name) == name && a->role() == role) {
                return i;
            }
        }
        return nullptr;
    }
    void click(QQuickItem *item)
    {
        QVERIFY(item);
        QTest::mouseClick(m_window, Qt::LeftButton, {}, item->mapToScene(QPointF(item->width() / 2, item->height() / 2)).toPoint());
        QTest::qWait(50);
    }

    // The last thing Help started.
    static QString ran()
    {
        QFile file(QDir::homePath() + QStringLiteral("/ran"));
        return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()).trimmed().section(u'\n', -1) : QString();
    }

    QList<QUrl> m_browsed;

public:
    Q_INVOKABLE void browse(const QUrl &url) { m_browsed << url; }

private Q_SLOTS:
    void initTestCase()
    {
        // Here, as QTest puts its own in before the first test.
        qInstallMessageHandler(listen);
        QAccessible::setActive(true);
        QQmlComponent main(&m_engine);
        main.loadFromModule("WildOS.Help", "Main");
        m_window = qobject_cast<QQuickWindow *>(main.create());
        QVERIFY2(m_window, qPrintable(main.errorString()));
        m_window->show();
        m_window->requestActivate();
        QVERIFY(QTest::qWaitForWindowExposed(m_window));
        QCOMPARE(kind(), QStringLiteral("home"));
        QVERIFY(m_window->activeFocusItem());
    }

    void subjects()
    {
        click(named(QStringLiteral("Security and privacy"), QAccessible::PageTab));
        QCOMPARE(kind(), QStringLiteral("subject"));
        QCOMPARE(view().value(QStringLiteral("subject")).toString(), QStringLiteral("security"));
        click(named(QStringLiteral("Home"), QAccessible::PageTab));
        QCOMPARE(kind(), QStringLiteral("home"));
    }

    void addresses()
    {
        handle(QStringLiteral("https://help.wildos.io/de/using/displays/#night-light"));
        QCOMPARE(kind(), QStringLiteral("guide"));
        QCOMPARE(view().value(QStringLiteral("article")).toString(), QStringLiteral("using/displays"));
        QTRY_VERIFY(page()->property("contentY").toReal() > 100);
        // The heading asked for is near the top of the view.
        QQuickItem *heading = named(QStringLiteral("Night light"), QAccessible::Heading);
        QVERIFY(heading);
        const qreal y = heading->mapToScene({}).y();
        const qreal end = page()->property("contentHeight").toReal() - page()->property("height").toReal();
        QVERIFY2(y > 60 && (y < 200 || page()->property("contentY").toReal() >= end - 1), qPrintable(QString::number(y)));

        // The form the older wildos-help command took.
        handle(QStringLiteral("windows-mode/guide/"));
        QCOMPARE(view().value(QStringLiteral("article")).toString(), QStringLiteral("windows-mode/guide"));
        QTRY_COMPARE(page()->property("contentY").toReal(), 0.0);
        handle(QStringLiteral("nothing/here"));
        QCOMPARE(kind(), QStringLiteral("home"));
        QTest::keyClick(m_window, Qt::Key_Left, Qt::AltModifier);
        QCOMPARE(kind(), QStringLiteral("guide"));
    }

    void headingsAndLinks()
    {
        handle(QStringLiteral("using/keyboard-shortcuts"));
        int headings = 0;
        QQuickItem *link = nullptr;
        for (QQuickItem *i : all(m_window->contentItem())) {
            QAccessibleInterface *a = QAccessible::queryAccessibleInterface(i);
            headings += a && a->role() == QAccessible::Heading;
            if (!link && a && a->role() == QAccessible::Link && !a->text(QAccessible::Name).isEmpty()) {
                link = i;
            }
        }
        QVERIFY(headings > 3);
        QVERIFY(link);
        // Tab reaches it, and Enter follows it.
        page()->property("prose").value<QQuickItem *>()->forceActiveFocus();
        QTest::keyClick(m_window, Qt::Key_Tab);
        QTRY_COMPARE(m_window->activeFocusItem(), link);
        const QVariantMap before = view();
        QTest::keyClick(m_window, Qt::Key_Return);
        QTest::qWait(50);
        QVERIFY(view() != before);
    }

    void keyboardScrolls()
    {
        handle(QStringLiteral("using/keyboard-shortcuts"));
        QTest::qWait(100);
        QTest::keyClick(m_window, Qt::Key_End);
        QTRY_VERIFY(page()->property("contentY").toReal() > 500);
        QTest::keyClick(m_window, Qt::Key_Home);
        QTRY_COMPARE(page()->property("contentY").toReal(), 0.0);
        QTest::keyClick(m_window, Qt::Key_PageDown);
        QTRY_VERIFY(page()->property("contentY").toReal() > 200);
    }

    void copies()
    {
        handle(QStringLiteral("using/emoji-and-clipboard"));
        QTest::keyClick(m_window, Qt::Key_A, Qt::ControlModifier);
        QTest::keyClick(m_window, Qt::Key_C, Qt::ControlModifier);
        const QString copied = QGuiApplication::clipboard()->text();
        QVERIFY2(copied.contains(QLatin1String("Emoji, symbols and your clipboard history share one panel")), qPrintable(copied.left(300)));
        QVERIFY(copied.contains(QLatin1String("Windows + V")));
        QVERIFY(!copied.contains(QLatin1String("**")));
        QVERIFY(!copied.contains(QChar(0xfffc)));
    }

    void finds()
    {
        handle(QStringLiteral("using/emoji-and-clipboard"));
        QTest::keyClick(m_window, Qt::Key_F, Qt::ControlModifier);
        type(QStringLiteral("clipboard"));
        QObject *text = page()->property("prose").value<QObject *>();
        QTRY_VERIFY(list(text, "hits").size() > 3);
        QCOMPARE(text->property("hit").toInt(), 0);
        QTest::keyClick(m_window, Qt::Key_Return);
        QCOMPARE(text->property("hit").toInt(), 1);
        QTest::keyClick(m_window, Qt::Key_Escape);
        QCOMPARE(text->property("selectedText").toString().toLower(), QStringLiteral("clipboard"));
        QCOMPARE(list(text, "hits").size(), 0);
    }

    void typesAQuestion()
    {
        handle(QString(), QStringLiteral("print"));
        QTRY_COMPARE(kind(), QStringLiteral("search"));
        QTest::keyClick(m_window, Qt::Key_A, Qt::ControlModifier);
        type(QStringLiteral("how do i sign a pdf"));
        QTRY_COMPARE(view().value(QStringLiteral("question")).toString(), QStringLiteral("how do i sign a pdf"));
        QCOMPARE(level(), QStringLiteral("maybe"));
        QCOMPARE(list(page(), "others").size(), 3);
        QVERIFY(named(QStringLiteral("These might help"), QAccessible::Heading));
        // The answer to the first word leaves the space before the next one.
        QTest::keyClick(m_window, Qt::Key_A, Qt::ControlModifier);
        type(QStringLiteral("hot "));
        QTRY_COMPARE(view().value(QStringLiteral("question")).toString(), QStringLiteral("hot"));
        type(QStringLiteral("corners"));
        QTRY_COMPARE(view().value(QStringLiteral("question")).toString(), QStringLiteral("hot corners"));
        // Emptied, it is the front page again.
        QTest::keyClick(m_window, Qt::Key_A, Qt::ControlModifier);
        QTest::keyClick(m_window, Qt::Key_Backspace);
        QTRY_COMPARE(kind(), QStringLiteral("home"));
    }

    void sure()
    {
        if (!m_service) {
            QSKIP("only the service is ever sure");
        }
        handle(QString(), QStringLiteral("sure night light"));
        QTRY_COMPARE(kind(), QStringLiteral("search"));
        QTRY_COMPARE(level(), QStringLiteral("sure"));
        QVERIFY(named(QStringLiteral("Night light"), QAccessible::Heading));
        QVERIFY(named(QStringLiteral("Show me"), QAccessible::Button));
        QVERIFY(named(QStringLiteral("Open Night light"), QAccessible::Button));
        QVERIFY(named(QStringLiteral("Or did you mean"), QAccessible::Heading));
        click(named(QStringLiteral("Show me"), QAccessible::Button));
        QTRY_COMPARE(ran(), QStringLiteral("wildos-settings --page nightlight --show using/displays#night-light"));
        click(named(QStringLiteral("Open Night light"), QAccessible::Button));
        QTRY_COMPARE(ran(), QStringLiteral("wildos-settings --page nightlight"));
    }

    void webLink()
    {
        handle(QStringLiteral("troubleshooting/report-a-problem"));
        QDesktopServices::setUrlHandler(QStringLiteral("https"), this, "browse");
        QDesktopServices::setUrlHandler(QStringLiteral("file"), this, "browse");
        const QVariantMap before = view();
        const auto follow = [&](const char *address) {
            QMetaObject::invokeMethod(m_window, "follow", QString::fromLatin1(address), QStringLiteral("x"), Q_ARG(QQuickItem *, m_window->contentItem()));
            QTest::qWait(100);
        };
        follow("https://github.com/wildorigins/wildos/issues");
        // Only the web and email leave the app.
        follow("file:///etc/passwd");
        QCOMPARE(m_browsed, QList<QUrl>{QUrl(QStringLiteral("https://github.com/wildorigins/wildos/issues"))});
        QCOMPARE(view(), before);
    }

    void none()
    {
        handle(QString(), QStringLiteral("nothing zzqx"));
        QTRY_COMPARE(level(), QStringLiteral("none"));
        QVERIFY(named(QStringLiteral("I don't have an answer for that"), QAccessible::Heading));
        QVERIFY(named(QStringLiteral("Updates"), QAccessible::PageTab));
    }

    void topic()
    {
        handle(QString(), QString(), QStringLiteral("using/displays#night-light"));
        QTRY_COMPARE(kind(), m_service ? QStringLiteral("answer") : QStringLiteral("guide"));
    }

    void narrow()
    {
        m_window->resize(500, 640);
        QTRY_VERIFY(m_window->property("small").toBool());
        for (const QString &where : {QStringLiteral("https://help.wildos.io"), QStringLiteral("using"), QStringLiteral("using/keyboard-shortcuts")}) {
            handle(where);
            QTest::qWait(60);
            QVERIFY(page()->property("contentWidth").toReal() <= 500);
        }
        m_window->resize(960, 650);
        QTRY_VERIFY(!m_window->property("small").toBool());
    }

    // Every guide opens without a word of complaint from QML.
    void everyGuideOpens()
    {
        for (const QString &subject : Guides::subjectIds()) {
            for (const QVariant &entry : Guides::instance()->articles(subject)) {
                const QString article = entry.toMap().value(QStringLiteral("article")).toString();
                handle(article);
                QCOMPARE(view().value(QStringLiteral("article")).toString(), article);
                QVERIFY(page()->property("contentHeight").toReal() > 200);
            }
        }
    }

    void cleanupTestCase()
    {
        delete m_window;
        QVERIFY2(complaints.isEmpty(), qPrintable(u'\n' + complaints.join(u'\n')));
    }
};

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    app.setOrganizationName(QStringLiteral("wildos"));
    app.setApplicationName(QStringLiteral("help"));
    app.setDesktopFileName(QStringLiteral("org.wildos.help"));
    QQuickStyle::setStyle(QStringLiteral("Basic"));
    QQuickWindow::setDefaultAlphaBuffer(true);
    WindowTest test;
    return QTest::qExec(&test, argc, argv);
}

#include "window_test.moc"
