#include "nvml.h"

#include <QDateTime>
#include <QLibrary>
#include <QList>

namespace
{
// From nvml.h.
struct Utilization {
    unsigned int gpu;
    unsigned int memory;
};
struct Memory {
    unsigned long long total;
    unsigned long long free;
    unsigned long long used;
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
constexpr int insufficientSize = 7;
constexpr unsigned int temperatureGpu = 0;
constexpr unsigned int clockGraphics = 0;
}

Nvml::Nvml()
{
    m_opener = std::thread([this] {
        open();
    });
}

Nvml::~Nvml()
{
    if (m_opener.joinable()) {
        m_opener.join();
    }
    close();
}

void Nvml::open()
{
    auto *library = new QLibrary(QStringLiteral("nvidia-ml"), 1);
    const auto init = reinterpret_cast<int (*)()>(library->resolve("nvmlInit_v2"));
    const auto handle = reinterpret_cast<int (*)(unsigned int, void **)>(library->resolve("nvmlDeviceGetHandleByIndex_v2"));
    const auto name = reinterpret_cast<int (*)(void *, char *, unsigned int)>(library->resolve("nvmlDeviceGetName"));
    m_shutdown = reinterpret_cast<int (*)()>(library->resolve("nvmlShutdown"));
    m_utilization = reinterpret_cast<int (*)(void *, void *)>(library->resolve("nvmlDeviceGetUtilizationRates"));
    m_memory = reinterpret_cast<int (*)(void *, void *)>(library->resolve("nvmlDeviceGetMemoryInfo"));
    m_temperature = reinterpret_cast<int (*)(void *, unsigned int, unsigned int *)>(library->resolve("nvmlDeviceGetTemperature"));
    m_clock = reinterpret_cast<int (*)(void *, unsigned int, unsigned int *)>(library->resolve("nvmlDeviceGetClockInfo"));
    m_power = reinterpret_cast<int (*)(void *, unsigned int *)>(library->resolve("nvmlDeviceGetPowerUsage"));
    m_processes = reinterpret_cast<int (*)(void *, void *, unsigned int *, unsigned long long)>(library->resolve("nvmlDeviceGetProcessUtilization"));
    if (!init || !handle || !m_shutdown || !m_utilization || init() != success) {
        library->unload();
        delete library;
        return;
    }
    m_library = library;
    if (handle(0, &m_device) != success) {
        m_device = nullptr;
        return;
    }
    char text[96] = {};
    if (name && name(m_device, text, sizeof text) == success) {
        m_name = QString::fromUtf8(text);
    }
    m_lastSeen = (QDateTime::currentMSecsSinceEpoch() - 1000) * 1000ULL;
    m_ready = true;
}

void Nvml::close()
{
    m_ready = false;
    if (!m_library) {
        return;
    }
    m_shutdown();
    m_library->unload();
    delete m_library;
    m_library = nullptr;
    m_device = nullptr;
}

Nvml::Reading Nvml::read()
{
    Reading out;
    if (!m_ready) {
        return out;
    }
    Utilization use{};
    if (m_utilization(m_device, &use) != success) {
        return out;
    }
    out.valid = true;
    out.usage = qMin(100u, use.gpu);
    out.name = m_name;
    Memory memory{};
    if (m_memory && m_memory(m_device, &memory) == success) {
        out.usedVram = qint64(memory.used);
        out.totalVram = qint64(memory.total);
    }
    unsigned int value = 0;
    // 0 degrees is a card passed through without its sensor, never a
    // working one; 0 reads as unknown either way.
    if (m_temperature && m_temperature(m_device, temperatureGpu, &value) == success) {
        out.temperature = value;
    }
    value = 0;
    if (m_clock && m_clock(m_device, clockGraphics, &value) == success) {
        out.clock = value;
    }
    value = 0;
    if (m_power && m_power(m_device, &value) == success) {
        out.power = value / 1000.0;
    }
    return out;
}

QHash<qint64, double> Nvml::processes()
{
    QHash<qint64, double> out;
    if (!m_ready || !m_processes) {
        return out;
    }
    unsigned int count = 0;
    if (m_processes(m_device, nullptr, &count, m_lastSeen) != insufficientSize || count == 0) {
        return out;
    }
    QList<ProcessSample> samples(count);
    if (m_processes(m_device, samples.data(), &count, m_lastSeen) != success) {
        return out;
    }
    QHash<qint64, unsigned long long> when;
    for (unsigned int i = 0; i < count && i < unsigned(samples.size()); ++i) {
        const ProcessSample &s = samples.at(i);
        m_lastSeen = qMax(m_lastSeen, s.timeStamp);
        if (s.smUtil > 0 && (!when.contains(s.pid) || when.value(s.pid) < s.timeStamp)) {
            when.insert(s.pid, s.timeStamp);
            out.insert(s.pid, qMin(100u, s.smUtil));
        }
    }
    return out;
}
