#include "popupplace.h"

#include <QEvent>
#include <QtQuickTemplates2/private/qquickpopup_p_p.h>
#include <QtQuickTemplates2/private/qquickpopupwindow_p_p.h>

QQuickPopup *PopupPlace::popup() const
{
    return m_popup;
}

void PopupPlace::setPopup(QQuickPopup *popup)
{
    if (m_popup != popup) {
        m_popup = popup;
        Q_EMIT popupChanged();
    }
}

void PopupPlace::setItem(QQuickItem *item)
{
    if (m_item == item) {
        return;
    }
    if (m_item) {
        disconnect(m_item, &QQuickItem::windowChanged, this, &PopupPlace::watch);
    }
    m_item = item;
    if (m_item) {
        connect(m_item, &QQuickItem::windowChanged, this, &PopupPlace::watch);
    }
    watch(m_item ? m_item->window() : nullptr);
    Q_EMIT itemChanged();
}

void PopupPlace::watch(QQuickWindow *window)
{
    if (m_window == window) {
        return;
    }
    if (m_window) {
        m_window->removeEventFilter(this);
    }
    m_window = window;
    if (m_window) {
        m_window->installEventFilter(this);
    }
}

bool PopupPlace::eventFilter(QObject *watched, QEvent *event)
{
    // Sent before the compositor is asked for a place, every time it opens.
    if (event->type() == QEvent::Show && m_active && watched == m_window) {
        place(m_window);
    }
    return false;
}

void PopupPlace::place(QQuickWindow *window)
{
    if (!m_popup) {
        return;
    }
    auto *d = QQuickPopupPrivate::get(m_popup.data());
    QQuickItem *from = d->parentItem;
    // An item drawn in an ordinary window sees that window shown as well.
    if (!from || static_cast<QObject *>(d->popupWindow) != window) {
        return;
    }
    Q_EMIT placing();
    // x and y as the app set them. The ones the pop-up gives out still say
    // where it was the last time, and the menu reads them as it opens, so
    // they are brought up to date as Qt 6.8 did.
    const QPointF wanted(d->x, d->y);
    d->setEffectivePosFromWindowPos(wanted - d->windowInsetsTopLeft());
    m_at = from->mapToScene(wanted - d->windowInsetsTopLeft()).toPoint();
    // Read by Qt's Wayland plugin (QWaylandXdgSurface::createPositioner).
    // Slides in from the edges of the screen, as it did with Qt 6.8.
    constexpr uint slideX = 1;
    constexpr uint slideY = 2;
    window->setProperty("_q_waylandPopupAnchorRect", QRect(m_at, QSize(1, 1)));
    window->setProperty("_q_waylandPopupAnchor", QVariant::fromValue(Qt::Edges(Qt::TopEdge | Qt::LeftEdge)));
    window->setProperty("_q_waylandPopupGravity", QVariant::fromValue(Qt::Edges(Qt::BottomEdge | Qt::RightEdge)));
    window->setProperty("_q_waylandPopupConstraintAdjustment", slideX | slideY);
    Q_EMIT placed();
}
