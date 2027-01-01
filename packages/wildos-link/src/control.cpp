#include "control.h"

#include "hid.h"
#include "packet.h"
#include "service.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMetaType>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QSettings>

#include <fcntl.h>
#include <linux/rfkill.h>
#include <unistd.h>

namespace
{
const QString BlueZ = QStringLiteral("org.bluez");
const QString AdapterInterface = QStringLiteral("org.bluez.Adapter1");
const QString DeviceInterface = QStringLiteral("org.bluez.Device1");
const QString ServiceInterface = QStringLiteral("org.bluez.GattService1");
const QString CharacteristicInterface = QStringLiteral("org.bluez.GattCharacteristic1");
const QString DescriptorInterface = QStringLiteral("org.bluez.GattDescriptor1");
const QString AgentInterface = QStringLiteral("org.bluez.Agent1");
const QString Properties = QStringLiteral("org.freedesktop.DBus.Properties");
const QString ObjectManager = QStringLiteral("org.freedesktop.DBus.ObjectManager");
const QString Rejected = QStringLiteral("org.bluez.Error.Rejected");
const QString Radio = QStringLiteral("/usr/libexec/wildos/wildos-link-radio");
constexpr int PairMs = 150 * 1000;
constexpr int LostMs = 20 * 1000;

QDBusConnection bus()
{
    return QDBusConnection::systemBus();
}

QString uuid(const char *number)
{
    return QStringLiteral("0000%1-0000-1000-8000-00805f9b34fb").arg(QLatin1String(number));
}

QDBusMessage to(const QString &path, const QString &interface, const QString &method, const QVariantList &arguments = {})
{
    QDBusMessage call = QDBusMessage::createMethodCall(BlueZ, path, interface, method);
    call.setArguments(arguments);
    return call;
}

void set(const QString &path, const QString &interface, const QString &name, const QVariant &value)
{
    bus().asyncCall(to(path, Properties, QStringLiteral("Set"), {interface, name, QVariant::fromValue(QDBusVariant(value))}));
}

QVariant path(const QString &path)
{
    return QVariant::fromValue(QDBusObjectPath(path));
}
}

const QString HidObjects::Root = QStringLiteral("/org/wildos/Link/hid");
const QString HidObjects::Agent = QStringLiteral("/org/wildos/Link/hid/agent");

HidObjects::HidObjects(QObject *parent)
    : QDBusVirtualObject(parent)
{
    qDBusRegisterMetaType<DBusInterfaces>();
    qDBusRegisterMetaType<DBusObjects>();
    const QString read = QStringLiteral("encrypt-read");
    const QString notify = QStringLiteral("encrypt-notify");
    const QString blind = QStringLiteral("write-without-response");
    // HID 1.11, no country, can wake the phone and is normally connectable.
    add(uuid("2a4a"), {read}, QByteArray("\x11\x01\x00\x03", 4));
    m_map = add(uuid("2a4b"), {read}, Hid::descriptor());
    add(uuid("2a4c"), {blind}, QByteArray(1, '\0'));
    add(uuid("2a4e"), {read, blind}, QByteArray(1, '\1'));
    for (const Hid::Report report : {Hid::Touch, Hid::Keyboard, Hid::Consumer}) {
        m_reports.insert(report, add(uuid("2a4d"), {read, notify}, QByteArray(Hid::size(report), '\0'), report));
    }
    m_touch = m_reports.value(Hid::Touch);
    add(uuid("2a4d"), {read, QStringLiteral("encrypt-write")}, QByteArray(1, '\2'), Hid::MaxContacts, 3);
}

QString HidObjects::add(const QString &uuid, const QStringList &flags, const QByteArray &value, int report, int kind)
{
    const QString service = Root + QStringLiteral("/service0");
    const QString path = QStringLiteral("%1/char%2").arg(service).arg(m_attributes.size(), 2, 10, QLatin1Char('0'));
    m_attributes.insert(path, {service, uuid, flags, value});
    if (report) {
        // Which report this is: its number, then 1 for input or 3 for feature.
        m_attributes.insert(path + QStringLiteral("/desc0"),
                            {path, ::uuid("2908"), {QStringLiteral("encrypt-read")}, QByteArray(1, char(report)) + char(kind), true});
    }
    return path;
}

DBusInterfaces HidObjects::describe(const QString &path) const
{
    const auto it = m_attributes.constFind(path);
    if (it == m_attributes.cend()) {
        return {{ServiceInterface, {{QStringLiteral("UUID"), uuid("1812")}, {QStringLiteral("Primary"), true}}}};
    }
    QVariantMap properties{{QStringLiteral("UUID"), it->uuid}, {QStringLiteral("Flags"), it->flags}};
    properties.insert(it->descriptor ? QStringLiteral("Characteristic") : QStringLiteral("Service"), ::path(it->parent));
    return {{it->descriptor ? DescriptorInterface : CharacteristicInterface, properties}};
}

QString HidObjects::introspect(const QString &) const
{
    return {};
}

void HidObjects::reset()
{
    m_listening.clear();
}

void HidObjects::send(quint8 report, const QByteArray &data)
{
    const QString path = m_reports.value(report);
    m_attributes[path].value = data;
    QDBusMessage signal = QDBusMessage::createSignal(path, Properties, QStringLiteral("PropertiesChanged"));
    signal << CharacteristicInterface << QVariantMap{{QStringLiteral("Value"), data}} << QStringList();
    bus().send(signal);
}

bool HidObjects::handleMessage(const QDBusMessage &message, const QDBusConnection &connection)
{
    const QString path = message.path();
    const QString member = message.member();
    // Anything on this PC can call these; only BlueZ has business to.
    const QString bluez = bus().interface()->serviceOwner(BlueZ);
    if (message.service() != bluez || bluez.isEmpty()) {
        return false;
    }
    if (path == Agent) {
        if (message.interface() == AgentInterface && agentCalled) {
            agentCalled(message);
            return true;
        }
        return false;
    }
    if (member == QLatin1String("GetManagedObjects") && path == Root) {
        DBusObjects objects;
        const QString service = Root + QStringLiteral("/service0");
        objects.insert(QDBusObjectPath(service), describe(service));
        for (auto it = m_attributes.cbegin(); it != m_attributes.cend(); ++it) {
            objects.insert(QDBusObjectPath(it.key()), describe(it.key()));
        }
        return connection.send(message.createReply(QVariant::fromValue(objects)));
    }
    if (member == QLatin1String("GetAll") && !message.arguments().isEmpty()) {
        return connection.send(message.createReply(QVariant(describe(path).value(message.arguments().constFirst().toString()))));
    }
    const auto it = m_attributes.find(path);
    if (it == m_attributes.end()) {
        return false;
    }
    if (member == QLatin1String("ReadValue") || member == QLatin1String("WriteValue")) {
        const bool reading = member == QLatin1String("ReadValue");
        const QVariantMap options = qdbus_cast<QVariantMap>(message.arguments().value(reading ? 0 : 1));
        const QString device = options.value(QStringLiteral("device")).value<QDBusObjectPath>().path();
        if (!allowed || !allowed(device)) {
            return connection.send(message.createErrorReply(QStringLiteral("org.bluez.Error.NotAuthorized"), QStringLiteral("Not this device")));
        }
        if (!reading) {
            return connection.send(message.createReply());
        }
        const int offset = options.value(QStringLiteral("offset")).toInt();
        if (offset > it->value.size()) {
            return connection.send(message.createErrorReply(QStringLiteral("org.bluez.Error.InvalidOffset"), QStringLiteral("Past the end")));
        }
        const bool sent = connection.send(message.createReply(it->value.mid(offset)));
        if (path == m_map) {
            Q_EMIT taken(device);
        }
        return sent;
    }
    if (member == QLatin1String("StartNotify") || member == QLatin1String("StopNotify")) {
        if (member == QLatin1String("StartNotify")) {
            m_listening.insert(path);
        } else {
            m_listening.remove(path);
        }
        const bool sent = connection.send(message.createReply());
        Q_EMIT listeningChanged();
        return sent;
    }
    return false;
}

Control::Control(Service *service, const QString &file, QObject *parent)
    : QObject(parent ? parent : service)
    , m_service(service)
    , m_file(file)
    , m_owners(QString(), QDBusConnection::sessionBus(), QDBusServiceWatcher::WatchForUnregistration)
    , m_bluez(BlueZ, bus(), QDBusServiceWatcher::WatchForOwnerChange)
{
    bus().registerVirtualObject(HidObjects::Root, &m_objects, QDBusConnection::SubPath);
    m_objects.allowed = [this](const QString &path) {
        if (m_id.isEmpty()) {
            return false;
        }
        return m_agreed || (!address(m_id).isEmpty() && m_devices.value(path).address == address(m_id));
    };
    m_objects.agentCalled = [this](const QDBusMessage &message) {
        agentAsked(message);
    };
    connect(&m_objects, &HidObjects::taken, this, &Control::took);
    connect(&m_objects, &HidObjects::listeningChanged, this, &Control::update);

    m_pairTimer.setSingleShot(true);
    m_pairTimer.setInterval(PairMs);
    connect(&m_pairTimer, &QTimer::timeout, this, [this] {
        endPairing();
        update();
    });
    m_lostTimer.setSingleShot(true);
    m_lostTimer.setInterval(LostMs);
    connect(&m_lostTimer, &QTimer::timeout, this, [this] {
        m_lost = true;
        update();
    });
    connect(&m_owners, &QDBusServiceWatcher::serviceUnregistered, this, [this](const QString &name) {
        if (name == m_owner) {
            Stop(m_id);
        }
    });
    connect(&m_bluez, &QDBusServiceWatcher::serviceOwnerChanged, this, [this](const QString &, const QString &, const QString &owner) {
        m_registered = false;
        m_objects.reset();
        m_adapter.clear();
        m_powered = false;
        m_devices.clear();
        if (!m_id.isEmpty()) {
            withdraw();
            if (!owner.isEmpty()) {
                look();
            }
            update();
        }
    });
    connect(service, &Service::DeviceRemoved, this, [this](const QString &id) {
        Stop(id);
        look();
        forget(id);
    });
    QDBusConnection::sessionBus().registerObject(QStringLiteral("/org/wildos/Link/Control"), this,
                                                 QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllSignals);
}

Control::~Control()
{
    withdraw();
}

// Only the program that started it may use it.
bool Control::mine(const QString &id) const
{
    return !id.isEmpty() && id == m_id && (!calledFromDBus() || message().service() == m_owner);
}

QString Control::address(const QString &id) const
{
    return QSettings(m_file, QSettings::IniFormat).value(id + QStringLiteral("/address")).toString();
}

// The adapter and the devices BlueZ knows, and from then on their changes.
void Control::look()
{
    m_devices.clear();
    m_adapter.clear();
    m_powered = false;
    QDBusConnection system = bus();
    system.connect(BlueZ, QStringLiteral("/"), ObjectManager, QStringLiteral("InterfacesAdded"), this, SLOT(onInterfacesAdded(QDBusObjectPath, DBusInterfaces)));
    system.connect(BlueZ, QStringLiteral("/"), ObjectManager, QStringLiteral("InterfacesRemoved"), this, SLOT(onInterfacesRemoved(QDBusObjectPath, QStringList)));
    system.connect(BlueZ, QString(), Properties, QStringLiteral("PropertiesChanged"), this,
                   SLOT(onPropertiesChanged(QString, QVariantMap, QStringList, QDBusMessage)));
    const QDBusReply<DBusObjects> reply = system.call(to(QStringLiteral("/"), ObjectManager, QStringLiteral("GetManagedObjects")), QDBus::Block, 3000);
    const DBusObjects objects = reply.value();
    for (auto it = objects.cbegin(); it != objects.cend(); ++it) {
        onInterfacesAdded(it.key(), it.value());
    }
}

void Control::onInterfacesAdded(const QDBusObjectPath &path, const DBusInterfaces &interfaces)
{
    const QVariantMap adapter = interfaces.value(AdapterInterface);
    if (!adapter.isEmpty() && m_adapter.isEmpty()) {
        m_adapter = path.path();
        m_powered = adapter.value(QStringLiteral("Powered")).toBool();
        m_pairable = adapter.value(QStringLiteral("Pairable")).toBool();
        update();
    }
    const QVariantMap device = interfaces.value(DeviceInterface);
    if (!device.isEmpty()) {
        m_devices.insert(path.path(), {device.value(QStringLiteral("Address")).toString(), device.value(QStringLiteral("Connected")).toBool(),
                                       device.value(QStringLiteral("Paired")).toBool()});
    }
}

void Control::onInterfacesRemoved(const QDBusObjectPath &path, const QStringList &interfaces)
{
    if (interfaces.contains(DeviceInterface)) {
        m_devices.remove(path.path());
        update();
    }
    if (interfaces.contains(AdapterInterface) && path.path() == m_adapter) {
        withdraw();
        look();
        update();
    }
}

void Control::onPropertiesChanged(const QString &interface, const QVariantMap &changed, const QStringList &, const QDBusMessage &message)
{
    if (interface == AdapterInterface && message.path() == m_adapter) {
        m_pairable = changed.value(QStringLiteral("Pairable"), m_pairable).toBool();
        if (changed.contains(QStringLiteral("Powered"))) {
            m_powered = changed.value(QStringLiteral("Powered")).toBool();
            if (!m_powered) {
                withdraw();
            }
            m_failed = false;
            update();
            if (m_powered && m_pairOnceOn) {
                Pair(m_id);
            }
        }
    } else if (interface == DeviceInterface && m_devices.contains(message.path())) {
        Device &device = m_devices[message.path()];
        device.address = changed.value(QStringLiteral("Address"), device.address).toString();
        device.connected = changed.value(QStringLiteral("Connected"), device.connected).toBool();
        device.paired = changed.value(QStringLiteral("Paired"), device.paired).toBool();
        if (changed.contains(QStringLiteral("Connected"))) {
            update();
        }
    }
}

void Control::update()
{
    if (m_id.isEmpty()) {
        return;
    }
    const QString known = address(m_id);
    bool connected = false;
    for (const Device &device : std::as_const(m_devices)) {
        connected = connected || (device.connected && !known.isEmpty() && device.address == known);
    }
    QString state;
    if (m_adapter.isEmpty()) {
        state = QStringLiteral("none");
    } else if (!m_powered) {
        state = QStringLiteral("off");
    } else if (m_failed) {
        state = QStringLiteral("failed");
    } else if (m_pairing) {
        state = m_code.isEmpty() || m_agreed ? QStringLiteral("pairing") : QStringLiteral("code");
    } else if (known.isEmpty()) {
        state = QStringLiteral("unpaired");
    } else {
        // Anyone may have turned Bluetooth on again since.
        offer();
        state = connected && m_objects.listening() ? QStringLiteral("ready") : m_lost ? QStringLiteral("lost") : QStringLiteral("connecting");
    }
    if (state == QLatin1String("connecting")) {
        if (!m_lostTimer.isActive()) {
            m_lostTimer.start();
        }
    } else if (state != QLatin1String("lost")) {
        m_lostTimer.stop();
        m_lost = false;
    }
    if (state != m_state || state == QLatin1String("code")) {
        m_state = state;
        const bool code = state == QLatin1String("code");
        Q_EMIT StateChanged(m_id, state, code ? m_code : QString(), code && m_typed);
    }
}

QString Control::Look(const QString &id)
{
    if (id == m_id && !m_state.isEmpty()) {
        return m_state;
    }
    look();
    return m_adapter.isEmpty() ? QStringLiteral("none")
        : address(id).isEmpty() ? QStringLiteral("unpaired")
        : m_powered             ? QStringLiteral("idle")
                                : QStringLiteral("off");
}

void Control::Start(const QString &id)
{
    if (id.isEmpty()) {
        return;
    }
    if (!m_id.isEmpty() && m_id != id) {
        Stop(m_id);
    }
    m_id = id;
    m_state.clear();
    m_failed = false;
    m_lost = false;
    m_pairOnceOn = false;
    if (calledFromDBus()) {
        m_owner = message().service();
        m_owners.setWatchedServices({m_owner});
    }
    look();
    update();
}

void Control::Stop(const QString &id)
{
    if (id.isEmpty() || id != m_id || (calledFromDBus() && message().service() != m_owner)) {
        return;
    }
    QProcess *radio = m_radio;
    withdraw();
    if (radio) {
        // Not before the advert is gone, or the phone is back at once.
        connect(radio, &QProcess::finished, this, [this, id] {
            letGo(id);
        });
    }
    m_id.clear();
    m_owner.clear();
    m_state.clear();
    m_owners.setWatchedServices({});
    m_lostTimer.stop();
    Q_EMIT StateChanged(id, QStringLiteral("idle"), {}, false);
}

// Without this the phone may keep a keyboard that is no longer there and hide
// its own. Sound from the phone uses the same connection, so that is left
// alone.
void Control::letGo(const QString &id)
{
    const QString known = address(id);
    if (id == m_id || known.isEmpty()) {
        return;
    }
    auto *watcher = new QDBusPendingCallWatcher(bus().asyncCall(to(QStringLiteral("/"), ObjectManager, QStringLiteral("GetManagedObjects"))), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, id, known](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        const QDBusPendingReply<DBusObjects> reply = *w;
        const DBusObjects objects = reply.isValid() ? reply.value() : DBusObjects();
        QString device;
        for (auto it = objects.cbegin(); it != objects.cend(); ++it) {
            const QVariantMap found = it.value().value(DeviceInterface);
            if (found.value(QStringLiteral("Address")).toString() == known && found.value(QStringLiteral("Connected")).toBool()) {
                device = it.key().path();
            }
        }
        if (device.isEmpty() || id == m_id) {
            return;
        }
        for (auto it = objects.cbegin(); it != objects.cend(); ++it) {
            if (it.key().path().startsWith(device + QLatin1Char('/')) && it.value().contains(QStringLiteral("org.bluez.MediaTransport1"))) {
                return;
            }
        }
        bus().asyncCall(to(device, DeviceInterface, QStringLiteral("Disconnect")));
    });
}

void Control::offer()
{
    if (m_registered || m_adapter.isEmpty() || !m_powered) {
        return;
    }
    m_registered = true;
    m_objects.reset();
    auto *watcher = new QDBusPendingCallWatcher(
        bus().asyncCall(to(m_adapter, QStringLiteral("org.bluez.GattManager1"), QStringLiteral("RegisterApplication"), {path(HidObjects::Root), QVariantMap()})), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        if (w->isError() && m_registered) {
            qWarning("wildos-link: Bluetooth refused the touchscreen: %s", qPrintable(w->error().message()));
            withdraw();
            m_failed = true;
            update();
        }
    });
    startRadio();
}

void Control::startRadio()
{
    const QDBusReply<QVariant> name = bus().call(to(m_adapter, Properties, QStringLiteral("Get"), {AdapterInterface, QStringLiteral("Alias")}), QDBus::Block, 2000);
    const QStringList arguments{m_adapter.section(QStringLiteral("/hci"), -1), name.value().toString()};
    m_radio = new QProcess(this);
    QProcess *radio = m_radio;
    radio->setProcessChannelMode(QProcess::ForwardedErrorChannel);
    const auto ended = [this, radio] {
        radio->deleteLater();
        if (m_radio == radio) {
            qWarning("wildos-link: the Bluetooth helper ended");
            m_radio = nullptr;
            withdraw();
            m_failed = true;
            update();
        }
    };
    connect(radio, &QProcess::finished, this, ended);
    connect(radio, &QProcess::errorOccurred, this, [ended](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            ended();
        }
    });
    if (::geteuid() == 0) {
        radio->start(Radio, arguments);
    } else {
        radio->start(QStringLiteral("pkexec"), QStringList{Radio} + arguments);
    }
}

void Control::withdraw()
{
    endPairing();
    if (m_radio) {
        // It puts the adapter back as it was once its input closes.
        QProcess *radio = m_radio;
        m_radio = nullptr;
        radio->setParent(nullptr);
        radio->closeWriteChannel();
    }
    if (m_registered) {
        m_registered = false;
        m_objects.reset();
        bus().asyncCall(to(m_adapter, QStringLiteral("org.bluez.GattManager1"), QStringLiteral("UnregisterApplication"), {path(HidObjects::Root)}));
    }
}

void Control::Pair(const QString &id)
{
    if (!mine(id) || m_pairing) {
        return;
    }
    if (m_adapter.isEmpty() || !m_powered) {
        m_pairOnceOn = true;
        TurnOn();
        return;
    }
    m_pairOnceOn = false;
    withdraw();
    forget(id);
    m_failed = false;
    m_lost = false;
    m_pairing = true;
    offer();
    if (m_radio) {
        m_radio->write("pair on\n");
    }
    m_restorePairable = !m_pairable;
    if (m_restorePairable) {
        set(m_adapter, AdapterInterface, QStringLiteral("Pairable"), true);
    }
    bus().asyncCall(to(QStringLiteral("/org/bluez"), QStringLiteral("org.bluez.AgentManager1"), QStringLiteral("RegisterAgent"),
                       {path(HidObjects::Agent), QStringLiteral("DisplayYesNo")}));
    bus().asyncCall(to(QStringLiteral("/org/bluez"), QStringLiteral("org.bluez.AgentManager1"), QStringLiteral("RequestDefaultAgent"), {path(HidObjects::Agent)}));
    m_pairTimer.start();
    // Nothing on the phone would say that anything is wanted of it.
    m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.live.pair"), {{QStringLiteral("on"), true}}));
    update();
}

void Control::endPairing()
{
    if (!m_pairing) {
        return;
    }
    m_pairing = false;
    m_service->sendPacket(m_id, Packet::make(QStringLiteral("wildos.live.pair"), {{QStringLiteral("on"), false}}));
    m_agreed = false;
    m_code.clear();
    m_pairTimer.stop();
    if (m_question.type() == QDBusMessage::MethodCallMessage) {
        bus().send(m_question.createErrorReply(Rejected, QStringLiteral("No")));
        m_question = {};
    }
    if (m_radio) {
        m_radio->write("pair off\n");
    }
    bus().asyncCall(to(QStringLiteral("/org/bluez"), QStringLiteral("org.bluez.AgentManager1"), QStringLiteral("UnregisterAgent"), {path(HidObjects::Agent)}));
    if (m_restorePairable) {
        m_restorePairable = false;
        set(m_adapter, AdapterInterface, QStringLiteral("Pairable"), false);
    }
}

void Control::agentAsked(const QDBusMessage &message)
{
    const QString member = message.member();
    if (member == QLatin1String("RequestConfirmation") && m_pairing && m_code.isEmpty()) {
        m_question = message;
        m_typed = false;
        m_code = QStringLiteral("%1").arg(message.arguments().value(1).toUInt(), 6, 10, QLatin1Char('0'));
        update();
        return;
    }
    // A phone without the newer kind of pairing has the code typed into it.
    if (member == QLatin1String("DisplayPasskey") && m_pairing) {
        bus().send(message.createReply());
        if (message.arguments().value(2).toUInt() == 0 && m_code.isEmpty()) {
            m_typed = true;
            m_code = QStringLiteral("%1").arg(message.arguments().value(1).toUInt(), 6, 10, QLatin1Char('0'));
            update();
        }
        return;
    }
    if (member == QLatin1String("Cancel") || member == QLatin1String("Release")) {
        bus().send(message.createReply());
        if (!m_agreed) {
            m_question = {};
            m_code.clear();
            update();
        }
        return;
    }
    bus().send(message.createErrorReply(Rejected, QStringLiteral("Not while a phone is being paired")));
}

void Control::Answer(const QString &id, bool same)
{
    if (!mine(id) || !m_pairing) {
        return;
    }
    if (!same) {
        withdraw();
        update();
        return;
    }
    if (m_question.type() == QDBusMessage::MethodCallMessage) {
        m_agreed = true;
        bus().send(m_question.createReply());
        m_question = {};
        update();
    }
}

void Control::took(const QString &path)
{
    if (!m_pairing || !m_agreed) {
        return;
    }
    const QString found = m_devices.value(path).address;
    if (found.isEmpty()) {
        return;
    }
    QSettings settings(m_file, QSettings::IniFormat);
    settings.setValue(m_id + QStringLiteral("/address"), found);
    settings.sync();
    endPairing();
    update();
}

// Ends the Bluetooth pairing with that phone as well, so that it does not stay
// behind in Bluetooth settings.
void Control::forget(const QString &id)
{
    const QString known = address(id);
    if (known.isEmpty()) {
        return;
    }
    QSettings(m_file, QSettings::IniFormat).remove(id);
    for (auto it = m_devices.cbegin(); it != m_devices.cend(); ++it) {
        if (it->address == known) {
            bus().asyncCall(to(m_adapter, AdapterInterface, QStringLiteral("RemoveDevice"), {path(it.key())}));
        }
    }
}

void Control::TurnOn()
{
    // A radio switched off in software refuses to power up until it is let.
    const int fd = ::open("/dev/rfkill", O_WRONLY | O_CLOEXEC);
    if (fd >= 0) {
        rfkill_event event{};
        event.type = RFKILL_TYPE_BLUETOOTH;
        event.op = RFKILL_OP_CHANGE_ALL;
        if (::write(fd, &event, RFKILL_EVENT_SIZE_V1) < 0) {
            qWarning("wildos-link: could not let Bluetooth on");
        }
        ::close(fd);
    }
    if (m_adapter.isEmpty()) {
        look();
    }
    if (!m_adapter.isEmpty()) {
        set(m_adapter, AdapterInterface, QStringLiteral("Powered"), true);
    }
}

// Reports go to every device that listens, so another phone that is still
// connected from before goes first.
bool Control::clear()
{
    const QString known = address(m_id);
    const QSettings settings(m_file, QSettings::IniFormat);
    QSet<QString> others;
    const QStringList ids = settings.childGroups();
    for (const QString &id : ids) {
        others.insert(settings.value(id + QStringLiteral("/address")).toString());
    }
    others.remove(known);
    bool alone = true;
    for (auto it = m_devices.cbegin(); it != m_devices.cend(); ++it) {
        if (it->connected && others.contains(it->address)) {
            bus().asyncCall(to(it.key(), DeviceInterface, QStringLiteral("Disconnect")));
            alone = false;
        }
    }
    return alone;
}

void Control::Touch(const QString &id, const QList<double> &fingers)
{
    if (!mine(id) || m_state != QLatin1String("ready") || !clear()) {
        return;
    }
    QList<Hid::Finger> down;
    for (qsizetype at = 0; at + 2 < fingers.size() && down.size() < 2; at += 3) {
        down.append({fingers[at] > 0, fingers[at + 1], fingers[at + 2]});
    }
    m_objects.send(Hid::Touch, Hid::touch(down));
}

void Control::Keys(const QString &id, uchar modifiers, const QByteArray &keys)
{
    if (mine(id) && m_state == QLatin1String("ready") && clear()) {
        m_objects.send(Hid::Keyboard, Hid::keyboard(modifiers, keys));
    }
}

void Control::Button(const QString &id, const QString &name)
{
    const quint16 button = name == QLatin1String("back") ? Hid::Back
        : name == QLatin1String("home")                  ? Hid::Home
        : name == QLatin1String("recent")                ? Hid::Recent
                                                         : 0;
    if (button && mine(id) && m_state == QLatin1String("ready") && clear()) {
        m_objects.send(Hid::Consumer, Hid::consumer(button));
        m_objects.send(Hid::Consumer, Hid::consumer(0));
    }
}
