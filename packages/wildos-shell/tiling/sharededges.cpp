/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "sharededges.h"
#include "snapedges.h"

#include <core/output.h>
#include <effect/globals.h>
#include <main.h>
#include <options.h>
#include <virtualdesktops.h>
#include <window.h>
#include <workspace.h>

#include <algorithm>
#include <cmath>

namespace WildOS
{

namespace
{

constexpr Qt::Edge allEdges[] = {Qt::LeftEdge, Qt::RightEdge, Qt::TopEdge, Qt::BottomEdge};

Qt::Edges edgesOf(KWin::Gravity gravity)
{
    switch (gravity) {
    case KWin::Gravity::Left:
        return Qt::LeftEdge;
    case KWin::Gravity::Right:
        return Qt::RightEdge;
    case KWin::Gravity::Top:
        return Qt::TopEdge;
    case KWin::Gravity::Bottom:
        return Qt::BottomEdge;
    case KWin::Gravity::TopLeft:
        return Qt::TopEdge | Qt::LeftEdge;
    case KWin::Gravity::TopRight:
        return Qt::TopEdge | Qt::RightEdge;
    case KWin::Gravity::BottomLeft:
        return Qt::BottomEdge | Qt::LeftEdge;
    case KWin::Gravity::BottomRight:
        return Qt::BottomEdge | Qt::RightEdge;
    default:
        return {};
    }
}

bool upright(Qt::Edge edge)
{
    return edge == Qt::LeftEdge || edge == Qt::RightEdge;
}

// The smallest frame the window accepts.
QSizeF leastSize(KWin::Window *window)
{
    return window->constrainFrameSize(QSizeF(1, 1));
}

}

SharedEdges::SharedEdges(std::function<bool(KWin::Window *)> inLayout, std::function<double()> gap, QObject *parent)
    : QObject(parent)
    , m_inLayout(std::move(inLayout))
    , m_gap(std::move(gap))
{
    connect(KWin::workspace(), &KWin::Workspace::windowAdded, this, &SharedEdges::watch);
    const auto windows = KWin::workspace()->windows();
    for (KWin::Window *window : windows) {
        watch(window);
    }
}

SharedEdges::~SharedEdges()
{
    finished();
}

void SharedEdges::watch(KWin::Window *window)
{
    if (!window || window->isDeleted() || window->isInternal() || !window->isClient()) {
        return;
    }
    connect(window, &KWin::Window::interactiveMoveResizeStarted, this, [this, window] {
        started(window);
    });
}

void SharedEdges::started(KWin::Window *window)
{
    finished();
    if (!window->isInteractiveResize() || !window->output()) {
        return;
    }
    KWin::Output *output = window->output();
    const auto joins = [this, output](KWin::Window *w) {
        return !w->isDeleted() && !w->isInternal() && w->isClient() && w->isNormalWindow() && w->isResizable() && !w->isMinimized()
            && !w->isHiddenByShowDesktop() && !w->isFullScreen() && w->maximizeMode() == KWin::MaximizeRestore && w->output() == output
            && w->isOnCurrentDesktop() && w->isOnCurrentActivity() && !m_inLayout(w);
    };
    if (!joins(window)) {
        return;
    }
    QList<KWin::Window *> windows{window};
    QList<QRectF> rects{window->moveResizeGeometry()};
    const auto stack = KWin::workspace()->stackingOrder();
    for (KWin::Window *w : stack) {
        if (w != window && joins(w)) {
            windows << w;
            rects << w->moveResizeGeometry();
        }
    }
    const QRectF area = KWin::workspace()->clientArea(KWin::MaximizeArea, output, KWin::VirtualDesktopManager::self()->currentDesktop());
    const Qt::Edges dragged = edgesOf(window->interactiveMoveResizeGravity());
    for (const Qt::Edge edge : allEdges) {
        if (dragged & edge) {
            joinAlong(windows, rects, area, edge);
        }
    }
    // KWin moves its own halves and quarters together already.
    if (window->tile()) {
        m_joined.removeIf([](const Joined &j) {
            return j.window->tile() != nullptr;
        });
    }
    if (m_joined.isEmpty()) {
        m_edges = {};
        return;
    }
    m_dragged = window;
    // A half or quarter that follows an edge KWin doesn't know about would be
    // put back in its place, so it becomes an ordinary window there.
    for (const Joined &j : std::as_const(m_joined)) {
        if (j.window->tile()) {
            j.window->requestTile(nullptr);
            j.window->moveResize(j.start);
        }
    }
    // The neighbours' edges trail the dragged one by a frame, and KWin would
    // hold it to them.
    m_windowSnapZone = KWin::options->windowSnapZone();
    KWin::options->setWindowSnapZone(0);
    m_snapZonePaused = true;

    m_connections << connect(window, &KWin::Window::interactiveMoveResizeStepped, this, &SharedEdges::follow);
    // A half or quarter is resized through its tile, which reports no steps.
    m_connections << connect(window, &KWin::Window::frameGeometryChanged, this, &SharedEdges::follow);
    m_connections << connect(window, &KWin::Window::interactiveMoveResizeFinished, this, [this] {
        follow();
        finished();
    });
    m_connections << connect(window, &KWin::Window::closed, this, &SharedEdges::finished);
}

void SharedEdges::joinAlong(const QList<KWin::Window *> &windows, const QList<QRectF> &rects, const QRectF &area, Qt::Edge edge)
{
    const auto found = SnapEdges::followers(area, rects, 0, edge, m_gap());
    if (found.isEmpty()) {
        return;
    }
    m_edges |= edge;
    for (const SnapEdges::Follower &f : found) {
        KWin::Window *w = windows[f.index];
        const auto known = std::find_if(m_joined.begin(), m_joined.end(), [w](const Joined &j) {
            return j.window == w;
        });
        if (known != m_joined.end()) {
            known->edges |= f.edge;
        } else {
            m_joined << Joined{w, rects[f.index], f.edge};
        }
    }
}

void SharedEdges::follow()
{
    if (!m_dragged || m_dragged->isDeleted() || m_following) {
        return;
    }
    m_following = true;
    QRectF frame = m_dragged->moveResizeGeometry();
    // Two edges that face each other stay the gap apart.
    const auto apart = [gap = m_gap()](Qt::Edge own, Qt::Edge edge) {
        return own == edge ? 0.0 : SnapEdges::outward(edge, gap);
    };
    // The edge stops where a window beside it can get no smaller.
    for (const Qt::Edge edge : allEdges) {
        if (!(m_edges & edge)) {
            continue;
        }
        double at = SnapEdges::edgeOf(frame, edge);
        for (const Joined &j : std::as_const(m_joined)) {
            if (!j.window || j.window->isDeleted()) {
                continue;
            }
            const QSizeF least = leastSize(j.window);
            for (const Qt::Edge own : allEdges) {
                if (!(j.edges & own) || upright(own) != upright(edge)) {
                    continue;
                }
                switch (own) {
                case Qt::LeftEdge:
                    at = std::min(at, j.start.right() - least.width() - apart(own, edge));
                    break;
                case Qt::RightEdge:
                    at = std::max(at, j.start.left() + least.width() - apart(own, edge));
                    break;
                case Qt::TopEdge:
                    at = std::min(at, j.start.bottom() - least.height() - apart(own, edge));
                    break;
                default:
                    at = std::max(at, j.start.top() + least.height() - apart(own, edge));
                    break;
                }
            }
        }
        frame = SnapEdges::withEdge(frame, edge, at);
    }
    if (frame != m_dragged->moveResizeGeometry() && !m_dragged->tile()) {
        m_dragged->moveResize(frame);
    }
    for (const Joined &j : std::as_const(m_joined)) {
        if (!j.window || j.window->isDeleted()) {
            continue;
        }
        QRectF r = j.start;
        for (const Qt::Edge edge : allEdges) {
            if (!(m_edges & edge)) {
                continue;
            }
            for (const Qt::Edge own : allEdges) {
                if ((j.edges & own) && upright(own) == upright(edge)) {
                    r = SnapEdges::withEdge(r, own, SnapEdges::edgeOf(frame, edge) + apart(own, edge));
                }
            }
        }
        if (r != j.window->moveResizeGeometry()) {
            j.window->moveResize(r);
        }
    }
    m_following = false;
}

void SharedEdges::finished()
{
    for (const auto &c : std::as_const(m_connections)) {
        disconnect(c);
    }
    m_connections.clear();
    m_joined.clear();
    m_edges = {};
    m_dragged = nullptr;
    if (m_snapZonePaused) {
        m_snapZonePaused = false;
        KWin::options->setWindowSnapZone(m_windowSnapZone);
    }
}

}
