#include "graphics.h"
#include "nvidia.h"
#include "sysfiles.h"

#include <QDir>
#include <QFileInfo>
#include <QRegularExpression>
#include <QThread>

namespace
{
// A sleeping card is checked on less often: each check through NVML wakes
// the driver, if not the card.
constexpr int sleepingCardEverySeconds = 5;

bool isDisplay(const QString &device)
{
    return SysFiles::firstLine(device + QStringLiteral("/class")).startsWith("0x03");
}
}

Graphics *Graphics::instance()
{
    static Graphics *self = new Graphics;
    return self;
}

Graphics *Graphics::create(QQmlEngine *, QJSEngine *engine)
{
    Graphics *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

Graphics::Graphics(QObject *parent)
    : SystemReading(parent)
{
    find();
}

void Graphics::find()
{
    if (QFileInfo::exists(QStringLiteral("/proc/driver/nvidia/version"))) {
        const QDir pci(QStringLiteral("/sys/bus/pci/devices"));
        const QStringList devices = pci.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
        int displays = 0;
        for (const QString &entry : devices) {
            const QString device = pci.filePath(entry);
            if (!isDisplay(device)) {
                continue;
            }
            ++displays;
            if (m_nvidiaDevice.isEmpty() && SysFiles::firstLine(device + QStringLiteral("/vendor")) == "0x10de"
                && QFileInfo(device + QStringLiteral("/driver")).symLinkTarget().endsWith(QLatin1String("/nvidia"))) {
                m_nvidiaDevice = device;
            }
        }
        if (!m_nvidiaDevice.isEmpty()) {
            m_nvidia = true;
            // Runtime power management on, beside another card that drives
            // the screen: a laptop whose NVIDIA card sleeps when idle.
            m_nvidiaSleeps = displays > 1 && SysFiles::firstLine(m_nvidiaDevice + QStringLiteral("/power/control")) == "auto";
            return;
        }
    }

    const QDir drm(QStringLiteral("/sys/class/drm"));
    static const QRegularExpression cardName(QStringLiteral("^card\\d+$"));
    qint64 bestMemory = -1;
    bool bestBusy = false;
    const QStringList cards = drm.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QString &card : cards) {
        if (!cardName.match(card).hasMatch()) {
            continue;
        }
        const QString device = drm.filePath(card) + QStringLiteral("/device");
        const QString busy = device + QStringLiteral("/gpu_busy_percent");
        const bool hasBusy = QFileInfo::exists(busy);
        QString temperature;
        const QDir hwmon(device + QStringLiteral("/hwmon"));
        const QStringList sensors = hwmon.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
        for (const QString &sensor : sensors) {
            if (QFileInfo::exists(hwmon.filePath(sensor) + QStringLiteral("/temp1_input"))) {
                temperature = hwmon.filePath(sensor) + QStringLiteral("/temp1_input");
                break;
            }
        }
        if (!hasBusy && temperature.isEmpty()) {
            continue;
        }
        const qint64 memory = SysFiles::number(device + QStringLiteral("/mem_info_vram_total"), 0);
        // A card that reports its load beats one that does not; then the
        // one with more of its own memory, the add-in card beside a
        // processor's built-in graphics.
        if ((hasBusy && !bestBusy) || (hasBusy == bestBusy && memory > bestMemory)) {
            bestBusy = hasBusy;
            bestMemory = memory;
            m_busyFile = hasBusy ? busy : QString();
            m_temperatureFile = temperature;
            m_usedFile = memory > 0 ? device + QStringLiteral("/mem_info_vram_used") : QString();
            m_totalFile = memory > 0 ? device + QStringLiteral("/mem_info_vram_total") : QString();
        }
    }
}

void Graphics::start()
{
    if (!m_nvidia) {
        return;
    }
    m_thread = new QThread(this);
    m_card = new NvidiaCard(m_nvidiaSleeps);
    m_card->moveToThread(m_thread);
    connect(m_card, &NvidiaCard::reading, this, &Graphics::fromNvidia);
    m_thread->start();
    m_asking = false;
    m_wait = 0;
}

void Graphics::stop()
{
    if (!m_thread) {
        return;
    }
    m_thread->quit();
    m_thread->wait();
    delete m_card;
    m_card = nullptr;
    delete m_thread;
    m_thread = nullptr;
}

void Graphics::read()
{
    if (m_nvidia) {
        if (m_nvidiaSleeps && SysFiles::firstLine(m_nvidiaDevice + QStringLiteral("/power/runtime_status")) != "active") {
            m_wait = 0;
            if (!m_asleep || m_usage != 0) {
                m_asleep = true;
                m_usage = 0;
                m_temperature = -1;
                Q_EMIT changed();
            }
            return;
        }
        if (m_nvidiaSleeps && m_wait-- > 0) {
            return;
        }
        m_wait = m_nvidiaSleeps ? sleepingCardEverySeconds - 1 : 0;
        // A reply still on its way (the driver waking the card) is waited
        // for rather than queued behind.
        if (!m_asking && m_card) {
            m_asking = true;
            QMetaObject::invokeMethod(m_card, &NvidiaCard::read, Qt::QueuedConnection);
        }
        return;
    }

    m_usage = m_busyFile.isEmpty() ? -1 : double(SysFiles::number(m_busyFile, -1));
    m_temperature = m_temperatureFile.isEmpty() ? -1 : SysFiles::degrees(m_temperatureFile);
    m_memoryUsed = m_usedFile.isEmpty() ? 0 : SysFiles::number(m_usedFile, 0);
    m_memoryTotal = m_totalFile.isEmpty() ? 0 : SysFiles::number(m_totalFile, 0);
    Q_EMIT changed();
}

void Graphics::fromNvidia(double usage, double temperature, qint64 used, qint64 total)
{
    m_asking = false;
    if (!active()) {
        return;
    }
    m_asleep = false;
    m_usage = usage;
    m_temperature = temperature;
    m_memoryUsed = used;
    m_memoryTotal = total;
    Q_EMIT changed();
}
