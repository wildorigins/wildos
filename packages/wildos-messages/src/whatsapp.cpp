#include "whatsapp.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>

using namespace Qt::StringLiterals;

namespace
{
const QString Page = u"/usr/share/wildos/messages/web/WhatsApp.qml"_s;
const QString Server = u"org.freedesktop.Notifications"_s;
const QString ServerPath = u"/org/freedesktop/Notifications"_s;

QString startFile()
{
    return QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + "/autostart/org.wildos.messages.whatsapp.desktop"_L1;
}
}

WhatsApp::WhatsApp(QObject *parent)
    : QObject(parent)
{
    // Signed out the last time, when the page still had its files open.
    if (!connected()) {
        QDir(folder()).removeRecursively();
    }
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(Server, ServerPath, Server, u"ActionInvoked"_s, this, SLOT(onActionInvoked(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"ActivationToken"_s, this, SLOT(onActivationToken(uint, QString)));
    bus.connect(Server, ServerPath, Server, u"NotificationClosed"_s, this, SLOT(onClosed(uint)));
}

WhatsApp *WhatsApp::instance()
{
    static auto *whatsapp = new WhatsApp(qApp);
    return whatsapp;
}

WhatsApp *WhatsApp::create(QQmlEngine *, QJSEngine *)
{
    QJSEngine::setObjectOwnership(instance(), QJSEngine::CppOwnership);
    return instance();
}

bool WhatsApp::connected() const
{
    return QSettings().value("whatsapp/connected"_L1, false).toBool();
}

void WhatsApp::setConnected(bool on)
{
    QSettings().setValue("whatsapp/connected"_L1, on);
    if (on) {
        // Only for this person: the sign-in is in there.
        QDir().mkpath(folder());
        QFile::setPermissions(folder(), QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
    } else {
        setKeep(false);
        QSettings().remove("whatsapp/keep"_L1);
        QDir(folder()).removeRecursively();
    }
    Q_EMIT changed();
}

bool WhatsApp::keep() const
{
    return connected() && QSettings().value("whatsapp/keep"_L1, false).toBool();
}

void WhatsApp::setKeep(bool on)
{
    QSettings().setValue("whatsapp/keep"_L1, on);
    const QString path = startFile();
    if (on) {
        QDir().mkpath(QFileInfo(path).path());
        QFile file(path);
        if (file.open(QFile::WriteOnly)) {
            file.write("[Desktop Entry]\nType=Application\nName=Messages\nExec=wildos-messages --service\nTryExec=wildos-messages\nIcon=wildos-messages\nX-KDE-autostart-phase=2\n");
        }
    } else {
        QFile::remove(path);
    }
    Q_EMIT changed();
}

void WhatsApp::signedIn()
{
    if (connected() && !QSettings().contains("whatsapp/keep"_L1)) {
        setKeep(true);
    }
}

bool WhatsApp::noted() const
{
    return QSettings().value("whatsapp/noted"_L1, false).toBool();
}

void WhatsApp::setNoted(bool on)
{
    QSettings().setValue("whatsapp/noted"_L1, on);
    Q_EMIT changed();
}

QUrl WhatsApp::page() const
{
    return QUrl::fromLocalFile(Page);
}

QString WhatsApp::folder() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/whatsapp"_L1;
}

void WhatsApp::popUp(const QString &title, const QString &body, const QString &show, const QString &plain)
{
    if (show == "none"_L1) {
        return;
    }
    QDBusMessage call = QDBusMessage::createMethodCall(Server, ServerPath, Server, u"Notify"_s);
    const QVariantMap hints{{u"desktop-entry"_s, u"org.wildos.messages"_s}, {u"category"_s, u"im.received"_s}};
    call.setArguments({u"WhatsApp"_s, m_popUps.key(title), u"wildos-messages"_s, title.toHtmlEscaped(), show == "all"_L1 ? body.toHtmlEscaped() : plain,
                       QStringList{u"default"_s, QString()}, hints, -1});
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(call), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, title](QDBusPendingCallWatcher *done) {
        if (const QDBusPendingReply<uint> reply = *done; reply.isValid()) {
            m_popUps.insert(reply.value(), title);
        }
        done->deleteLater();
    });
}

void WhatsApp::openLink(const QUrl &address) const
{
    if (address.scheme() == "https"_L1 || address.scheme() == "http"_L1) {
        QDesktopServices::openUrl(address);
    }
}

void WhatsApp::onActivationToken(uint id, const QString &token)
{
    if (m_popUps.contains(id)) {
        qputenv("XDG_ACTIVATION_TOKEN", token.toUtf8());
    }
}

void WhatsApp::onActionInvoked(uint id, const QString &action)
{
    if (m_popUps.contains(id) && action == "default"_L1) {
        Q_EMIT popUpClicked(m_popUps.value(id));
    }
}

void WhatsApp::onClosed(uint id)
{
    m_popUps.remove(id);
}
