#include "telephony.h"

#include "callaudio.h"
#include "packet.h"
#include "service.h"

#include <QDBusConnection>
#include <QDBusInterface>
#include <QDBusReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSslSocket>

namespace
{
const QString Server = QStringLiteral("org.freedesktop.Notifications");
const QString ServerPath = QStringLiteral("/org/freedesktop/Notifications");
}

Telephony::Telephony(Service *service)
    : QObject(service)
    , m_service(service)
{
    connect(service, &Service::PacketReceived, this, [this](const QString &type, const QString &id, const QString &body) {
        onPacket(type, id, body);
    });
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(Server, ServerPath, Server, QStringLiteral("ActionInvoked"), this, SLOT(onActionInvoked(uint, QString)));
    bus.connect(Server, ServerPath, Server, QStringLiteral("NotificationClosed"), this, SLOT(onClosed(uint, uint)));
}

QString Telephony::deviceName(const QString &deviceId) const
{
    const DeviceRecord *device = m_service->store()->device(deviceId);
    return device ? device->name : tr("your phone");
}

uint Telephony::notify(uint replaces, const QString &title, const QString &body, const QStringList &actions, const QVariantMap &hints, int stays)
{
    QVariantMap all = hints;
    all.insert(QStringLiteral("desktop-entry"), QStringLiteral("org.wildos.Settings"));
    QDBusInterface server(Server, ServerPath, Server);
    const QDBusReply<uint> reply = server.call(QStringLiteral("Notify"), tr("Phone"), replaces, QStringLiteral("phone"), title, body, actions, all, stays);
    return reply.isValid() ? reply.value() : 0;
}

void Telephony::onPacket(const QString &type, const QString &deviceId, const QString &body)
{
    const QJsonObject object = QJsonDocument::fromJson(body.toUtf8()).object();
    if (type == QLatin1String("kdeconnect.telephony")) {
        const QString event = object.value(QStringLiteral("event")).toString();
        const QString callId = object.value(QStringLiteral("callId")).toString(object.value(QStringLiteral("phoneNumber")).toString());
        if (event == QLatin1String("ringing") && !object.value(QStringLiteral("isCancel")).toBool()) {
            showCall(deviceId, object);
        } else {
            // Answered: it stops ringing here, and one answered here keeps
            // its Hang up until the call is over.
            endCall(deviceId, callId, event == QLatin1String("talking") && !object.value(QStringLiteral("isCancel")).toBool());
        }
    }
}

void Telephony::showCall(const QString &deviceId, const QJsonObject &event)
{
    const QString number = event.value(QStringLiteral("phoneNumber")).toString().left(64);
    const QString name = event.value(QStringLiteral("contactName")).toString().left(64);
    const QString callId = event.value(QStringLiteral("callId")).toString(number);
    for (auto it = m_shown.cbegin(); it != m_shown.cend(); ++it) {
        if (it->kind == QLatin1String("call") && it->deviceId == deviceId && it->callId == callId) {
            return;
        }
    }
    const QString caller = name.isEmpty() ? (number.isEmpty() ? tr("Unknown caller") : number) : name;
    const uint id = notify(0, caller, tr("Calling %1").arg(deviceName(deviceId)),
                           {QStringLiteral("decline"), tr("Decline"), QStringLiteral("phone"), tr("On phone"), QStringLiteral("answer"), tr("Answer")},
                           {{QStringLiteral("urgency"), QVariant::fromValue(uchar(2))}, {QStringLiteral("category"), QStringLiteral("call.incoming")},
                            {QStringLiteral("resident"), true}});
    if (id) {
        m_shown.insert(id, {deviceId, QStringLiteral("call"), callId, caller});
    }
}

void Telephony::endCall(const QString &deviceId, const QString &callId, bool answered)
{
    if (!answered) {
        stopAudio(callId);
    }
    for (auto it = m_shown.begin(); it != m_shown.end(); ++it) {
        if (it->kind == QLatin1String("call") && it->deviceId == deviceId && (callId.isEmpty() || it->callId == callId)) {
            const uint id = it.key();
            m_shown.erase(it);
            QDBusInterface(Server, ServerPath, Server).call(QDBus::NoBlock, QStringLiteral("CloseNotification"), id);
            return;
        }
    }
}

void Telephony::onActionInvoked(uint id, const QString &key)
{
    const auto it = m_shown.find(id);
    if (it == m_shown.end()) {
        return;
    }
    const Shown shown = it.value();
    if (shown.kind == QLatin1String("oncall")) {
        if (key == QLatin1String("hangup")) {
            m_service->sendPacket(shown.deviceId, Packet::make(QStringLiteral("wildos.call.control"),
                                                                {{QStringLiteral("callId"), shown.callId}, {QStringLiteral("action"), key}}));
            stopAudio(shown.callId);
        }
        return;
    }
    if (shown.kind == QLatin1String("call")) {
        m_shown.erase(it);
        if (key == QLatin1String("decline") || key == QLatin1String("answer")) {
            m_service->sendPacket(shown.deviceId, Packet::make(QStringLiteral("wildos.call.control"), {
                {QStringLiteral("callId"), shown.callId},
                {QStringLiteral("action"), key},
                {QStringLiteral("audio"), QStringLiteral("desktop")},
            }));
        }
        if (key == QLatin1String("answer")) {
            startAudio(shown.deviceId, shown.callId, shown.caller);
        }
        QDBusInterface(Server, ServerPath, Server).call(QDBus::NoBlock, QStringLiteral("CloseNotification"), id);
    }
}

void Telephony::startAudio(const QString &deviceId, const QString &callId, const QString &caller)
{
    // Android keeps a call's sound to itself, so there it is only answered
    // and hung up from here.
    const bool onPhone = m_service->Device(deviceId).value(QStringLiteral("formFactor")).toString() == QLatin1String("android");
    const uint id = notify(0, caller, onPhone ? tr("On the call, on %1").arg(deviceName(deviceId)) : tr("On the call, through this computer"),
                           {QStringLiteral("hangup"), tr("Hang up")},
                           {{QStringLiteral("resident"), true}, {QStringLiteral("category"), QStringLiteral("call")}});
    if (id) {
        m_shown.insert(id, {deviceId, QStringLiteral("oncall"), callId, caller});
    }
    m_calls.insert(callId, {nullptr, id, deviceId});
    if (onPhone) {
        return;
    }
    m_service->openStream(deviceId, Packet::make(QStringLiteral("wildos.call.audio"), {{QStringLiteral("callId"), callId}}),
                          [this, callId](QSslSocket *socket) {
                              auto it = m_calls.find(callId);
                              if (!socket || it == m_calls.end()) {
                                  if (socket) {
                                      socket->deleteLater();
                                  }
                                  return;
                              }
                              auto *audio = new CallAudio(socket, true, this);
                              it->audio = audio;
                              connect(audio, &CallAudio::finished, this, [this, callId] {
                                  stopAudio(callId);
                              });
                              audio->start();
                          });
}

void Telephony::stopAudio(const QString &callId)
{
    const auto it = m_calls.find(callId);
    if (it == m_calls.end()) {
        return;
    }
    const Call call = it.value();
    m_calls.erase(it);
    if (call.audio) {
        call.audio->disconnect(this);
        call.audio->stop();
        call.audio->deleteLater();
    }
    if (call.notification) {
        m_shown.remove(call.notification);
        QDBusInterface(Server, ServerPath, Server).call(QDBus::NoBlock, QStringLiteral("CloseNotification"), call.notification);
    }
}

void Telephony::onClosed(uint id, uint)
{
    // The on-call one stays usable until the call ends.
    const auto it = m_shown.constFind(id);
    if (it != m_shown.cend() && it->kind != QLatin1String("oncall")) {
        m_shown.remove(id);
    }
}
