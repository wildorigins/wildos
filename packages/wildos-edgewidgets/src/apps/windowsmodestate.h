#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantMap>

// Windows mode for its widget, from the service Settings > Windows apps >
// Windows mode reads, org.wildos.WindowsMode1 on the session bus: its
// status is one JSON object, read again whenever the service says Changed.
// Until Windows mode is set up the service is left asleep, as Settings
// leaves it, since asking would start it.
class WindowsModeState : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    // wildos-winmode is installed.
    Q_PROPERTY(bool installed READ installed CONSTANT)
    Q_PROPERTY(QVariantMap status READ status NOTIFY statusChanged)
    // none, setup, failed or ready; empty until the service answers, or
    // while it is not set up.
    Q_PROPERTY(QString state READ state NOTIFY statusChanged)
    // running, paused, saved, or another libvirt state for off.
    Q_PROPERTY(QString vm READ vm NOTIFY statusChanged)
    // Names of the Windows apps with a window open.
    Q_PROPERTY(QStringList openApps READ openApps NOTIFY statusChanged)

public:
    explicit WindowsModeState(QObject *parent = nullptr);

    bool installed() const;
    QVariantMap status() const { return m_status; }
    QString state() const { return m_status.value(QStringLiteral("state")).toString(); }
    QString vm() const { return m_status.value(QStringLiteral("vm")).toString(); }
    QStringList openApps() const;

    // "3.1 GB" from bytes, in Settings' words; "" for nothing.
    Q_INVOKABLE QString size(double bytes) const;

private Q_SLOTS:
    void refresh();

Q_SIGNALS:
    void statusChanged();

private:
    static bool setUp();

    QVariantMap m_status;
    bool m_asking = false;
    bool m_askAgain = false;
};
