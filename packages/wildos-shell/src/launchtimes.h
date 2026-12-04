#pragma once

#include <QHash>
#include <QList>
#include <QObject>
#include <QQmlEngine>
#include <QString>

// How long each app usually takes to show its first window, so the
// taskbar knows when a start is slower than usual and puts up the Starting
// card above the app's button.
//
// Kept per desktop id in ~/.local/state/wildos/launch-times.json: the last
// five times in milliseconds, oldest first. One object serves every
// taskbar, since a launch shows on the taskbar of each screen and must be
// learnt only once.
namespace LaunchTiming
{
// The card waits this long for an app it knows nothing about, or one that
// usually takes longer anyway.
constexpr int defaultDelayMs = 4000;
// It never comes sooner than this, so a quick app that is a moment late
// does not flash a card that is gone again before it can be read.
constexpr int shortestDelayMs = 1000;
constexpr int kept = 5;
// Longer than any start the launch service waits for; a time past this is
// not a start that worked.
constexpr int longestMs = 120000;

int median(QList<int> samples);
// The wait before the card shows: an app that usually opens in under the
// default wait gets half as long again as its usual time.
int delayFor(const QList<int> &samples);
QList<int> withSample(QList<int> samples, int ms);
QString normalise(const QString &desktopId);
QHash<QString, QList<int>> parse(const QByteArray &json);
QByteArray serialise(const QHash<QString, QList<int>> &times);
}

class LaunchTimes : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit LaunchTimes(QObject *parent = nullptr);
    // For tests: keep the times in this file instead.
    explicit LaunchTimes(const QString &path, QObject *parent = nullptr);

    // Milliseconds from the start of a launch until its card shows.
    Q_INVOKABLE int delayFor(const QString &desktopId) const;
    // The app's first window appeared this many milliseconds after the
    // launch began.
    Q_INVOKABLE void record(const QString &desktopId, int ms);

    QList<int> samples(const QString &desktopId) const;

private:
    void load();
    void save() const;

    QString m_path;
    QHash<QString, QList<int>> m_times;
    // When each app's last time was taken, so the same launch seen by the
    // taskbars on two screens counts once.
    QHash<QString, qint64> m_lastRecord;
};
