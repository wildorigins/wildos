#include "watcher.h"
#include "drives.h"
#include "history.h"
#include "netdrives.h"
#include "schedule.h"
#include "settings.h"

#include <QTimer>

Watcher::Watcher(QObject *parent)
    : QObject(parent)
{
    Drives *drives = Drives::instance();
    connect(drives, &Drives::appeared, this, [](const QString &uuid) {
        Settings *settings = Settings::instance();
        // The drive list may have changed in the app since this started.
        settings->reload();
        if (!settings->drive(uuid).isEmpty()) {
            Schedule::startRun(QStringLiteral("catch-up"));
        }
    });
    drives->watch();

    // A NAS that was switched off keeps its folder connected, and nothing
    // tells this PC when it's back on.
    auto *again = new QTimer(this);
    again->setTimerType(Qt::VeryCoarseTimer);
    again->setInterval(5 * 60 * 1000);
    connect(again, &QTimer::timeout, this, [] {
        if (!History::pendingSince().isValid()) {
            return;
        }
        Settings *settings = Settings::instance();
        settings->reload();
        for (const NetDrives::Mount &mount : NetDrives::mounts()) {
            if (!settings->drive(mount.id()).isEmpty() && NetDrives::answers(mount)) {
                Schedule::startRun(QStringLiteral("catch-up"));
                return;
            }
        }
    });
    again->start();
}
