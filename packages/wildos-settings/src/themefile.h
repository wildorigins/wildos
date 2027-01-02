#pragma once

#include <QColor>
#include <QImage>
#include <QJsonObject>
#include <QString>

// A theme someone made: what they chose, on top of one of the built-in
// themes. Saved beside the built-in ones' format, in
// ~/.local/share/wildos/themes/mine-<id>.json, so everything that reads a
// theme reads these too. Shared as a .wildostheme file: a zip of theme.json,
// holding only the choices, and the wallpaper when it is a picture of their
// own.
namespace ThemeFile
{
struct Choices {
    QString name;
    QString base = QStringLiteral("dawn"); // the built-in theme under it
    bool light = false;
    QString shell; // light or dark when the taskbar differs from the apps
    QColor accent;
    bool taskbarBackground = true;
    int taskbarTransparency = 50;
    bool transparency = true;
    bool underglow = false;
    QString underglowColour = QStringLiteral("accent");
    QColor underglowCustom;
    QString underglowEffect = QStringLiteral("steady");
    // One of Wild OS's own wallpapers, as WildOS-lake; empty for a picture.
    QString wallpaperName;
};

struct Shared {
    Choices choices;
    QImage wallpaper;
};

// What's allowed in, whoever wrote it: known keys, known values, in range.
Choices fromJson(const QJsonObject &object);
QJsonObject toJson(const Choices &choices);

// The whole theme as the desktop reads it. `base` is the built-in theme's
// own file; `wallpaper` the folder or picture to show.
QJsonObject full(const QString &id, const Choices &choices, const QJsonObject &base, const QString &wallpaper);

// The picture as it is kept and shared: no larger than a 4K screen needs,
// and without what a camera wrote into it, such as where it was taken.
QImage fitted(const QImage &picture);
QImage readPicture(const QString &path);

bool write(const QString &path, const Shared &theme);
// False for anything that isn't a theme, or is too big to be one.
bool read(const QString &path, Shared *theme);

// Text that can be read on this colour.
QColor inkOn(const QColor &colour);
}
