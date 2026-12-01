#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QThread>
#include <QVariantMap>

class NvidiaReader;

// An NVIDIA card's use, temperature and core speed, and which app uses it
// most, read from the driver's management library (NVML, libnvidia-ml.so.1)
// for the top bar. ksystemstats and libksysguard get these figures by
// running nvidia-smi, which NVIDIA's own repository leaves out; the library
// comes with the driver however it was installed.
//
// The library is opened only while `live` is on and let go when it goes
// off, so a hidden bar holds nothing. Every call into it runs on a thread
// of its own: the first one can wait on the driver waking the card.
class NvidiaGpu : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool live READ live WRITE setLive NOTIFY liveChanged)
    // Also count which app uses the card most (the reading panel's row).
    Q_PROPERTY(bool watchApps READ watchApps WRITE setWatchApps NOTIFY watchAppsChanged)
    // The library opened and found a card. False until the first reading.
    Q_PROPERTY(bool available READ available NOTIFY readingChanged)
    // Answered either way: the library opened or could not.
    Q_PROPERTY(bool checked READ checked NOTIFY readingChanged)
    Q_PROPERTY(double percent READ percent NOTIFY readingChanged)
    // Degrees, NaN when the card does not say.
    Q_PROPERTY(double temperature READ temperature NOTIFY readingChanged)
    // MHz, 0 when the card does not say.
    Q_PROPERTY(double speed READ speed NOTIFY readingChanged)
    // { name, value } for the app with the largest share, or empty.
    Q_PROPERTY(QVariantMap leader READ leader NOTIFY appsChanged)
    // At least one round of the apps has been counted.
    Q_PROPERTY(bool appsCounted READ appsCounted NOTIFY appsChanged)
    // The driver gives per-app figures for this card.
    Q_PROPERTY(bool appsSupported READ appsSupported NOTIFY appsChanged)

public:
    explicit NvidiaGpu(QObject *parent = nullptr);
    ~NvidiaGpu() override;

    bool live() const { return m_live; }
    void setLive(bool live);
    bool watchApps() const { return m_watchApps; }
    void setWatchApps(bool watch);
    bool available() const { return m_available; }
    bool checked() const { return m_checked; }
    double percent() const { return m_percent; }
    double temperature() const { return m_temperature; }
    double speed() const { return m_speed; }
    QVariantMap leader() const { return m_leader; }
    bool appsCounted() const { return m_appsCounted; }
    bool appsSupported() const { return m_appsSupported; }

    // The app a process belongs to, from the systemd unit Plasma starts each
    // app in ("app-org.kde.dolphin@1a2b.service",
    // "app-flatpak-com.brave.Browser-1234.scope"): its launcher's id, or
    // empty for anything not started as an app. Public for the tests.
    static QString appIdFromCgroup(const QByteArray &cgroup);
    // The launcher's name for the app a process belongs to, or empty.
    // Shared with DrmGpu; call from the GUI thread.
    static QString appName(quint32 pid);

Q_SIGNALS:
    void liveChanged();
    void watchAppsChanged();
    void readingChanged();
    void appsChanged();

private:
    void start();
    void stop();
    void reading(bool available, double percent, double temperature, double speed);
    void apps(bool supported, const QList<QPair<quint32, quint32>> &samples);

    bool m_live = false;
    bool m_watchApps = false;
    bool m_available = false;
    bool m_checked = false;
    double m_percent = 0;
    double m_temperature = qQNaN();
    double m_speed = 0;
    QVariantMap m_leader;
    bool m_appsCounted = false;
    bool m_appsSupported = true;

    QThread *m_thread = nullptr;
    NvidiaReader *m_reader = nullptr;
};
