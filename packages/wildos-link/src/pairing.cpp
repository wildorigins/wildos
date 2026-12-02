#include "pairing.h"

#include <QJsonArray>
#include <QTcpSocket>

namespace
{
const QString Hello = QStringLiteral("wildos.pair.hello");
const QString Proof = QStringLiteral("wildos.pair.proof");
const QString Confirm = QStringLiteral("wildos.pair.confirm");
// Hellos and proofs are short; anything longer is not a pairing.
constexpr int MaxPairingLine = 8 * 1024;
}

Pairing::Pairing(QTcpSocket *socket, bool initiator, EVP_PKEY *identity, const QString &deviceName, const QString &deviceType,
                 QObject *parent)
    : QObject(parent)
    , m_socket(socket)
    , m_initiator(initiator)
    , m_identity(identity)
    , m_ephemeral(Crypto::generateX25519())
    , m_deviceName(deviceName)
    , m_deviceType(deviceType)
{
    socket->setParent(this);
    connect(socket, &QTcpSocket::readyRead, this, &Pairing::readLines);
    // The other side closes as soon as it has sent its confirm, so what is
    // still unread is read before the close counts as a failure.
    connect(socket, &QTcpSocket::disconnected, this, [this] {
        readLines();
        fail(QStringLiteral("closed"));
    });
}

Pairing::~Pairing() = default;

void Pairing::start()
{
    m_ownHello = {
        {QStringLiteral("deviceName"), m_deviceName},
        {QStringLiteral("deviceType"), m_deviceType},
        {QStringLiteral("protocolVersion"), 1},
        {QStringLiteral("identityKey"), QString::fromLatin1(Crypto::publicRaw(m_identity).toBase64())},
        {QStringLiteral("ephemeralKey"), QString::fromLatin1(Crypto::publicRaw(m_ephemeral.get()).toBase64())},
    };
    send(Hello, m_ownHello);
    readLines();
}

void Pairing::confirm(bool accept)
{
    if (m_done || m_transcript.isEmpty()) {
        return;
    }
    send(Confirm, {{QStringLiteral("accept"), accept}});
    if (!accept) {
        fail(QStringLiteral("refused"));
        return;
    }
    m_localAccepted = true;
    finishIfAgreed();
}

QString Pairing::codeFor(const QByteArray &transcript)
{
    const QByteArray hash = Crypto::sha256(transcript);
    const quint32 first20 = (quint32(quint8(hash[0])) << 12) | (quint32(quint8(hash[1])) << 4) | (quint32(quint8(hash[2])) >> 4);
    const QString digits = QStringLiteral("%1").arg(first20 % 1000000, 6, 10, QLatin1Char('0'));
    return digits.left(3) + QLatin1Char(' ') + digits.mid(3);
}

QByteArray Pairing::pairSecretFor(const QByteArray &shared, const QByteArray &transcript)
{
    return Crypto::hkdfSha256(shared, Crypto::sha256(transcript), QByteArrayLiteral("wildos-link pair v1"), 32);
}

void Pairing::readLines()
{
    while (m_socket && !m_done && m_socket->canReadLine()) {
        const QByteArray line = m_socket->readLine(MaxPairingLine + 1);
        if (line.size() > MaxPairingLine) {
            fail(QStringLiteral("error"));
            return;
        }
        const Packet packet = Packet::parse(line);
        if (!packet.valid()) {
            fail(QStringLiteral("error"));
            return;
        }
        handle(packet);
    }
    if (m_socket && m_socket->bytesAvailable() > MaxPairingLine) {
        fail(QStringLiteral("error"));
    }
}

void Pairing::handle(const Packet &packet)
{
    if (packet.type == Hello && m_peerHello.isEmpty()) {
        const QByteArray identity = QByteArray::fromBase64(packet.body.value(QStringLiteral("identityKey")).toString().toLatin1());
        const QByteArray ephemeral = QByteArray::fromBase64(packet.body.value(QStringLiteral("ephemeralKey")).toString().toLatin1());
        const QString type = packet.body.value(QStringLiteral("deviceType")).toString();
        if (identity.size() != 32 || ephemeral.size() != 32 || (type != QLatin1String("desktop") && type != QLatin1String("phone"))
            || identity == Crypto::publicRaw(m_identity)) {
            fail(QStringLiteral("error"));
            return;
        }
        m_peerHello = packet.body;
        const QJsonArray both = m_initiator ? QJsonArray{m_ownHello, m_peerHello} : QJsonArray{m_peerHello, m_ownHello};
        m_transcript = Crypto::canonicalJson(both);
        send(Proof, {{QStringLiteral("signature"), QString::fromLatin1(Crypto::sign(m_identity, m_transcript).toBase64())}});
        m_proofSent = true;
        return;
    }
    if (packet.type == Proof && !m_transcript.isEmpty() && !m_peerProven) {
        const QByteArray identity = QByteArray::fromBase64(m_peerHello.value(QStringLiteral("identityKey")).toString().toLatin1());
        const QByteArray signature = QByteArray::fromBase64(packet.body.value(QStringLiteral("signature")).toString().toLatin1());
        if (!Crypto::verify(identity, m_transcript, signature)) {
            fail(QStringLiteral("mismatch"));
            return;
        }
        m_peerProven = true;
        Q_EMIT codeReady(codeFor(m_transcript), m_peerHello.value(QStringLiteral("deviceName")).toString().left(64),
                         m_peerHello.value(QStringLiteral("deviceType")).toString());
        return;
    }
    if (packet.type == Confirm && m_peerProven) {
        if (!packet.body.value(QStringLiteral("accept")).toBool()) {
            fail(QStringLiteral("refused"));
            return;
        }
        m_peerAccepted = true;
        finishIfAgreed();
        return;
    }
    fail(QStringLiteral("error"));
}

void Pairing::finishIfAgreed()
{
    if (m_done || !m_localAccepted || !m_peerAccepted) {
        return;
    }
    const QByteArray ephemeral = QByteArray::fromBase64(m_peerHello.value(QStringLiteral("ephemeralKey")).toString().toLatin1());
    const QByteArray shared = Crypto::agree(m_ephemeral.get(), ephemeral);
    if (shared.isEmpty()) {
        fail(QStringLiteral("error"));
        return;
    }
    PairedPeer peer;
    peer.identityKey = QByteArray::fromBase64(m_peerHello.value(QStringLiteral("identityKey")).toString().toLatin1());
    peer.id = Crypto::deviceId(peer.identityKey);
    peer.name = m_peerHello.value(QStringLiteral("deviceName")).toString().left(64);
    peer.type = m_peerHello.value(QStringLiteral("deviceType")).toString();
    peer.pairSecret = pairSecretFor(shared, m_transcript);
    peer.address = m_socket ? m_socket->peerAddress().toString() : QString();
    m_done = true;
    Q_EMIT succeeded(peer);
    if (m_socket) {
        m_socket->disconnectFromHost();
    }
}

void Pairing::send(const QString &type, const QJsonObject &body)
{
    // Written out at once: the service deletes a finished pairing, socket and
    // all, before the event loop would write the last confirm, and the phone
    // then saw the connection close instead of the pairing succeed.
    if (m_socket) {
        m_socket->write(Packet::make(type, body).serialise());
        m_socket->flush();
    }
}

void Pairing::fail(const QString &reason)
{
    if (m_done) {
        return;
    }
    m_done = true;
    if (m_socket) {
        m_socket->disconnect(this);
        m_socket->abort();
    }
    Q_EMIT failed(reason);
}
