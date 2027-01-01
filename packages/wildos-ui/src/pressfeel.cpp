#include "pressfeel.h"

#include <QCursor>
#include <QGuiApplication>
#include <QMatrix4x4>
#include <QMouseEvent>
#include <QQmlListReference>
#include <QQuickWindow>

namespace
{
// A tap on a touchpad presses and lets go within a frame or two. The button
// stays down this long so that it is seen to have been pressed; what the
// click does is not held up.
constexpr int ShortestPress = 70;
// A dialog may wait on something before it opens. Longer than this and the
// press was most likely for something else.
constexpr int AskedRecently = 1500;
// A button let go is still by then.
constexpr int ReleaseTime = 600;

PressOrigin::Place s_last;
QPointer<QQuickWindow> s_lastWindow;
QElapsedTimer s_lastAt;
bool s_settled = false;

// Follows the pointer less and less the further it goes, never past `most`.
qreal pull(qreal distance, qreal most)
{
    const qreal far = qAbs(distance);
    return (distance < 0 ? -1 : 1) * (1 - 1 / (far * 0.55 / most + 1)) * most;
}

QPointF centreOf(QQuickItem *item)
{
    return item->mapToScene(QPointF(item->width() / 2, item->height() / 2));
}
}

namespace
{
class PointerWatch : public QObject
{
public:
    using QObject::QObject;
    QPointF at;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() == QEvent::MouseMove && watched->isWindowType()) {
            at = static_cast<QMouseEvent *>(event)->globalPosition();
        }
        return false;
    }
};
}

QPointF PressOrigin::pointer()
{
    static QPointer<PointerWatch> watch;
    if (!watch) {
        watch = new PointerWatch(qGuiApp);
        watch->at = QCursor::pos();
        qGuiApp->installEventFilter(watch);
    }
    return watch->at;
}

PressFeel::PressFeel(QObject *parent)
    : QQuickTransform(parent)
{
}

QQuickItem *PressFeel::item() const
{
    return qobject_cast<QQuickItem *>(parent());
}

Spring *PressFeel::spring(std::unique_ptr<Spring> &slot, qreal epsilon)
{
    if (!slot) {
        slot = std::make_unique<Spring>();
        slot->setProperty("epsilon", epsilon);
        connect(slot.get(), &Spring::valueChanged, this, [this] { update(); });
    }
    return slot.get();
}

void PressFeel::setPressed(bool pressed)
{
    if (m_pressed == pressed) {
        return;
    }
    m_pressed = pressed;
    Q_EMIT pressedChanged();
    QQuickItem *button = item();
    if (!button) {
        return;
    }
    if (pressed) {
        PressOrigin::note(button);
        if (Spring::reduced()) {
            return;
        }
        m_seen.stop();
        m_since.start();
        m_started = false;
        button->installEventFilter(this);
        Spring *depth = spring(m_depth, 0.0015);
        depth->setMotion(m_pressMotion);
        depth->setTo(1);
        return;
    }
    button->removeEventFilter(this);
    if (!m_depth) {
        return;
    }
    const int left = ShortestPress - int(m_since.elapsed());
    if (left > 0) {
        m_seen.start(left, Qt::PreciseTimer, this);
    } else {
        rise();
    }
}

void PressFeel::rise()
{
    if (m_depth) {
        m_depth->setMotion(m_releaseMotion);
        m_depth->setTo(0);
    }
    for (Spring *lean : {m_leanX.get(), m_leanY.get()}) {
        if (lean) {
            lean->setTo(0);
        }
    }
}

void PressFeel::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_seen.timerId()) {
        m_seen.stop();
        rise();
    } else {
        QQuickTransform::timerEvent(event);
    }
}

bool PressFeel::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::MouseMove) {
        const QPointF scene = static_cast<QMouseEvent *>(event)->scenePosition();
        if (!m_started) {
            m_started = true;
            m_start = scene;
        }
        const QPointF moved = scene - m_start;
        spring(m_leanX, 0.02)->setMotion(m_leanMotion);
        spring(m_leanY, 0.02)->setMotion(m_leanMotion);
        m_leanX->setTo(pull(moved.x(), 5));
        m_leanY->setTo(pull(moved.y(), 4));
    }
    return QQuickTransform::eventFilter(watched, event);
}

void PressFeel::applyTo(QMatrix4x4 *matrix) const
{
    QQuickItem *button = item();
    if (!button || !m_depth || PressOrigin::settled()) {
        return;
    }
    const qreal depth = m_depth->value();
    const qreal x = m_leanX ? m_leanX->value() : 0;
    const qreal y = m_leanY ? m_leanY->value() : 0;
    if (depth == 0 && x == 0 && y == 0) {
        return;
    }
    const qreal cx = button->width() / 2;
    const qreal cy = button->height() / 2;
    matrix->translate(cx + x, cy + y);
    matrix->scale(1 - depth * 2 * m_sinkX / qMax(button->width(), m_leastWidth),
                  1 - depth * 2 * m_sinkY / qMax(button->height(), m_leastHeight));
    matrix->translate(-cx, -cy);
}

void PressOrigin::note(QQuickItem *item)
{
    if (!item || !item->window()) {
        return;
    }
    s_last = {item, centreOf(item), true};
    s_lastWindow = item->window();
    s_lastAt.start();
}

PressOrigin::PressOrigin(QObject *parent)
    : QObject(parent)
{
    m_watch.setSingleShot(true);
    m_watch.setInterval(ReleaseTime);
    connect(&m_watch, &QTimer::timeout, this, &PressOrigin::unwatchWindows);
}

PressOrigin::~PressOrigin()
{
    unwatchWindows();
}

void PressOrigin::settle()
{
    s_settled = true;
    watchWindows();
    m_watch.start();
    // By then a menu with a window of its own has it.
    QMetaObject::invokeMethod(this, [this] {
        s_settled = false;
        if (m_watch.isActive()) {
            watchWindows();
        }
    }, Qt::QueuedConnection);
}

bool PressOrigin::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::UpdateRequest) {
        s_settled = true;
    }
    return QObject::eventFilter(watched, event);
}

void PressOrigin::draw()
{
    s_settled = false;
}

void PressOrigin::watchWindows()
{
    unwatchWindows();
    const auto windows = QGuiApplication::allWindows();
    for (QWindow *window : windows) {
        if (auto *quick = qobject_cast<QQuickWindow *>(window)) {
            // Items are laid out between the update request and this signal,
            // and drawn after it. It comes from the render thread, with this
            // one waiting for it.
            connect(quick, &QQuickWindow::beforeSynchronizing, this, &PressOrigin::draw, Qt::DirectConnection);
            quick->installEventFilter(this);
            m_watched << quick;
        }
    }
}

void PressOrigin::unwatchWindows()
{
    for (const auto &window : std::as_const(m_watched)) {
        if (window) {
            disconnect(window, &QQuickWindow::beforeSynchronizing, this, &PressOrigin::draw);
            window->removeEventFilter(this);
        }
    }
    m_watched.clear();
    s_settled = false;
}

bool PressOrigin::settled()
{
    return s_settled;
}

PressOrigin::Place PressOrigin::find(QQuickWindow *window)
{
    if (s_last.valid && window && s_lastWindow == window && s_lastAt.isValid() && s_lastAt.elapsed() < AskedRecently) {
        return s_last;
    }
    // Pressed from the keyboard, which moves no pointer.
    QQuickItem *focus = window ? window->activeFocusItem() : nullptr;
    if (focus && focus->inherits("QQuickAbstractButton")) {
        return {focus, centreOf(focus), true};
    }
    return {};
}

void GrowFrom::setTarget(QQuickItem *target)
{
    if (m_target == target) {
        return;
    }
    m_target = target;
    if (target) {
        QQmlListReference(target, "transform").append(this);
    }
    Q_EMIT targetChanged();
}

void GrowFrom::setProgress(qreal progress)
{
    if (m_progress == progress) {
        return;
    }
    m_progress = progress;
    update();
    Q_EMIT progressChanged();
}

void GrowFrom::locate()
{
    m_from = PressOrigin::find(m_target ? m_target->window() : nullptr);
    update();
}

void GrowFrom::relocate()
{
    if (m_from.valid && m_from.item && m_from.item->isVisible() && m_from.item->window()) {
        m_from.centre = centreOf(m_from.item);
        update();
    }
}

void GrowFrom::applyTo(QMatrix4x4 *matrix) const
{
    if (!m_target || m_progress == 1) {
        return;
    }
    const QPointF half(m_target->width() / 2, m_target->height() / 2);
    const qreal least = m_from.valid ? m_smallest : m_smallestInPlace;
    const qreal scale = least + (1 - least) * m_progress;
    QPointF away;
    if (m_from.valid && m_target->parentItem()) {
        away = (m_from.centre - m_target->parentItem()->mapToScene(m_target->position() + half)) * (1 - m_progress);
    }
    matrix->translate(half.x() + away.x(), half.y() + away.y());
    matrix->scale(scale, scale);
    matrix->translate(-half.x(), -half.y());
}
