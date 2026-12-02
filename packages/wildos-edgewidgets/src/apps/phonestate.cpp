#include "phonestate.h"

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QSaveFile>
#include <QStandardPaths>

namespace
{
const QString Service = QStringLiteral("org.wildos.Link");
const QString Path = QStringLiteral("/org/wildos/Link");

QVariantMap unwrap(const QVariant &value)
{
    if (value.canConvert<QDBusArgument>()) {
        QVariantMap map;
        value.value<QDBusArgument>() >> map;
        return map;
    }
    return value.toMap();
}
}

PhoneState::PhoneState(QObject *parent)
    : QObject(parent)
    , m_directory(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wildos-link"))
    , m_stateFile(QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wildos-edgewidgets/phone.json"))
{
    // The folder is watched rather than the file: a pairing writes
    // devices.json with a rename.
    QDir().mkpath(m_directory);
    m_watcher.addPath(m_directory);
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, this, &PhoneState::readPaired);
    load();
    readPaired();
}

void PhoneState::readPaired()
{
    QFile file(m_directory + QStringLiteral("/devices.json"));
    QString id;
    QString name;
    if (file.open(QIODevice::ReadOnly)) {
        for (const QJsonValue &value : QJsonDocument::fromJson(file.readAll()).array()) {
            const QJsonObject device = value.toObject();
            if (device.value(QStringLiteral("type")).toString() == QLatin1String("phone")) {
                id = device.value(QStringLiteral("id")).toString();
                name = device.value(QStringLiteral("name")).toString();
                break;
            }
        }
    }
    if (id == m_id) {
        return;
    }
    m_id = id;
    m_name = name;
    m_reachable = false;
    m_battery = -1;
    m_charging = false;
    m_signal = -1;
    Q_EMIT changed();
    if (!m_id.isEmpty()) {
        connectService();
    }
}

void PhoneState::connectService()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    if (!m_connected) {
        bus.connect(Service, Path, Service, QStringLiteral("DeviceChanged"), this, SLOT(onDeviceChanged(QString, QVariantMap)));
        bus.connect(Service, Path, Service, QStringLiteral("DeviceRemoved"), this, SLOT(onDeviceRemoved(QString)));
        bus.connect(Service, Path, Service, QStringLiteral("PacketReceived"), this, SLOT(onPacket(QString, QString, QString, qint64, bool)));
        m_connected = true;
    }
    QDBusMessage call = QDBusMessage::createMethodCall(Service, Path, Service, QStringLiteral("Device"));
    call << m_id;
    auto *watcher = new QDBusPendingCallWatcher(bus.asyncCall(call), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        const QDBusMessage reply = w->reply();
        if (reply.type() == QDBusMessage::ReplyMessage && !reply.arguments().isEmpty()) {
            apply(unwrap(reply.arguments().first()));
        }
    });
}

void PhoneState::apply(const QVariantMap &device)
{
    if (device.value(QStringLiteral("id")).toString() != m_id) {
        return;
    }
    m_name = device.value(QStringLiteral("name")).toString();
    m_reachable = device.value(QStringLiteral("reachable")).toBool();
    m_battery = m_reachable ? device.value(QStringLiteral("battery"), -1).toInt() : -1;
    m_charging = device.value(QStringLiteral("charging")).toBool();
    m_signal = m_reachable ? device.value(QStringLiteral("signal"), -1).toInt() : -1;
    Q_EMIT changed();
}

void PhoneState::onDeviceChanged(const QString &id, const QVariantMap &device)
{
    if (id == m_id) {
        apply(device);
    }
}

void PhoneState::onDeviceRemoved(const QString &id)
{
    if (id == m_id) {
        readPaired();
    }
}

void PhoneState::onPacket(const QString &type, const QString &id, const QString &body, qint64, bool)
{
    if (id != m_id) {
        return;
    }
    const QJsonObject object = QJsonDocument::fromJson(body.toUtf8()).object();
    bool updated = false;
    if (type == QLatin1String("kdeconnect.sms.messages")) {
        for (const QJsonValue &value : object.value(QStringLiteral("messages")).toArray()) {
            const QJsonObject message = value.toObject();
            // Type 1 is a text that came in.
            const qint64 date = message.value(QStringLiteral("date")).toInteger();
            if (message.value(QStringLiteral("type")).toInt(1) != 1 || date <= m_messageDate) {
                continue;
            }
            const QJsonObject from = message.value(QStringLiteral("addresses")).toArray().first().toObject();
            const QString name = from.value(QStringLiteral("name")).toString().left(64);
            m_messageFrom = name.isEmpty() ? from.value(QStringLiteral("address")).toString().left(64) : name;
            m_messageText = message.value(QStringLiteral("sensitive")).toBool()
                ? tr("Verification code")
                : message.value(QStringLiteral("body")).toString().simplified().left(200);
            m_messageDate = date;
            updated = true;
        }
    } else if (type == QLatin1String("kdeconnect.telephony") && object.value(QStringLiteral("event")).toString() == QLatin1String("missedCall")) {
        const QString name = object.value(QStringLiteral("contactName")).toString().left(64);
        m_callFrom = name.isEmpty() ? object.value(QStringLiteral("phoneNumber")).toString().left(64) : name;
        m_callWhen = QDateTime::currentDateTime();
        updated = true;
    }
    if (updated) {
        save();
        Q_EMIT changed();
    }
}

void PhoneState::open() const
{
    QProcess::startDetached(QStringLiteral("wildos-settings"), {QStringLiteral("--page"), QStringLiteral("phone")});
}

void PhoneState::load()
{
    QFile file(m_stateFile);
    if (!file.open(QIODevice::ReadOnly)) {
        return;
    }
    const QJsonObject object = QJsonDocument::fromJson(file.readAll()).object();
    m_messageFrom = object.value(QStringLiteral("messageFrom")).toString();
    m_messageText = object.value(QStringLiteral("messageText")).toString();
    m_messageDate = object.value(QStringLiteral("messageDate")).toInteger();
    m_callFrom = object.value(QStringLiteral("callFrom")).toString();
    const qint64 when = object.value(QStringLiteral("callWhen")).toInteger();
    m_callWhen = when ? QDateTime::fromMSecsSinceEpoch(when) : QDateTime();
}

void PhoneState::save() const
{
    QDir().mkpath(QFileInfo(m_stateFile).path());
    QSaveFile file(m_stateFile);
    if (!file.open(QIODevice::WriteOnly)) {
        return;
    }
    const QJsonObject object{{QStringLiteral("messageFrom"), m_messageFrom},
                             {QStringLiteral("messageText"), m_messageText},
                             {QStringLiteral("messageDate"), m_messageDate},
                             {QStringLiteral("callFrom"), m_callFrom},
                             {QStringLiteral("callWhen"), m_callWhen.isValid() ? m_callWhen.toMSecsSinceEpoch() : 0}};
    file.write(QJsonDocument(object).toJson(QJsonDocument::Compact));
    file.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    file.commit();
}
