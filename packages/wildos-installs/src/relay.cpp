#include "relay.h"
#include "appinfo.h"
#include "aptwatch.h"
#include "procinfo.h"
#include "service.h"
#include "text.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QFileInfo>

Relay::Relay(Service *service, AptWatch *apt, QObject *parent)
    : QObject(parent)
    , m_service(service)
    , m_apt(apt)
{
}

Job *Relay::own(const QString &id)
{
    Job *job = m_service->job(id);
    if (!job || job->relay != message().service()) {
        sendErrorReply(QDBusError::AccessDenied, QStringLiteral("Not this terminal's install"));
        return nullptr;
    }
    return job;
}

QString Relay::Attach(const QVariantMap &incoming)
{
    const QString caller = message().service();
    const uint uid = connection().interface()->serviceUid(caller).value();
    const uint callerPid = connection().interface()->servicePid(caller).value();
    const QVariantMap in = normaliseProps(incoming);

    QVariantMap props = {{QStringLiteral("state"), QStringLiteral("installing")}, {QStringLiteral("progress"), -1.0}};
    // The command's process counts only if it really is the terminal's own
    // child: no claiming someone else's apt run.
    const uint pid = in.value(QStringLiteral("pid")).toUInt();
    if (pid > 0) {
        for (const Proc::Entry &e : Proc::ancestry(pid)) {
            if (e.pid == callerPid) {
                props.insert(QStringLiteral("pid"), pid);
                break;
            }
        }
    }
    const QStringList command = in.value(QStringLiteral("command")).toStringList();
    const QStringList packages = AptWatch::requestedPackages(command);
    const QString joined = command.join(QLatin1Char(' '));
    props.insert(QStringLiteral("source"), joined.contains(QLatin1String("flatpak")) ? QStringLiteral("flatpak") : QStringLiteral("apt"));

    AppInfo info = AppInfoLookup::instance()->best(packages);
    if (!in.value(QStringLiteral("app")).toString().isEmpty()) {
        info.name = in.value(QStringLiteral("app")).toString();
        info.icon = in.value(QStringLiteral("icon")).toString();
    }
    if (!info.isApp()) {
        // Steam's setup and the like: named after the program, until apt
        // says which packages it is installing.
        const QString program = command.isEmpty() ? QString() : QFileInfo(command.value(command.first() == QLatin1String("sudo") || command.first() == QLatin1String("pkexec") ? 1 : 0)).fileName();
        info.name = packages.isEmpty() ? Text::titleCase(program) : packages.first();
        info.icon = QStringLiteral("utilities-terminal");
    }
    props.insert(QStringLiteral("app"), info.name);
    props.insert(QStringLiteral("icon"), info.icon);
    props.insert(QStringLiteral("desktopId"), info.desktopId);

    Job *job = m_service->create(props, uid);
    job->relay = caller;
    m_service->watchName(caller);
    return job->id;
}

void Relay::Report(const QString &id, const QVariantMap &incoming)
{
    Job *job = own(id);
    if (!job) {
        return;
    }
    const QVariantMap in = normaliseProps(incoming);
    const QString state = in.value(QStringLiteral("state")).toString();
    if (state == QLatin1String("waiting-input") || state == QLatin1String("waiting-password")) {
        job->relayWaiting = true;
        m_service->change(job, {{QStringLiteral("state"), state},
                                {QStringLiteral("note"), in.value(QStringLiteral("note")).toString()},
                                {QStringLiteral("left"), Text::tr("Waiting for you")}});
    } else if (state == QLatin1String("installing")) {
        job->relayWaiting = false;
        m_service->change(job, {{QStringLiteral("state"), state}, {QStringLiteral("note"), QString()}, {QStringLiteral("left"), QString()}});
    }
}

void Relay::Output(const QString &id, const QString &text)
{
    if (Job *job = own(id)) {
        m_service->appendLog(job, text);
    }
}

void Relay::Detach(const QString &id, bool ok, const QString &message)
{
    Job *job = own(id);
    if (!job) {
        return;
    }
    // apt's own record of what it installed beats what the terminal can
    // tell from outside.
    bool aptOk = ok;
    QString aptMessage = message;
    if (m_apt->outcome(id, &aptOk, &aptMessage)) {
        ok = aptOk;
        if (!ok) {
            m_service->finish(job, false, aptMessage);
            return;
        }
    }
    m_service->finish(job, ok, ok ? QString() : !message.isEmpty() ? message : Text::tr("The installer stopped with an error. Show details to see what happened."));
}
