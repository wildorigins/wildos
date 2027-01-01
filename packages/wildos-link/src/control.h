#pragma once

#include "beacon.h"

#include <QDBusContext>
#include <QDBusMessage>
#include <QDBusServiceWatcher>
#include <QDBusVirtualObject>
#include <QHash>
#include <QObject>
#include <QProcess>
#include <QSet>
#include <QTimer>

#include <functional>

class Service;

// What BlueZ sees of this PC as a phone's touchscreen and keyboard: a HID
// service (src/hid.h) and the agent that is asked about the pairing.
class HidObjects : public QDBusVirtualObject
{
    Q_OBJECT

public:
    explicit HidObjects(QObject *parent = nullptr);

    static const QString Root;
    static const QString Agent;

    void send(quint8 report, const QByteArray &data);
    // The phone listens to the touchscreen.
    bool listening() const { return m_listening.contains(m_touch); }
    void reset();

    // Whether the device at that BlueZ path may have the service.
    std::function<bool(const QString &path)> allowed;
    std::function<void(const QDBusMessage &)> agentCalled;

    QString introspect(const QString &path) const override;
    bool handleMessage(const QDBusMessage &message, const QDBusConnection &connection) override;

Q_SIGNALS:
    void listeningChanged();
    // That device has read what this PC is, which only a paired one can.
    void taken(const QString &path);

private:
    struct Attribute {
        QString parent;
        QString uuid;
        QStringList flags;
        QByteArray value;
        bool descriptor = false;
    };

    QString add(const QString &uuid, const QStringList &flags, const QByteArray &value, int report = 0, int kind = 1);
    DBusInterfaces describe(const QString &path) const;

    QMap<QString, Attribute> m_attributes;
    QHash<quint8, QString> m_reports;
    QSet<QString> m_listening;
    QString m_map;
    QString m_touch;
};

// Using a linked phone from this PC. Android lets no app tap in others, so to
// the phone this PC is a Bluetooth touchscreen and keyboard, offered only
// while somebody here is using the phone. Pairing is a second one beside the
// link's own, over Bluetooth, with the same code on both screens.
//
// D-Bus: org.wildos.Link.Control at /org/wildos/Link/Control
// (data/org.wildos.Link.Control.xml).
class Control : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Link.Control")

public:
    // Which Bluetooth device each linked phone is goes in the file.
    Control(Service *service, const QString &file, QObject *parent = nullptr);
    ~Control() override;

public Q_SLOTS:
    QString Look(const QString &id);
    void Start(const QString &id);
    void Stop(const QString &id);
    void Pair(const QString &id);
    void Answer(const QString &id, bool same);
    void TurnOn();
    void Touch(const QString &id, const QList<double> &fingers);
    void Keys(const QString &id, uchar modifiers, const QByteArray &keys);
    void Button(const QString &id, const QString &name);

Q_SIGNALS:
    void StateChanged(const QString &id, const QString &state, const QString &code, bool typed);

private Q_SLOTS:
    void onInterfacesAdded(const QDBusObjectPath &path, const DBusInterfaces &interfaces);
    void onInterfacesRemoved(const QDBusObjectPath &path, const QStringList &interfaces);
    void onPropertiesChanged(const QString &interface, const QVariantMap &changed, const QStringList &invalidated, const QDBusMessage &message);

private:
    struct Device {
        QString address;
        bool connected = false;
        bool paired = false;
    };

    bool mine(const QString &id) const;
    QString address(const QString &id) const;
    void look();
    void update();
    void offer();
    void withdraw();
    void letGo(const QString &id);
    void startRadio();
    void endPairing();
    void agentAsked(const QDBusMessage &message);
    void took(const QString &path);
    void forget(const QString &id);
    bool clear();

    Service *m_service;
    QString m_file;
    HidObjects m_objects;
    QDBusServiceWatcher m_owners;
    QDBusServiceWatcher m_bluez;
    QHash<QString, Device> m_devices;
    QString m_adapter;
    bool m_powered = false;
    bool m_pairable = true;

    QString m_id;
    QString m_owner;
    QString m_state;
    QString m_code;
    bool m_typed = false;
    bool m_registered = false;
    bool m_pairing = false;
    bool m_pairOnceOn = false;
    bool m_agreed = false;
    bool m_failed = false;
    bool m_restorePairable = false;
    QDBusMessage m_question;
    QProcess *m_radio = nullptr;
    QTimer m_pairTimer;
    QTimer m_lostTimer;
    bool m_lost = false;
};
