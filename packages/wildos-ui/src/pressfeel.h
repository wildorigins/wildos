#pragma once

#include "spring.h"

#include <QBasicTimer>
#include <QElapsedTimer>
#include <QPointF>
#include <QPointer>
#include <QQuickItem>
#include <QTimer>

// A button giving under a press: it sinks by the same few pixels whatever
// its size, leans a little towards the pointer and springs back when let
// go. Every button declares it as its transform, so nothing is laid out
// again and the button keeps its size:
//
//     transform: PressFeel { pressed: control.pressed }
//
// The values come from Style through Press.qml, which is what to use.
class PressFeel : public QQuickTransform
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(bool pressed READ pressed WRITE setPressed NOTIFY pressedChanged FINAL)
    Q_PROPERTY(SpringMotion pressMotion MEMBER m_pressMotion FINAL)
    Q_PROPERTY(SpringMotion releaseMotion MEMBER m_releaseMotion FINAL)
    Q_PROPERTY(SpringMotion leanMotion MEMBER m_leanMotion FINAL)
    // How far each side goes in, and the size below which it goes in by
    // less, so a small button does not shrink to nothing.
    Q_PROPERTY(qreal sinkX MEMBER m_sinkX FINAL)
    Q_PROPERTY(qreal sinkY MEMBER m_sinkY FINAL)
    Q_PROPERTY(qreal leastWidth MEMBER m_leastWidth FINAL)
    Q_PROPERTY(qreal leastHeight MEMBER m_leastHeight FINAL)

public:
    explicit PressFeel(QObject *parent = nullptr);

    bool pressed() const { return m_pressed; }
    void setPressed(bool pressed);
    void applyTo(QMatrix4x4 *matrix) const override;

Q_SIGNALS:
    void pressedChanged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;
    void timerEvent(QTimerEvent *event) override;

private:
    QQuickItem *item() const;
    void rise();
    Spring *spring(std::unique_ptr<Spring> &slot, qreal epsilon);

    std::unique_ptr<Spring> m_depth;
    std::unique_ptr<Spring> m_leanX;
    std::unique_ptr<Spring> m_leanY;
    SpringMotion m_pressMotion;
    SpringMotion m_releaseMotion;
    SpringMotion m_leanMotion;
    QBasicTimer m_seen;
    QElapsedTimer m_since;
    QPointF m_start;
    bool m_started = false;
    bool m_pressed = false;
    qreal m_sinkX = 2.5;
    qreal m_sinkY = 1.5;
    qreal m_leastWidth = 60;
    qreal m_leastHeight = 34;
};

// Which button was pressed last, so that a dialog can grow out of the one
// that asked for it.
class PressOrigin : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit PressOrigin(QObject *parent = nullptr);
    ~PressOrigin() override;
    Q_INVOKABLE static void note(QQuickItem *item);
    // For the next moment every button is measured as if at rest, and still
    // drawn as it moves. A menu asks for this as it opens: it finds its place
    // from its button, now and again as each frame is laid out, and that is
    // still on its way up from the click, which left the menu a pixel or two
    // off for good.
    Q_INVOKABLE void settle();
    // Where the pointer was last seen by any window of this app.
    Q_INVOKABLE static QPointF pointer();
    static bool settled();

    struct Place {
        QPointer<QQuickItem> item;
        QPointF centre;
        bool valid = false;
    };
    static Place find(QQuickWindow *window);

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void draw();
    void watchWindows();
    void unwatchWindows();

    QTimer m_watch;
    QList<QPointer<QQuickWindow>> m_watched;
};

// Grows an item out of the button that opened it and back into it. It is
// added to the item's transforms from outside, because a pop-up's own item
// cannot be reached from QML.
class GrowFrom : public QQuickTransform
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QQuickItem *target READ target WRITE setTarget NOTIFY targetChanged FINAL)
    Q_PROPERTY(qreal progress READ progress WRITE setProgress NOTIFY progressChanged FINAL)
    Q_PROPERTY(qreal smallest MEMBER m_smallest FINAL)
    // Its size when nothing asked for it, as for a question from a job in
    // the background: it settles in place instead.
    Q_PROPERTY(qreal smallestInPlace MEMBER m_smallestInPlace FINAL)

public:
    using QQuickTransform::QQuickTransform;

    QQuickItem *target() const { return m_target; }
    void setTarget(QQuickItem *target);
    qreal progress() const { return m_progress; }
    void setProgress(qreal progress);
    // Looks for the button as it opens, and where it has got to as it
    // closes.
    Q_INVOKABLE void locate();
    Q_INVOKABLE void relocate();
    void applyTo(QMatrix4x4 *matrix) const override;

Q_SIGNALS:
    void targetChanged();
    void progressChanged();

private:
    QPointer<QQuickItem> m_target;
    PressOrigin::Place m_from;
    qreal m_progress = 1;
    qreal m_smallest = 0.22;
    qreal m_smallestInPlace = 0.94;
};
