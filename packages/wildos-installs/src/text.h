#pragma once

#include <QString>

// The words the service puts on the card. They follow the PC's language
// (the service runs before and outside anyone's session); the raw figures
// go out alongside them for a desktop that words them itself.
namespace Text
{
QString tr(const char *text);
QString size(quint64 bytes);
QString sizeOf(quint64 done, quint64 total);
QString speed(quint64 bytesPerSecond);
QString count(uint n, uint total);
// "steam-installer" as a title when nothing better names it.
QString titleCase(const QString &text);
// Terminal text as plain lines: colours, cursor moves and carriage-return
// redraws removed.
QString plain(const QString &text);
}
