#pragma once

#include <QHash>
#include <QJsonObject>
#include <QSet>
#include <QObject>

class Service;
struct Packet;

// Phone notifications on the desktop, through the session's notification
// server (org.freedesktop.Notifications), kept in step both ways: one
// dismissed here is dismissed on the phone, one cleared on the phone goes
// from here, a reply typed into it goes back as a text, and its buttons
// work. Packets are KDE Connect's kdeconnect.notification family.
class Notifications : public QObject
{
    Q_OBJECT

public:
    explicit Notifications(Service *service);

private Q_SLOTS:
    void onPacket(const QString &type, const QString &deviceId, const QString &body);
    void onActionInvoked(uint id, const QString &key);
    void onReplied(uint id, const QString &text);
    void onClosed(uint id, uint reason);

private:
    struct Shown {
        QString deviceId;
        QString phoneId;
        QString replyId;
    };

    void show(const QString &deviceId, const QJsonObject &body);
    void close(const QString &deviceId, const QString &phoneId);
    uint localFor(const QString &deviceId, const QString &phoneId) const;

    Service *m_service;
    QHash<uint, Shown> m_shown;
    // Notifications this side closed itself, so their NotificationClosed is
    // not sent back to the phone as a dismissal.
    QSet<uint> m_closingHere;
};
