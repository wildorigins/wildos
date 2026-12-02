#pragma once

#include <QString>
#include <QStringList>
#include <QtGlobal>

// The names in ~/.config/wildoscoolerrc. The Cooler window writes them and
// the program that draws the faces (wildos-cooler-faces) reads them, so they
// are spelled once, here.

namespace Cooler::Settings
{
inline constexpr char file[] = "wildoscoolerrc";

inline constexpr char screenGroup[] = "Screen";
// A face id from WildOS.Cooler.Faces.
inline constexpr char face[] = "Face";
inline constexpr char brightness[] = "Brightness";
inline constexpr char rotation[] = "Rotation";
inline constexpr char showMark[] = "ShowMark";
inline constexpr char themeColours[] = "ThemeColours";
// Whose temperature the faces lead with: "cpu", "gpu" or "both" (taking
// turns). The faces read it as the reading "show".
inline constexpr char temperature[] = "Temperature";
inline constexpr char dimWhenIdle[] = "DimWhenIdle";
inline constexpr char warnLiquidAbove[] = "WarnLiquidAbove";
inline constexpr char warnCpuLimitSeconds[] = "WarnCpuLimitSeconds";
// false leaves the cooler on its own liquid screen. The window has no
// control for it yet; it is here for whoever wants the faces off.
inline constexpr char showFaces[] = "ShowFaces";
// The ring colour of the bold faces: two colours blended along the ring,
// written as #rrggbb, or the theme's accent while RingTheme is on, and
// whether a ring turns amber to red from 80 degrees.
inline constexpr char ringFrom[] = "RingFrom";
inline constexpr char ringTo[] = "RingTo";
inline constexpr char ringTheme[] = "RingTheme";
inline constexpr char turnRedWhenHot[] = "TurnRedWhenHot";

// The person's own pictures, kept in picturesFolder under the user's data
// folder (~/.local/share). Each has a group of its own under Pictures,
// named by its file, with the name it was added under and how it is shown.
// A picture is the face "picture:FILE".
inline constexpr char picturesGroup[] = "Pictures";
inline constexpr char pictureName[] = "Name";
// "fill" or "fit".
inline constexpr char pictureFit[] = "Fit";
// "none", "one" or "both".
inline constexpr char pictureReading[] = "Reading";
inline constexpr char pictureDim[] = "Dim";
inline constexpr char picturesFolder[] = "wildos-cooler/pictures";
inline constexpr char picturePrefix[] = "picture:";
inline constexpr qint64 pictureLimit = 32 * 1024 * 1024;

inline constexpr char coolingGroup[] = "Cooling";
inline constexpr char mode[] = "Mode";
inline constexpr char fanCurve[] = "FanCurve";
inline constexpr char pumpCurve[] = "PumpCurve";
inline constexpr char stopFansWhenCool[] = "StopFansWhenCool";
inline constexpr char pumpMinimum[] = "PumpMinimum";
// Replaced by GameMode; read once to carry the old choice over.
inline constexpr char fullSpeedInGames[] = "FullSpeedInGames";
// What the cooler runs while a game is on: "off" (the chosen mode),
// "balanced", "performance" or "full".
inline constexpr char gameMode[] = "GameMode";

// What holds until the person chooses otherwise.
inline constexpr char defaultFace[] = "tide";
inline constexpr int defaultBrightness = 70;
inline constexpr bool defaultShowMark = true;
inline constexpr bool defaultThemeColours = true;
inline constexpr char defaultTemperature[] = "cpu";
inline constexpr bool defaultDimWhenIdle = true;
inline constexpr int defaultWarnLiquidAbove = 50;
inline constexpr int defaultWarnCpuLimitSeconds = 30;
inline constexpr char defaultGameMode[] = "performance";
inline constexpr int defaultPumpMinimum = 60;
inline constexpr char defaultRingFrom[] = "#7fd0ff";
inline constexpr char defaultRingTo[] = "#8d7df0";
inline constexpr bool defaultRingTheme = false;
inline constexpr bool defaultTurnRedWhenHot = true;
inline constexpr char defaultPictureFit[] = "fill";
inline constexpr char defaultPictureReading[] = "one";
inline constexpr bool defaultPictureDim = true;

// The game mode in a Cooling group, or the old "Full speed in games" answer
// if that is all there is. A template so this file needs no KConfig.
template<typename Group>
QString readGameMode(const Group &cooling)
{
    if (!cooling.hasKey(gameMode) && cooling.hasKey(fullSpeedInGames)) {
        return cooling.readEntry(fullSpeedInGames, true) ? QStringLiteral("full") : QStringLiteral("off");
    }
    const QString mode = cooling.readEntry(gameMode, QString::fromLatin1(defaultGameMode));
    static const QStringList known{QStringLiteral("off"), QStringLiteral("balanced"), QStringLiteral("performance"), QStringLiteral("full")};
    return known.contains(mode) ? mode : QString::fromLatin1(defaultGameMode);
}
}
