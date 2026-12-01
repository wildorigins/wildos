#include "packet.h"

#include <QDateTime>
#include <QJsonDocument>

Packet Packet::make(const QString &type, const QJsonObject &body)
{
    Packet packet;
    packet.id = QDateTime::currentMSecsSinceEpoch();
    packet.type = type;
    packet.body = body;
    return packet;
}

QByteArray Packet::serialise() const
{
    QJsonObject object{{QStringLiteral("id"), id}, {QStringLiteral("type"), type}, {QStringLiteral("body"), body}};
    if (payloadSize != 0) {
        object.insert(QStringLiteral("payloadSize"), payloadSize);
        object.insert(QStringLiteral("payloadTransferInfo"), payloadTransferInfo);
    }
    return QJsonDocument(object).toJson(QJsonDocument::Compact) + '\n';
}

Packet Packet::parse(const QByteArray &line)
{
    Packet packet;
    QJsonParseError error;
    const QJsonDocument document = QJsonDocument::fromJson(line.trimmed(), &error);
    if (error.error != QJsonParseError::NoError || !document.isObject()) {
        return packet;
    }
    const QJsonObject object = document.object();
    const QJsonValue type = object.value(QStringLiteral("type"));
    const QJsonValue body = object.value(QStringLiteral("body"));
    if (!type.isString() || !body.isObject()) {
        return packet;
    }
    packet.id = object.value(QStringLiteral("id")).toInteger();
    packet.type = type.toString();
    packet.body = body.toObject();
    packet.payloadSize = object.value(QStringLiteral("payloadSize")).toInteger();
    packet.payloadTransferInfo = object.value(QStringLiteral("payloadTransferInfo")).toObject();
    return packet;
}
