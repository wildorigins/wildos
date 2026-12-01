#include "topapps.h"

#include <KService>
#include <KShell>

#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>

#include <algorithm>
#include <unistd.h>

namespace
{
constexpr int shown = 3;
// Less than this reads as idle and is left off the list.
constexpr double idle = 0.05;

QByteArray readAll(const QString &file)
{
    QFile in(file);
    return in.open(QIODevice::ReadOnly) ? in.readAll() : QByteArray();
}

QString lastUnit(const QString &cgroup)
{
    const QStringList parts = cgroup.split(QLatin1Char('/'), Qt::SkipEmptyParts);
    for (auto it = parts.crbegin(); it != parts.crend(); ++it) {
        if (it->endsWith(QLatin1String(".service")) || it->endsWith(QLatin1String(".scope"))) {
            return *it;
        }
    }
    return {};
}

// systemd writes characters a unit name cannot hold as \xNN.
QString unescape(const QString &name)
{
    QString out;
    out.reserve(name.size());
    for (int i = 0; i < name.size(); ++i) {
        if (name.at(i) == QLatin1Char('\\') && i + 3 < name.size() && name.at(i + 1) == QLatin1Char('x')) {
            bool ok = false;
            const int code = name.mid(i + 2, 2).toInt(&ok, 16);
            if (ok) {
                out += QChar(code);
                i += 3;
                continue;
            }
        }
        out += name.at(i);
    }
    return out;
}

KService::Ptr launcher(const QString &id)
{
    // KService's cache first; the launcher's file itself when the cache has
    // not caught up with a newly installed app.
    KService::Ptr found = KService::serviceByDesktopName(id);
    if (!found) {
        const QString path = QStandardPaths::locate(QStandardPaths::ApplicationsLocation, id + QStringLiteral(".desktop"));
        if (!path.isEmpty()) {
            found = KService::Ptr(new KService(path));
        }
    }
    return found && found->isValid() ? found : KService::Ptr();
}
}

TopApps *TopApps::instance()
{
    static TopApps *self = new TopApps;
    return self;
}

TopApps *TopApps::create(QQmlEngine *, QJSEngine *engine)
{
    TopApps *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

TopApps::TopApps(QObject *parent)
    : SystemReading(parent)
    , m_uid(getuid())
    , m_cpus(std::max(1L, sysconf(_SC_NPROCESSORS_ONLN)))
    , m_ticksPerSecond(std::max(1L, sysconf(_SC_CLK_TCK)))
{
    m_firstReadAfter = 300;
}

void TopApps::start()
{
    m_processes.clear();
    sample(m_processes);
    m_clock.start();
}

void TopApps::sample(QHash<qint64, Process> &into)
{
    const QDir proc(QStringLiteral("/proc"));
    const QStringList entries = proc.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &entry : entries) {
        bool number = false;
        const qint64 pid = entry.toLongLong(&number);
        if (!number || QFileInfo(proc.filePath(entry)).ownerId() != m_uid) {
            continue;
        }
        const QByteArray stat = readAll(proc.filePath(entry) + QStringLiteral("/stat"));
        // The name in brackets may hold spaces; the fields after it do not.
        const QList<QByteArray> fields = stat.mid(stat.lastIndexOf(')') + 2).split(' ');
        if (fields.size() <= 19) {
            continue;
        }
        Process process;
        process.started = fields.at(19);
        process.ticks = fields.at(11).toULongLong() + fields.at(12).toULongLong();
        const auto known = m_processes.constFind(pid);
        process.app = known != m_processes.constEnd() && known->started == process.started ? known->app : appFor(pid);
        into.insert(pid, process);
    }
}

void TopApps::read()
{
    QHash<qint64, Process> now;
    sample(now);
    const double seconds = std::max<qint64>(1, m_clock.restart()) / 1000.0;
    const double whole = seconds * double(m_ticksPerSecond) * double(m_cpus);

    struct Total {
        App app;
        quint64 ticks = 0;
    };
    QHash<QString, Total> totals;
    for (auto it = now.cbegin(); it != now.cend(); ++it) {
        if (it->app.id.isEmpty()) {
            continue;
        }
        const auto before = m_processes.constFind(it.key());
        if (before == m_processes.constEnd() || before->started != it->started || before->ticks > it->ticks) {
            continue;
        }
        Total &total = totals[it->app.id];
        total.app = it->app;
        total.ticks += it->ticks - before->ticks;
    }
    m_processes = now;

    QList<Total> busiest = totals.values();
    std::sort(busiest.begin(), busiest.end(), [](const Total &a, const Total &b) {
        return a.ticks != b.ticks ? a.ticks > b.ticks : a.app.name < b.app.name;
    });
    QVariantList apps;
    for (const Total &total : std::as_const(busiest)) {
        const double usage = 100.0 * double(total.ticks) / whole;
        if (apps.size() == shown || usage < idle) {
            break;
        }
        apps << QVariantMap{
            {QStringLiteral("name"), total.app.name},
            {QStringLiteral("icon"), total.app.icon},
            {QStringLiteral("usage"), usage},
        };
    }
    if (apps != m_apps) {
        m_apps = apps;
        Q_EMIT changed();
    }
}

TopApps::App TopApps::appFor(qint64 pid)
{
    const QString dir = QStringLiteral("/proc/%1").arg(pid);
    // cgroup v2 has a single "0::/path" line.
    QString cgroup;
    const QList<QByteArray> lines = readAll(dir + QStringLiteral("/cgroup")).split('\n');
    for (const QByteArray &line : lines) {
        if (line.startsWith("0::")) {
            cgroup = QString::fromUtf8(line.mid(3)).trimmed();
            break;
        }
    }
    const QString unit = lastUnit(cgroup);
    if (cgroup.contains(QLatin1String("/user@")) && unit.startsWith(QLatin1String("app-"))) {
        const App app = appForUnit(unit);
        if (!app.id.isEmpty()) {
            return app;
        }
    }
    const QByteArray command = readAll(dir + QStringLiteral("/cmdline"));
    QString program = QFileInfo(QString::fromUtf8(command.left(command.indexOf('\0')))).fileName();
    if (program.isEmpty()) {
        program = QString::fromUtf8(readAll(dir + QStringLiteral("/comm")).trimmed());
    }
    return appForProgram(program);
}

TopApps::App TopApps::appForUnit(const QString &unit)
{
    const auto cached = m_units.constFind(unit);
    if (cached != m_units.constEnd()) {
        return *cached;
    }
    App app;
    QString base = unit;
    const bool scope = base.endsWith(QLatin1String(".scope"));
    base.chop(scope ? 6 : 8);
    base = unescape(base.mid(4));
    if (const int at = base.indexOf(QLatin1Char('@')); at >= 0) {
        base = base.left(at);
    } else if (scope) {
        // Scopes end in a number or a random string after the last dash;
        // desktop ids never have a dot there.
        const int dash = base.lastIndexOf(QLatin1Char('-'));
        if (dash > 0 && !base.mid(dash + 1).contains(QLatin1Char('.'))) {
            base = base.left(dash);
        }
    }
    bool flatpak = false;
    if (base.startsWith(QLatin1String("flatpak-"))) {
        base = base.mid(8);
        flatpak = true;
    }
    if (!base.startsWith(QLatin1String("dbus-"))) {
        KService::Ptr service = launcher(base);
        if (!service && base.contains(QLatin1Char('-'))) {
            // A launcher name in front ("app-gnome-<id>").
            service = launcher(base.mid(base.indexOf(QLatin1Char('-')) + 1));
        }
        // Autostarted helpers with no launcher of their own are background
        // work, not apps, as in Task Manager.
        if (service && service->isApplication() && (!service->noDisplay() || flatpak)) {
            app = {service->desktopEntryName(), service->name(), service->icon()};
        } else if (flatpak) {
            app = {base, base.section(QLatin1Char('.'), -1), base};
        }
    }
    m_units.insert(unit, app);
    return app;
}

TopApps::App TopApps::appForProgram(const QString &program)
{
    // Launchers come and go with installs; the folders are read again at
    // most once a minute.
    const qint64 now = QDateTime::currentSecsSinceEpoch();
    if (now - m_programsRead > 60) {
        m_programsRead = now;
        m_programs.clear();
        const QStringList dirs = QStandardPaths::standardLocations(QStandardPaths::ApplicationsLocation);
        // Earlier folders win, as they do for the launchers themselves.
        for (auto dir = dirs.crbegin(); dir != dirs.crend(); ++dir) {
            QDirIterator it(*dir, {QStringLiteral("*.desktop")}, QDir::Files, QDirIterator::Subdirectories);
            while (it.hasNext()) {
                KService service(it.next());
                if (!service.isValid() || !service.isApplication() || service.noDisplay()) {
                    continue;
                }
                const QStringList args = KShell::splitArgs(service.exec());
                if (args.isEmpty()) {
                    continue;
                }
                const QString name = QFileInfo(args.constFirst()).fileName();
                // Launchers that go through a helper or an interpreter are
                // found by their unit instead; matching the helper would
                // claim every process that runs it.
                static const QStringList helpers = {
                    QStringLiteral("env"), QStringLiteral("flatpak"), QStringLiteral("kstart"), QStringLiteral("kstart6"), QStringLiteral("sh"),
                    QStringLiteral("bash"), QStringLiteral("python3"), QStringLiteral("python"), QStringLiteral("java"), QStringLiteral("perl"),
                    QStringLiteral("wildos-winmode"), QStringLiteral("wildos-appbridge"),
                };
                if (helpers.contains(name)) {
                    continue;
                }
                const App app{service.desktopEntryName(), service.name(), service.icon()};
                m_programs.insert(name, app);
                // The kernel keeps only the first 15 characters of a name.
                m_programs.insert(name.left(15), app);
            }
        }
    }
    return m_programs.value(program);
}
