/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "edges.h"

#include <effect/effecthandler.h>
#include <input_event.h>
#include <options.h>
#include <window.h>
#include <workspace.h>

namespace WildOS
{

namespace
{
// The band outside the window, matching the Wild OS decoration's 7 px
// resize-only border plus its 1 px frame, which is Windows' 8 px at 100%.
// KWin's pixels already follow the display's scaling, as Windows' do.
constexpr qreal band = 8;
// How far along an edge from a corner still counts as the corner.
constexpr qreal corner = 16;
constexpr qreal decorationBand = 7;

bool resizable(KWin::Window *window)
{
    return (window->isNormalWindow() || window->isDialog() || window->isUtility())
        && window->isResizable() && !window->isFullScreen();
}

Qt::CursorShape shapeFor(Qt::Edges edges)
{
    if (edges == (Qt::TopEdge | Qt::LeftEdge) || edges == (Qt::BottomEdge | Qt::RightEdge)) {
        return Qt::SizeFDiagCursor;
    }
    if (edges == (Qt::TopEdge | Qt::RightEdge) || edges == (Qt::BottomEdge | Qt::LeftEdge)) {
        return Qt::SizeBDiagCursor;
    }
    return (edges & (Qt::LeftEdge | Qt::RightEdge)) ? Qt::SizeHorCursor : Qt::SizeVerCursor;
}
}

EdgesEffect::EdgesEffect()
    : KWin::InputEventFilter(KWin::InputFilterOrder::GlobalShortcut)
{
    connect(KWin::workspace(), &KWin::Workspace::windowRemoved, this, [this](KWin::Window *window) {
        if (window == m_window) {
            release();
        }
    });
    KWin::input()->installInputEventFilter(this);
}

EdgesEffect::~EdgesEffect()
{
    KWin::input()->uninstallInputEventFilter(this);
    release();
}

EdgesEffect::Hit EdgesEffect::hitTest(const QPointF &pos) const
{
    // Docked windows (docked/docked.cpp) are sized by their place in the
    // layout: they, their tab rows and the gaps between them, which resize
    // the windows either side, have no band of their own here.
    if (KWin::workspace()->property("wildosDockedGap").toBool()) {
        return {};
    }
    const auto &order = KWin::workspace()->stackingOrder();
    for (auto it = order.crbegin(); it != order.crend(); ++it) {
        KWin::Window *window = *it;
        if (window->isDeleted() || !window->isShown() || !window->isOnCurrentDesktop() || !window->readyForPainting()) {
            continue;
        }
        const QRectF frame = window->frameGeometry();
        // A window KWin frames has its own band from the decoration on the
        // sides and the foot (wildos-shell's aurorae.qml: 7 px, none on a
        // maximised side). Aurorae drops the top one, so above the title
        // bar the band is drawn here as for any other window.
        if (window->isDecorated()) {
            const KWin::MaximizeMode mode = window->maximizeMode();
            const qreal x = (mode & KWin::MaximizeHorizontal) ? 0 : decorationBand;
            const qreal y = (mode & KWin::MaximizeVertical) ? 0 : decorationBand;
            if (frame.adjusted(-x, 0, x, y).contains(pos)) {
                return {};
            }
        } else if (frame.contains(pos)) {
            return {};
        }
        if (window->property("wildosDocked").toBool() || !resizable(window)) {
            continue;
        }
        if (window->isDecorated() && pos.y() >= frame.top()) {
            continue;
        }
        const bool left = pos.x() < frame.left() && pos.x() >= frame.left() - band;
        const bool right = pos.x() >= frame.right() && pos.x() < frame.right() + band;
        const bool top = pos.y() < frame.top() && pos.y() >= frame.top() - band;
        const bool bottom = pos.y() >= frame.bottom() && pos.y() < frame.bottom() + band;
        const bool alongX = pos.x() >= frame.left() - band && pos.x() < frame.right() + band;
        const bool alongY = pos.y() >= frame.top() - band && pos.y() < frame.bottom() + band;
        if (!alongX || !alongY) {
            continue;
        }
        Qt::Edges edges;
        if (left || right) {
            edges |= left ? Qt::LeftEdge : Qt::RightEdge;
            if (pos.y() < frame.top() + corner) {
                edges |= Qt::TopEdge;
            } else if (pos.y() >= frame.bottom() - corner) {
                edges |= Qt::BottomEdge;
            }
        }
        if (top || bottom) {
            edges |= top ? Qt::TopEdge : Qt::BottomEdge;
            if (pos.x() < frame.left() + corner) {
                edges |= Qt::LeftEdge;
            } else if (pos.x() >= frame.right() - corner) {
                edges |= Qt::RightEdge;
            }
        }
        // A maximised side has no band: it would lie on the next screen.
        const KWin::MaximizeMode mode = window->maximizeMode();
        if (mode & KWin::MaximizeHorizontal) {
            edges &= ~(Qt::LeftEdge | Qt::RightEdge);
        }
        if (mode & KWin::MaximizeVertical) {
            edges &= ~(Qt::TopEdge | Qt::BottomEdge);
        }
        if (edges) {
            return {window, edges};
        }
    }
    return {};
}

void EdgesEffect::hold(const Hit &hit)
{
    m_window = hit.window;
    if (m_intercepting && m_edges == hit.edges) {
        return;
    }
    m_edges = hit.edges;
    if (m_intercepting) {
        KWin::effects->defineCursor(shapeFor(m_edges));
    } else {
        m_intercepting = true;
        KWin::effects->startMouseInterception(this, shapeFor(m_edges));
    }
}

void EdgesEffect::release()
{
    m_window.clear();
    if (m_intercepting) {
        m_intercepting = false;
        KWin::effects->stopMouseInterception(this);
    }
}

bool EdgesEffect::pointerMotion(KWin::PointerMotionEvent *event)
{
    // Something else has the pointer: a drag, a resize under way, Task view,
    // another effect's own interception.
    if (event->buttons != Qt::NoButton || KWin::workspace()->moveResizeWindow()
        || KWin::effects->hasActiveFullScreenEffect() || (!m_intercepting && KWin::effects->isMouseInterception())) {
        if (m_intercepting && event->buttons == Qt::NoButton) {
            release();
        }
        return false;
    }
    const Hit hit = hitTest(event->position);
    if (hit.window) {
        hold(hit);
    } else {
        release();
    }
    return false;
}

bool EdgesEffect::pointerButton(KWin::PointerButtonEvent *event)
{
    if (!m_intercepting || event->state != KWin::PointerButtonState::Pressed) {
        return false;
    }
    const Hit hit = hitTest(event->position);
    release();
    if (event->button != Qt::LeftButton || !hit.window) {
        return false;
    }
    // KWin's resize command picks the edge from which third of the window
    // the press is in, so the press is put level with the middle of the
    // window along the edge it is on. Only the edge's own axis is used while
    // resizing, so the edge still follows the pointer exactly.
    const QRectF frame = hit.window->frameGeometry();
    QPointF at = event->position;
    if (!(hit.edges & (Qt::LeftEdge | Qt::RightEdge))) {
        at.setX(frame.center().x());
    }
    if (!(hit.edges & (Qt::TopEdge | Qt::BottomEdge))) {
        at.setY(frame.center().y());
    }
    KWin::workspace()->activateWindow(hit.window);
    hit.window->performMousePressCommand(KWin::Options::MouseResize, at);
    return true;
}

}

KWIN_EFFECT_FACTORY(WildOS::EdgesEffect, "metadata.json")

#include "edges.moc"
