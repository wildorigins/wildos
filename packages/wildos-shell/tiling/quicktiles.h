/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <effect/globals.h>

// KWin exports its tiles but doesn't ship their headers, so the few calls
// snapgaps.cpp makes are declared here. They are only ever reached through
// pointers KWin hands out, and none is virtual. The plugin is linked with no
// undefined names allowed, so a KWin that changed one fails the build rather
// than the desktop.
namespace KWin
{

class Tile
{
public:
    void setPadding(qreal padding);
    QuickTileMode quickTileMode() const;

    Tile() = delete;
};

class TileManager
{
public:
    Tile *quickTile(QuickTileMode mode) const;

    TileManager() = delete;
};

}
