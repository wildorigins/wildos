#pragma once

#include <QFile>
#include <QStandardPaths>
#include <QString>

// A Windows game added by hand, which Wild OS Proton runs (wildos-proton run).
namespace WindowsGame {
inline bool isProgram(const QString& path) {
  QFile file(path);
  return file.open(QIODevice::ReadOnly) && file.read(2) == "MZ";
}

// Where it keeps its own C: drive, settings and saves.
inline QString data(const QString& id) {
  return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) +
         QStringLiteral("/wildos-games/windows/") + id;
}
} // namespace WindowsGame
