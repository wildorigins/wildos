#pragma once

#include <QDir>
#include <QFileInfo>
#include <QString>
#include <QStringList>

// The application a command opens through Flatpak, as in flatpak run --branch=stable org.game.Id,
// or nothing for any other command.
inline QString flatpakAppIn(const QString& program, const QStringList& arguments) {
  if (QFileInfo(program).fileName() != QLatin1String("flatpak") ||
      arguments.value(0) != QLatin1String("run")) {
    return {};
  }
  for (const QString& argument : arguments.mid(1)) {
    if (argument.startsWith(QLatin1Char('-'))) continue;
    // A full reference goes on with the architecture and branch: org.game.Id/x86_64/stable.
    const QString id = argument.section(QLatin1Char('/'), 0, 0);
    return id.contains(QLatin1Char('.')) ? id : QString();
  }
  return {};
}

// Reports whether a Flatpak application is installed for the system or the current user
// without spawning the flatpak binary, so launch paths never block the interface.
inline bool flatpakAppInstalled(const QString& appId) {
  const QStringList roots = {QStringLiteral("/var/lib/flatpak/app/"),
                             QDir::homePath() + QStringLiteral("/.local/share/flatpak/app/")};
  for (const QString& root : roots) {
    if (QFileInfo(root + appId).isDir()) {
      return true;
    }
  }
  return false;
}
