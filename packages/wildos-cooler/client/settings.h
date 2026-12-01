#pragma once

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
inline constexpr char fullSpeedInGames[] = "FullSpeedInGames";

// What holds until the person chooses otherwise.
inline constexpr char defaultFace[] = "tide";
inline constexpr int defaultBrightness = 70;
inline constexpr bool defaultShowMark = true;
inline constexpr bool defaultThemeColours = true;
inline constexpr char defaultTemperature[] = "cpu";
inline constexpr bool defaultDimWhenIdle = true;
inline constexpr int defaultWarnLiquidAbove = 50;
inline constexpr int defaultWarnCpuLimitSeconds = 30;
inline constexpr bool defaultFullSpeedInGames = true;
inline constexpr char defaultRingFrom[] = "#7fd0ff";
inline constexpr char defaultRingTo[] = "#8d7df0";
inline constexpr bool defaultRingTheme = false;
inline constexpr bool defaultTurnRedWhenHot = true;
inline constexpr char defaultPictureFit[] = "fill";
inline constexpr char defaultPictureReading[] = "one";
inline constexpr bool defaultPictureDim = true;
}
