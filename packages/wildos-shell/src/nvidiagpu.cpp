#include "nvidiagpu.h"

#include <QDateTime>
#include <QFile>
#include <QLibrary>
#include <QStandardPaths>
#include <QTimer>

#include <KDesktopFile>

#include <atomic>
#include <cmath>

namespace
{
// From nvml.h. The library is opened at run time rather than linked, so a
// PC without NVIDIA's driver loads the bar the same as before.
using Device = void *;
struct Utilization {
    unsigned int gpu;
    unsigned int memory;
};
struct ProcessSample {
    unsigned int pid;
    unsigned long long timeStamp;
    unsigned int smUtil;
    unsigned int memUtil;
    unsigned int encUtil;
    unsigned int decUtil;
};
constexpr int success = 0;
constexpr int notFound = 6;
constexpr int insufficientSize = 7;
constexpr unsigned int temperatureGpu = 0;
constexpr unsigned int clockGraphics = 0;
}

class NvidiaReader : public QObject
{
    Q_OBJECT

public:
    std::atomic_bool watchApps = false;

    void open()
    {
        if (!m_timer) {
            m_timer = new QTimer(this);
            m_timer->setInterval(1000);
            connect(m_timer, &QTimer::timeout, this, &NvidiaReader::read);
        }
        if (!m_library) {
            load();
        }
        if (!m_device) {
            Q_EMIT reading(false, 0, qQNaN(), 0);
            return;
        }
        m_lastSeen = (QDateTime::currentMSecsSinceEpoch() - 1000) * 1000ULL;
        read();
        m_timer->start();
    }

    void close()
    {
        if (m_timer) {
            m_timer->stop();
        }
        if (!m_library) {
            return;
        }
        if (m_shutdown) {
            m_shutdown();
        }
        m_library->unload();
        delete m_library;
        m_library = nullptr;
        m_device = nullptr;
    }

Q_SIGNALS:
    void reading(bool available, double percent, double temperature, double speed);
    void apps(bool supported, const QList<QPair<quint32, quint32>> &samples);

private:
    template<typename T>
    T resolve(const char *name)
    {
        return reinterpret_cast<T>(m_library->resolve(name));
    }

    void load()
    {
        m_library = new QLibrary(QStringLiteral("nvidia-ml"), 1);
        const auto init = resolve<int (*)()>("nvmlInit_v2");
        const auto handle = resolve<int (*)(unsigned int, Device *)>("nvmlDeviceGetHandleByIndex_v2");
        m_shutdown = resolve<int (*)()>("nvmlShutdown");
        m_utilization = resolve<int (*)(Device, Utilization *)>("nvmlDeviceGetUtilizationRates");
        m_temperature = resolve<int (*)(Device, unsigned int, unsigned int *)>("nvmlDeviceGetTemperature");
        m_clock = resolve<int (*)(Device, unsigned int, unsigned int *)>("nvmlDeviceGetClockInfo");
        m_processes = resolve<int (*)(Device, ProcessSample *, unsigned int *, unsigned long long)>("nvmlDeviceGetProcessUtilization");
        // init fails where the library is installed but the card is on the
        // open driver, or there is no NVIDIA card at all.
        if (!init || !handle || !m_shutdown || !m_utilization || init() != success) {
            m_shutdown = nullptr;
            close();
            return;
        }
        if (handle(0, &m_device) != success) {
            m_device = nullptr;
            close();
        }
    }

    void read()
    {
        if (!m_device) {
            return;
        }
        Utilization use{};
        if (m_utilization(m_device, &use) != success) {
            Q_EMIT reading(false, 0, qQNaN(), 0);
            return;
        }
        unsigned int value = 0;
        // 0 degrees is a card passed through without its sensor (WSL, some
        // virtual machines), never a working one.
        const double degrees = m_temperature && m_temperature(m_device, temperatureGpu, &value) == success && value > 0
            ? double(value) : qQNaN();
        value = 0;
        const double megahertz = m_clock && m_clock(m_device, clockGraphics, &value) == success ? double(value) : 0;
        Q_EMIT reading(true, std::min(100u, use.gpu), degrees, megahertz);
        if (watchApps) {
            readApps();
        }
    }

    // NVML keeps a few samples per process for the last second or two; each
    // call asks for those newer than the last one seen and keeps each
    // process's latest share of the card's cores.
    void readApps()
    {
        if (!m_processes) {
            Q_EMIT apps(false, {});
            return;
        }
        unsigned int count = 0;
        int result = m_processes(m_device, nullptr, &count, m_lastSeen);
        QList<QPair<quint32, quint32>> out;
        if (result == insufficientSize && count > 0) {
            QList<ProcessSample> samples(count);
            result = m_processes(m_device, samples.data(), &count, m_lastSeen);
            if (result == success) {
                QHash<quint32, ProcessSample> latest;
                for (unsigned int i = 0; i < count && i < unsigned(samples.size()); ++i) {
                    const ProcessSample &s = samples.at(i);
                    m_lastSeen = std::max(m_lastSeen, s.timeStamp);
                    if (!latest.contains(s.pid) || latest.value(s.pid).timeStamp < s.timeStamp) {
                        latest.insert(s.pid, s);
                    }
                }
                for (auto it = latest.cbegin(); it != latest.cend(); ++it) {
                    out << qMakePair(it.key(), std::min(100u, it.value().smUtil));
                }
            }
        }
        if (result == success || result == notFound || result == insufficientSize) {
            Q_EMIT apps(true, out);
        } else {
            Q_EMIT apps(false, {});
        }
    }

    QLibrary *m_library = nullptr;
    Device m_device = nullptr;
    QTimer *m_timer = nullptr;
    unsigned long long m_lastSeen = 0;
    int (*m_shutdown)() = nullptr;
    int (*m_utilization)(Device, Utilization *) = nullptr;
    int (*m_temperature)(Device, unsigned int, unsigned int *) = nullptr;
    int (*m_clock)(Device, unsigned int, unsigned int *) = nullptr;
    int (*m_processes)(Device, ProcessSample *, unsigned int *, unsigned long long) = nullptr;
};

NvidiaGpu::NvidiaGpu(QObject *parent)
    : QObject(parent)
{
}

NvidiaGpu::~NvidiaGpu()
{
    stop();
}

void NvidiaGpu::setLive(bool live)
{
    if (m_live == live) {
        return;
    }
    m_live = live;
    Q_EMIT liveChanged();
    live ? start() : stop();
}

void NvidiaGpu::setWatchApps(bool watch)
{
    if (m_watchApps == watch) {
        return;
    }
    m_watchApps = watch;
    if (m_reader) {
        m_reader->watchApps = watch;
    }
    if (!watch) {
        m_leader.clear();
        m_appsCounted = false;
        Q_EMIT appsChanged();
    }
    Q_EMIT watchAppsChanged();
}

void NvidiaGpu::start()
{
    if (m_thread) {
        return;
    }
    m_thread = new QThread(this);
    m_thread->setObjectName(QStringLiteral("NVIDIA readings"));
    m_reader = new NvidiaReader;
    m_reader->watchApps = m_watchApps;
    m_reader->moveToThread(m_thread);
    connect(m_thread, &QThread::finished, m_reader, &QObject::deleteLater);
    connect(m_reader, &NvidiaReader::reading, this, &NvidiaGpu::reading);
    connect(m_reader, &NvidiaReader::apps, this, &NvidiaGpu::apps);
    m_thread->start(QThread::LowPriority);
    QMetaObject::invokeMethod(m_reader, &NvidiaReader::open, Qt::QueuedConnection);
}

void NvidiaGpu::stop()
{
    if (!m_thread) {
        return;
    }
    QMetaObject::invokeMethod(m_reader, &NvidiaReader::close, Qt::BlockingQueuedConnection);
    m_thread->quit();
    m_thread->wait();
    delete m_thread;
    m_thread = nullptr;
    m_reader = nullptr;
    m_leader.clear();
    m_appsCounted = false;
    Q_EMIT appsChanged();
}

void NvidiaGpu::reading(bool available, double percent, double temperature, double speed)
{
    m_available = available;
    m_checked = true;
    m_percent = percent;
    m_temperature = temperature;
    m_speed = speed;
    Q_EMIT readingChanged();
}

void NvidiaGpu::apps(bool supported, const QList<QPair<quint32, quint32>> &samples)
{
    if (!m_watchApps) {
        return;
    }
    // One app can draw from several processes (a browser's GPU process and
    // its tabs): they add up under the app's name.
    QHash<QString, double> shares;
    for (const auto &[pid, share] : samples) {
        const QString name = appName(pid);
        if (!name.isEmpty()) {
            shares[name] += share;
        }
    }
    QVariantMap best;
    for (auto it = shares.cbegin(); it != shares.cend(); ++it) {
        if (best.isEmpty() || it.value() > best.value(QStringLiteral("value")).toDouble()) {
            best = {{QStringLiteral("name"), it.key()}, {QStringLiteral("value"), std::min(100.0, it.value())}};
        }
    }
    m_leader = best;
    m_appsSupported = supported;
    m_appsCounted = true;
    Q_EMIT appsChanged();
}

QString NvidiaGpu::appIdFromCgroup(const QByteArray &cgroup)
{
    // cgroup v2 has the one line "0::/path".
    QByteArray path;
    for (const QByteArray &line : cgroup.split('\n')) {
        if (line.startsWith("0::")) {
            path = line.mid(3).trimmed();
        }
    }
    QByteArray unit = path.mid(path.lastIndexOf('/') + 1);
    if (!unit.startsWith("app-")) {
        return {};
    }
    unit = unit.mid(4);
    if (unit.endsWith(".service")) {
        unit.chop(8);
        const int at = unit.indexOf('@');
        if (at >= 0) {
            unit.truncate(at);
        }
    } else if (unit.endsWith(".scope")) {
        unit.chop(6);
        const int dash = unit.lastIndexOf('-');
        if (dash <= 0) {
            return {};
        }
        unit.truncate(dash);
    } else {
        return {};
    }
    // systemd writes a dash inside a name as \x2d.
    return QString::fromUtf8(unit.replace("\\x2d", "-"));
}

// The launcher's own name, as Start and Task Manager show it. The unit
// name may start with the launcher that started it ("flatpak-"), so each
// leading part is dropped in turn until a launcher matches.
QString NvidiaGpu::appName(quint32 pid)
{
    QFile file(QStringLiteral("/proc/%1/cgroup").arg(pid));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    QString id = appIdFromCgroup(file.readAll());
    if (id.isEmpty()) {
        return {};
    }
    static QHash<QString, QString> names;
    if (const auto known = names.constFind(id); known != names.cend()) {
        return known.value();
    }
    const QString key = id;
    QString name;
    while (!id.isEmpty()) {
        const QString desktop = QStandardPaths::locate(QStandardPaths::ApplicationsLocation, id + QStringLiteral(".desktop"));
        if (!desktop.isEmpty()) {
            name = KDesktopFile(desktop).readName();
            break;
        }
        const int dash = id.indexOf(QLatin1Char('-'));
        if (dash < 0) {
            break;
        }
        id = id.mid(dash + 1);
    }
    names.insert(key, name);
    return name;
}

#include "nvidiagpu.moc"
