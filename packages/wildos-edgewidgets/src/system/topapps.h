#pragma once

#include "reading.h"

#include <QElapsedTimer>
#include <QHash>
#include <QVariantList>

// The three apps using the most of the processor, each counted with all of
// its processes, named and drawn as Start shows them. Processes are tied to
// apps as Task Manager ties them (packages/wildos-taskmanager,
// processes.cpp): by the systemd unit the desktop starts each app in
// (app-<desktop id>-<n>.scope, app-<desktop id>@<n>.service), else by the
// program a launcher runs. Only this account's processes count; the
// system's own work is not an app.
class TopApps : public SystemReading
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Up to three {name, icon, usage}, busiest first; usage is per cent of
    // the whole processor.
    Q_PROPERTY(QVariantList apps READ apps NOTIFY changed)

public:
    static TopApps *instance();
    static TopApps *create(QQmlEngine *, QJSEngine *engine);

    QVariantList apps() const { return m_apps; }

protected:
    void start() override;
    void read() override;

private:
    struct App {
        QString id;
        QString name;
        QString icon;
    };
    struct Process {
        QByteArray started;
        quint64 ticks = 0;
        // Which app it belongs to, worked out once; empty id for none.
        App app;
    };

    explicit TopApps(QObject *parent = nullptr);
    void sample(QHash<qint64, Process> &into);
    App appFor(qint64 pid);
    App appForUnit(const QString &unit);
    App appForProgram(const QString &program);

    uint m_uid = 0;
    int m_cpus = 1;
    long m_ticksPerSecond = 100;
    QElapsedTimer m_clock;
    QHash<qint64, Process> m_processes;
    QHash<QString, App> m_units;
    QHash<QString, App> m_programs;
    qint64 m_programsRead = 0;
    QVariantList m_apps;
};
