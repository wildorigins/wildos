#include "keyboardlight.h"

#include <KConfigGroup>
#include <KIdleTime>
#include <KSharedConfig>

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusReply>

namespace
{
const QString service = QStringLiteral("org.kde.Solid.PowerManagement");
const QString path = QStringLiteral("/org/kde/Solid/PowerManagement/Actions/KeyboardBrightnessControl");
const QString interface = QStringLiteral("org.kde.Solid.PowerManagement.Actions.KeyboardBrightnessControl");

int askInt(const QString &method)
{
    const QDBusReply<int> reply = QDBusConnection::sessionBus().call(QDBusMessage::createMethodCall(service, path, interface, method), QDBus::Block, 2000);
    return reply.isValid() ? reply.value() : -1;
}
}

KeyboardLight::KeyboardLight(QObject *parent)
    : QObject(parent)
{
    m_watcher = KConfigWatcher::create(KSharedConfig::openConfig(QStringLiteral("wildosrc")));
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, [this](const KConfigGroup &group) {
        if (group.name() == QLatin1String("KeyboardLight")) {
            readSettings();
        }
    });
    connect(KIdleTime::instance(), &KIdleTime::timeoutReached, this, [this](int id) {
        if (id == m_timeout) {
            idle();
        }
    });
    connect(KIdleTime::instance(), &KIdleTime::resumingFromIdle, this, &KeyboardLight::resumed);
    readSettings();
}

void KeyboardLight::readSettings()
{
    KSharedConfig::openConfig(QStringLiteral("wildosrc"))->reparseConfiguration();
    const int seconds = KSharedConfig::openConfig(QStringLiteral("wildosrc"))->group(QStringLiteral("KeyboardLight")).readEntry("OffAfter", defaultSeconds);
    if (m_timeout >= 0) {
        KIdleTime::instance()->removeIdleTimeout(m_timeout);
        m_timeout = -1;
    }
    // A light already off for the old wait comes back on at once.
    resumed();
    if (seconds > 0) {
        m_timeout = KIdleTime::instance()->addIdleTimeout(seconds * 1000);
    }
}

int KeyboardLight::brightness() const
{
    return askInt(QStringLiteral("keyboardBrightness"));
}

void KeyboardLight::setBrightness(int value)
{
    // Silent: no brightness pop-up on screen for a light going off by itself.
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, QStringLiteral("setKeyboardBrightnessSilent"));
    message << value;
    QDBusConnection::sessionBus().call(message, QDBus::Block, 2000);
}

void KeyboardLight::idle()
{
    // A PC without a keyboard light has no maximum; one turned off by hand
    // stays as it is.
    if (askInt(QStringLiteral("keyboardBrightnessMax")) <= 0) {
        return;
    }
    const int now = brightness();
    if (now <= 0) {
        return;
    }
    m_saved = now;
    setBrightness(0);
    KIdleTime::instance()->catchNextResumeEvent();
}

void KeyboardLight::resumed()
{
    if (m_saved < 0) {
        return;
    }
    const int saved = m_saved;
    m_saved = -1;
    // Someone who set a brightness with the Fn keys while it was off keeps
    // theirs.
    if (brightness() == 0) {
        setBrightness(saved);
    }
}
