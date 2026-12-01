#include "clipboard.h"

#include "packet.h"
#include "service.h"

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTimer>

namespace
{
const QString Klipper = QStringLiteral("org.kde.klipper");
const QString KlipperPath = QStringLiteral("/klipper");
const QString KlipperInterface = QStringLiteral("org.kde.klipper.klipper");
// Long enough for any sensible copy; a bigger one is a file, which goes
// through Files instead.
constexpr int MaxText = 512 * 1024;
constexpr int SensitiveMs = 30 * 1000;
}

Clipboard::Clipboard(Service *service)
    : QObject(service)
    , m_service(service)
    , m_expiry(new QTimer(this))
{
    m_expiry->setSingleShot(true);
    connect(m_expiry, &QTimer::timeout, this, [this] {
        // Only if the code is still what is on the clipboard.
        if (!m_sensitive.isEmpty() && current() == m_sensitive) {
            QDBusInterface(Klipper, KlipperPath, KlipperInterface).call(QStringLiteral("clearClipboardContents"));
        }
        m_sensitive.clear();
    });
    connect(service, &Service::PacketReceived, this, [this](const QString &type, const QString &id, const QString &body) {
        onPacket(type, id, body);
    });
    connect(service, &Service::PresenceChanged, this, [this](const QString &id, const QString &presence) {
        if (presence == QLatin1String("near")) {
            onNear(id);
        }
    });
    QDBusConnection::sessionBus().connect(Klipper, KlipperPath, KlipperInterface, QStringLiteral("clipboardHistoryUpdated"), this,
                                          SLOT(onLocalChange()));
}

void Clipboard::copyLocalSecret(const QString &text)
{
    set(text);
    m_sensitive = text;
    m_expiry->start(SensitiveMs);
}

QString Clipboard::current() const
{
    const QDBusReply<QString> reply = QDBusInterface(Klipper, KlipperPath, KlipperInterface).call(QStringLiteral("getClipboardContents"));
    return reply.isValid() ? reply.value() : QString();
}

void Clipboard::set(const QString &text)
{
    m_last = text;
    QDBusInterface(Klipper, KlipperPath, KlipperInterface).call(QDBus::NoBlock, QStringLiteral("setClipboardContents"), text);
}

void Clipboard::onLocalChange()
{
    const QString text = current();
    // What the phone just sent comes back through the history signal.
    if (text.isEmpty() || text == m_last || text.size() > MaxText) {
        return;
    }
    m_last = text;
    m_lastChanged = QDateTime::currentMSecsSinceEpoch();
    if (text != m_sensitive) {
        m_sensitive.clear();
        m_expiry->stop();
    }
    for (const DeviceRecord &device : m_service->store()->devices()) {
        sendAll(QStringLiteral("kdeconnect.clipboard"), device.id, 0);
    }
}

void Clipboard::sendAll(const QString &type, const QString &deviceId, qint64 timestamp)
{
    QJsonObject body{{QStringLiteral("content"), m_last}};
    if (type == QLatin1String("kdeconnect.clipboard.connect")) {
        body.insert(QStringLiteral("timestamp"), timestamp);
    }
    m_service->sendPacket(deviceId, Packet::make(type, body));
}

// On connecting, each side offers its clipboard with when it last
// changed, and the newer one wins.
void Clipboard::onNear(const QString &deviceId)
{
    if (!m_last.isEmpty() && m_lastChanged > 0) {
        sendAll(QStringLiteral("kdeconnect.clipboard.connect"), deviceId, m_lastChanged);
    }
}

void Clipboard::onPacket(const QString &type, const QString &, const QString &body)
{
    if (type != QLatin1String("kdeconnect.clipboard") && type != QLatin1String("kdeconnect.clipboard.connect")) {
        return;
    }
    const QJsonObject object = QJsonDocument::fromJson(body.toUtf8()).object();
    const QString text = object.value(QStringLiteral("content")).toString();
    if (text.isEmpty() || text.size() > MaxText || text == m_last) {
        return;
    }
    if (type == QLatin1String("kdeconnect.clipboard.connect") && object.value(QStringLiteral("timestamp")).toInteger() <= m_lastChanged) {
        return;
    }
    m_lastChanged = QDateTime::currentMSecsSinceEpoch();
    set(text);
    if (object.value(QStringLiteral("sensitive")).toBool()) {
        m_sensitive = text;
        m_expiry->start(SensitiveMs);
    }
}
