#pragma once

#include <QString>

#include <optional>

// The name GIO's DesktopAppInfo would give for a desktop file id such as
// "org.kde.kate.desktop", or nothing where GIO would have no app. The
// script asked GIO; this follows the same rules so the names people are
// shown stay the same: the same folders in the same order, the same
// reasons for refusing a file (wrong first group, not an Application, a
// TryExec or Exec program that isn't there, Hidden) and the same choice of
// translation for the language the session runs in.
std::optional<QString> desktopAppName(const QString &desktopId);
