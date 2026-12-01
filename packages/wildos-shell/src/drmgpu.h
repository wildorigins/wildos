#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QThread>
#include <QVariantMap>

class DrmReader;

// A graphics card's use read from what its kernel driver reports for each
// program using it (the drm-engine-* lines of /proc/PID/fdinfo, as nvtop
// and intel_gpu_top read them), with the core speed from sysfs. For the
// top bar on cards ksystemstats has no sensors for: Intel's built-in
// graphics, among others. Only this account's programs can be read, which
// is where nearly all of the drawing happens (the compositor included).
//
// Read on a thread of its own once a second, only while `live` is on.
class DrmGpu : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool live READ live WRITE setLive NOTIFY liveChanged)
    Q_PROPERTY(bool watchApps READ watchApps WRITE setWatchApps NOTIFY watchAppsChanged)
    // The driver reports engine time for this card. False until the
    // second reading, as use is the difference between two.
    Q_PROPERTY(bool available READ available NOTIFY readingChanged)
    Q_PROPERTY(bool checked READ checked NOTIFY readingChanged)
    Q_PROPERTY(double percent READ percent NOTIFY readingChanged)
    // MHz, 0 when the driver does not say.
    Q_PROPERTY(double speed READ speed NOTIFY readingChanged)
    // The same shape as NvidiaGpu's, so the panel reads either.
    Q_PROPERTY(QVariantMap leader READ leader NOTIFY appsChanged)
    Q_PROPERTY(bool appsCounted READ appsCounted NOTIFY appsChanged)
    Q_PROPERTY(bool appsSupported READ appsSupported CONSTANT)

public:
    explicit DrmGpu(QObject *parent = nullptr);
    ~DrmGpu() override;

    bool live() const { return m_live; }
    void setLive(bool live);
    bool watchApps() const { return m_watchApps; }
    void setWatchApps(bool watch);
    bool available() const { return m_available; }
    bool checked() const { return m_checked; }
    double percent() const { return m_percent; }
    double speed() const { return m_speed; }
    QVariantMap leader() const { return m_leader; }
    bool appsCounted() const { return m_appsCounted; }
    bool appsSupported() const { return true; }

Q_SIGNALS:
    void liveChanged();
    void watchAppsChanged();
    void readingChanged();
    void appsChanged();

private:
    void start();
    void stop();
    void reading(bool available, double percent, double speed, const QList<QPair<quint32, double>> &apps);

    bool m_live = false;
    bool m_watchApps = false;
    bool m_available = false;
    bool m_checked = false;
    double m_percent = 0;
    double m_speed = 0;
    QVariantMap m_leader;
    bool m_appsCounted = false;

    QThread *m_thread = nullptr;
    DrmReader *m_reader = nullptr;
};
