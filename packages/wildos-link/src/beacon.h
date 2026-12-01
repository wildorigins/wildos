#pragma once

#include <QDBusObjectPath>
#include <QHostAddress>
#include <QObject>
#include <QSet>
#include <QVariantMap>

// How two devices find each other to pair without a cable. The computer in
// pairing mode advertises the pairing service over Bluetooth LE (UUID
// below, from the brief) with its local network address as service data;
// the phone in pairing mode scans for it and opens the pairing connection
// (TCP 1717) to that address. The code compared on both screens is what
// proves the two ends, so the address needs no secrecy. Nothing is
// advertised outside the two minutes of pairing mode.
//
// Service data, 7 bytes: version (1), IPv4 address (4), port (2, big endian).
namespace Beacon
{
extern const QString ServiceUuid;
QByteArray encode(const QHostAddress &address, quint16 port);
bool decode(const QByteArray &data, QHostAddress *address, quint16 *port);
// The address other devices on the local network reach this one at: the
// source address of the default route, or nothing when there is none.
QHostAddress localAddress();
}

using DBusInterfaces = QMap<QString, QVariantMap>;
using DBusObjects = QMap<QDBusObjectPath, DBusInterfaces>;

// The computer's side: registers an LE advertisement with BlueZ while it
// exists. Without a Bluetooth adapter or a network address it does nothing
// and says why in the journal; USB pairing is unaffected.
class BeaconAdvert : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.bluez.LEAdvertisement1")
    Q_PROPERTY(QString Type READ type)
    Q_PROPERTY(QVariantMap ServiceData READ serviceData)

public:
    BeaconAdvert(quint16 port, QObject *parent = nullptr);
    ~BeaconAdvert() override;

    QString type() const { return QStringLiteral("broadcast"); }
    QVariantMap serviceData() const { return m_serviceData; }

public Q_SLOTS:
    void Release();

private:
    QVariantMap m_serviceData;
    QString m_adapter;
    bool m_registered = false;
};

// The phone's side: scans for the computer's advertisement and reports
// each address it carries. Stops scanning when deleted.
class BeaconScan : public QObject
{
    Q_OBJECT

public:
    explicit BeaconScan(QObject *parent = nullptr);
    ~BeaconScan() override;

Q_SIGNALS:
    void found(const QHostAddress &address, quint16 port);

private Q_SLOTS:
    void onInterfacesAdded(const QDBusObjectPath &path, const DBusInterfaces &interfaces);
    void onPropertiesChanged(const QString &interface, const QVariantMap &changed, const QStringList &invalidated);

private:
    void consider(const QVariant &serviceData);

    QString m_adapter;
    bool m_discovering = false;
};

Q_DECLARE_METATYPE(DBusInterfaces)
Q_DECLARE_METATYPE(DBusObjects)
