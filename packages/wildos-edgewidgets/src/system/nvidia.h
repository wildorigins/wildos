#pragma once

#include <QObject>

class QLibrary;

// An NVIDIA card on NVIDIA's own driver, read through the driver's library
// (NVML, libnvidia-ml.so.1), as Cooler and Task Manager read it. The
// library is opened with dlopen, so a PC without it loses nothing but
// this reading. It lives on a thread of its own: opening the library can
// wait while the driver wakes the card.
//
// A card that sleeps when idle (a laptop's second graphics card) is opened
// for each reading and let go straight after, since keeping the library
// open keeps the card awake.
class NvidiaCard : public QObject
{
    Q_OBJECT

public:
    explicit NvidiaCard(bool sleeps);
    ~NvidiaCard() override;

public Q_SLOTS:
    void read();

Q_SIGNALS:
    // usage per cent and temperature in degrees, negative when unknown;
    // video memory in bytes, 0 when unknown.
    void reading(double usage, double temperature, qint64 usedMemory, qint64 totalMemory);

private:
    bool open();
    void close();

    bool m_sleeps = false;
    bool m_failed = false;
    QLibrary *m_library = nullptr;
    void *m_device = nullptr;
    int (*m_shutdown)() = nullptr;
    int (*m_utilization)(void *, void *) = nullptr;
    int (*m_memory)(void *, void *) = nullptr;
    int (*m_temperature)(void *, unsigned int, unsigned int *) = nullptr;
};
