#pragma once

#include <QDateTime>
#include <QFileSystemWatcher>
#include <QObject>
#include <QQmlEngine>
#include <QUrl>

// The linked phone for the Phone widget: its name, whether it is in reach,
// its battery, the newest text that came in and the last missed call. The
// paired list is read from wildos-link's own file, and the service is only
// talked to once a phone is there, as the taskbar's phone icon does. The
// newest text and missed call are kept in a small file so they survive a
// restart; a one-time code is kept as "Verification code", never the code.
//
// The phone sends a small picture of its home screen (wildos.screen with a
// JPEG) by itself each time it connects; it is never a picture of an app or
// the lock screen. The PC also asks once on reconnecting while a Phone
// widget is on screen (wildos.screen.request), which the phone answers with
// the same picture, or "unavailable" until it has made one. The newest
// picture is kept in the user's cache, so it is there after a restart and
// while the phone is out of reach, until the phone is unpaired.
// The newest picture of the phone's home screen, one for every Phone widget
// (there can be one on each edge): asked for at most every 20 seconds,
// fetched once per answer, kept as one file in the cache with the phone's id
// beside it.
class PhoneScreen : public QObject
{
    Q_OBJECT

public:
    static PhoneScreen *instance();
    QUrl url() const { return m_url; }
    void request(const QString &deviceId);
    void receive(const QString &deviceId, qint64 packetId, bool hasPayload, bool unavailable);
    // The picture kept from before, if it is this phone's.
    void restore(const QString &deviceId);

Q_SIGNALS:
    void changed();
    // One Phone widget was clicked: what was new is seen on every edge.
    void seen();

private:
    void fetch(const QString &deviceId, qint64 packetId);

    QUrl m_url;
    int m_count = 0;
    bool m_fetching = false;
    qint64 m_lastRequest = 0;
    qint64 m_lastPacket = 0;
    QString m_deviceId;
};

class PhoneState : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // A phone is paired.
    Q_PROPERTY(bool available READ available NOTIFY changed)
    Q_PROPERTY(bool reachable READ reachable NOTIFY changed)
    Q_PROPERTY(QString name READ name NOTIFY changed)
    // -1 while unknown or out of reach.
    Q_PROPERTY(int battery READ battery NOTIFY changed)
    Q_PROPERTY(bool charging READ charging NOTIFY changed)
    // Signal bars 0 to 4, -1 while the phone reports no mobile network.
    Q_PROPERTY(int signal READ signal NOTIFY changed)
    // Empty until a text comes in.
    Q_PROPERTY(QString messageFrom READ messageFrom NOTIFY changed)
    Q_PROPERTY(QString messageText READ messageText NOTIFY changed)
    // Empty until a call is missed.
    Q_PROPERTY(QString callFrom READ callFrom NOTIFY changed)
    Q_PROPERTY(QDateTime callWhen READ callWhen NOTIFY changed)
    // The newest text and the last missed call while not yet seen: clicking
    // the widget marks them seen, and they stop counting as new after a day.
    Q_PROPERTY(bool messageNew READ messageNew NOTIFY changed)
    Q_PROPERTY(bool callNew READ callNew NOTIFY changed)
    // The newest picture of the phone's screen, empty while there is none.
    Q_PROPERTY(QUrl screen READ screen NOTIFY changed)
    Q_PROPERTY(bool watching READ watching WRITE setWatching NOTIFY changed)

public:
    explicit PhoneState(QObject *parent = nullptr);

    bool available() const { return !m_id.isEmpty(); }
    bool reachable() const { return m_reachable; }
    QString name() const { return m_name; }
    int battery() const { return m_battery; }
    bool charging() const { return m_charging; }
    int signal() const { return m_signal; }
    QString messageFrom() const { return m_messageFrom; }
    QString messageText() const { return m_messageText; }
    QString callFrom() const { return m_callFrom; }
    QDateTime callWhen() const { return m_callWhen; }
    bool messageNew() const;
    bool callNew() const;
    bool hasNews() const { return messageNew() || callNew(); }
    QUrl screen() const { return PhoneScreen::instance()->url(); }
    bool watching() const { return m_watching; }
    void setWatching(bool watching);

    // Opens Settings at the phone's page, and marks what was new as seen.
    Q_INVOKABLE void open();

Q_SIGNALS:
    void changed();

private Q_SLOTS:
    void onDeviceChanged(const QString &id, const QVariantMap &device);
    void onDeviceRemoved(const QString &id);
    void onPacket(const QString &type, const QString &id, const QString &body, qint64 packetId, bool hasPayload);

private:
    void readPaired();
    void connectService();
    void apply(const QVariantMap &device);
    void load();
    void save() const;
    void requestScreen();
    void markSeen();

    QString m_directory;
    QString m_stateFile;
    QFileSystemWatcher m_watcher;
    bool m_connected = false;
    QString m_id;
    QString m_name;
    bool m_reachable = false;
    int m_battery = -1;
    bool m_charging = false;
    int m_signal = -1;
    QString m_messageFrom;
    QString m_messageText;
    qint64 m_messageDate = 0;
    QString m_callFrom;
    QDateTime m_callWhen;
    qint64 m_seenMessage = 0;
    qint64 m_seenCall = 0;
    bool m_watching = false;
};
