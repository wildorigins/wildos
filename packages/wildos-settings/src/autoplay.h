#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QVariantList>
#include <QVariantMap>

// AutoPlay, as Plasma's device automounter does it: whether drives and
// memory cards are mounted, ready in Files, when they are plugged in or
// already there at sign-in, and which drives always are. The settings live
// in kded_device_automounterrc, read by the device_automounter module of
// kded, which is loaded or unloaded to match, as KDE's own module does.
//
// What AutoPlay does with each kind of device when it is plugged in, as
// Windows sets it (Removable, MemoryCard and Phone: ask, open, import or
// none), and whether it does anything at all, live in wildos-autoplayrc,
// read by the session service in wildos-system-dialogs.
class AutoPlay : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool enabled READ enabled NOTIFY changed)
    Q_PROPERTY(QVariantMap choices READ choices NOTIFY changed)
    Q_PROPERTY(bool onPlugin READ onPlugin NOTIFY changed)
    Q_PROPERTY(bool onLogin READ onLogin NOTIFY changed)
    Q_PROPERTY(bool unknownDevices READ unknownDevices NOTIFY changed)
    Q_PROPERTY(QVariantList drives READ drives NOTIFY changed)

public:
    explicit AutoPlay(QObject *parent = nullptr);

    bool enabled() const { return m_enabled; }
    // Removable, MemoryCard and Phone, each ask, open, import or none.
    QVariantMap choices() const { return m_choices; }
    bool onPlugin() const { return m_onPlugin; }
    bool onLogin() const { return m_onLogin; }
    bool unknownDevices() const { return m_unknownDevices; }
    // Drives the automounter has seen, as { udi, name, always }.
    QVariantList drives() const { return m_drives; }

    Q_INVOKABLE void reload();
    Q_INVOKABLE void setEnabled(bool on);
    Q_INVOKABLE void setChoice(const QString &kind, const QString &choice);
    Q_INVOKABLE void setOnPlugin(bool on);
    Q_INVOKABLE void setOnLogin(bool on);
    Q_INVOKABLE void setUnknownDevices(bool on);
    // Mount this drive whenever it is plugged in or there at sign-in,
    // whatever the general settings say.
    Q_INVOKABLE void setAlways(const QString &udi, bool always);
    Q_INVOKABLE void forget(const QString &udi);

Q_SIGNALS:
    void changed();

private:
    void save();

    bool m_enabled = true;
    QVariantMap m_choices;
    bool m_onPlugin = false;
    bool m_onLogin = false;
    bool m_unknownDevices = false;
    QVariantList m_drives;
};
