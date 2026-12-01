#include "sysfiles.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>

namespace SysFiles
{
QByteArray firstLine(const QString &file)
{
    QFile in(file);
    if (!in.open(QIODevice::ReadOnly)) {
        return {};
    }
    return in.readLine(256).trimmed();
}

qint64 number(const QString &file, qint64 fallback)
{
    bool ok = false;
    const qint64 value = firstLine(file).toLongLong(&ok);
    return ok ? value : fallback;
}

double degrees(const QString &file)
{
    bool ok = false;
    const double value = firstLine(file).toDouble(&ok);
    return ok ? value / 1000.0 : -1;
}

// The same choice Cooler makes (packages/wildos-cooler/sensors): coretemp's
// "Package id 0" on Intel, the control temperature on AMD. Older Ryzens
// report Tctl with an offset added for their fans and the true figure as
// Tdie, which is preferred where it is there.
QString processorTemperatureFile()
{
    static bool found = false;
    static QString file;
    if (found) {
        return file;
    }
    found = true;
    const QDir hwmon(QStringLiteral("/sys/class/hwmon"));
    const QStringList entries = hwmon.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    QString fallback;
    for (const QString &entry : entries) {
        const QString dir = hwmon.filePath(entry);
        const QByteArray name = firstLine(dir + QStringLiteral("/name"));
        if (name == "coretemp" || name == "k10temp" || name == "zenpower") {
            QString sensor = QStringLiteral("temp1");
            const QStringList labels = QDir(dir).entryList({QStringLiteral("temp*_label")}, QDir::Files, QDir::Name);
            for (const QString &label : labels) {
                const QByteArray text = firstLine(dir + QLatin1Char('/') + label);
                if (text.startsWith("Package id") || text == "Tdie") {
                    sensor = label.left(label.indexOf(QLatin1Char('_')));
                    break;
                }
            }
            const QString input = dir + QLatin1Char('/') + sensor + QStringLiteral("_input");
            if (QFileInfo::exists(input)) {
                file = input;
                return file;
            }
        } else if (fallback.isEmpty() && name == "cpu_thermal" && QFileInfo::exists(dir + QStringLiteral("/temp1_input"))) {
            fallback = dir + QStringLiteral("/temp1_input");
        }
    }
    file = fallback;
    return file;
}

QList<Drive> driveTemperatureFiles()
{
    QList<Drive> drives;
    const QDir hwmon(QStringLiteral("/sys/class/hwmon"));
    const QStringList entries = hwmon.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
    for (const QString &entry : entries) {
        const QString dir = hwmon.filePath(entry);
        const QByteArray name = firstLine(dir + QStringLiteral("/name"));
        const QString input = dir + QStringLiteral("/temp1_input");
        if (!QFileInfo::exists(input)) {
            continue;
        }
        if (name == "nvme") {
            drives << Drive{input, QString::fromUtf8(firstLine(dir + QStringLiteral("/device/model")))};
        } else if (name == "drivetemp") {
            const QDir block(dir + QStringLiteral("/device/block"));
            const QStringList disks = block.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
            if (disks.isEmpty() || firstLine(block.filePath(disks.constFirst()) + QStringLiteral("/queue/rotational")) != "0") {
                continue;
            }
            drives << Drive{input, QString::fromUtf8(firstLine(dir + QStringLiteral("/device/model")))};
        }
    }
    return drives;
}
}
