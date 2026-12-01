#include "beacon.h"

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusMetaType>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QDBusVariant>
#include <QUdpSocket>
#include <QtEndian>

namespace
{
const QString BlueZ = QStringLiteral("org.bluez");
const QString AdvertPath = QStringLiteral("/org/wildos/Link/beacon");

QDBusConnection systemBus()
{
    return QDBusConnection::systemBus();
}

void registerTypes()
{
    static bool done = false;
    if (!done) {
        qDBusRegisterMetaType<DBusInterfaces>();
        qDBusRegisterMetaType<DBusObjects>();
        done = true;
    }
}

// The first adapter object that has the given interface, or empty.
QString adapterWith(const QString &interface)
{
    registerTypes();
    QDBusMessage call = QDBusMessage::createMethodCall(BlueZ, QStringLiteral("/"), QStringLiteral("org.freedesktop.DBus.ObjectManager"),
                                                       QStringLiteral("GetManagedObjects"));
    QDBusReply<DBusObjects> reply = systemBus().call(call, QDBus::Block, 5000);
    if (!reply.isValid()) {
        return {};
    }
    const DBusObjects objects = reply.value();
    for (auto it = objects.cbegin(); it != objects.cend(); ++it) {
        if (it.value().contains(interface)) {
            return it.key().path();
        }
    }
    return {};
}

// BlueZ's ServiceData values arrive as nested D-Bus structures; this finds
// the bytes under the pairing service's UUID, whatever wrapping they come in.
QByteArray bytesFor(const QVariant &serviceData)
{
    QVariantMap map;
    if (serviceData.canConvert<QDBusArgument>()) {
        serviceData.value<QDBusArgument>() >> map;
    } else {
        map = serviceData.toMap();
    }
    QVariant value;
    for (auto it = map.cbegin(); it != map.cend(); ++it) {
        if (it.key().compare(Beacon::ServiceUuid, Qt::CaseInsensitive) == 0) {
            value = it.value();
        }
    }
    if (value.canConvert<QDBusVariant>()) {
        value = value.value<QDBusVariant>().variant();
    }
    if (value.canConvert<QDBusArgument>()) {
        QByteArray bytes;
        value.value<QDBusArgument>() >> bytes;
        return bytes;
    }
    return value.toByteArray();
}
}

namespace Beacon
{
const QString ServiceUuid = QStringLiteral("5c7e0a1d-3b6f-4e2a-9d41-7a2f6c1e8b90");

QByteArray encode(const QHostAddress &address, quint16 port)
{
    QByteArray data(7, '\0');
    data[0] = 1;
    qToBigEndian(address.toIPv4Address(), data.data() + 1);
    qToBigEndian(port, data.data() + 5);
    return data;
}

bool decode(const QByteArray &data, QHostAddress *address, quint16 *port)
{
    if (data.size() < 7 || data.at(0) != 1) {
        return false;
    }
    *address = QHostAddress(qFromBigEndian<quint32>(data.constData() + 1));
    *port = qFromBigEndian<quint16>(data.constData() + 5);
    return *port != 0 && !address->isNull();
}

QHostAddress localAddress()
{
    // Connecting a UDP socket sends nothing; it only picks the route.
    QUdpSocket probe;
    probe.connectToHost(QHostAddress(QStringLiteral("192.0.2.1")), 9);
    if (!probe.waitForConnected(1000)) {
        return {};
    }
    const QHostAddress address = probe.localAddress();
    return address.protocol() == QAbstractSocket::IPv4Protocol && !address.isLoopback() ? address : QHostAddress();
}
}

BeaconAdvert::BeaconAdvert(quint16 port, QObject *parent)
    : QObject(parent)
{
    const QHostAddress address = Beacon::localAddress();
    if (address.isNull()) {
        qWarning("wildos-link: no network address to advertise for pairing");
        return;
    }
    m_serviceData.insert(Beacon::ServiceUuid, Beacon::encode(address, port));
    m_adapter = adapterWith(QStringLiteral("org.bluez.LEAdvertisingManager1"));
    if (m_adapter.isEmpty()) {
        qWarning("wildos-link: no Bluetooth adapter to advertise pairing on");
        return;
    }
    if (!systemBus().registerObject(AdvertPath, this, QDBusConnection::ExportAllProperties | QDBusConnection::ExportAllSlots)) {
        qWarning("wildos-link: could not export the pairing advertisement");
        return;
    }
    QDBusMessage call = QDBusMessage::createMethodCall(BlueZ, m_adapter, QStringLiteral("org.bluez.LEAdvertisingManager1"),
                                                       QStringLiteral("RegisterAdvertisement"));
    call << QVariant::fromValue(QDBusObjectPath(AdvertPath)) << QVariantMap();
    auto *watcher = new QDBusPendingCallWatcher(systemBus().asyncCall(call), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, address](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        if (w->isError()) {
            qWarning("wildos-link: Bluetooth refused the pairing advertisement: %s", qPrintable(w->error().message()));
            return;
        }
        m_registered = true;
        qInfo("wildos-link: advertising pairing at %s", qPrintable(address.toString()));
    });
}

BeaconAdvert::~BeaconAdvert()
{
    if (m_registered) {
        QDBusMessage call = QDBusMessage::createMethodCall(BlueZ, m_adapter, QStringLiteral("org.bluez.LEAdvertisingManager1"),
                                                           QStringLiteral("UnregisterAdvertisement"));
        call << QVariant::fromValue(QDBusObjectPath(AdvertPath));
        systemBus().call(call, QDBus::Block, 2000);
    }
    systemBus().unregisterObject(AdvertPath);
}

void BeaconAdvert::Release()
{
    m_registered = false;
}

BeaconScan::BeaconScan(QObject *parent)
    : QObject(parent)
{
    registerTypes();
    m_adapter = adapterWith(QStringLiteral("org.bluez.Adapter1"));
    if (m_adapter.isEmpty()) {
        qWarning("wildos-link: no Bluetooth adapter to look for a computer with");
        return;
    }
    QDBusConnection bus = systemBus();
    bus.connect(BlueZ, QStringLiteral("/"), QStringLiteral("org.freedesktop.DBus.ObjectManager"), QStringLiteral("InterfacesAdded"), this,
                SLOT(onInterfacesAdded(QDBusObjectPath, DBusInterfaces)));
    bus.connect(BlueZ, QString(), QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("PropertiesChanged"), this,
                SLOT(onPropertiesChanged(QString, QVariantMap, QStringList)));

    // No UUIDs in the filter: BlueZ matches it against advertised service
    // UUIDs only, and the beacon carries its UUID as service data.
    QVariantMap filter;
    filter.insert(QStringLiteral("Transport"), QStringLiteral("le"));
    filter.insert(QStringLiteral("DuplicateData"), true);
    QDBusMessage setFilter =
        QDBusMessage::createMethodCall(BlueZ, m_adapter, QStringLiteral("org.bluez.Adapter1"), QStringLiteral("SetDiscoveryFilter"));
    setFilter << filter;
    bus.call(setFilter, QDBus::Block, 3000);
    QDBusMessage start = QDBusMessage::createMethodCall(BlueZ, m_adapter, QStringLiteral("org.bluez.Adapter1"), QStringLiteral("StartDiscovery"));
    const QDBusMessage reply = bus.call(start, QDBus::Block, 3000);
    if (reply.type() == QDBusMessage::ErrorMessage) {
        qWarning("wildos-link: could not scan for a computer: %s", qPrintable(reply.errorMessage()));
        return;
    }
    m_discovering = true;
    qInfo("wildos-link: looking for a computer in pairing mode over Bluetooth");

    // A computer BlueZ already knows raises no signal until its data
    // changes. An address left from an older scan may be stale; that only
    // costs a failed dial.
    QDBusMessage call = QDBusMessage::createMethodCall(BlueZ, QStringLiteral("/"), QStringLiteral("org.freedesktop.DBus.ObjectManager"),
                                                       QStringLiteral("GetManagedObjects"));
    QDBusReply<DBusObjects> objects = bus.call(call, QDBus::Block, 3000);
    if (objects.isValid()) {
        for (const DBusInterfaces &interfaces : objects.value()) {
            onInterfacesAdded(QDBusObjectPath(), interfaces);
        }
    }
}

BeaconScan::~BeaconScan()
{
    if (m_discovering) {
        QDBusMessage stop = QDBusMessage::createMethodCall(BlueZ, m_adapter, QStringLiteral("org.bluez.Adapter1"), QStringLiteral("StopDiscovery"));
        systemBus().call(stop, QDBus::Block, 2000);
    }
}

void BeaconScan::onInterfacesAdded(const QDBusObjectPath &, const DBusInterfaces &interfaces)
{
    const QVariantMap device = interfaces.value(QStringLiteral("org.bluez.Device1"));
    if (device.contains(QStringLiteral("ServiceData"))) {
        consider(device.value(QStringLiteral("ServiceData")));
    }
}

void BeaconScan::onPropertiesChanged(const QString &interface, const QVariantMap &changed, const QStringList &)
{
    if (interface == QLatin1String("org.bluez.Device1") && changed.contains(QStringLiteral("ServiceData"))) {
        consider(changed.value(QStringLiteral("ServiceData")));
    }
}

void BeaconScan::consider(const QVariant &serviceData)
{
    QHostAddress address;
    quint16 port = 0;
    if (Beacon::decode(bytesFor(serviceData), &address, &port)) {
        Q_EMIT found(address, port);
    }
}
