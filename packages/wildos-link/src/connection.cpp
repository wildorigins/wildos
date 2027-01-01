#include "connection.h"

#include "addresses.h"
#include "crypto.h"
#include "store.h"
#include "tlssocket.h"

#include <QDateTime>
#include <QFile>
#include <QJsonArray>
#include <QSslConfiguration>
#include <QSslSocket>
#include <QTimer>

Connection::Connection(TlsSocket *socket, Store *store, const QString &deviceName, const QString &deviceType, QObject *parent)
    : QObject(parent)
    , m_socket(socket)
    , m_store(store)
    , m_deviceName(deviceName)
    , m_deviceType(deviceType)
{
    socket->setParent(this);
    connect(socket, &TlsSocket::encrypted, this, &Connection::onEncrypted);
    connect(socket, &TlsSocket::readyRead, this, &Connection::readLines);
    connect(socket, &TlsSocket::disconnected, this, &Connection::close);
    m_keepAlive = new QTimer(this);
    m_keepAlive->setInterval(30 * 1000);
    connect(m_keepAlive, &QTimer::timeout, this, [this] {
        if (QDateTime::currentMSecsSinceEpoch() - m_lastHeard > 90 * 1000) {
            close();
            return;
        }
        send(Packet::make(PacketType::Ping));
    });
}

Connection::~Connection() = default;

// SMBIOS chassis types for portables: portable, laptop, notebook,
// sub notebook, convertible, detachable.
QString Connection::ownFormFactor()
{
    static const QString own = [] {
        QFile file(QStringLiteral("/sys/class/dmi/id/chassis_type"));
        if (!file.open(QIODevice::ReadOnly)) {
            return QStringLiteral("desktop");
        }
        const QList<int> portable = {8, 9, 10, 14, 31, 32};
        return portable.contains(file.readAll().trimmed().toInt()) ? QStringLiteral("laptop") : QStringLiteral("desktop");
    }();
    return own;
}

QSslConfiguration Connection::tlsConfiguration(Store *store, const QString &deviceName)
{
    QSslConfiguration config = QSslConfiguration::defaultConfiguration();
    config.setProtocol(QSsl::TlsV1_3OrLater);
    config.setLocalCertificate(Crypto::certificate(store->identity(), deviceName));
    config.setPrivateKey(Crypto::sslKey(store->identity()));
    config.setPeerVerifyMode(QSslSocket::QueryPeer);
    config.setCaCertificates({});
    return config;
}

void Connection::startServer()
{
    m_socket->startServer();
}

void Connection::startClient()
{
    m_outgoing = true;
    onEncrypted();
}

QHostAddress Connection::localAddress() const
{
    return m_socket ? m_socket->localAddress() : QHostAddress();
}

QString Connection::peerAddress() const
{
    return m_socket ? m_socket->peerAddress().toString() : QString();
}

void Connection::onEncrypted()
{
    const QByteArray key = m_socket->peerKey();
    const DeviceRecord *device = m_store->deviceByKey(key);
    if (!device) {
        if (m_acceptStrangers && key.size() == 32) {
            m_keepAlive->stop();
            Q_EMIT strangerReady(key);
            return;
        }
        // Unknown peers are dropped without a word.
        close();
        return;
    }
    m_deviceId = device->id;
    m_overVpn = Addresses::overVpn(m_socket->localAddress());
    m_lastHeard = QDateTime::currentMSecsSinceEpoch();
    // Who calls speaks first: a stream or a payload carries nothing from here
    // but its bytes, and only a session is told who this is.
    if (m_outgoing) {
        sendIdentity();
    }
    m_keepAlive->start();
    readLines();
}

void Connection::sendIdentity()
{
    const DeviceRecord *device = m_store->device(m_deviceId);
    if (!device || m_identitySent) {
        return;
    }
    QJsonArray on;
    for (auto it = device->enabled.cbegin(); it != device->enabled.cend(); ++it) {
        if (it.value()) {
            on.append(it.key());
        }
    }
    m_identitySent = true;
    QJsonObject body{
        {QStringLiteral("deviceName"), m_deviceName},
        {QStringLiteral("deviceType"), m_deviceType},
        {QStringLiteral("protocolVersion"), 1},
        {QStringLiteral("features"), on},
        {QStringLiteral("port"), int(m_listenPort)},
    };
    if (m_deviceType == QLatin1String("desktop")) {
        body.insert(QStringLiteral("formFactor"), ownFormFactor());
    }
    for (auto it = m_extras.constBegin(); it != m_extras.constEnd(); ++it) {
        body.insert(it.key(), it.value());
    }
    send(Packet::make(PacketType::Identity, body));
}

void Connection::readLines()
{
    while (m_socket && !m_payload && m_socket->isEncrypted() && !m_deviceId.isEmpty() && m_socket->canReadLine()) {
        const QByteArray line = m_socket->readLine(MaxPacketLine + 1);
        if (line.size() > MaxPacketLine) {
            close();
            return;
        }
        const Packet packet = Packet::parse(line);
        if (!packet.valid()) {
            continue;
        }
        m_lastHeard = QDateTime::currentMSecsSinceEpoch();
        // A second connection that only fetches a payload: no identity,
        // no keep-alive, closed once the bytes are sent.
        if (!m_ready && packet.type == QLatin1String("wildos.payload.fetch")) {
            m_payload = true;
            m_keepAlive->stop();
            Q_EMIT payloadRequested(packet.body.value(QStringLiteral("packetId")).toInteger());
            return;
        }
        if (!m_ready && (packet.type == PacketType::CallAudio || packet.type == PacketType::GangerStream || packet.type == PacketType::LiveStream)) {
            m_payload = true;
            m_keepAlive->stop();
            Q_EMIT streamRequested(packet);
            return;
        }
        if (packet.type == PacketType::Identity) {
            m_peerProtocol = packet.body.value(QStringLiteral("protocolVersion")).toInt();
            m_peerListenPort = quint16(packet.body.value(QStringLiteral("port")).toInt());
            const QString form = packet.body.value(QStringLiteral("formFactor")).toString();
            static const QStringList known = {QStringLiteral("laptop"), QStringLiteral("desktop"), QStringLiteral("android")};
            m_peerFormFactor = known.contains(form) ? form : QString();
            if (packet.body.contains(QStringLiteral("addresses"))) {
                m_peerAddresses = Addresses::accepted(packet.body.value(QStringLiteral("addresses")).toArray());
            }
            m_peerHasGanger = packet.body.value(QStringLiteral("ganger")).toBool();
            m_peerFeatures.clear();
            for (const QJsonValue &feature : packet.body.value(QStringLiteral("features")).toArray()) {
                m_peerFeatures.append(feature.toString());
            }
            if (!m_ready) {
                sendIdentity();
                m_ready = true;
                Q_EMIT established();
            } else {
                Q_EMIT featuresChanged();
            }
            continue;
        }
        if (!m_ready || packet.type == PacketType::Ping) {
            continue;
        }
        Q_EMIT packetReceived(packet);
    }
    if (m_socket && m_socket->bytesAvailable() > MaxPacketLine) {
        close();
    }
}

TlsSocket *Connection::takeSocket()
{
    TlsSocket *socket = m_socket;
    if (!socket) {
        return nullptr;
    }
    socket->disconnect(this);
    socket->setParent(nullptr);
    m_socket.clear();
    m_keepAlive->stop();
    return socket;
}

void Connection::resendIdentity()
{
    // Not said yet, it goes out as it is by then.
    if (m_identitySent) {
        m_identitySent = false;
        sendIdentity();
    }
}

void Connection::streamPayload(QIODevice *source, qint64 size)
{
    if (!m_socket) {
        delete source;
        return;
    }
    source->setParent(this);
    m_source = source;
    m_remaining = size;
    m_socket->write(Packet::make(QStringLiteral("wildos.payload.start"), {{QStringLiteral("size"), size}}).serialise());
    connect(m_socket, &TlsSocket::bytesWritten, this, &Connection::pump);
    pump();
}

// Keeps about 1 MB queued on the socket, so a big file never sits in memory.
void Connection::pump()
{
    if (!m_socket || !m_source) {
        return;
    }
    while (m_remaining > 0 && m_socket->bytesToWrite() < 1024 * 1024) {
        const QByteArray chunk = m_source->read(qMin<qint64>(m_remaining, 256 * 1024));
        if (chunk.isEmpty()) {
            close();
            return;
        }
        m_remaining -= chunk.size();
        m_socket->write(chunk);
    }
    if (m_remaining == 0 && m_socket->bytesToWrite() == 0) {
        m_socket->disconnectFromHost();
    }
}

bool Connection::send(const Packet &packet)
{
    if (!m_socket || !m_socket->isEncrypted() || m_deviceId.isEmpty()) {
        return false;
    }
    return m_socket->write(packet.serialise()) > 0;
}

void Connection::close()
{
    if (!m_socket) {
        return;
    }
    TlsSocket *socket = m_socket;
    m_socket.clear();
    socket->disconnect(this);
    socket->abort();
    socket->deleteLater();
    m_keepAlive->stop();
    m_ready = false;
    Q_EMIT closed();
}
