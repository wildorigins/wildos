#pragma once

#include <QHash>
#include <QString>

#include <atomic>
#include <thread>

class QLibrary;

// NVIDIA's driver library (NVML, libnvidia-ml.so.1), for an NVIDIA card on
// NVIDIA's driver. ksystemstats reads such a card only by running
// nvidia-smi, which NVIDIA's own repository leaves out, and the driver
// gives the kernel no per-app figures (DRM fdinfo); the library comes with
// the driver however it was installed and has both.
//
// Opening it can wait on the driver waking the card, so that happens on a
// thread of its own; until it has, every reading is empty.
class Nvml
{
public:
    struct Reading {
        bool valid = false;
        double usage = 0;
        double temperature = 0;
        double clock = 0;
        double power = 0;
        qint64 usedVram = 0;
        qint64 totalVram = 0;
        QString name;
    };

    Nvml();
    ~Nvml();

    Reading read();
    // Each process's share of the card's cores since the last call.
    QHash<qint64, double> processes();

private:
    void open();
    void close();

    std::thread m_opener;
    std::atomic_bool m_ready = false;
    QLibrary *m_library = nullptr;
    void *m_device = nullptr;
    unsigned long long m_lastSeen = 0;
    QString m_name;

    int (*m_shutdown)() = nullptr;
    int (*m_utilization)(void *, void *) = nullptr;
    int (*m_memory)(void *, void *) = nullptr;
    int (*m_temperature)(void *, unsigned int, unsigned int *) = nullptr;
    int (*m_clock)(void *, unsigned int, unsigned int *) = nullptr;
    int (*m_power)(void *, unsigned int *) = nullptr;
    int (*m_processes)(void *, void *, unsigned int *, unsigned long long) = nullptr;
};
