#pragma once

#include <QByteArray>
#include <QList>
#include <QString>

// Small reads of the kernel's files in /sys and /proc, shared by the
// readings.
namespace SysFiles
{
QByteArray firstLine(const QString &file);
// A whole number from a file, or the fallback when there is none.
qint64 number(const QString &file, qint64 fallback = -1);
// hwmon gives thousandths of a degree. Negative when unreadable.
double degrees(const QString &file);

// The processor's own temperature sensor, found once. Empty when this PC
// has none the readings know.
QString processorTemperatureFile();

struct Drive {
    QString file;
    QString model;
};
// Temperature sensors of drives that can be read without waking them: NVMe
// drives and solid-state SATA drives (drivetemp). A spinning disk is left
// out, since asking it can spin it up.
QList<Drive> driveTemperatureFiles();
}
