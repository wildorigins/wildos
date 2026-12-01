#include "stacksurface.h"

#include <LayerShellQt/Window>

#include <algorithm>

#include <QEvent>
#include <QGuiApplication>
#include <QRegion>
#include <QScreen>

namespace
{
bool onWayland()
{
    return QGuiApplication::platformName().startsWith(QLatin1String("wayland"));
}
}

StackSurface::StackSurface(QObject *parent)
    : QObject(parent)
{
}

void StackSurface::componentComplete()
{
    m_complete = true;
    apply();
}

void StackSurface::setWindow(QWindow *window)
{
    if (m_window == window) {
        return;
    }
    if (m_window) {
        m_window->removeEventFilter(this);
        disconnect(m_window, nullptr, this, nullptr);
    }
    m_window = window;
    if (m_window) {
        m_window->installEventFilter(this);
        connect(m_window, &QWindow::screenChanged, this, &StackSurface::placeOnX11);
        connect(m_window, &QWindow::widthChanged, this, &StackSurface::placeOnX11);
        connect(m_window, &QWindow::heightChanged, this, &StackSurface::placeOnX11);
    }
    Q_EMIT changed();
    apply();
}

#define SETTER(member)       \
    if (member == value) {   \
        return;              \
    }                        \
    member = value;          \
    Q_EMIT changed();        \
    apply();

void StackSurface::setEdge(Edge value)
{
    SETTER(m_edge)
}

void StackSurface::setExclusiveZone(int value)
{
    SETTER(m_exclusiveZone)
}

void StackSurface::setMarginStart(int value)
{
    SETTER(m_marginStart)
}

void StackSurface::setMarginEnd(int value)
{
    SETTER(m_marginEnd)
}

void StackSurface::setAbove(bool value)
{
    SETTER(m_above)
}

void StackSurface::setKeyboard(bool value)
{
    SETTER(m_keyboard)
}

#undef SETTER

void StackSurface::setInputRect(const QRect &rect)
{
    if (m_inputRect == rect) {
        return;
    }
    m_inputRect = rect;
    Q_EMIT changed();
    applyMask();
}

void StackSurface::setExposed(bool exposed)
{
    if (exposed != m_exposed) {
        m_exposed = exposed;
        Q_EMIT exposedChanged();
    }
}

bool StackSurface::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_window) {
        switch (event->type()) {
        case QEvent::Expose:
            // Qt's Wayland backend reports the window unexposed when the
            // compositor stops sending it frame callbacks, which KWin does
            // for a surface it is not drawing.
            setExposed(m_window->isExposed());
            break;
        case QEvent::Hide:
            setExposed(false);
            break;
        case QEvent::Show:
            // A hidden window's surface is destroyed; the mask goes with it.
            applyMask();
            placeOnX11();
            break;
        default:
            break;
        }
    }
    return QObject::eventFilter(watched, event);
}

void StackSurface::apply()
{
    if (!m_complete || !m_window) {
        return;
    }
    if (!onWayland()) {
        placeOnX11();
        return;
    }
    auto *surface = LayerShellQt::Window::get(m_window);
    if (!surface) {
        return;
    }
    using Anchor = LayerShellQt::Window::Anchor;
    LayerShellQt::Window::Anchors anchors;
    QMargins margins;
    switch (m_edge) {
    case Top:
        anchors = {Anchor::AnchorTop, Anchor::AnchorLeft, Anchor::AnchorRight};
        margins = QMargins(m_marginStart, 0, m_marginEnd, 0);
        break;
    case Bottom:
        anchors = {Anchor::AnchorBottom, Anchor::AnchorLeft, Anchor::AnchorRight};
        margins = QMargins(m_marginStart, 0, m_marginEnd, 0);
        break;
    case Left:
        anchors = {Anchor::AnchorLeft, Anchor::AnchorTop, Anchor::AnchorBottom};
        margins = QMargins(0, m_marginStart, 0, m_marginEnd);
        break;
    case Right:
        anchors = {Anchor::AnchorRight, Anchor::AnchorTop, Anchor::AnchorBottom};
        margins = QMargins(0, m_marginStart, 0, m_marginEnd);
        break;
    case Whole:
        anchors = {Anchor::AnchorTop, Anchor::AnchorBottom, Anchor::AnchorLeft, Anchor::AnchorRight};
        break;
    }
    surface->setScope(QStringLiteral("wildos-edgewidgets"));
    surface->setLayer(m_above ? LayerShellQt::Window::LayerTop : LayerShellQt::Window::LayerBottom);
    surface->setKeyboardInteractivity(m_keyboard ? LayerShellQt::Window::KeyboardInteractivityOnDemand
                                                 : LayerShellQt::Window::KeyboardInteractivityNone);
    surface->setAnchors(anchors);
    surface->setMargins(margins);
    // Never -1: even the edit overlay stays inside the space the taskbar
    // leaves, so its edges are drawn where the stacks really go.
    surface->setExclusiveZone(std::max(0, m_exclusiveZone));
    surface->setScreenConfiguration(LayerShellQt::Window::ScreenFromQWindow);
}

void StackSurface::applyMask()
{
    if (!m_window) {
        return;
    }
    m_window->setMask(m_inputRect.isEmpty() ? QRegion() : QRegion(m_inputRect));
}

// The X11 dev rig has no layer shell: the window is put on its edge of the
// work area instead, which is enough to see the widgets.
void StackSurface::placeOnX11()
{
    if (!m_complete || !m_window || onWayland()) {
        return;
    }
    QScreen *screen = m_window->screen() ? m_window->screen() : QGuiApplication::primaryScreen();
    if (!screen) {
        return;
    }
    const QRect area = screen->availableGeometry();
    QRect geometry;
    switch (m_edge) {
    case Top:
        geometry = QRect(area.x() + m_marginStart, area.y(), area.width() - m_marginStart - m_marginEnd, m_window->height());
        break;
    case Bottom:
        geometry = QRect(area.x() + m_marginStart, area.bottom() + 1 - m_window->height(), area.width() - m_marginStart - m_marginEnd,
                         m_window->height());
        break;
    case Left:
        geometry = QRect(area.x(), area.y() + m_marginStart, m_window->width(), area.height() - m_marginStart - m_marginEnd);
        break;
    case Right:
        geometry = QRect(area.right() + 1 - m_window->width(), area.y() + m_marginStart, m_window->width(),
                         area.height() - m_marginStart - m_marginEnd);
        break;
    case Whole:
        geometry = area;
        break;
    }
    if (m_window->geometry() != geometry) {
        m_window->setGeometry(geometry);
    }
}
