#pragma once

#include <QByteArray>
#include <QJsonObject>
#include <QString>

// One Protocol v1 packet: a JSON object on one line,
// {"id": <ms timestamp>, "type": "<type>", "body": {...}}, with
// payloadSize and payloadTransferInfo when a payload follows on the second
// TLS socket, as in KDE Connect.
struct Packet {
    qint64 id = 0;
    QString type;
    QJsonObject body;
    qint64 payloadSize = 0;
    QJsonObject payloadTransferInfo;

    static Packet make(const QString &type, const QJsonObject &body = {});
    // The packet as one line, newline included.
    QByteArray serialise() const;
    // A line read off the socket (with or without its newline). A line that
    // is not a packet gives one with an empty type.
    static Packet parse(const QByteArray &line);
    bool valid() const { return !type.isEmpty(); }
};

namespace PacketType
{
inline const QString Identity = QStringLiteral("wildos.identity");
inline const QString Ping = QStringLiteral("kdeconnect.ping");
inline const QString Unpair = QStringLiteral("wildos.unpair");
inline const QString ApproveRequest = QStringLiteral("wildos.approve.request");
inline const QString ApproveResponse = QStringLiteral("wildos.approve.response");
inline const QString Battery = QStringLiteral("kdeconnect.battery");
inline const QString CallAudio = QStringLiteral("wildos.call.audio");
inline const QString GangerStream = QStringLiteral("wildos.ganger.stream");
inline const QString LiveStream = QStringLiteral("wildos.live.stream");
inline const QString Connectivity = QStringLiteral("kdeconnect.connectivity_report");
}

// The longest line accepted before a peer is dropped: big enough for a
// notification with its actions, small enough that a peer cannot make the
// daemon buffer without end. Large data travels as payloads.
constexpr int MaxPacketLine = 1024 * 1024;
