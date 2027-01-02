/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "snapgaps.h"
#include "../effects/gaps.h"
#include "quicktiles.h"
#include "snapedges.h"

#include <core/output.h>
#include <effect/effecthandler.h>
#include <main.h>
#include <virtualdesktops.h>
#include <window.h>
#include <workspace.h>
#include <x11window.h>

#include <QCoreApplication>

namespace WildOS
{

SnapGaps::SnapGaps(QObject *parent)
    : QObject(parent)
{
    m_later.setSingleShot(true);
    m_later.setInterval(0);
    connect(&m_later, &QTimer::timeout, this, &SnapGaps::applyAll);
}

SnapGaps::~SnapGaps()
{
    if (KWin::workspace() && !KWin::kwinApp()->isTerminating() && !QCoreApplication::closingDown()) {
        setGap(0);
    }
}

void SnapGaps::setGap(double gap)
{
    if (gap == m_gap) {
        return;
    }
    const double before = m_gap;
    m_gap = gap;
    // Read by the effects that draw corners and borders (effects/gaps.h).
    KWin::workspace()->setProperty(KWin::WildOS::snapGapProperty, gap > 0 ? QVariant(gap) : QVariant());
    if (gap > 0 && before <= 0) {
        listen();
    } else if (gap <= 0) {
        deafen();
    }
    moveSnapped(before, gap);
    applyAll();
    tellSnapped();
    if (KWin::effects) {
        KWin::effects->addRepaintFull();
    }
}

void SnapGaps::listen()
{
    KWin::Workspace *ws = KWin::workspace();
    m_connections << connect(ws, &KWin::Workspace::windowAdded, this, [this](KWin::Window *window) {
        watch(window);
        apply(window);
    });
    m_connections << connect(ws, &KWin::Workspace::windowRemoved, this, &SnapGaps::forget);
    // A screen that has just come has tiles of its own, without padding.
    m_connections << connect(ws, &KWin::Workspace::outputsChanged, &m_later, qOverload<>(&QTimer::start));
    // KWin sizes every maximised window again after this, and says nothing
    // once it has.
    m_connections << connect(ws, &KWin::Workspace::aboutToRearrange, &m_later, qOverload<>(&QTimer::start));
    const auto windows = ws->windows();
    for (KWin::Window *window : windows) {
        watch(window);
    }
}

void SnapGaps::deafen()
{
    m_later.stop();
    for (const auto &c : std::as_const(m_connections)) {
        disconnect(c);
    }
    m_connections.clear();
    const auto watched = m_watched.keys();
    for (KWin::Window *window : watched) {
        forget(window);
    }
}

void SnapGaps::watch(KWin::Window *window)
{
    if (!window || m_watched.contains(window) || window->isDeleted() || window->isInternal() || window->isUnmanaged() || !window->isClient()) {
        return;
    }
    const auto again = [this, window] {
        apply(window);
    };
    auto &c = m_watched[window];
    // Before KWin picks the size. The answer is queued, which still comes
    // ahead of the configure a Wayland app gets, so it is asked for the
    // right size the first time.
    c << connect(window, &KWin::Window::maximizedAboutToChange, this, again, Qt::QueuedConnection);
    // An X11 app is sized straight away, and this follows in the same step.
    c << connect(window, &KWin::Window::maximizedChanged, this, again);
    // The rest are what makes KWin size a maximised window anew.
    c << connect(window, &KWin::Window::fullScreenChanged, this, again);
    c << connect(window, &KWin::Window::outputChanged, this, again);
    c << connect(window, &KWin::Window::desktopsChanged, this, again, Qt::QueuedConnection);
    c << connect(window, &KWin::Window::decorationChanged, this, again, Qt::QueuedConnection);
    c << connect(window, &KWin::Window::desktopFileNameChanged, this, again);
    c << connect(window, &KWin::Window::interactiveMoveResizeFinished, this, again, Qt::QueuedConnection);
}

void SnapGaps::forget(KWin::Window *window)
{
    const auto connections = m_watched.take(window);
    for (const auto &c : connections) {
        disconnect(c);
    }
}

void SnapGaps::applyAll()
{
    padTiles();
    const auto windows = KWin::workspace()->windows();
    for (KWin::Window *window : windows) {
        apply(window);
    }
}

void SnapGaps::apply(KWin::Window *window)
{
    if (!window || window->isDeleted() || window->isInternal() || window->isUnmanaged() || !window->isClient() || window->isRequestedFullScreen()
        || window->isInteractiveMove() || window->isInteractiveResize() || !window->moveResizeOutput()) {
        return;
    }
    const KWin::MaximizeMode mode = window->requestedMaximizeMode();
    // With the on-screen keyboard up, KWin has made room for that instead.
    if (mode == KWin::MaximizeRestore || !window->virtualKeyboardGeometry().isEmpty()) {
        return;
    }
    const double gap = KWin::WildOS::maximisesToEdge(window) ? 0 : m_gap;
    const QRectF area = KWin::workspace()->clientArea(KWin::MaximizeArea, window, window->moveResizeOutput());
    if (area.width() <= 2 * gap || area.height() <= 2 * gap) {
        return;
    }
    QRectF rect = window->moveResizeGeometry();
    if (mode & KWin::MaximizeHorizontal) {
        rect.setLeft(area.left() + gap);
        rect.setRight(area.right() - gap);
    }
    if (mode & KWin::MaximizeVertical) {
        rect.setTop(area.top() + gap);
        rect.setBottom(area.bottom() - gap);
    }
    if (rect != window->moveResizeGeometry()) {
        window->moveResize(rect);
    }
}

void SnapGaps::padTiles()
{
    using Flag = KWin::QuickTileFlag;
    static const KWin::QuickTileMode modes[] = {
        Flag::Left, Flag::Right, Flag::Top, Flag::Bottom,
        Flag::Left | Flag::Top, Flag::Right | Flag::Top, Flag::Left | Flag::Bottom, Flag::Right | Flag::Bottom,
    };
    const auto outputs = KWin::workspace()->outputs();
    for (KWin::Output *output : outputs) {
        KWin::TileManager *tiles = KWin::workspace()->tileManager(output);
        if (!tiles) {
            continue;
        }
        for (const KWin::QuickTileMode mode : modes) {
            if (KWin::Tile *tile = tiles->quickTile(mode)) {
                tile->setPadding(m_gap);
            }
        }
    }
}

// A window in a half or quarter with padding round it counts as touching no
// edge, and one without as touching its own, which decides whether it is
// drawn with square corners. KWin works that out only as a window is snapped.
void SnapGaps::tellSnapped()
{
    const auto windows = KWin::workspace()->windows();
    for (KWin::Window *window : windows) {
        KWin::Tile *tile = window->isDeleted() ? nullptr : window->requestedTile();
        if (!tile || tile->quickTileMode() == KWin::QuickTileMode(KWin::QuickTileFlag::None)) {
            continue;
        }
        // Both requests go to the app as one. An X11 app is never told of
        // edges, and would move there and back.
        if (!qobject_cast<KWin::X11Window *>(window)) {
            window->requestTile(nullptr);
            window->requestTile(tile);
        }
        Q_EMIT window->quickTileModeChanged();
    }
}

// Thirds and two thirds, and anything dragged wider from one, have only a
// size and a place, so they are found by lying against the edges and each
// other, and moved along with the halves.
void SnapGaps::moveSnapped(double from, double to)
{
    const auto outputs = KWin::workspace()->outputs();
    const auto desktops = KWin::VirtualDesktopManager::self()->desktops();
    const auto all = KWin::workspace()->windows();
    QList<KWin::Window *> moved;
    for (KWin::Output *output : outputs) {
        for (KWin::VirtualDesktop *desktop : desktops) {
            QList<KWin::Window *> windows;
            QList<QRectF> rects;
            for (KWin::Window *window : all) {
                if (!window->isDeleted() && !window->isInternal() && window->isClient() && window->isNormalWindow() && window->isResizable()
                    && !window->isMinimized() && !window->isRequestedFullScreen() && window->requestedMaximizeMode() == KWin::MaximizeRestore
                    && window->output() == output && window->isOnDesktop(desktop)) {
                    windows << window;
                    rects << window->moveResizeGeometry();
                }
            }
            const QRectF area = KWin::workspace()->clientArea(KWin::MaximizeArea, output, desktop);
            const QList<QRectF> placed = SnapEdges::withGap(area, rects, from, to);
            for (int i = 0; i < windows.size(); ++i) {
                if (placed[i] != rects[i] && !windows[i]->requestedTile() && !moved.contains(windows[i])) {
                    moved << windows[i];
                    windows[i]->moveResize(placed[i]);
                }
            }
        }
    }
}

}
