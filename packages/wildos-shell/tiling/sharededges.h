/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QList>
#include <QMetaObject>
#include <QObject>
#include <QPointer>
#include <QRectF>

#include <functional>

namespace KWin
{
class Window;
}

namespace WildOS
{

// Dragging the edge between snapped windows resizes the ones on both sides
// of it, as on Windows.
//
// KWin does this for its own halves and quarters. The other snap layouts
// (org.wildos.snap) give a window only a size and a place, and those are
// joined up here for as long as an edge is dragged.
class SharedEdges : public QObject
{
    Q_OBJECT

public:
    // inLayout says whether a window belongs to an arranged desktop, whose
    // layout sizes it instead.
    // gap says how far apart snapped windows are kept.
    SharedEdges(std::function<bool(KWin::Window *)> inLayout, std::function<double()> gap, QObject *parent = nullptr);
    ~SharedEdges() override;

private:
    struct Joined {
        QPointer<KWin::Window> window;
        // As the drag began.
        QRectF start;
        // The edges that follow the drag, at most one each way.
        Qt::Edges edges;
    };

    void watch(KWin::Window *window);
    void started(KWin::Window *window);
    void follow();
    void finished();
    void joinAlong(const QList<KWin::Window *> &windows, const QList<QRectF> &rects, const QRectF &area, Qt::Edge edge);

    std::function<bool(KWin::Window *)> m_inLayout;
    std::function<double()> m_gap;
    QPointer<KWin::Window> m_dragged;
    // The edges of the dragged window that others follow.
    Qt::Edges m_edges;
    QList<Joined> m_joined;
    QList<QMetaObject::Connection> m_connections;
    int m_windowSnapZone = 0;
    bool m_snapZonePaused = false;
    bool m_following = false;
};

}
