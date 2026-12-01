// Smooth mouse-wheel scrolling in every Wild OS app, as Windows has it.
//
// Qt Quick moves a list a whole step at each notch of a mouse wheel. Here a
// notch on a wheel (not a touchpad, which already scrolls smoothly) over a
// list or page that can scroll that way is eased there instead, in the time
// Windows takes, and notches that come quickly add up. Anything that does
// its own thing with the wheel is left alone: a slider, a combo box, text
// being edited, a WheelHandler or a MouseArea with onWheel, and the wheel
// with Ctrl or Shift held, which apps use for zoom and sideways scrolling.
// A list at its end lets the wheel go on to the page around it, as before.
//
// Installed once per app by WildOS.UI, which every Wild OS app loads.

#include <QCoreApplication>
#include <algorithm>
#include <QEasingCurve>
#include <QGuiApplication>
#include <QHash>
#include <QMetaMethod>
#include <QPointer>
#include <QPointF>
#include <QPropertyAnimation>
#include <QQuickItem>
#include <QQuickWindow>
#include <QStyleHints>
#include <QWheelEvent>

namespace
{

// Windows scrolls three lines a notch, about 100 px of a list.
constexpr qreal pixelsPerLine = 33;
constexpr int duration = 220;

// QObject keeps isSignalConnected to itself and its subclasses; MouseArea
// asks the same question before it takes the wheel.
struct SignalPeek : QObject {
    using QObject::isSignalConnected;
};

bool wheelConnected(QObject *object)
{
    const QMetaObject *meta = object->metaObject();
    const int index = meta->indexOfSignal("wheel(QQuickWheelEvent*)");
    return index >= 0 && static_cast<SignalPeek *>(object)->isSignalConnected(meta->method(index));
}

// Something between the pointer and the list that wants the wheel itself.
bool takesWheel(QQuickItem *item, Qt::KeyboardModifiers modifiers)
{
    for (const char *type : {"QQuickSlider", "QQuickRangeSlider", "QQuickDial", "QQuickSpinBox", "QQuickComboBox",
                             "QQuickTumbler", "QQuickTextEdit", "QQuickWebEngineView"}) {
        if (item->inherits(type)) {
            return true;
        }
    }
    if (item->inherits("QQuickMouseArea") && item->isEnabled() && wheelConnected(item)) {
        return true;
    }
    // Pointer handlers sit among the item's children as plain objects.
    for (QObject *child : item->children()) {
        if (!child->inherits("QQuickWheelHandler") || !child->property("enabled").toBool()) {
            continue;
        }
        const auto wanted = Qt::KeyboardModifiers(child->property("acceptedModifiers").toInt());
        // Qt::KeyboardModifierMask means any modifiers at all.
        if (wanted == Qt::KeyboardModifierMask || wanted == modifiers) {
            return true;
        }
    }
    return false;
}

QQuickItem *deepestAt(QQuickItem *item, const QPointF &scenePos)
{
    // Topmost first: the last child drawn at the highest z.
    auto children = item->childItems();
    std::stable_sort(children.begin(), children.end(), [](QQuickItem *a, QQuickItem *b) {
        return a->z() < b->z();
    });
    for (auto it = children.crbegin(); it != children.crend(); ++it) {
        QQuickItem *child = *it;
        if (!child->isVisible() || !child->isEnabled() || child->opacity() <= 0) {
            continue;
        }
        const QPointF local = child->mapFromScene(scenePos);
        if (child->clip() && !child->contains(local)) {
            continue;
        }
        if (child->contains(local)) {
            return deepestAt(child, scenePos);
        }
        // Children can lie outside an item that does not clip.
        if (!child->clip()) {
            if (QQuickItem *inside = deepestAt(child, scenePos); inside != child) {
                return inside;
            }
        }
    }
    return item;
}

class SmoothWheel : public QObject
{
public:
    using QObject::QObject;

    bool eventFilter(QObject *watched, QEvent *event) override
    {
        if (event->type() != QEvent::Wheel) {
            return false;
        }
        auto *window = qobject_cast<QQuickWindow *>(watched);
        if (!window) {
            return false;
        }
        auto *wheel = static_cast<QWheelEvent *>(event);
        // A touchpad sends pixels and phases and already moves smoothly.
        if (!wheel->pixelDelta().isNull() || wheel->phase() != Qt::NoScrollPhase
            || wheel->modifiers() != Qt::NoModifier || wheel->angleDelta().y() == 0 || wheel->angleDelta().x() != 0) {
            return false;
        }
        const QPointF scenePos = wheel->position();
        const qreal step = -wheel->angleDelta().y() / 120.0 * QGuiApplication::styleHints()->wheelScrollLines() * pixelsPerLine;
        for (QQuickItem *item = deepestAt(window->contentItem(), scenePos); item; item = item->parentItem()) {
            if (takesWheel(item, wheel->modifiers())) {
                return false;
            }
            if (item->inherits("QQuickFlickable") && item->property("interactive").toBool() && scroll(item, step)) {
                return true;
            }
        }
        return false;
    }

private:
    // Eases the list by step, adding to where a scroll still under way is
    // heading. False when it cannot move that way, so the wheel goes on.
    bool scroll(QQuickItem *flickable, qreal step)
    {
        const qreal height = flickable->height();
        const qreal contentHeight = flickable->property("contentHeight").toReal();
        const qreal top = flickable->property("originY").toReal() - flickable->property("topMargin").toReal();
        const qreal bottom = flickable->property("originY").toReal() + contentHeight + flickable->property("bottomMargin").toReal() - height;
        if (bottom <= top) {
            return false;
        }
        const int direction = flickable->property("flickableDirection").toInt();
        // Flickable.HorizontalFlick only.
        if (direction == 1) {
            return false;
        }
        QPointer<QPropertyAnimation> &animation = m_animations[flickable];
        const qreal now = flickable->property("contentY").toReal();
        const bool running = animation && animation->state() == QAbstractAnimation::Running;
        const qreal from = running ? m_targets.value(flickable, now) : now;
        if ((step > 0 && from >= bottom - 0.5) || (step < 0 && from <= top + 0.5)) {
            return running;
        }
        const qreal target = std::clamp(from + step, top, bottom);
        m_targets[flickable] = target;
        if (!animation) {
            animation = new QPropertyAnimation(flickable, "contentY", flickable);
            // Style.easeOut, cubic-bezier(.22, 1, .3, 1).
            QEasingCurve curve(QEasingCurve::BezierSpline);
            curve.addCubicBezierSegment(QPointF(0.22, 1.0), QPointF(0.3, 1.0), QPointF(1.0, 1.0));
            animation->setEasingCurve(curve);
            connect(flickable, &QObject::destroyed, this, [this, flickable] {
                m_animations.remove(flickable);
                m_targets.remove(flickable);
            });
        }
        animation->stop();
        animation->setDuration(duration);
        animation->setStartValue(now);
        animation->setEndValue(target);
        animation->start();
        return true;
    }

    QHash<QObject *, QPointer<QPropertyAnimation>> m_animations;
    QHash<QObject *, qreal> m_targets;
};

void installSmoothWheel()
{
    if (!qobject_cast<QGuiApplication *>(QCoreApplication::instance())) {
        return;
    }
    // Plasma's own widgets keep Qt's wheel; this is for Wild OS's apps.
    if (QCoreApplication::applicationName() == QLatin1String("plasmashell")) {
        return;
    }
    // QML loads this library on its loading thread; the filter belongs to
    // the app's own thread, where the events are.
    QCoreApplication *app = QCoreApplication::instance();
    QMetaObject::invokeMethod(
        app,
        [app] {
            app->installEventFilter(new SmoothWheel(app));
        },
        Qt::QueuedConnection);
}

}

Q_COREAPP_STARTUP_FUNCTION(installSmoothWheel)
