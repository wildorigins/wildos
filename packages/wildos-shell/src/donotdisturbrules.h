#pragma once

#include <KConfigWatcher>

#include <QObject>
#include <QQmlEngine>

// The full screen rule of do not disturb, from Settings > Notifications,
// kept in wildosrc [DoNotDisturb] WhenFullScreen. On unless turned off, as
// on Windows. The game rule beside it (WhenGaming) is read by
// wildos-game-performance, which is what holds notifications back while a
// game runs.
class DoNotDisturbRules : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(bool whenFullScreen READ whenFullScreen NOTIFY changed)

public:
    explicit DoNotDisturbRules(QObject *parent = nullptr);

    bool whenFullScreen() const { return m_fullScreen; }

Q_SIGNALS:
    void changed();

private:
    void read();

    KConfigWatcher::Ptr m_watcher;
    bool m_fullScreen = true;
};
