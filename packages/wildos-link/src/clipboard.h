#pragma once

#include <QObject>

class QTimer;
class Service;

// The shared clipboard, through Plasma's clipboard (org.kde.klipper),
// which the desktop session runs anyway, so the daemon needs no display
// connection of its own. Klipper leaves out what password managers mark
// secret, so those never leave this computer. Text the phone sends marked
// "sensitive" (a one-time code the person tapped Copy on) is cleared from
// the clipboard 30 seconds later, unless something else was copied since.
class Clipboard : public QObject
{
    Q_OBJECT

public:
    explicit Clipboard(Service *service);

    // Puts text on this computer's clipboard without sending it to any
    // phone, cleared after 30 seconds unless something else was copied:
    // for a one-time code copied from a text.
    void copyLocalSecret(const QString &text);

private Q_SLOTS:
    void onLocalChange();

private:
    void onPacket(const QString &type, const QString &deviceId, const QString &body);
    void onNear(const QString &deviceId);
    QString current() const;
    void set(const QString &text);
    void sendAll(const QString &type, const QString &deviceId, qint64 timestamp);

    Service *m_service;
    QString m_last;
    qint64 m_lastChanged = 0;
    QString m_sensitive;
    QTimer *m_expiry;
};
