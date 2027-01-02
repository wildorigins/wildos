/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <QHash>
#include <QList>
#include <QMetaObject>
#include <QObject>
#include <QTimer>

namespace KWin
{
class Window;
}

namespace WildOS
{

// The gap around maximised and snapped windows, off unless turned on in
// Settings > System > Multitasking.
//
// KWin's halves and quarters have padding of their own, which is set to the
// gap. Maximising has nothing like it, so a maximised window is made smaller
// again as KWin sizes it, before the app hears of the larger size. The other
// snap layouts put the gap in themselves (org.wildos.snap).
//
// While it is off nothing here listens to any window.
class SnapGaps : public QObject
{
    Q_OBJECT

public:
    explicit SnapGaps(QObject *parent = nullptr);
    ~SnapGaps() override;

    double gap() const { return m_gap; }
    // Windows already maximised or snapped move to suit.
    void setGap(double gap);

private:
    void listen();
    void deafen();
    void watch(KWin::Window *window);
    void forget(KWin::Window *window);
    void applyAll();
    void apply(KWin::Window *window);
    void padTiles();
    void tellSnapped();
    void moveSnapped(double from, double to);

    double m_gap = 0;
    QTimer m_later;
    QList<QMetaObject::Connection> m_connections;
    QHash<KWin::Window *, QList<QMetaObject::Connection>> m_watched;
};

}
