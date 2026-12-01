#include "dockedtrail.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

namespace
{
const QString service = QStringLiteral("org.wildos.Docked");
const QString path = QStringLiteral("/Docked");
const QString interface = QStringLiteral("org.wildos.Docked");
}

DockedTrail::DockedTrail(QObject *parent)
    : QObject(parent)
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.connect(service, path, interface, QStringLiteral("TrailsChanged"), this, SLOT(onTrailsChanged(QString)));
    bus.connect(service, path, interface, QStringLiteral("TrailHot"), this, SLOT(onTrailHot(QString,int)));
    // The effect comes and goes with the Settings switch; with it gone the
    // trail is gone too.
    auto *watcher = new QDBusServiceWatcher(service, bus, QDBusServiceWatcher::WatchForOwnerChange, this);
    connect(watcher, &QDBusServiceWatcher::serviceOwnerChanged, this, [this](const QString &, const QString &, const QString &owner) {
        if (owner.isEmpty()) {
            onTrailsChanged(QString());
        } else {
            fetch();
        }
    });
    fetch();
}

QVariantMap DockedTrail::trails() const
{
    return m_trails;
}

QStringList DockedTrail::names(const QString &screen) const
{
    return m_trails.value(screen).toStringList();
}

void DockedTrail::fetch()
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, QStringLiteral("Trails"));
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(message), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *call) {
        QDBusPendingReply<QString> reply = *call;
        if (!reply.isError()) {
            onTrailsChanged(reply.value());
        }
        call->deleteLater();
    });
}

void DockedTrail::onTrailsChanged(const QString &json)
{
    const QVariantMap trails = QJsonDocument::fromJson(json.toUtf8()).object().toVariantMap();
    if (trails != m_trails) {
        m_trails = trails;
        Q_EMIT trailsChanged();
    }
}

void DockedTrail::onTrailHot(const QString &screen, int index)
{
    Q_EMIT hot(screen, index);
}

void DockedTrail::call(const QString &method, const QVariantList &args)
{
    QDBusMessage message = QDBusMessage::createMethodCall(service, path, interface, method);
    message.setArguments(args);
    QDBusConnection::sessionBus().asyncCall(message);
}

void DockedTrail::stepTo(const QString &screen, int depth)
{
    call(QStringLiteral("StepTo"), {screen, depth});
}

void DockedTrail::stepOut()
{
    call(QStringLiteral("StepOut"), {});
}

void DockedTrail::setGeometry(const QString &screen, qreal panelWidth, qreal panelHeight, const QVariantList &rects)
{
    QJsonArray list;
    for (const QVariant &value : rects) {
        const QVariantMap m = value.toMap();
        list.append(QJsonArray{m.value(QStringLiteral("x")).toDouble(), m.value(QStringLiteral("y")).toDouble(), m.value(QStringLiteral("width")).toDouble(),
                               m.value(QStringLiteral("height")).toDouble(), m.value(QStringLiteral("level")).toInt()});
    }
    call(QStringLiteral("SetTrailGeometry"),
         {screen, double(panelWidth), double(panelHeight), QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact))});
}
