#include "protectpc.h"

#include <QDBusConnection>
#include <QDBusMetaType>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QJsonDocument>

namespace
{
const QString Service = QStringLiteral("org.wildos.Protect");
const QString Path = QStringLiteral("/org/wildos/Protect");
const QString Interface = QStringLiteral("org.wildos.Protect1");
// Adding a key slot runs Argon2id at 1 GiB, and a TPM or YubiKey step
// rebuilds the start-up image: minutes, not the bus's default 25 seconds.
const int StepTimeout = 15 * 60 * 1000;

QVariantMap fromJson(const QString &text)
{
    return QJsonDocument::fromJson(text.toUtf8()).toVariant().toMap();
}

// The service's own message, which is written for the person; the bus's
// own errors ("no reply", "not allowed") become one plain line.
QString messageOf(const QDBusError &error)
{
    if (error.name() == QLatin1String("org.wildos.Protect.Failed"))
        return error.message();
    if (error.name() == QLatin1String("org.wildos.Protect.NotAllowed"))
        return ProtectPC::tr("The administrator password wasn't given, so nothing was changed.");
    return ProtectPC::tr("Protect this PC didn't answer, so nothing was changed.");
}
}

ProtectPC::ProtectPC(QObject *parent)
    : QObject(parent)
{
    qDBusRegisterMetaType<QMap<QString, QString>>();
    QDBusConnection::systemBus().connect(Service, Path, Interface, QStringLiteral("Progress"), this,
                                         SLOT(onProgress(QString, double, QString)));
    refresh();
}

void ProtectPC::refresh()
{
    const auto msg = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Check"));
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(msg), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        QDBusPendingReply<QString> reply = *w;
        m_available = !reply.isError();
        if (m_available)
            m_state = fromJson(reply.value());
        const auto score = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Strength"));
        auto *next = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(score), this);
        connect(next, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *n) {
            n->deleteLater();
            QDBusPendingReply<QString> r = *n;
            if (!r.isError())
                m_strength = fromJson(r.value());
            Q_EMIT changed();
        });
    });
}

void ProtectPC::plan(const QString &choice)
{
    auto msg = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Plan"));
    msg << choice;
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(msg), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        QDBusPendingReply<QString> reply = *w;
        Q_EMIT planReady(reply.isError() ? QVariantMap() : fromJson(reply.value()));
    });
}

void ProtectPC::authorise()
{
    const auto msg = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Authorise"));
    // The administrator prompt waits for the person.
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(msg, StepTimeout), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        Q_EMIT authorised(!w->isError());
    });
}

void ProtectPC::apply(const QString &step, const QVariantMap &args)
{
    QMap<QString, QString> strings;
    for (auto it = args.cbegin(); it != args.cend(); ++it)
        strings.insert(it.key(), it.value().toString());
    auto msg = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Apply"));
    msg << step << QVariant::fromValue(strings);
    setBusy(true);
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(msg, StepTimeout), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, step](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        QDBusPendingReply<QString> reply = *w;
        setBusy(false);
        if (reply.isError())
            Q_EMIT stepFailed(step, messageOf(reply.error()));
        else
            Q_EMIT stepDone(step, fromJson(reply.value()));
        refresh();
    });
}

void ProtectPC::onProgress(const QString &step, double fraction, const QString &message)
{
    Q_EMIT stepProgress(step, fraction, message);
}

void ProtectPC::setBusy(bool busy)
{
    if (m_busy == busy)
        return;
    m_busy = busy;
    Q_EMIT busyChanged();
}
