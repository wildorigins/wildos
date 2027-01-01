#include "livescreen.h"

#include "packet.h"
#include "service.h"
#include "splice.h"
#include "tlssocket.h"

#include <QDateTime>
#include <QJsonDocument>
#include <QTimer>

#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
const QString Feature = QStringLiteral("live");
// The question stays up for a minute, and Android's own comes after it.
constexpr qint64 AskedMs = 3 * 60 * 1000;
constexpr int TakeMs = 15 * 1000;
// The reason comes over the session, which may be behind the stream.
constexpr int ReasonMs = 700;

void refuse(TlsSocket *socket)
{
    QObject::connect(socket, &TlsSocket::disconnected, socket, &QObject::deleteLater);
    socket->disconnectFromHost();
    QTimer::singleShot(5000, socket, [socket] {
        socket->abort();
        socket->deleteLater();
    });
}
}

LiveScreen::LiveScreen(Service *service, bool onBus)
    : QObject(service)
    , m_service(service)
{
    service->setStreamHandler(PacketType::LiveStream, [this](const QString &deviceId, const Packet &, TlsSocket *socket) {
        incoming(deviceId, socket);
    });
    service->addChangeObserver([this] {
        update();
    });
    connect(service, &Service::PacketReceived, this, [this](const QString &type, const QString &id, const QString &body) {
        heard(type, id, body);
    });
    if (onBus) {
        QDBusConnection::sessionBus().registerObject(QStringLiteral("/org/wildos/Link/Live"), this,
                                                     QDBusConnection::ExportAllSlots | QDBusConnection::ExportAllSignals);
    }
}

LiveScreen::~LiveScreen()
{
    for (const Showing &showing : std::as_const(m_showing)) {
        if (showing.ours >= 0) {
            ::close(showing.ours);
        }
    }
}

void LiveScreen::Ask(const QString &id)
{
    if (!m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.live.ask")))) {
        if (calledFromDBus()) {
            sendErrorReply(QStringLiteral("org.wildos.Link.Error.NotReachable"), QStringLiteral("The phone is not connected, or this is off for it"));
        }
        return;
    }
    m_asked.insert(id, QDateTime::currentMSecsSinceEpoch());
}

void LiveScreen::Stop(const QString &id)
{
    m_asked.remove(id);
    m_service->sendPacket(id, Packet::make(QStringLiteral("wildos.live.stop")));
    drop(id);
}

QDBusUnixFileDescriptor LiveScreen::Open(const QString &id)
{
    const auto it = m_showing.find(id);
    if (it == m_showing.end() || it->ours < 0) {
        if (calledFromDBus()) {
            sendErrorReply(QStringLiteral("org.wildos.Link.Error.Busy"), QStringLiteral("Nothing is waiting to be shown"));
        }
        return {};
    }
    // The reply carries a copy of its own.
    QDBusUnixFileDescriptor end(it->ours);
    ::close(it->ours);
    it->ours = -1;
    return end;
}

void LiveScreen::incoming(const QString &deviceId, TlsSocket *socket)
{
    const qint64 asked = m_asked.take(deviceId);
    int ends[2];
    if (asked == 0 || QDateTime::currentMSecsSinceEpoch() - asked > AskedMs || !m_service->usable(deviceId, Feature)
        || ::socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, ends) != 0) {
        socket->setParent(this);
        refuse(socket);
        return;
    }
    drop(deviceId);
    m_told.remove(deviceId);
    m_unexplained.remove(deviceId);
    auto *splice = new Splice(socket, ends[1], {}, this);
    m_showing.insert(deviceId, {ends[0], splice});
    connect(splice, &Splice::finished, this, [this, deviceId, splice] {
        const auto it = m_showing.find(deviceId);
        if (it != m_showing.end() && it->splice == splice) {
            if (it->ours >= 0) {
                ::close(it->ours);
            }
            m_showing.erase(it);
            if (!m_told.remove(deviceId)) {
                m_unexplained.insert(deviceId);
                QTimer::singleShot(ReasonMs, this, [this, deviceId] {
                    if (m_unexplained.remove(deviceId)) {
                        Q_EMIT StateChanged(deviceId, QStringLiteral("closed"));
                    }
                });
            }
        }
        splice->deleteLater();
    });
    QTimer::singleShot(TakeMs, splice, [this, deviceId, splice] {
        const auto it = m_showing.constFind(deviceId);
        if (it != m_showing.constEnd() && it->splice == splice && it->ours >= 0) {
            splice->stop();
        }
    });
    splice->start();
    Q_EMIT StateChanged(deviceId, QStringLiteral("ready"));
}

void LiveScreen::heard(const QString &type, const QString &deviceId, const QString &body)
{
    if (type != QLatin1String("wildos.live.state")) {
        return;
    }
    const QString state = QJsonDocument::fromJson(body.toUtf8()).object().value(QStringLiteral("state")).toString();
    // Ours to say, once there is a stream to open.
    if (state.isEmpty() || state == QLatin1String("ready")) {
        return;
    }
    if (state != QLatin1String("asking")) {
        m_asked.remove(deviceId);
        m_unexplained.remove(deviceId);
        if (m_showing.contains(deviceId)) {
            m_told.insert(deviceId);
        }
    }
    Q_EMIT StateChanged(deviceId, state);
}

void LiveScreen::drop(const QString &deviceId)
{
    const auto it = m_showing.constFind(deviceId);
    if (it != m_showing.constEnd() && it->splice) {
        it->splice->stop();
    }
}

void LiveScreen::update()
{
    const QStringList ids = m_showing.keys();
    for (const QString &id : ids) {
        if (!m_service->usable(id, Feature)) {
            drop(id);
        }
    }
}
