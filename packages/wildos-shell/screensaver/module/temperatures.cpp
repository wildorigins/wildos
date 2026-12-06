#include "temperatures.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLibrary>

namespace
{
QByteArray firstLine(const QString &file)
{
    QFile in(file);
    if (!in.open(QIODevice::ReadOnly)) {
        return {};
    }
    return in.readLine(256).trimmed();
}

// hwmon gives thousandths of a degree.
double degrees(const QString &file)
{
    bool ok = false;
    const double value = firstLine(file).toDouble(&ok);
    return ok ? value / 1000.0 : -1;
}
}

Temperatures::Temperatures(QObject *parent)
    : QObject(parent)
{
    // A temperature on a screen saver needs no more than this, and the
    // coarse timer wakes along with others.
    m_timer.setInterval(2000);
    m_timer.setTimerType(Qt::VeryCoarseTimer);
    connect(&m_timer, &QTimer::timeout, this, &Temperatures::read);
}

Temperatures::~Temperatures()
{
    closeNvidia();
}

void Temperatures::setActive(bool active)
{
    if (active == m_timer.isActive()) {
        return;
    }
    if (active) {
        if (!m_found) {
            find();
        }
        openNvidia();
        m_tick = 0;
        read();
        m_timer.start();
    } else {
        m_timer.stop();
        closeNvidia();
    }
    Q_EMIT activeChanged();
}

// Intel's coretemp (the "Package id 0" sensor), AMD's k10temp or zenpower
// (temp1), and the graphics driver's own hwmon where it has one.
void Temperatures::find()
{
    m_found = true;
    const QDir hwmon(QStringLiteral("/sys/class/hwmon"));
    const QStringList entries = hwmon.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QString &entry : entries) {
        const QString dir = hwmon.filePath(entry);
        const QByteArray name = firstLine(dir + QStringLiteral("/name"));
        if (m_cpuFile.isEmpty() && (name == "coretemp" || name == "k10temp" || name == "zenpower")) {
            QString sensor = QStringLiteral("temp1");
            const QStringList labels = QDir(dir).entryList({QStringLiteral("temp*_label")}, QDir::Files, QDir::Name);
            for (const QString &label : labels) {
                if (firstLine(dir + QLatin1Char('/') + label).startsWith("Package id")) {
                    sensor = label.left(label.indexOf(QLatin1Char('_')));
                    break;
                }
            }
            if (QFileInfo::exists(dir + QLatin1Char('/') + sensor + QStringLiteral("_input"))) {
                m_cpuFile = dir + QLatin1Char('/') + sensor + QStringLiteral("_input");
            }
        } else if (m_gpuFile.isEmpty() && (name == "amdgpu" || name == "nouveau" || name == "radeon" || name == "xe")
                   && QFileInfo::exists(dir + QStringLiteral("/temp1_input"))) {
            m_gpuFile = dir + QStringLiteral("/temp1_input");
        }
    }
}

// NVIDIA's driver has no hwmon; its management library comes with the
// driver however it was packaged.
void Temperatures::openNvidia()
{
    if (!m_gpuFile.isEmpty() || m_nvml || !QFileInfo::exists(QStringLiteral("/proc/driver/nvidia/version"))) {
        return;
    }
    m_nvml = new QLibrary(QStringLiteral("nvidia-ml"), 1);
    using Init = int (*)();
    using Handle = int (*)(unsigned int, void **);
    auto init = reinterpret_cast<Init>(m_nvml->resolve("nvmlInit_v2"));
    auto handle = reinterpret_cast<Handle>(m_nvml->resolve("nvmlDeviceGetHandleByIndex_v2"));
    m_nvmlTemperature = reinterpret_cast<int (*)(void *, int, unsigned int *)>(m_nvml->resolve("nvmlDeviceGetTemperature"));
    m_nvmlShutdown = reinterpret_cast<int (*)()>(m_nvml->resolve("nvmlShutdown"));
    if (!init || !handle || !m_nvmlTemperature || !m_nvmlShutdown || init() != 0) {
        delete m_nvml;
        m_nvml = nullptr;
        return;
    }
    if (handle(0, &m_nvmlDevice) != 0) {
        m_nvmlDevice = nullptr;
    }
}

void Temperatures::closeNvidia()
{
    if (!m_nvml) {
        return;
    }
    m_nvmlShutdown();
    m_nvml->unload();
    delete m_nvml;
    m_nvml = nullptr;
    m_nvmlDevice = nullptr;
}

void Temperatures::read()
{
    const double cpu = m_cpuFile.isEmpty() ? -1 : degrees(m_cpuFile);
    double gpu = m_gpuFile.isEmpty() ? -1 : degrees(m_gpuFile);
    if (m_nvmlDevice) {
        unsigned int value = 0;
        gpu = m_nvmlTemperature(m_nvmlDevice, 0, &value) == 0 ? double(value) : -1;
    }
    if (cpu != m_cpu || gpu != m_gpu) {
        m_cpu = cpu;
        m_gpu = gpu;
        Q_EMIT changed();
    }
    // The liquid changes slowly and its reading crosses to another process.
    if (m_tick++ % 3 == 0) {
        readLiquid();
    }
}

void Temperatures::readLiquid()
{
    const QDBusMessage call = QDBusMessage::createMethodCall(QStringLiteral("io.wildos.Cooler"), QStringLiteral("/io/wildos/Cooler"),
                                                             QStringLiteral("io.wildos.Cooler1"), QStringLiteral("Readings"));
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(call, 1000), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this](QDBusPendingCallWatcher *watcher) {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        const QVariantMap readings = reply.isValid() ? reply.value() : QVariantMap();
        const double liquid = readings.contains(QStringLiteral("liquid")) ? readings.value(QStringLiteral("liquid")).toDouble() : -1;
        if (liquid != m_liquid) {
            m_liquid = liquid;
            Q_EMIT changed();
        }
    });
}
