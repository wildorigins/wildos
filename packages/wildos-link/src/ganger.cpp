#include "ganger.h"

#include "connection.h"
#include "service.h"
#include "splice.h"
#include "tlssocket.h"

#include <QDir>
#include <QFile>
#include <QFileSystemWatcher>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLocalSocket>
#include <QTimer>

#include <cerrno>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

namespace
{
const QString Feature = QStringLiteral("ganger");
constexpr int RetryMs = 30 * 1000;
// Ganger's folder changes many times while it works.
constexpr int SettleMs = 500;
// More than any use of it needs; past this a device has gone wrong.
constexpr int StreamsPerDevice = 128;
constexpr int OpeningAtOnce = 256;
constexpr qint64 MaxUnread = 4 * 1024 * 1024;

QByteArray line(const QJsonObject &message)
{
    return QJsonDocument(message).toJson(QJsonDocument::Compact) + '\n';
}

QString kindOf(const QString &type, const QString &formFactor)
{
    if (type == QLatin1String("phone")) {
        return type;
    }
    return formFactor == QLatin1String("laptop") ? formFactor : QStringLiteral("desktop");
}

// These reach another PC's Ganger itself, so they are only for a PC. What a
// phone may do goes through the kinds made for it.
bool onlyForPcs(const QJsonObject &first)
{
    static const QStringList kinds = {QStringLiteral("host"), QStringLiteral("share")};
    return kinds.contains(first.value(QStringLiteral("kind")).toString());
}

bool sameUser(int fd)
{
    ucred peer{};
    socklen_t size = sizeof(peer);
    return ::getsockopt(fd, SOL_SOCKET, SO_PEERCRED, &peer, &size) == 0 && peer.uid == ::getuid();
}
}

QString Ganger::defaultFolder()
{
    for (const char *variable : {"WILDOS_GANGER_HOME", "GANGER_HOME"}) {
        const QString folder = qEnvironmentVariable(variable);
        if (!folder.isEmpty()) {
            return folder;
        }
    }
    return QDir::homePath() + QStringLiteral("/.ganger");
}

Ganger::Ganger(Service *service, const QString &folder, QObject *parent)
    : QObject(parent ? parent : service)
    , m_service(service)
    , m_folder(folder.isEmpty() ? defaultFolder() : folder)
    , m_watcher(new QFileSystemWatcher(this))
    , m_soon(new QTimer(this))
{
    service->setStreamHandler(PacketType::GangerStream, [this](const QString &deviceId, const Packet &first, TlsSocket *socket) {
        incoming(deviceId, first, socket);
    });
    service->setGangerHandler([this](const QString &deviceId, const Packet &packet) {
        say({{QStringLiteral("type"), QStringLiteral("packet")},
             {QStringLiteral("device"), deviceId},
             {QStringLiteral("packet"), QJsonObject{{QStringLiteral("type"), packet.type}, {QStringLiteral("body"), packet.body}}}});
    });
    service->addChangeObserver([this] {
        update();
    });

    m_soon->setSingleShot(true);
    m_soon->setInterval(SettleMs);
    connect(m_soon, &QTimer::timeout, this, &Ganger::look);
    connect(m_watcher, &QFileSystemWatcher::directoryChanged, this, [this] {
        // Started, not restarted: a folder that keeps changing must not put
        // it off for ever.
        if (!m_soon->isActive()) {
            m_soon->start();
        }
    });
    auto *retry = new QTimer(this);
    retry->setInterval(RetryMs);
    connect(retry, &QTimer::timeout, this, &Ganger::look);
    retry->start();
    look();
}

void Ganger::look()
{
    if (m_watcher->directories().isEmpty() && QFile::exists(m_folder)) {
        m_watcher->addPath(m_folder);
    }
    m_service->setHasGanger(QFile::exists(m_folder + QStringLiteral("/server-id")));
    if (!m_control) {
        connectControl();
    }
}

int Ganger::connectLocal() const
{
    const QByteArray path = QFile::encodeName(m_folder + QStringLiteral("/link.sock"));
    sockaddr_un address{};
    address.sun_family = AF_UNIX;
    if (path.size() >= qsizetype(sizeof(address.sun_path))) {
        return -1;
    }
    memcpy(address.sun_path, path.constData(), size_t(path.size()));
    const int fd = ::socket(AF_UNIX, SOCK_STREAM | SOCK_NONBLOCK | SOCK_CLOEXEC, 0);
    if (fd < 0) {
        return -1;
    }
    if (::connect(fd, reinterpret_cast<sockaddr *>(&address), sizeof(address)) != 0 || !sameUser(fd)) {
        ::close(fd);
        return -1;
    }
    return fd;
}

void Ganger::connectControl()
{
    const int fd = connectLocal();
    if (fd < 0) {
        return;
    }
    m_control = new QLocalSocket(this);
    if (!m_control->setSocketDescriptor(fd)) {
        ::close(fd);
        m_control->deleteLater();
        m_control = nullptr;
        return;
    }
    ++m_connected;
    m_control->setReadBufferSize(MaxPacketLine + 64 * 1024);
    connect(m_control, &QLocalSocket::readyRead, this, &Ganger::readControl);
    connect(m_control, &QLocalSocket::disconnected, this, &Ganger::controlLost);
    qInfo("wildos-link: connected to Ganger");
    m_said = {};
    say({{QStringLiteral("type"), QStringLiteral("control")}, {QStringLiteral("version"), 1}});
    sayDevices();
}

void Ganger::controlLost()
{
    if (!m_control) {
        return;
    }
    QLocalSocket *gone = m_control;
    m_control = nullptr;
    m_opening.clear();
    gone->disconnect(this);
    gone->abort();
    gone->deleteLater();
    qInfo("wildos-link: Ganger has gone");
    // It may only be restarting. The folder says when it is back, and the
    // retry is there for when it does not.
    m_soon->start();
}

void Ganger::readControl()
{
    while (m_control && m_control->canReadLine()) {
        const QByteArray text = m_control->readLine(MaxPacketLine + 1);
        if (text.size() > MaxPacketLine) {
            controlLost();
            return;
        }
        handle(QJsonDocument::fromJson(text).object());
    }
    if (m_control && m_control->bytesAvailable() > MaxPacketLine) {
        controlLost();
    }
}

void Ganger::handle(const QJsonObject &message)
{
    const QString type = message.value(QStringLiteral("type")).toString();
    if (type == QLatin1String("open")) {
        open(message);
    } else if (type == QLatin1String("packet")) {
        const QJsonObject packet = message.value(QStringLiteral("packet")).toObject();
        const QString packetType = packet.value(QStringLiteral("type")).toString();
        if (Service::featureOf(packetType) == Feature) {
            m_service->sendPacket(message.value(QStringLiteral("device")).toString(),
                                  Packet::make(packetType, packet.value(QStringLiteral("body")).toObject()));
        }
    }
}

void Ganger::open(const QJsonObject &message)
{
    const qint64 number = message.value(QStringLiteral("stream")).toInteger(-1);
    const QString deviceId = message.value(QStringLiteral("device")).toString();
    if (number < 0 || m_opening.contains(number)) {
        return;
    }
    const auto failed = [this, number](const QString &error) {
        say({{QStringLiteral("type"), QStringLiteral("failed")}, {QStringLiteral("stream"), number}, {QStringLiteral("error"), error}});
    };
    if (m_service->via(deviceId).isEmpty()) {
        failed(QStringLiteral("offline"));
        return;
    }
    if (!m_service->usable(deviceId, Feature)) {
        failed(QStringLiteral("off"));
        return;
    }
    const DeviceRecord *record = m_service->store()->device(deviceId);
    const QJsonObject first = message.value(QStringLiteral("first")).toObject();
    if (m_opening.size() >= OpeningAtOnce || (record && record->type == QLatin1String("phone") && onlyForPcs(first))) {
        failed(QStringLiteral("refused"));
        return;
    }
    m_opening.insert(number);
    m_service->openStream(deviceId, Packet::make(PacketType::GangerStream, first),
                          [this, number, deviceId, failed, asked = m_connected](TlsSocket *socket) {
                              // The Ganger that asked has gone, and a new one
                              // counts its streams afresh.
                              const bool wanted = m_control && asked == m_connected;
                              if (wanted) {
                                  m_opening.remove(number);
                              }
                              const int local = wanted && socket && m_service->usable(deviceId, Feature) ? connectLocal() : -1;
                              if (local >= 0) {
                                  join(deviceId, socket, local, {{QStringLiteral("type"), QStringLiteral("stream")}, {QStringLiteral("stream"), number}});
                                  return;
                              }
                              if (socket) {
                                  socket->abort();
                                  socket->deleteLater();
                              }
                              if (wanted) {
                                  failed(m_service->via(deviceId).isEmpty() ? QStringLiteral("offline")
                                             : m_service->usable(deviceId, Feature) ? QStringLiteral("refused")
                                                                                    : QStringLiteral("off"));
                              }
                          });
}

void Ganger::incoming(const QString &deviceId, const Packet &first, TlsSocket *socket)
{
    int open = 0;
    for (const Stream &stream : std::as_const(m_streams)) {
        open += stream.deviceId == deviceId ? 1 : 0;
    }
    const DeviceRecord *record = m_service->store()->device(deviceId);
    const bool allowed = record && open < StreamsPerDevice && !(record->type == QLatin1String("phone") && onlyForPcs(first.body));
    const int local = allowed ? connectLocal() : -1;
    if (local < 0) {
        // Refused, or Ganger is not running: the device sees a stream that
        // ends without a byte.
        connect(socket, &TlsSocket::disconnected, socket, &QObject::deleteLater);
        socket->setParent(this);
        socket->disconnectFromHost();
        QTimer::singleShot(5000, socket, [socket] {
            socket->abort();
            socket->deleteLater();
        });
        return;
    }
    join(deviceId, socket, local,
         {{QStringLiteral("type"), QStringLiteral("incoming")},
          {QStringLiteral("device"), deviceId},
          {QStringLiteral("name"), record->name},
          {QStringLiteral("deviceType"), kindOf(record->type, record->formFactor)},
          {QStringLiteral("first"), first.body}});
}

void Ganger::join(const QString &deviceId, TlsSocket *socket, int local, const QJsonObject &first)
{
    auto *splice = new Splice(socket, local, line(first), this);
    m_streams.append({deviceId, splice, m_service->sessionAddress(deviceId)});
    connect(splice, &Splice::finished, this, [this, splice] {
        m_streams.removeIf([splice](const Stream &stream) {
            return stream.splice == splice;
        });
        splice->deleteLater();
    });
    splice->start();
}

void Ganger::update()
{
    const QList<Stream> streams = m_streams;
    for (const Stream &stream : streams) {
        if (stream.splice
            && (!m_service->usable(stream.deviceId, Feature) || m_service->sessionAddress(stream.deviceId) != stream.sessionAddress)) {
            stream.splice->stop();
        }
    }
    sayDevices();
}

void Ganger::say(const QJsonObject &message)
{
    if (!m_control) {
        return;
    }
    // It has stopped reading. A new connection starts from what is true then.
    if (m_control->bytesToWrite() > MaxUnread) {
        qWarning("wildos-link: Ganger is not reading; starting over");
        controlLost();
        return;
    }
    m_control->write(line(message));
}

void Ganger::sayDevices()
{
    QJsonArray devices;
    for (const DeviceRecord &record : m_service->store()->devices()) {
        const QString via = m_service->via(record.id);
        devices.append(QJsonObject{
            {QStringLiteral("id"), record.id},
            {QStringLiteral("name"), record.name},
            {QStringLiteral("type"), kindOf(record.type, record.formFactor)},
            {QStringLiteral("connected"), !via.isEmpty()},
            {QStringLiteral("via"), via.isEmpty() ? QJsonValue() : QJsonValue(via)},
            {QStringLiteral("ganger"), record.ganger},
            {QStringLiteral("usable"), m_service->usable(record.id, Feature)},
        });
    }
    const QString own = m_service->deviceType();
    const QJsonObject message{
        {QStringLiteral("type"), QStringLiteral("devices")},
        {QStringLiteral("self"), QJsonObject{{QStringLiteral("id"), m_service->store()->deviceId()},
                                             {QStringLiteral("name"), m_service->deviceName()},
                                             {QStringLiteral("type"), kindOf(own, Connection::ownFormFactor())}}},
        {QStringLiteral("devices"), devices},
    };
    // Battery and signal change far more often than any of this.
    if (m_control && message != m_said) {
        m_said = message;
        say(message);
    }
}
