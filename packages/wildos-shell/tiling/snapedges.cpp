/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "snapedges.h"

#include <algorithm>
#include <cmath>

namespace WildOS::SnapEdges
{

namespace
{

constexpr Qt::Edge edges[] = {Qt::LeftEdge, Qt::RightEdge, Qt::TopEdge, Qt::BottomEdge};

Qt::Edge opposite(Qt::Edge edge)
{
    switch (edge) {
    case Qt::LeftEdge:
        return Qt::RightEdge;
    case Qt::RightEdge:
        return Qt::LeftEdge;
    case Qt::TopEdge:
        return Qt::BottomEdge;
    default:
        return Qt::TopEdge;
    }
}

bool near(double a, double b)
{
    return std::abs(a - b) <= tolerance;
}

// Whether two windows are beside each other along an edge, more than corner
// to corner.
bool alongside(const QRectF &a, const QRectF &b, Qt::Edge edge)
{
    const bool upright = edge == Qt::LeftEdge || edge == Qt::RightEdge;
    const double shared = upright ? std::min(a.bottom(), b.bottom()) - std::max(a.top(), b.top())
                                  : std::min(a.right(), b.right()) - std::max(a.left(), b.left());
    return shared > tolerance;
}

}

double outward(Qt::Edge edge, double step)
{
    return edge == Qt::LeftEdge || edge == Qt::TopEdge ? -step : step;
}

double edgeOf(const QRectF &rect, Qt::Edge edge)
{
    switch (edge) {
    case Qt::LeftEdge:
        return rect.left();
    case Qt::RightEdge:
        return rect.right();
    case Qt::TopEdge:
        return rect.top();
    default:
        return rect.bottom();
    }
}

QRectF withEdge(const QRectF &rect, Qt::Edge edge, double at)
{
    QRectF r = rect;
    switch (edge) {
    case Qt::LeftEdge:
        r.setLeft(at);
        break;
    case Qt::RightEdge:
        r.setRight(at);
        break;
    case Qt::TopEdge:
        r.setTop(at);
        break;
    default:
        r.setBottom(at);
        break;
    }
    return r;
}

namespace
{

enum class Against {
    Nothing,
    Screen,
    Window,
};

Against against(const QRectF &area, const QList<QRectF> &windows, const QList<bool> &in, int index, Qt::Edge edge, double gap)
{
    const double reach = edgeOf(windows[index], edge) + outward(edge, gap);
    if (near(reach, edgeOf(area, edge))) {
        return Against::Screen;
    }
    for (int j = 0; j < windows.size(); ++j) {
        if (j != index && in[j] && near(reach, edgeOf(windows[j], opposite(edge))) && alongside(windows[index], windows[j], edge)) {
            return Against::Window;
        }
    }
    return Against::Nothing;
}

}

QList<bool> snapped(const QRectF &area, const QList<QRectF> &windows, double gap)
{
    QList<bool> in(windows.size(), true);
    // Leaving one window out can leave its neighbour with nothing to lie
    // against, so it runs until nothing changes.
    for (bool changed = true; changed;) {
        changed = false;
        for (int i = 0; i < windows.size(); ++i) {
            if (!in[i]) {
                continue;
            }
            int held = 0;
            for (const Qt::Edge edge : edges) {
                held += against(area, windows, in, i, edge, gap) != Against::Nothing;
            }
            if (held < 3) {
                in[i] = false;
                changed = true;
            }
        }
    }
    return in;
}

QList<QRectF> withGap(const QRectF &area, const QList<QRectF> &windows, double from, double to)
{
    const QList<bool> in = snapped(area, windows, from);
    QList<QRectF> placed = windows;
    for (int i = 0; i < windows.size(); ++i) {
        if (!in[i]) {
            continue;
        }
        for (const Qt::Edge edge : edges) {
            switch (against(area, windows, in, i, edge, from)) {
            case Against::Screen:
                placed[i] = withEdge(placed[i], edge, edgeOf(area, edge) - outward(edge, to));
                break;
            case Against::Window:
                placed[i] = withEdge(placed[i], edge, edgeOf(windows[i], edge) + outward(edge, (from - to) / 2));
                break;
            case Against::Nothing:
                break;
            }
        }
    }
    return placed;
}

QList<Follower> followers(const QRectF &area, const QList<QRectF> &windows, int dragged, Qt::Edge edge, double gap)
{
    const QList<bool> in = snapped(area, windows, gap);
    if (dragged < 0 || dragged >= windows.size() || !in[dragged]) {
        return {};
    }
    const double at = edgeOf(windows[dragged], edge);
    QList<Follower> found;
    QList<int> reached{dragged};
    bool across = false;
    // A half beside two quarters takes both of them, and a quarter takes the
    // half and through it the other quarter.
    for (int next = 0; next < reached.size(); ++next) {
        const QRectF from = windows[reached[next]];
        for (int i = 0; i < windows.size(); ++i) {
            if (!in[i] || reached.contains(i) || !alongside(from, windows[i], edge)) {
                continue;
            }
            const bool facing = near(edgeOf(windows[i], opposite(edge)), at + outward(edge, gap));
            if (!facing && !near(edgeOf(windows[i], edge), at)) {
                continue;
            }
            across = across || facing;
            reached << i;
            found << Follower{i, facing ? opposite(edge) : edge};
        }
    }
    return across ? found : QList<Follower>();
}

}
