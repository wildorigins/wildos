#pragma once

#include <QHash>
#include <QObject>
#include <QPointer>

class QQuickWindow;
class QTimer;

// Popups in plasmashell (Start, quick settings, the calendar, tooltips)
// keep their native window and its buffers after they close, for the rest
// of the session: about 100 MB for those three on a 4K screen. Once one has
// been closed for half a minute it gives them back; opened again sooner, it
// is as quick as before.
class PopupRelease : public QObject
{
    Q_OBJECT

public:
    static void install();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    explicit PopupRelease(QObject *parent);
    void release(QQuickWindow *window);

    QHash<QQuickWindow *, QPointer<QTimer>> m_timers;
};
