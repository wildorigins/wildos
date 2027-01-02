/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include "focus/windowsapp.h"

#include <window.h>
#include <workspace.h>

#include <QVariant>

namespace KWin::WildOS
{

// Set on KWin's workspace by tiling/snapgaps.cpp: the gap kept around
// maximised and snapped windows, and not there while there is none
// (Settings > System > Multitasking).
inline constexpr const char *snapGapProperty = "wildosSnapGap";

inline bool gapsOn()
{
    return workspace()->property(snapGapProperty).toDouble() > 0;
}

// Whether a maximised window stays at the screen's edges all the same. A
// Windows app's is as large as Windows makes it, which is the whole of the
// screen it was told about.
inline bool maximisesToEdge(const Window *window)
{
    return isWindowsApp(window);
}

// Whether a maximised or snapped window has the wallpaper round it, and so
// rounded corners and room for a border, like any other window.
inline bool standsClear(const Window *window)
{
    return gapsOn() && !(window->maximizeMode() == MaximizeFull && maximisesToEdge(window));
}

}
