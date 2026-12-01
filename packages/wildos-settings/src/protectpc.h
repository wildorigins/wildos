#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantMap>

// Protect this PC (Privacy and security > Advanced protection): the card
// that rates how hard this PC is to get into, and the guided set-up behind
// it. Everything goes through wildos-protectd (org.wildos.Protect on the
// system bus), which reads the PC's state for anyone and asks for the
// administrator password once before it changes anything. PINs, passwords
// and recovery keys pass straight through to it and are kept nowhere here.
class ProtectPC : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool available READ available NOTIFY changed)
    // wildos-protectd's Check: disk, tpm, secure_boot, fido2, power and the rest.
    Q_PROPERTY(QVariantMap state READ state NOTIFY changed)
    // rung (none, weak, fair, strong, very-strong), level 0 to 4, of 4, next.
    Q_PROPERTY(QVariantMap strength READ strength NOTIFY changed)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)

public:
    explicit ProtectPC(QObject *parent = nullptr);

    bool available() const { return m_available; }
    QVariantMap state() const { return m_state; }
    QVariantMap strength() const { return m_strength; }
    bool busy() const { return m_busy; }

    Q_INVOKABLE void refresh();
    // home, everyday, move or peak; answered by planReady.
    Q_INVOKABLE void plan(const QString &choice);
    // The administrator prompt, once, at the start of the guided set-up;
    // answered by authorised.
    Q_INVOKABLE void authorise();
    // One step (check-recovery, new-recovery, tpm-pin, yubikey,
    // lockdown-password, lockdown, sleep-cold, header-backup); answered by
    // stepDone or stepFailed.
    Q_INVOKABLE void apply(const QString &step, const QVariantMap &args);

Q_SIGNALS:
    void changed();
    void busyChanged();
    void planReady(const QVariantMap &plan);
    void authorised(bool ok);
    void stepProgress(const QString &step, double fraction, const QString &message);
    void stepDone(const QString &step, const QVariantMap &result);
    void stepFailed(const QString &step, const QString &message);

private Q_SLOTS:
    void onProgress(const QString &step, double fraction, const QString &message);

private:
    void setBusy(bool busy);

    bool m_available = false;
    bool m_busy = false;
    QVariantMap m_state;
    QVariantMap m_strength;
};
