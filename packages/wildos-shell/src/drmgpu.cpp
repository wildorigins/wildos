#include "drmgpu.h"
#include "nvidiagpu.h"

#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QTimer>

#include <algorithm>

namespace
{
QByteArray readSmall(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.read(16384) : QByteArray();
}

// The card the desktop is drawn on: the boot display's, else the first.
QString findCard(QString *pdev)
{
    const QDir drm(QStringLiteral("/sys/class/drm"));
    QString first;
    for (const QString &name : drm.entryList({QStringLiteral("card*")}, QDir::Dirs | QDir::System, QDir::Name)) {
        if (name.contains(QLatin1Char('-'))) {
            continue; // a connector, such as card0-eDP-1
        }
        const QString device = drm.filePath(name + QStringLiteral("/device"));
        const QString bus = QFileInfo(device).canonicalFilePath().section(QLatin1Char('/'), -1);
        if (first.isEmpty()) {
            first = name;
            *pdev = bus;
        }
        if (readSmall(device + QStringLiteral("/boot_vga")).trimmed() == "1") {
            *pdev = bus;
            return drm.filePath(name);
        }
    }
    return first.isEmpty() ? QString() : drm.filePath(first);
}
}

class DrmReader : public QObject
{
    Q_OBJECT

public:
    void open()
    {
        m_card = findCard(&m_pdev);
        m_timer = new QTimer(this);
        m_timer->setInterval(1000);
        connect(m_timer, &QTimer::timeout, this, &DrmReader::read);
        m_timer->start();
        read();
    }

    void close()
    {
        delete m_timer;
        m_timer = nullptr;
        m_previous.clear();
    }

Q_SIGNALS:
    void reading(bool available, double percent, double speed, const QList<QPair<quint32, double>> &apps);

private:
    struct Client {
        quint32 pid = 0;
        // Busy nanoseconds per engine class, and how many engines it has.
        QHash<QByteArray, qint64> busy;
        QHash<QByteArray, int> capacity;
    };

    void read()
    {
        const qint64 now = m_clock.isValid() ? m_clock.nsecsElapsed() : 0;
        if (!m_clock.isValid()) {
            m_clock.start();
        }
        QHash<QByteArray, Client> clients;
        bool engines = false;
        const QDir proc(QStringLiteral("/proc"));
        for (const QString &pid : proc.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
            bool numeric = false;
            const quint32 id = pid.toUInt(&numeric);
            if (!numeric) {
                continue;
            }
            const QString fdDir = QStringLiteral("/proc/%1/fd").arg(pid);
            const QStringList fds = QDir(fdDir).entryList(QDir::Files | QDir::System | QDir::NoDotAndDotDot);
            for (const QString &fd : fds) {
                if (!QFileInfo(fdDir + QLatin1Char('/') + fd).symLinkTarget().startsWith(QLatin1String("/dev/dri/"))) {
                    continue;
                }
                parse(readSmall(QStringLiteral("/proc/%1/fdinfo/%2").arg(pid, fd)), id, &clients, &engines);
            }
        }

        const double elapsed = double(now - m_previousAt);
        QHash<QByteArray, double> perEngine;
        QHash<quint32, double> perPid;
        if (m_previousAt > 0 && elapsed > 0) {
            for (auto it = clients.cbegin(); it != clients.cend(); ++it) {
                const auto before = m_previous.constFind(it.key());
                if (before == m_previous.cend()) {
                    continue;
                }
                double clientMost = 0;
                for (auto engine = it->busy.cbegin(); engine != it->busy.cend(); ++engine) {
                    const qint64 delta = engine.value() - before->busy.value(engine.key(), engine.value());
                    if (delta <= 0) {
                        continue;
                    }
                    const double share = delta / (elapsed * std::max(1, it->capacity.value(engine.key(), 1)));
                    perEngine[engine.key()] += share;
                    clientMost = std::max(clientMost, share);
                }
                perPid[it->pid] += clientMost;
            }
        }
        // The card is as busy as its busiest kind of engine.
        double percent = 0;
        for (const double share : std::as_const(perEngine)) {
            percent = std::max(percent, share);
        }
        QList<QPair<quint32, double>> apps;
        for (auto it = perPid.cbegin(); it != perPid.cend(); ++it) {
            apps.append({it.key(), std::min(100.0, it.value() * 100)});
        }

        const bool ready = engines && m_previousAt > 0;
        m_previous = clients;
        m_previousAt = now;
        Q_EMIT reading(ready, std::min(100.0, percent * 100), speed(), apps);
    }

    void parse(const QByteArray &info, quint32 pid, QHash<QByteArray, Client> *clients, bool *engines)
    {
        QByteArray pdev;
        QByteArray clientId;
        Client client;
        client.pid = pid;
        for (const QByteArray &line : info.split('\n')) {
            const int colon = line.indexOf(':');
            if (colon < 0) {
                continue;
            }
            const QByteArray key = line.left(colon);
            const QByteArray value = line.mid(colon + 1).trimmed();
            if (key == "drm-pdev") {
                pdev = value;
            } else if (key == "drm-client-id") {
                clientId = value;
            } else if (key.startsWith("drm-engine-capacity-")) {
                client.capacity.insert(key.mid(20), value.toInt());
            } else if (key.startsWith("drm-engine-") && value.endsWith(" ns")) {
                client.busy.insert(key.mid(11), value.chopped(3).trimmed().toLongLong());
            }
        }
        if (clientId.isEmpty() || client.busy.isEmpty() || (!m_pdev.isEmpty() && pdev != m_pdev.toUtf8())) {
            return;
        }
        *engines = true;
        // One client can be open in several processes; the first holds it.
        if (!clients->contains(clientId)) {
            clients->insert(clientId, client);
        }
    }

    double speed() const
    {
        // i915 names it here; Xe under its first tile.
        for (const QString &file : {QStringLiteral("/gt_act_freq_mhz"), QStringLiteral("/device/tile0/gt0/freq0/act_freq")}) {
            bool ok = false;
            const double mhz = readSmall(m_card + file).trimmed().toDouble(&ok);
            if (ok && mhz > 0) {
                return mhz;
            }
        }
        return 0;
    }

    QString m_card;
    QString m_pdev;
    QTimer *m_timer = nullptr;
    QElapsedTimer m_clock;
    qint64 m_previousAt = 0;
    QHash<QByteArray, Client> m_previous;
};

DrmGpu::DrmGpu(QObject *parent)
    : QObject(parent)
{
}

DrmGpu::~DrmGpu()
{
    stop();
}

void DrmGpu::setLive(bool live)
{
    if (m_live == live) {
        return;
    }
    m_live = live;
    live ? start() : stop();
    Q_EMIT liveChanged();
}

void DrmGpu::setWatchApps(bool watch)
{
    if (m_watchApps == watch) {
        return;
    }
    m_watchApps = watch;
    if (!watch) {
        m_leader.clear();
        m_appsCounted = false;
        Q_EMIT appsChanged();
    }
    Q_EMIT watchAppsChanged();
}

void DrmGpu::start()
{
    if (m_thread) {
        return;
    }
    m_thread = new QThread(this);
    m_thread->setObjectName(QStringLiteral("Graphics readings"));
    m_reader = new DrmReader;
    m_reader->moveToThread(m_thread);
    connect(m_thread, &QThread::finished, m_reader, &QObject::deleteLater);
    connect(m_reader, &DrmReader::reading, this, &DrmGpu::reading);
    m_thread->start(QThread::LowPriority);
    QMetaObject::invokeMethod(m_reader, &DrmReader::open, Qt::QueuedConnection);
}

void DrmGpu::stop()
{
    if (!m_thread) {
        return;
    }
    QMetaObject::invokeMethod(m_reader, &DrmReader::close, Qt::BlockingQueuedConnection);
    m_thread->quit();
    m_thread->wait();
    delete m_thread;
    m_thread = nullptr;
    m_reader = nullptr;
}

void DrmGpu::reading(bool available, double percent, double speed, const QList<QPair<quint32, double>> &apps)
{
    m_available = available;
    m_checked = true;
    m_percent = percent;
    m_speed = speed;
    Q_EMIT readingChanged();

    if (!m_watchApps || !available) {
        return;
    }
    // A browser draws from several processes; they add up under its name.
    QHash<QString, double> shares;
    for (const auto &[pid, share] : apps) {
        const QString name = NvidiaGpu::appName(pid);
        if (!name.isEmpty()) {
            shares[name] += share;
        }
    }
    QVariantMap best;
    for (auto it = shares.cbegin(); it != shares.cend(); ++it) {
        if (it.value() >= 1 && (best.isEmpty() || it.value() > best.value(QStringLiteral("value")).toDouble())) {
            best = {{QStringLiteral("name"), it.key()}, {QStringLiteral("value"), std::min(100.0, it.value())}};
        }
    }
    m_leader = best;
    m_appsCounted = true;
    Q_EMIT appsChanged();
}

#include "drmgpu.moc"
