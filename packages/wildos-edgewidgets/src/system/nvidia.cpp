#include "nvidia.h"

#include <QLibrary>

namespace
{
// From nvml.h.
struct Utilization {
    unsigned int gpu;
    unsigned int memory;
};
struct MemoryInfo {
    unsigned long long total;
    unsigned long long free;
    unsigned long long used;
};
constexpr int success = 0;
constexpr unsigned int temperatureGpu = 0;
}

NvidiaCard::NvidiaCard(bool sleeps)
    : m_sleeps(sleeps)
{
}

NvidiaCard::~NvidiaCard()
{
    close();
}

bool NvidiaCard::open()
{
    if (m_library) {
        return true;
    }
    // A PC whose library refused once (no card, a driver mismatch after an
    // update) is not asked again until the widgets start afresh.
    if (m_failed) {
        return false;
    }
    auto *library = new QLibrary(QStringLiteral("nvidia-ml"), 1);
    const auto init = reinterpret_cast<int (*)()>(library->resolve("nvmlInit_v2"));
    const auto handle = reinterpret_cast<int (*)(unsigned int, void **)>(library->resolve("nvmlDeviceGetHandleByIndex_v2"));
    m_shutdown = reinterpret_cast<int (*)()>(library->resolve("nvmlShutdown"));
    m_utilization = reinterpret_cast<int (*)(void *, void *)>(library->resolve("nvmlDeviceGetUtilizationRates"));
    m_memory = reinterpret_cast<int (*)(void *, void *)>(library->resolve("nvmlDeviceGetMemoryInfo"));
    m_temperature = reinterpret_cast<int (*)(void *, unsigned int, unsigned int *)>(library->resolve("nvmlDeviceGetTemperature"));
    if (!init || !handle || !m_shutdown || !m_utilization || init() != success) {
        library->unload();
        delete library;
        m_failed = true;
        return false;
    }
    m_library = library;
    if (handle(0, &m_device) != success) {
        close();
        m_failed = true;
        return false;
    }
    return true;
}

void NvidiaCard::close()
{
    if (!m_library) {
        return;
    }
    m_shutdown();
    m_library->unload();
    delete m_library;
    m_library = nullptr;
    m_device = nullptr;
}

void NvidiaCard::read()
{
    if (!open()) {
        Q_EMIT reading(-1, -1, 0, 0);
        return;
    }
    double usage = -1;
    double temperature = -1;
    qint64 used = 0;
    qint64 total = 0;
    Utilization use{};
    if (m_utilization(m_device, &use) == success) {
        usage = qMin(100u, use.gpu);
    }
    unsigned int degrees = 0;
    // 0 degrees is a card passed through without its sensor (WSL, some
    // virtual machines), never a working one.
    if (m_temperature && m_temperature(m_device, temperatureGpu, &degrees) == success && degrees > 0) {
        temperature = degrees;
    }
    MemoryInfo memory{};
    if (m_memory && m_memory(m_device, &memory) == success) {
        used = qint64(memory.used);
        total = qint64(memory.total);
    }
    if (m_sleeps) {
        close();
    }
    Q_EMIT reading(usage, temperature, used, total);
}
