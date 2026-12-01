#pragma once

#include <QDateTime>
#include <QObject>
#include <QQmlEngine>
#include <QStringList>
#include <QTimer>
#include <QVariantMap>

class QProcess;

// Protection and updates for the Security and updates widget, from
// /usr/libexec/wildos/security-status: the tool Settings' Privacy and
// security page and the taskbar's Protected chip read, so the widget never
// has a notion of "protected" or "up to date" of its own. Its updates keys
// come from PackageKit, as Settings > Updates and the Store do.
class SecurityState : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool available READ available CONSTANT)
    // Read once a minute, as the Protected chip does, only while shown.
    Q_PROPERTY(bool active READ active WRITE setActive NOTIFY activeChanged)
    // key -> value, as security-status prints it.
    Q_PROPERTY(QVariantMap status READ status NOTIFY statusChanged)
    Q_PROPERTY(bool checked READ checked NOTIFY statusChanged)
    // The protections that need a look, worst first, in the chip's order:
    // firewall, encryption, updates, apps, devices, secureboot. Warnings the
    // person chose to ignore are left out, as the chip leaves them quiet.
    Q_PROPERTY(QStringList warnings READ warnings NOTIFY statusChanged)

public:
    explicit SecurityState(QObject *parent = nullptr);

    bool available() const;
    bool active() const { return m_active; }
    void setActive(bool active);
    QVariantMap status() const { return m_status; }
    bool checked() const { return !m_status.isEmpty(); }
    QStringList warnings() const { return warningsIn(m_status); }

    Q_INVOKABLE void refresh();

Q_SIGNALS:
    void activeChanged();
    void statusChanged();

private:
    static QStringList warningsIn(const QVariantMap &status);
    void receive(const QByteArray &output);

    QTimer m_timer;
    QTimer m_recheck;
    QProcess *m_process = nullptr;
    bool m_active = false;
    bool m_warningSeenOnce = false;
    QVariantMap m_status;
};
