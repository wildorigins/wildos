#pragma once

#include <QString>

// One wallpaper for light mode and another for dark mode (wildosrc
// [ModeWallpaper]), off until chosen in Settings > Personalisation >
// Background. Settings writes the pair and wildos-auto-theme changes the
// desktop when the colour scheme goes from light to dark or back, whoever
// changed it. A Plasma wallpaper package with a dark picture of its own
// (contents/images_dark) needs none of this: Plasma swaps that by itself.
namespace WallpaperPair
{
struct Pair {
    bool on = false;
    // Plain paths: a picture, or a wallpaper package's folder.
    QString light;
    QString dark;
    // The mode the desktop was last given a picture for.
    bool lightShown = false;

    QString picture(bool forLight) const { return forLight ? light : dark; }
};

Pair read();
void write(const Pair &pair);

// Light or dark by the window colour of the scheme applied, the rule
// wildos-auto-theme goes by.
bool lightMode();

// A path from a wallpaper setting: a file:// address, a package with or
// without its last slash, or one of a package's sizes.
QString plainPath(const QString &urlOrPath);

// The wallpaper plugin to draw `path` with, when it is not Plasma's plain
// image one. A theme can name a plugin for its own wallpaper with
// "wallpaperPlugin", as Overclock does for Warp's live W; the same picture
// chosen under another theme stays a still image.
QString pluginFor(const QString &path);

// The Plasma script that shows `path` on every screen.
QString showScript(const QString &path);
// Makes `path` the picture for the mode on screen now, for anyone with one
// for light mode and another for dark.
void adopt(const QString &path);
// The lock screen's picture; `file` is a picture, not a package.
void showOnLockScreen(const QString &file);

// For a single-quoted string in a Plasma script.
QString scriptString(QString text);

// The Plasma script that shows the picture for one mode. A screen on a
// slideshow, a plain colour or a picture of its own keeps it. With `leaving`,
// a picture every screen shares that is neither of the pair was picked
// outside Settings, so it becomes the picture of the mode being left. Prints
// how many desktops there are, then that picture if there is one.
QString switchScript(const Pair &pair, bool toLight, bool leaving, const QString &plugin);
// What the script printed; false when Plasma has no desktops yet.
bool readAnswer(const QString &printed, QString *adopted);
}
