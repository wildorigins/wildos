#include "pkwatch.h"
#include "appinfo.h"
#include "service.h"
#include "text.h"

#include <PackageKit/Transaction>

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>

using PackageKit::Transaction;

namespace
{
const QString pkService = QStringLiteral("org.freedesktop.PackageKit");
const QString pkPath = QStringLiteral("/org/freedesktop/PackageKit");
}

PkWatch::PkWatch(Service *service, QObject *parent)
    : QObject(parent)
    , m_service(service)
{
    QDBusConnection bus = QDBusConnection::systemBus();
    // Never starts PackageKit: the list is only asked for once it is there.
    auto *watcher = new QDBusServiceWatcher(pkService, bus, QDBusServiceWatcher::WatchForOwnerChange, this);
    connect(watcher, &QDBusServiceWatcher::serviceRegistered, this, [this] {
        m_running = true;
        listChanged({});
    });
    connect(watcher, &QDBusServiceWatcher::serviceUnregistered, this, [this] {
        m_running = false;
        m_service->poke();
    });
    bus.connect(pkService, pkPath, pkService, QStringLiteral("TransactionListChanged"), this, SLOT(onListChanged(QStringList)));
    m_running = bus.interface()->isServiceRegistered(pkService);
    if (m_running) {
        listChanged({});
    }
}

void PkWatch::onListChanged(const QStringList &tids)
{
    listChanged(tids);
}

void PkWatch::listChanged(const QStringList &tids)
{
    m_service->poke();
    if (!tids.isEmpty()) {
        for (const QString &tid : tids) {
            track(tid);
        }
        return;
    }
    QDBusMessage call = QDBusMessage::createMethodCall(pkService, pkPath, pkService, QStringLiteral("GetTransactionList"));
    call.setAutoStartService(false);
    auto *pending = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(call), this);
    connect(pending, &QDBusPendingCallWatcher::finished, this, [this, pending] {
        QDBusPendingReply<QList<QDBusObjectPath>> reply = *pending;
        pending->deleteLater();
        if (reply.isError()) {
            return;
        }
        for (const QDBusObjectPath &path : reply.value()) {
            track(path.path());
        }
    });
}

void PkWatch::track(const QString &tid)
{
    if (m_tracked.contains(tid)) {
        return;
    }
    auto *t = new Transaction(QDBusObjectPath(tid));
    Tracked tracked;
    tracked.transaction = t;
    m_tracked.insert(tid, tracked);

    auto refresh = [this, tid] {
        update(tid);
    };
    connect(t, &Transaction::roleChanged, this, refresh);
    connect(t, &Transaction::statusChanged, this, refresh);
    connect(t, &Transaction::percentageChanged, this, refresh);
    connect(t, &Transaction::speedChanged, this, refresh);
    connect(t, &Transaction::downloadSizeRemainingChanged, this, refresh);
    connect(t, &Transaction::transactionFlagsChanged, this, refresh);
    connect(t, &Transaction::uidChanged, this, refresh);
    connect(t, &Transaction::package, this, [this, tid](Transaction::Info info, const QString &id, const QString &summary) {
        onPackage(tid, uint(info), id, summary);
    });
    connect(t, &Transaction::errorCode, this, [this, tid](Transaction::Error, const QString &details) {
        auto it = m_tracked.find(tid);
        if (it != m_tracked.end()) {
            it->error = details;
        }
    });
    connect(t, &Transaction::finished, this, [this, tid](Transaction::Exit exit, uint) {
        onFinished(tid, uint(exit));
    });
    connect(t, &QObject::destroyed, this, [this, tid] {
        auto it = m_tracked.find(tid);
        if (it == m_tracked.end()) {
            return;
        }
        // Gone without a finish we saw: PackageKit stopped or crashed.
        if (Job *job = m_service->job(it->jobId); job && !job->finished) {
            m_service->finish(job, false, Text::tr("The install stopped before it finished."));
        }
        m_tracked.erase(it);
    });
}

void PkWatch::name(Tracked &t)
{
    Job *job = m_service->job(t.jobId);
    if (!job || t.packages.isEmpty()) {
        return;
    }
    const AppInfo info = AppInfoLookup::instance()->best(t.packages);
    if (info.isApp()) {
        m_service->change(job, {{QStringLiteral("app"), info.name},
                                {QStringLiteral("icon"), info.icon.isEmpty() ? QStringLiteral("package-x-generic") : info.icon},
                                {QStringLiteral("desktopId"), info.desktopId}});
    } else if (job->props.value(QStringLiteral("desktopId")).toString().isEmpty()) {
        const QString first = AppInfoLookup::mainPackage(t.packages);
        const QString summary = t.summaries.value(first);
        m_service->change(job, {{QStringLiteral("app"), summary.isEmpty() ? first : Text::titleCase(summary)},
                                {QStringLiteral("icon"), QStringLiteral("package-x-generic")}});
    }
}

void PkWatch::update(const QString &tid)
{
    auto it = m_tracked.find(tid);
    if (it == m_tracked.end() || it->skipped || !it->transaction) {
        return;
    }
    Tracked &t = *it;
    Transaction *tr = t.transaction;
    const Transaction::Role role = tr->role();
    if (role == Transaction::RoleUnknown) {
        return;
    }
    const auto flags = tr->transactionFlags();
    if ((role != Transaction::RoleInstallPackages && role != Transaction::RoleInstallFiles) || flags.testFlag(Transaction::TransactionFlagSimulate)
        || flags.testFlag(Transaction::TransactionFlagOnlyDownload)) {
        t.skipped = true;
        return;
    }
    Job *job = m_service->job(t.jobId);
    if (!job) {
        const uint uid = tr->uid();
        job = m_service->create({{QStringLiteral("source"), QStringLiteral("packagekit")}, {QStringLiteral("state"), QStringLiteral("queued")}},
                                uid == uint(-1) ? 0 : uid);
        t.jobId = job->id;
        name(t);
    }
    if (job->finished) {
        return;
    }

    const Transaction::Status status = tr->status();
    const uint percentage = tr->percentage();
    const double progress = percentage <= 100 ? percentage / 100.0 : -1.0;
    const QString was = job->state();
    QVariantMap c;
    switch (status) {
    case Transaction::StatusFinished:
        return;
    case Transaction::StatusUnknown:
    case Transaction::StatusWait:
    case Transaction::StatusWaitingForLock: {
        Job *ahead = m_service->firstActive(job);
        c.insert(QStringLiteral("state"), QStringLiteral("queued"));
        c.insert(QStringLiteral("queuedBehind"), ahead ? ahead->id : QString());
        c.insert(QStringLiteral("left"), ahead ? Text::tr("Waiting for %1 to finish").arg(ahead->app()) : Text::tr("Waiting for another install to finish"));
        c.insert(QStringLiteral("right"), Text::tr("Next"));
        c.insert(QStringLiteral("progress"), -1.0);
        break;
    }
    case Transaction::StatusWaitingForAuth:
        c.insert(QStringLiteral("state"), QStringLiteral("waiting-password"));
        c.insert(QStringLiteral("left"), Text::tr("Waiting for you"));
        c.insert(QStringLiteral("right"), QString());
        break;
    case Transaction::StatusDownload:
    case Transaction::StatusDownloadRepository:
    case Transaction::StatusDownloadPackagelist:
    case Transaction::StatusDownloadFilelist:
    case Transaction::StatusDownloadChangelog:
    case Transaction::StatusDownloadGroup:
    case Transaction::StatusDownloadUpdateinfo: {
        const quint64 remaining = tr->downloadSizeRemaining();
        if (remaining > t.totalBytes) {
            t.totalBytes = remaining;
        }
        c.insert(QStringLiteral("state"), QStringLiteral("downloading"));
        c.insert(QStringLiteral("queuedBehind"), QString());
        if (t.totalBytes > 0 && status == Transaction::StatusDownload) {
            const quint64 done = t.totalBytes - std::min(remaining, t.totalBytes);
            c.insert(QStringLiteral("progress"), double(done) / double(t.totalBytes));
            c.insert(QStringLiteral("left"), Text::sizeOf(done, t.totalBytes));
            c.insert(QStringLiteral("bytes"), done);
            c.insert(QStringLiteral("totalBytes"), t.totalBytes);
        } else {
            c.insert(QStringLiteral("progress"), progress);
            c.insert(QStringLiteral("left"), Text::tr("Getting ready"));
        }
        c.insert(QStringLiteral("speed"), quint64(tr->speed()));
        c.insert(QStringLiteral("right"), tr->speed() > 0 ? Text::speed(tr->speed()) : QString());
        break;
    }
    case Transaction::StatusSetup:
    case Transaction::StatusRunning:
    case Transaction::StatusQuery:
    case Transaction::StatusInfo:
    case Transaction::StatusDepResolve:
    case Transaction::StatusLoadingCache:
    case Transaction::StatusRequest:
    case Transaction::StatusRefreshCache:
        if (was == QLatin1String("installing")) {
            c.insert(QStringLiteral("progress"), progress);
            break;
        }
        c.insert(QStringLiteral("state"), QStringLiteral("downloading"));
        c.insert(QStringLiteral("queuedBehind"), QString());
        c.insert(QStringLiteral("left"), Text::tr("Getting ready"));
        c.insert(QStringLiteral("right"), QString());
        c.insert(QStringLiteral("progress"), -1.0);
        break;
    default:
        c.insert(QStringLiteral("state"), QStringLiteral("installing"));
        c.insert(QStringLiteral("queuedBehind"), QString());
        c.insert(QStringLiteral("progress"), progress);
        if (was != QLatin1String("installing")) {
            // The apt hook fills these in with the package being set up.
            c.insert(QStringLiteral("left"), Text::tr("Installing"));
            c.insert(QStringLiteral("right"), QString());
        }
        break;
    }
    m_service->change(job, c);
}

void PkWatch::onPackage(const QString &tid, uint info, const QString &packageId, const QString &summary)
{
    auto it = m_tracked.find(tid);
    if (it == m_tracked.end() || it->skipped) {
        return;
    }
    switch (Transaction::Info(info)) {
    case Transaction::InfoDownloading:
    case Transaction::InfoInstalling:
    case Transaction::InfoPreparing:
    case Transaction::InfoDecompressing:
    case Transaction::InfoInstall:
        break;
    default:
        return;
    }
    const QString package = Transaction::packageName(packageId);
    if (package.isEmpty() || it->packages.contains(package)) {
        return;
    }
    it->packages.append(package);
    if (!summary.isEmpty()) {
        it->summaries.insert(package, summary);
    }
    if (Job *job = m_service->job(it->jobId)) {
        const QString action = Transaction::Info(info) == Transaction::InfoDownloading ? Text::tr("Downloading %1") : Text::tr("Getting %1 ready");
        m_service->appendLog(job, action.arg(package) + QLatin1Char('\n'));
    }
    name(*it);
}

void PkWatch::onFinished(const QString &tid, uint exit)
{
    auto it = m_tracked.find(tid);
    if (it == m_tracked.end()) {
        return;
    }
    const QString jobId = it->jobId;
    const QString error = it->error;
    m_tracked.erase(it);
    Job *job = m_service->job(jobId);
    if (!job) {
        return;
    }
    switch (Transaction::Exit(exit)) {
    case Transaction::ExitSuccess:
        m_service->finish(job, true, QString());
        break;
    case Transaction::ExitCancelled:
    case Transaction::ExitCancelledPriority:
        m_service->drop(job);
        break;
    default:
        // Refused before it got to a package, so there is no name to put on
        // the card. The app that asked says what happened, or, like the
        // Store after an install that was cut off, tries again.
        if (job->app().isEmpty()) {
            m_service->drop(job);
            break;
        }
        if (!error.isEmpty()) {
            m_service->appendLog(job, error + QLatin1Char('\n'));
        }
        m_service->finish(job, false, error.isEmpty() ? Text::tr("The install didn't finish.") : error.section(QLatin1Char('\n'), 0, 0));
        break;
    }
}
