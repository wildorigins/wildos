#include "speakers.h"

#include <QDBusContext>
#include <QDBusMetaType>
#include <QDBusObjectPath>
#include <QTemporaryDir>
#include <QtTest>

using Interfaces = QMap<QString, QVariantMap>;
using Objects = QMap<QDBusObjectPath, Interfaces>;
Q_DECLARE_METATYPE(Interfaces)
Q_DECLARE_METATYPE(Objects)

class FakeManager : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.freedesktop.DBus.ObjectManager")
public:
    Objects objects;
public Q_SLOTS:
    Objects GetManagedObjects() { return objects; }
};

class FakeDevice : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.bluez.Device1")
    Q_PROPERTY(QString Address MEMBER address)
    Q_PROPERTY(QStringList UUIDs MEMBER uuids)
public:
    QString address;
    QStringList uuids;
    int calls = 0;
    int refuse = 0;
public Q_SLOTS:
    void Connect()
    {
        ++calls;
        if (refuse-- > 0) {
            sendErrorReply(QStringLiteral("org.bluez.Error.Failed"), QStringLiteral("br-connection-page-timeout"));
        }
    }
};

class SpeakersTest : public QObject
{
    Q_OBJECT

    const QString m_sink = QStringLiteral("0000110b-0000-1000-8000-00805f9b34fb");
    const QString m_mouse = QStringLiteral("00001124-0000-1000-8000-00805f9b34fb");
    QDBusConnection m_bus = QDBusConnection::sessionBus();
    FakeManager m_manager;
    FakeDevice m_speaker;
    QScopedPointer<QTemporaryDir> m_dir;

    QString state() const { return m_dir->filePath(QStringLiteral("state/last-speaker")); }
    QString marker() const { return m_dir->filePath(QStringLiteral("marker")); }

    void put(const QString &file, const QByteArray &text)
    {
        QDir().mkpath(QFileInfo(file).path());
        QFile f(file);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(text);
    }

    QByteArray kept() const
    {
        QFile f(state());
        return f.open(QIODevice::ReadOnly) ? f.readAll().trimmed() : QByteArray();
    }

    void bluetooth(bool powered, bool paired = true, bool otherConnected = false)
    {
        m_manager.objects.clear();
        const QDBusObjectPath adapter(QStringLiteral("/org/bluez/hci0"));
        m_manager.objects[adapter][QStringLiteral("org.bluez.Adapter1")] = {{QStringLiteral("Powered"), powered}};
        m_manager.objects[QDBusObjectPath(QStringLiteral("/org/bluez/hci0/dev_1"))][QStringLiteral("org.bluez.Device1")] = {
            {QStringLiteral("Address"), QStringLiteral("00:11")}, {QStringLiteral("Adapter"), QVariant::fromValue(adapter)}, {QStringLiteral("Paired"), paired},
            {QStringLiteral("Connected"), false}, {QStringLiteral("UUIDs"), QStringList{m_sink}}};
        m_manager.objects[QDBusObjectPath(QStringLiteral("/org/bluez/hci0/dev_2"))][QStringLiteral("org.bluez.Device1")] = {
            {QStringLiteral("Address"), QStringLiteral("00:22")}, {QStringLiteral("Adapter"), QVariant::fromValue(adapter)}, {QStringLiteral("Paired"), true},
            {QStringLiteral("Connected"), otherConnected}, {QStringLiteral("UUIDs"), QStringList{m_sink}}};
    }

    void say(const QString &path, bool connected)
    {
        auto signal = QDBusMessage::createSignal(path, QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("PropertiesChanged"));
        signal << QStringLiteral("org.bluez.Device1") << QVariantMap{{QStringLiteral("Connected"), connected}} << QStringList();
        QVERIFY(m_bus.send(signal));
    }

private Q_SLOTS:
    void initTestCase()
    {
        qDBusRegisterMetaType<Interfaces>();
        qDBusRegisterMetaType<Objects>();
        Speakers::tries = {20, 60, 100, 140};
        QVERIFY(m_bus.registerService(QStringLiteral("org.bluez")));
        QVERIFY(m_bus.registerObject(QStringLiteral("/"), &m_manager, QDBusConnection::ExportAllSlots));
        QVERIFY(m_bus.registerObject(QStringLiteral("/org/bluez/hci0/dev_1"), &m_speaker, QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllProperties));
    }

    void init()
    {
        m_dir.reset(new QTemporaryDir);
        m_speaker.address = QStringLiteral("00:11");
        m_speaker.uuids = {m_sink};
        m_speaker.calls = 0;
        m_speaker.refuse = 0;
        bluetooth(true);
    }

    void callsTheLastOne()
    {
        put(state(), "00:11\n");
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        QTRY_COMPARE(m_speaker.calls, 1);
        QTest::qWait(250);
        QCOMPARE(m_speaker.calls, 1);
    }

    void waitsForTheAdapter()
    {
        put(state(), "00:11\n");
        bluetooth(false);
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        QTest::qWait(45);
        QCOMPARE(m_speaker.calls, 0);
        bluetooth(true);
        QTRY_COMPARE(m_speaker.calls, 1);
    }

    void triesAgainThenGivesUp()
    {
        put(state(), "00:11\n");
        m_speaker.refuse = 99;
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        QTRY_COMPARE(m_speaker.calls, 4);
        QTest::qWait(250);
        QCOMPARE(m_speaker.calls, 4);
    }

    void leavesAnotherAlone()
    {
        put(state(), "00:11\n");
        bluetooth(true, true, true);
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        QTest::qWait(250);
        QCOMPARE(m_speaker.calls, 0);
        QCOMPARE(kept(), QByteArray("00:22"));
    }

    void notWhenRemoved()
    {
        put(state(), "00:11\n");
        bluetooth(true, false);
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        QTest::qWait(250);
        QCOMPARE(m_speaker.calls, 0);
    }

    void onlyOncePerSignIn()
    {
        put(state(), "00:11\n");
        put(marker(), "");
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        QTest::qWait(250);
        QCOMPARE(m_speaker.calls, 0);
    }

    void remembersSpeakersOnly()
    {
        Speakers speakers(m_bus, state(), marker());
        speakers.watch();
        m_speaker.uuids = {m_mouse};
        say(QStringLiteral("/org/bluez/hci0/dev_1"), true);
        QTest::qWait(100);
        QCOMPARE(kept(), QByteArray());
        m_speaker.uuids = {m_mouse, m_sink};
        say(QStringLiteral("/org/bluez/hci0/dev_1"), true);
        QTRY_COMPARE(kept(), QByteArray("00:11"));
        say(QStringLiteral("/org/bluez/hci0/dev_1"), false);
        QTest::qWait(60);
        QCOMPARE(kept(), QByteArray("00:11"));
    }
};

QTEST_GUILESS_MAIN(SpeakersTest)
#include "speakers_test.moc"
