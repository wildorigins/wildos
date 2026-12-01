#include "popuprelease.h"

#include <QCoreApplication>
#include <QEvent>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTimer>

namespace
{
constexpr int releaseAfterMs = 30 * 1000;

// Qt 6.8's Shape keeps its paths marked as drawn when the scene graph is
// thrown away, so a rebuilt window showed every line icon blank (Start's
// power and Settings icons). Marking each path changed makes the next
// frame draw them again.
void redrawShapes(QObject *object)
{
    if (object->inherits("QQuickShapePath")) {
        QMetaObject::invokeMethod(object, "changed");
    }
    const QObjectList children = object->children();
    for (QObject *child : children) {
        redrawShapes(child);
    }
    if (auto *item = qobject_cast<QQuickItem *>(object)) {
        const QList<QQuickItem *> items = item->childItems();
        for (QQuickItem *child : items) {
            if (child->parent() != object) {
                redrawShapes(child);
            }
        }
    }
}
}

void PopupRelease::install()
{
    static bool installed = false;
    // Only plasmashell: other programs that load this module own their
    // windows and decide for themselves.
    if (installed || QCoreApplication::applicationName() != QLatin1String("plasmashell")) {
        return;
    }
    installed = true;
    qApp->installEventFilter(new PopupRelease(qApp));
}

PopupRelease::PopupRelease(QObject *parent)
    : QObject(parent)
{
}

bool PopupRelease::eventFilter(QObject *watched, QEvent *event)
{
    const QEvent::Type type = event->type();
    if (type != QEvent::Hide && type != QEvent::Show) {
        return false;
    }
    auto *window = qobject_cast<QQuickWindow *>(watched);
    if (!window) {
        return false;
    }
    QPointer<QTimer> timer = m_timers.value(window);
    if (type == QEvent::Show) {
        if (timer) {
            timer->stop();
        }
        return false;
    }
    if (!timer) {
        connect(window, &QQuickWindow::sceneGraphInvalidated, window, [window] {
            redrawShapes(window->contentItem());
        }, Qt::QueuedConnection);
        timer = new QTimer(window);
        timer->setSingleShot(true);
        timer->setInterval(releaseAfterMs);
        connect(timer, &QTimer::timeout, this, [this, window] {
            release(window);
        });
        connect(window, &QObject::destroyed, this, [this, window] {
            m_timers.remove(window);
        });
        m_timers.insert(window, timer);
    }
    timer->start();
    return false;
}

void PopupRelease::release(QQuickWindow *window)
{
    if (window->isVisible()) {
        return;
    }
    // releaseResources() alone leaves a hidden window's surface and its
    // buffers in place; destroying the native window frees them, and Qt
    // makes it again when the popup next opens.
    window->setPersistentGraphics(false);
    window->setPersistentSceneGraph(false);
    window->releaseResources();
    window->destroy();
}
