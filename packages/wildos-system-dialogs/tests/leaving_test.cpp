#include "security.h"

#include <QDBusConnection>
#include <QDBusContext>
#include <QDBusMessage>
#include <QElapsedTimer>
#include <QProcess>
#include <QTest>
#include <QTimer>

// What the Ctrl+Alt+Del screen does with each answer Ganger can give to
// BeforeLeaving: only a yes in time may hold back a shutdown, restart or
// sleep.

class FakeGanger : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "io.wildos.Ganger1")

public:
    enum Mode { No, Yes, Hung, Error, Late, Nonsense };
    Mode mode = No;
    QStringList asked;

public Q_SLOTS:
    bool BeforeLeaving(const QString &action)
    {
        asked.append(action);
        const QDBusMessage call = message();
        const QDBusConnection bus = connection();
        switch (mode) {
        case No:
        case Yes:
            return mode == Yes;
        case Hung:
            setDelayedReply(true);
            break;
        case Error:
            sendErrorReply(QStringLiteral("io.wildos.Ganger1.Broken"), QStringLiteral("broken"));
            break;
        case Late:
            setDelayedReply(true);
            QTimer::singleShot(800, this, [call, bus] {
                bus.send(call.createReply(true));
            });
            break;
        case Nonsense:
            setDelayedReply(true);
            bus.send(call.createReply(QStringLiteral("true")));
            break;
        }
        return false;
    }
};

class FakeShutdown : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.Shutdown")

public:
    QStringList calls;

public Q_SLOTS:
    void logoutAndShutdown() { calls.append(QStringLiteral("shutdown")); }
    void logoutAndReboot() { calls.append(QStringLiteral("restart")); }
};

class FakeLogin : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.login1.Manager")

public:
    QStringList calls;

public Q_SLOTS:
    void Suspend(bool) { calls.append(QStringLiteral("sleep")); }
    void Hibernate(bool) { calls.append(QStringLiteral("hibernate")); }
};

class LeavingTest : public QObject
{
    Q_OBJECT

    QProcess m_system;
    FakeGanger m_ganger;
    FakeShutdown m_shutdown;
    FakeLogin m_login;
    Security *m_security = nullptr;

    QStringList done() const { return m_shutdown.calls + m_login.calls; }
    void press(const QString &action)
    {
        if (action == u"shutdown") {
            m_security->shutDown();
        } else if (action == u"restart") {
            m_security->restart();
        } else {
            m_security->sleep();
        }
    }

private Q_SLOTS:
    void initTestCase()
    {
        m_system.start(QStringLiteral("dbus-daemon"), {QStringLiteral("--session"), QStringLiteral("--nofork"), QStringLiteral("--print-address")});
        QVERIFY(m_system.waitForReadyRead());
        qputenv("DBUS_SYSTEM_BUS_ADDRESS", m_system.readLine().trimmed());
        m_security = new Security(this);
        QDBusConnection system = QDBusConnection::connectToBus(QDBusConnection::SystemBus, QStringLiteral("fake-system"));
        QVERIFY(system.registerObject(QStringLiteral("/org/freedesktop/login1"), &m_login, QDBusConnection::ExportAllSlots));
        QVERIFY(system.registerService(QStringLiteral("org.freedesktop.login1")));
        QDBusConnection kde = QDBusConnection::connectToBus(QDBusConnection::SessionBus, QStringLiteral("fake-kde"));
        QVERIFY(kde.registerObject(QStringLiteral("/Shutdown"), &m_shutdown, QDBusConnection::ExportAllSlots));
        QVERIFY(kde.registerService(QStringLiteral("org.kde.Shutdown")));
        QDBusConnection ganger = QDBusConnection::connectToBus(QDBusConnection::SessionBus, QStringLiteral("fake-ganger"));
        QVERIFY(ganger.registerObject(QStringLiteral("/io/wildos/Ganger"), &m_ganger, QDBusConnection::ExportAllSlots));
    }

    void cleanupTestCase()
    {
        m_system.terminate();
        m_system.waitForFinished();
    }

    void answers_data()
    {
        QTest::addColumn<QString>("action");
        QTest::addColumn<int>("mode");
        QTest::addColumn<bool>("goes");
        QTest::addColumn<int>("within");
        for (const char *action : {"shutdown", "restart", "sleep"}) {
            const auto row = [action](const char *what, int mode, bool goes, int within) {
                QTest::addRow("%s, %s", action, what) << QString::fromLatin1(action) << mode << goes << within;
            };
            row("no Ganger", -1, true, 300);
            row("no", FakeGanger::No, true, 300);
            row("yes", FakeGanger::Yes, false, 300);
            row("no answer", FakeGanger::Hung, true, 900);
            row("an error", FakeGanger::Error, true, 300);
            row("yes, too late", FakeGanger::Late, true, 900);
            row("a yes that is no boolean", FakeGanger::Nonsense, true, 300);
        }
    }

    void answers()
    {
        QFETCH(QString, action);
        QFETCH(int, mode);
        QFETCH(bool, goes);
        QFETCH(int, within);
        QDBusConnection bus(QStringLiteral("fake-ganger"));
        if (mode >= 0) {
            m_ganger.mode = FakeGanger::Mode(mode);
            QVERIFY(bus.registerService(QStringLiteral("io.wildos.Ganger")));
        } else {
            bus.unregisterService(QStringLiteral("io.wildos.Ganger"));
        }
        m_ganger.asked.clear();
        m_shutdown.calls.clear();
        m_login.calls.clear();

        m_security->show();
        QTest::qWait(50);
        QElapsedTimer timer;
        timer.start();
        press(action);
        // A second press while it waits changes nothing, nor does Escape.
        press(action);
        m_security->close();
        QTRY_VERIFY_WITH_TIMEOUT(!m_security->isOpen(), 3000);
        QVERIFY2(timer.elapsed() < within, qPrintable(QString::number(timer.elapsed())));
        QTest::qWait(mode == FakeGanger::Late ? 700 : 150);
        QCOMPARE(done(), goes ? QStringList{action} : QStringList{});
        QCOMPARE(m_ganger.asked, mode >= 0 ? QStringList{action} : QStringList{});
    }

    void hibernateNeverAsks()
    {
        m_ganger.mode = FakeGanger::Yes;
        QVERIFY(QDBusConnection(QStringLiteral("fake-ganger")).registerService(QStringLiteral("io.wildos.Ganger")));
        m_ganger.asked.clear();
        m_login.calls.clear();
        m_security->hibernate();
        QTRY_COMPARE(m_login.calls, QStringList{QStringLiteral("hibernate")});
        QVERIFY(m_ganger.asked.isEmpty());
    }
};

QTEST_GUILESS_MAIN(LeavingTest)
#include "leaving_test.moc"
