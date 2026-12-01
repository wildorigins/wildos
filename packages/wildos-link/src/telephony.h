#pragma once

#include <QHash>
#include <QObject>
#include <QPointer>

class CallAudio;
class Clipboard;
class Service;

// Texts and calls from a linked phone, as the Alerts board draws them:
//  - a new text pops up with the sender and a reply box;
//  - a text the phone marks "sensitive" (a one-time code) is hidden, with
//    Copy code, which keeps it on the clipboard for 30 seconds, and Show;
//  - a ringing call offers Decline, On phone (stop showing it here) and
//    Answer, and goes away when the phone stops ringing.
// Packets: kdeconnect.sms.messages and kdeconnect.sms.request for texts,
// kdeconnect.telephony and wildos.call.control for calls.
class Telephony : public QObject
{
    Q_OBJECT

public:
    Telephony(Service *service, Clipboard *clipboard);

private Q_SLOTS:
    void onActionInvoked(uint id, const QString &key);
    void onReplied(uint id, const QString &text);
    void onClosed(uint id, uint reason);

private:
    struct Shown {
        QString deviceId;
        QString kind; // "text", "code" or "call"
        QString address;
        QString text;
        QString callId;
        QString caller;
    };

    void onPacket(const QString &type, const QString &deviceId, const QString &body);
    void showText(const QString &deviceId, const class QJsonObject &message);
    void showCall(const QString &deviceId, const class QJsonObject &event);
    void endCall(const QString &deviceId, const QString &callId);
    uint notify(uint replaces, const QString &title, const QString &body, const QStringList &actions, const QVariantMap &hints);
    QString deviceName(const QString &deviceId) const;
    // Answered here: the call's sound through this computer, and a
    // notification to hang up while it lasts.
    void startAudio(const QString &deviceId, const QString &callId, const QString &caller);
    void stopAudio(const QString &callId);

    struct Call {
        QPointer<CallAudio> audio;
        uint notification = 0;
        QString deviceId;
    };
    QHash<QString, Call> m_calls;

    Service *m_service;
    Clipboard *m_clipboard;
    QHash<uint, Shown> m_shown;
};
