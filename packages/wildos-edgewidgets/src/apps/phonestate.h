#pragma once

#include <QDateTime>
#include <QFileSystemWatcher>
#include <QObject>
#include <QQmlEngine>

// The linked phone for the Phone widget: its name, whether it is in reach,
// its battery, the newest text that came in and the last missed call. The
// paired list is read from wildos-link's own file, and the service is only
// talked to once a phone is there, as the taskbar's phone icon does. The
// newest text and missed call are kept in a small file so they survive a
// restart; a one-time code is kept as "Verification code", never the code.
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

    // Opens Settings at the phone's page.
    Q_INVOKABLE void open() const;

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
};
