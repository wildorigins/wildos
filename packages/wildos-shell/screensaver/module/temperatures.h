#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QTimer>

class QLibrary;

// The Hive saver's readings: the processor's and graphics card's
// temperatures from the kernel's sensors (hwmon), or for NVIDIA cards from
// the driver's NVML library, and the liquid's from Cooler's service when a
// liquid cooler is connected. Found the same way as Cooler finds them.
// Nothing is read while it is not active.
class Temperatures : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool active READ active WRITE setActive NOTIFY activeChanged)
    // Degrees Celsius, negative where this PC has no such sensor.
    Q_PROPERTY(double cpu READ cpu NOTIFY changed)
    Q_PROPERTY(double gpu READ gpu NOTIFY changed)
    Q_PROPERTY(double liquid READ liquid NOTIFY changed)

public:
    explicit Temperatures(QObject *parent = nullptr);
    ~Temperatures() override;

    bool active() const { return m_timer.isActive(); }
    void setActive(bool active);
    double cpu() const { return m_cpu; }
    double gpu() const { return m_gpu; }
    double liquid() const { return m_liquid; }

Q_SIGNALS:
    void activeChanged();
    void changed();

private:
    void find();
    void read();
    void readLiquid();
    void openNvidia();
    void closeNvidia();

    QTimer m_timer;
    bool m_found = false;
    QString m_cpuFile;
    QString m_gpuFile;
    QLibrary *m_nvml = nullptr;
    void *m_nvmlDevice = nullptr;
    int (*m_nvmlTemperature)(void *, int, unsigned int *) = nullptr;
    int (*m_nvmlShutdown)() = nullptr;
    int m_tick = 0;
    double m_cpu = -1;
    double m_gpu = -1;
    double m_liquid = -1;
};
