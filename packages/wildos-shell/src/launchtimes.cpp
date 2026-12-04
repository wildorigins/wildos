#include "launchtimes.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QStandardPaths>

#include <algorithm>
#include <cmath>

namespace
{
// The taskbars on other screens report the same window moments apart.
constexpr qint64 sameLaunchMs = 2000;
}

namespace LaunchTiming
{
int median(QList<int> samples)
{
    if (samples.isEmpty()) {
        return -1;
    }
    std::sort(samples.begin(), samples.end());
    const qsizetype middle = samples.size() / 2;
    if (samples.size() % 2 == 1) {
        return samples[middle];
    }
    return int(std::lround((qint64(samples[middle - 1]) + samples[middle]) / 2.0));
}

int delayFor(const QList<int> &samples)
{
    const int usual = median(samples);
    if (usual < 0 || usual >= defaultDelayMs) {
        return defaultDelayMs;
    }
    return std::max(shortestDelayMs, int(std::lround(usual * 1.5)));
}

QList<int> withSample(QList<int> samples, int ms)
{
    if (ms <= 0 || ms > longestMs) {
        return samples;
    }
    samples.append(ms);
    while (samples.size() > kept) {
        samples.removeFirst();
    }
    return samples;
}

QString normalise(const QString &desktopId)
{
    QString id = desktopId.section(QLatin1Char('/'), -1).section(QLatin1Char(':'), -1);
    if (id.endsWith(QLatin1String(".desktop"))) {
        id.chop(8);
    }
    return id.toLower();
}

QHash<QString, QList<int>> parse(const QByteArray &json)
{
    QHash<QString, QList<int>> times;
    const QJsonObject root = QJsonDocument::fromJson(json).object();
    for (auto it = root.constBegin(); it != root.constEnd(); ++it) {
        QList<int> samples;
        for (const QJsonValue &value : it.value().toArray()) {
            samples = withSample(samples, value.toInt());
        }
        if (!samples.isEmpty()) {
            times.insert(normalise(it.key()), samples);
        }
    }
    return times;
}

QByteArray serialise(const QHash<QString, QList<int>> &times)
{
    QJsonObject root;
    for (auto it = times.constBegin(); it != times.constEnd(); ++it) {
        QJsonArray samples;
        for (int ms : it.value()) {
            samples.append(ms);
        }
        root.insert(it.key(), samples);
    }
    return QJsonDocument(root).toJson(QJsonDocument::Compact);
}
}

LaunchTimes::LaunchTimes(QObject *parent)
    : LaunchTimes(QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation) + QStringLiteral("/wildos/launch-times.json"), parent)
{
}

LaunchTimes::LaunchTimes(const QString &path, QObject *parent)
    : QObject(parent)
    , m_path(path)
{
    load();
}

int LaunchTimes::delayFor(const QString &desktopId) const
{
    return LaunchTiming::delayFor(samples(desktopId));
}

QList<int> LaunchTimes::samples(const QString &desktopId) const
{
    return m_times.value(LaunchTiming::normalise(desktopId));
}

void LaunchTimes::record(const QString &desktopId, int ms)
{
    const QString id = LaunchTiming::normalise(desktopId);
    if (id.isEmpty() || ms <= 0 || ms > LaunchTiming::longestMs) {
        return;
    }
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (now - m_lastRecord.value(id, 0) < sameLaunchMs) {
        return;
    }
    m_lastRecord.insert(id, now);
    m_times.insert(id, LaunchTiming::withSample(m_times.value(id), ms));
    save();
}

void LaunchTimes::load()
{
    QFile file(m_path);
    if (file.open(QIODevice::ReadOnly)) {
        m_times = LaunchTiming::parse(file.readAll());
    }
}

void LaunchTimes::save() const
{
    QDir().mkpath(QFileInfo(m_path).absolutePath());
    QSaveFile file(m_path);
    if (!file.open(QIODevice::WriteOnly)) {
        return;
    }
    file.write(LaunchTiming::serialise(m_times));
    file.commit();
}
