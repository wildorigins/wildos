/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QList>
#include <QRectF>

// Which snapped windows share an edge, kept apart from KWin so it can be
// tested on its own.
//
// Nothing records that a window was snapped: KWin remembers it for halves and
// quarters, but a third is only a size and a place, and any of them stops
// matching a snap layout once its edge has been dragged. So it is read from
// where the windows are.
namespace WildOS::SnapEdges
{

// How far apart two edges can be and still count as touching. Apps that size
// themselves in whole characters stop a little short of their place.
constexpr double tolerance = 8;

struct Follower {
    // Its place in the list handed in.
    int index;
    // The edge that goes where the dragged edge goes, a gap away from it
    // when the two face each other.
    Qt::Edge edge;
};

// gap is what Settings keeps around snapped windows, 0 for none: between
// them and the screen's edge, and between two of them.

// Whether each window is snapped: at least three of its edges lie on the
// screen's edge or against another snapped window. The fourth may be free,
// for a layout with an empty place.
QList<bool> snapped(const QRectF &area, const QList<QRectF> &windows, double gap = 0);

// The windows that move with one edge of a window. Empty when nothing snapped
// lies on the other side of it.
QList<Follower> followers(const QRectF &area, const QList<QRectF> &windows, int dragged, Qt::Edge edge, double gap = 0);

// Where the windows go when the gap changes. The ones that aren't snapped
// stay as they are.
QList<QRectF> withGap(const QRectF &area, const QList<QRectF> &windows, double from, double to);

// A step from an edge away from the window.
double outward(Qt::Edge edge, double step);
double edgeOf(const QRectF &rect, Qt::Edge edge);
QRectF withEdge(const QRectF &rect, Qt::Edge edge, double at);

}
