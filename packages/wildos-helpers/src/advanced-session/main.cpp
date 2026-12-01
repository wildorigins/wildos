// The parts of Advanced protection that belong to each person's session.
//
// Presenting mode (presenting in /etc/wildos/advanced-protection) is the
// notification server's own "do not disturb while sharing or mirroring the
// screen", which Settings > System > Notifications also switches. When the
// store's value changes (from Advanced protection, a protection level or
// Reset to defaults), each session is moved to it; a change made since on
// the Notifications page stays until the store changes again.
//
// Restart when left locked (restart_locked_hours, 0 for off): once the screen
// has been locked for the whole of that time, the PC restarts, so the disk is
// fully encrypted again and only the disk password opens it. It goes through
// Plasma's own restart, which asks every app to close first. By default an
// app holding work it hasn't saved keeps the restart from happening and it
// is tried again an hour later. With restart_locked_force on, the person's
// choice, whatever is still open two minutes after that is closed by
// restarting through logind, with the inhibitors this session's own apps
// hold overridden (logind lets a person's restart pass their own apps'
// inhibitors; one held by the system, such as an update being installed,
// still holds it, and it is tried again an hour later). Never while the PC
// runs on its battery below 20 per cent. The time counts from the lock, and
// includes time asleep.
//
// This was a Python script; it is C++ so the resident process costs a few
// MB instead of about 12. The store is parsed and the commands' failures are
// worded the way Python did, so the store and the journal read as before.

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusVariant>
#include <QDir>
#include <QFile>
#include <QHash>
#include <QSocketNotifier>
#include <QTimer>

#include <optional>
#include <vector>

#include <cerrno>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <pwd.h>
#include <signal.h>
#include <spawn.h>
#include <sys/inotify.h>
#include <sys/wait.h>
#include <unistd.h>

extern char **environ;

namespace {

const QString storeDir = QStringLiteral("/etc/wildos");
const QString storeName = QStringLiteral("advanced-protection");
const QString storeFile = storeDir + QLatin1Char('/') + storeName;

constexpr int check = 60;
constexpr int retry = 3600;
// How long Plasma's restart gets to close every app before a forced one.
constexpr int grace = 120;
constexpr int lowBattery = 20;
// GIO looks for a watched folder that has gone this often, and so do we.
constexpr int missingPoll = 4;

const QString upower = QStringLiteral("org.freedesktop.UPower");
const QString screenSaver = QStringLiteral("org.freedesktop.ScreenSaver");

void log(const QString &line)
{
    std::fputs(line.toUtf8().constData(), stdout);
    std::fputc('\n', stdout);
    std::fflush(stdout);
}

QString stateDir()
{
    // As Python's expanduser: HOME even when empty, else the password entry.
    QByteArray base = qgetenv("XDG_STATE_HOME");
    if (base.isEmpty()) {
        QByteArray home;
        if (qEnvironmentVariableIsSet("HOME")) {
            home = qgetenv("HOME");
        } else if (const passwd *pw = getpwuid(getuid())) {
            home = pw->pw_dir;
        }
        while (home.endsWith('/'))
            home.chop(1);
        base = home + "/.local/state";
    }
    return QString::fromLocal8Bit(base) + QStringLiteral("/wildos");
}

bool pySpace(char32_t c)
{
    return (c >= 0x1c && c <= 0x1f) || QChar::isSpace(c);
}

QString pyStrip(const QString &s)
{
    const std::u32string text = s.toStdU32String();
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && pySpace(text[begin]))
        ++begin;
    while (end > begin && pySpace(text[end - 1]))
        --end;
    return QString::fromStdU32String(text.substr(begin, end - begin));
}

// Python's int(): surrounding space, a sign, any script's decimal digits
// and single underscores between them. Doubles are exact for every number
// of hours a PC can stay up for, and anything bigger never comes due.
std::optional<double> pyInt(const QString &s)
{
    const std::u32string text = pyStrip(s).toStdU32String();
    size_t i = 0;
    bool negative = false;
    if (i < text.size() && (text[i] == U'+' || text[i] == U'-'))
        negative = text[i++] == U'-';
    double value = 0;
    bool digits = false;
    bool afterUnderscore = false;
    for (; i < text.size(); ++i) {
        if (text[i] == U'_') {
            if (!digits || afterUnderscore)
                return std::nullopt;
            afterUnderscore = true;
            continue;
        }
        if (QChar::category(text[i]) != QChar::Number_DecimalDigit)
            return std::nullopt;
        value = value * 10 + QChar::digitValue(text[i]);
        digits = true;
        afterUnderscore = false;
    }
    if (!digits || afterUnderscore)
        return std::nullopt;
    return negative ? -value : value;
}

QHash<QString, QString> store()
{
    QHash<QString, QString> values{
        {QStringLiteral("presenting"), QStringLiteral("on")},
        {QStringLiteral("restart_locked_hours"), QStringLiteral("0")},
        {QStringLiteral("restart_locked_force"), QStringLiteral("off")},
    };
    QFile f(storeFile);
    if (!f.open(QIODevice::ReadOnly))
        return values;
    QString text = QString::fromUtf8(f.readAll());
    // Python reads text with universal newlines: \r\n and a lone \r end a line too.
    text.replace(QStringLiteral("\r\n"), QStringLiteral("\n"));
    text.replace(QLatin1Char('\r'), QLatin1Char('\n'));
    const QStringList lines = text.split(QLatin1Char('\n'));
    for (const QString &raw : lines) {
        const QString line = pyStrip(raw);
        const qsizetype sep = line.indexOf(QLatin1Char('='));
        if (sep < 0)
            continue;
        const QString key = line.left(sep);
        if (values.contains(key))
            values[key] = line.mid(sep + 1);
    }
    return values;
}

// Seconds since start-up, counting sleep, which the clock can't move.
double sinceStart()
{
    timespec ts{};
    clock_gettime(CLOCK_BOOTTIME, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

QString pyList(const QStringList &args)
{
    QStringList quoted;
    for (const QString &a : args)
        quoted << QLatin1Char('\'') + a + QLatin1Char('\'');
    return QLatin1Char('[') + quoted.join(QStringLiteral(", ")) + QLatin1Char(']');
}

QString pyOSError(int err, const QString &filename)
{
    return QStringLiteral("[Errno %1] %2: '%3'").arg(err).arg(QString::fromLocal8Bit(std::strerror(err)), filename);
}

// subprocess.run(args, check=True, timeout=...) as the script had it: the
// output goes to the journal, the event loop waits, and a command still
// running at the timeout is killed. Returns the failure as Python worded it.
std::optional<QString> run(const QStringList &args, int timeout)
{
    std::vector<QByteArray> bytes;
    std::vector<char *> argv;
    for (const QString &a : args)
        bytes.push_back(QFile::encodeName(a));
    for (QByteArray &b : bytes)
        argv.push_back(b.data());
    argv.push_back(nullptr);

    pid_t pid = 0;
    const int err = posix_spawnp(&pid, argv[0], nullptr, nullptr, argv.data(), environ);
    if (err != 0)
        return pyOSError(err, args.first());

    const QString cmd = QStringLiteral("Command '%1'").arg(pyList(args));
    timespec start{};
    clock_gettime(CLOCK_MONOTONIC, &start);
    int status = 0;
    for (;;) {
        const pid_t done = waitpid(pid, &status, WNOHANG);
        if (done == pid)
            break;
        if (done < 0 && errno != EINTR)
            return std::nullopt;
        timespec now{};
        clock_gettime(CLOCK_MONOTONIC, &now);
        if ((now.tv_sec - start.tv_sec) + (now.tv_nsec - start.tv_nsec) / 1e9 >= timeout) {
            kill(pid, SIGKILL);
            while (waitpid(pid, &status, 0) < 0 && errno == EINTR) {
            }
            return QStringLiteral("%1 timed out after %2 seconds").arg(cmd).arg(timeout);
        }
        const timespec nap{0, 20 * 1000 * 1000};
        nanosleep(&nap, nullptr);
    }
    if (WIFSIGNALED(status)) {
        const int sig = WTERMSIG(status);
        if (const char *name = sigabbrev_np(sig))
            return QStringLiteral("%1 died with <Signals.SIG%2: %3>.").arg(cmd, QString::fromLatin1(name)).arg(sig);
        return QStringLiteral("%1 died with unknown signal %2.").arg(cmd).arg(sig);
    }
    if (WEXITSTATUS(status) != 0)
        return QStringLiteral("%1 returned non-zero exit status %2.").arg(cmd).arg(WEXITSTATUS(status));
    return std::nullopt;
}

// Python's truth test on a D-Bus value, which is what the script applied.
bool truthy(const QVariant &v)
{
    switch (v.typeId()) {
    case QMetaType::Bool:
        return v.toBool();
    case QMetaType::QString:
        return !v.toString().isEmpty();
    case QMetaType::UChar:
    case QMetaType::Short:
    case QMetaType::UShort:
    case QMetaType::Int:
    case QMetaType::UInt:
    case QMetaType::LongLong:
    case QMetaType::ULongLong:
    case QMetaType::Double:
        return v.toDouble() != 0;
    default:
        return v.isValid();
    }
}

class Session : public QObject
{
    Q_OBJECT

public:
    Session(const QDBusConnection &session, const QDBusConnection &system)
        : m_session(session)
        , m_system(system)
        , m_stateDir(stateDir())
        , m_applied(m_stateDir + QStringLiteral("/advanced-presenting"))
        , m_values(store())
    {
        m_inotify = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
        if (m_inotify >= 0) {
            auto *notifier = new QSocketNotifier(m_inotify, QSocketNotifier::Read, this);
            connect(notifier, &QSocketNotifier::activated, this, &Session::storeEvents);
        }
        m_missing.setInterval(missingPoll * 1000);
        connect(&m_missing, &QTimer::timeout, this, &Session::watchStore);
        watchStore();
    }

    bool start()
    {
        if (!presenting())
            return false;

        m_session.connect(screenSaver, QStringLiteral("/ScreenSaver"), screenSaver, QStringLiteral("ActiveChanged"), this,
                          SLOT(lockChanged(QDBusMessage)));
        locked(screenLocked());

        m_tick.setTimerType(Qt::VeryCoarseTimer);
        m_tick.setInterval(check * 1000);
        connect(&m_tick, &QTimer::timeout, this, &Session::tick);
        m_tick.start();
        return true;
    }

private Q_SLOTS:
    void lockChanged(const QDBusMessage &message)
    {
        if (!message.arguments().isEmpty())
            locked(truthy(message.arguments().constFirst()));
    }

private:
    void watchStore()
    {
        if (m_inotify < 0)
            return;
        constexpr uint32_t mask = IN_MODIFY | IN_ATTRIB | IN_CLOSE_WRITE | IN_MOVED_FROM | IN_MOVED_TO | IN_CREATE
            | IN_DELETE | IN_DELETE_SELF | IN_MOVE_SELF | IN_ONLYDIR;
        m_watch = inotify_add_watch(m_inotify, QFile::encodeName(storeDir).constData(), mask);
        if (m_watch < 0)
            m_missing.start();
        else
            m_missing.stop();
    }

    void storeEvents()
    {
        alignas(inotify_event) char buffer[4096];
        for (;;) {
            const ssize_t n = read(m_inotify, buffer, sizeof buffer);
            if (n <= 0)
                return;
            for (ssize_t i = 0; i < n;) {
                const auto *event = reinterpret_cast<const inotify_event *>(buffer + i);
                i += sizeof(inotify_event) + event->len;
                if (event->wd != m_watch)
                    continue;
                if (event->mask & IN_MOVE_SELF) {
                    // The watch would follow the folder to its new name; the
                    // store is only ever read at its own path.
                    inotify_rm_watch(m_inotify, m_watch);
                } else if (event->mask & IN_IGNORED) {
                    m_watch = -1;
                    m_missing.start();
                } else if (event->len > 0 && QFile::decodeName(event->name) == storeName) {
                    m_values = store();
                    presenting();
                }
            }
        }
    }

    bool presenting()
    {
        const QString want = m_values.value(QStringLiteral("presenting"));
        if (want != QLatin1String("on") && want != QLatin1String("off"))
            return true;
        bool first = true;
        QFile applied(m_applied);
        if (applied.open(QIODevice::ReadOnly)) {
            if (pyStrip(QString::fromUtf8(applied.readAll())) == want)
                return true;
            first = false;
        }
        // The first time, whatever the person already chose on the
        // Notifications page stays: only later changes to the store move it.
        if (!first) {
            const QString value = want == QLatin1String("on") ? QStringLiteral("true") : QStringLiteral("false");
            for (const QString &key : {QStringLiteral("WhenScreenSharing"), QStringLiteral("WhenScreensMirrored")}) {
                const auto error = run({QStringLiteral("kwriteconfig6"), QStringLiteral("--file"), QStringLiteral("plasmanotifyrc"),
                                        QStringLiteral("--group"), QStringLiteral("DoNotDisturb"), QStringLiteral("--key"), key,
                                        QStringLiteral("--type"), QStringLiteral("bool"), QStringLiteral("--notify"), value},
                                       10);
                if (error) {
                    log(QStringLiteral("could not set presenting mode: ") + *error);
                    return true;
                }
            }
            log(QStringLiteral("presenting mode ") + want);
        }
        QDir().mkpath(m_stateDir);
        const QString temp = m_applied + QStringLiteral(".new");
        const QByteArray tempName = QFile::encodeName(temp);
        const QByteArray content = want.toUtf8() + '\n';
        const int fd = ::open(tempName.constData(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0666);
        if (fd < 0 || ::write(fd, content.constData(), content.size()) != content.size() || ::close(fd) != 0
            || ::rename(tempName.constData(), QFile::encodeName(m_applied).constData()) != 0) {
            std::fprintf(stderr, "%s\n", pyOSError(errno, temp).toUtf8().constData());
            return false;
        }
        return true;
    }

    bool screenLocked()
    {
        const QDBusMessage call = QDBusMessage::createMethodCall(screenSaver, QStringLiteral("/ScreenSaver"), screenSaver,
                                                                 QStringLiteral("GetActive"));
        const QDBusMessage reply = m_session.call(call, QDBus::Block, 3000);
        if (reply.type() != QDBusMessage::ReplyMessage || reply.signature() != QLatin1String("b"))
            return false;
        return reply.arguments().constFirst().toBool();
    }

    void locked(bool isLocked)
    {
        if (isLocked && !m_lockedSince) {
            m_lockedSince = sinceStart();
            m_nextTry = 0;
        } else if (!isLocked) {
            m_lockedSince.reset();
        }
    }

    std::optional<QVariant> upowerGet(const QString &path, const QString &interface, const QString &property)
    {
        QDBusMessage call = QDBusMessage::createMethodCall(upower, path, QStringLiteral("org.freedesktop.DBus.Properties"),
                                                           QStringLiteral("Get"));
        call << interface << property;
        const QDBusMessage reply = m_system.call(call, QDBus::Block, 3000);
        if (reply.type() != QDBusMessage::ReplyMessage || reply.signature() != QLatin1String("v"))
            return std::nullopt;
        return reply.arguments().constFirst().value<QDBusVariant>().variant();
    }

    bool batteryLow()
    {
        const auto onBattery = upowerGet(QStringLiteral("/org/freedesktop/UPower"), upower, QStringLiteral("OnBattery"));
        if (!onBattery)
            return false;
        if (!truthy(*onBattery))
            return false;
        const auto percent = upowerGet(QStringLiteral("/org/freedesktop/UPower/devices/DisplayDevice"),
                                       upower + QStringLiteral(".Device"), QStringLiteral("Percentage"));
        if (!percent)
            return false;
        bool ok = false;
        const double value = percent->toDouble(&ok);
        return ok && value < lowBattery;
    }

    void tick()
    {
        const double hours = pyInt(m_values.value(QStringLiteral("restart_locked_hours"))).value_or(0);
        if (hours <= 0 || !m_lockedSince)
            return;
        const double now = sinceStart();
        if (now - *m_lockedSince < hours * 3600 || now < m_nextTry)
            return;
        if (batteryLow())
            return;
        // Still locked right now, not just as last heard.
        if (!screenLocked()) {
            m_lockedSince.reset();
            return;
        }
        m_nextTry = now + retry;
        log(QStringLiteral("locked for %1 hours: restarting, once every app has closed").arg(static_cast<qint64>(hours)));
        m_session.send(QDBusMessage::createMethodCall(QStringLiteral("org.kde.Shutdown"), QStringLiteral("/Shutdown"),
                                                      QStringLiteral("org.kde.Shutdown"), QStringLiteral("logoutAndReboot")));
        if (m_values.value(QStringLiteral("restart_locked_force")) == QLatin1String("on"))
            QTimer::singleShot(grace * 1000, Qt::VeryCoarseTimer, this, &Session::force);
    }

    // Still here after the grace period: Plasma's restart was held up by an
    // app, or refused.
    void force()
    {
        if (m_values.value(QStringLiteral("restart_locked_force")) != QLatin1String("on") || !m_lockedSince)
            return;
        if (batteryLow() || !screenLocked())
            return;
        log(QStringLiteral("an app kept the restart from happening: restarting anyway"));
        if (const auto error = run({QStringLiteral("systemctl"), QStringLiteral("reboot"), QStringLiteral("--check-inhibitors=no")}, 30))
            log(QStringLiteral("could not restart: ") + *error);
    }

    QDBusConnection m_session;
    QDBusConnection m_system;
    const QString m_stateDir;
    const QString m_applied;
    QHash<QString, QString> m_values;
    std::optional<double> m_lockedSince;
    double m_nextTry = 0;
    int m_inotify = -1;
    int m_watch = -1;
    QTimer m_missing;
    QTimer m_tick;
};

}

int main(int argc, char **argv)
{
    if (argc > 1) {
        std::fputs("usage: wildos-advanced-session\n", stderr);
        return 2;
    }
    QCoreApplication app(argc, argv);

    const QDBusConnection session = QDBusConnection::sessionBus();
    if (!session.isConnected()) {
        std::fprintf(stderr, "could not reach the session bus: %s\n", session.lastError().message().toUtf8().constData());
        return 1;
    }
    const QDBusConnection system = QDBusConnection::systemBus();
    if (!system.isConnected()) {
        std::fprintf(stderr, "could not reach the system bus: %s\n", system.lastError().message().toUtf8().constData());
        return 1;
    }

    Session helper(session, system);
    if (!helper.start())
        return 1;
    return app.exec();
}

#include "main.moc"
