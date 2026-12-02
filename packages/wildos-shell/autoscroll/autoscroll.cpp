/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "autoscroll.h"

#include <core/inputdevice.h>
#include <pointer_input.h>

#include <QLineF>

#include <cmath>

namespace WildOS
{

namespace
{
// Around the point where the wheel was pressed nothing scrolls, as on
// Windows, so the hand can rest.
constexpr qreal deadZone = 12;
// Pixels a second for each pixel the pointer is past the dead zone.
constexpr qreal speedPerPixel = 7;
// Pointer travel that turns a press into a press-and-drag.
constexpr qreal dragSlop = 6;
constexpr int frameMs = 16;

// Window classes, lower case, that keep the middle button for themselves.
const char *const ownMiddleButton[] = {
    "brave", "firefox", "mullvad", "librewolf", "chromium", "chrome", "vivaldi", "opera", "edge",
    "libreoffice", "soffice",
    "konsole", "terminal", "kitty", "alacritty", "foot", "wezterm",
    "steam", "lutris", "heroic", "gamescope", "wine", ".exe",
};

qreal along(qreal offset)
{
    const qreal past = std::abs(offset) - deadZone;
    if (past <= 0) {
        return 0;
    }
    return std::copysign(past * speedPerPixel, offset);
}
}

Autoscroll::Autoscroll()
    : KWin::InputEventFilter(KWin::InputFilterOrder::WindowAction)
{
    m_timer.setInterval(frameMs);
    m_timer.setTimerType(Qt::PreciseTimer);
    connect(&m_timer, &QTimer::timeout, this, &Autoscroll::tick);
    KWin::input()->installInputEventFilter(this);
}

Autoscroll::~Autoscroll()
{
    if (m_active) {
        stop();
    }
    if (KWin::input()) {
        KWin::input()->uninstallInputEventFilter(this);
    }
}

bool Autoscroll::wanted(KWin::Window *window)
{
    if (!window || window->isDeleted() || window->isInternal() || window->isFullScreen()
        || !(window->isNormalWindow() || window->isDialog())) {
        return false;
    }
    const QString names = (window->resourceClass() + QLatin1Char(' ') + window->resourceName() + QLatin1Char(' ')
                           + window->desktopFileName())
                              .toLower();
    for (const char *own : ownMiddleButton) {
        if (names.contains(QLatin1String(own))) {
            return false;
        }
    }
    return true;
}

void Autoscroll::start(const QPointF &origin)
{
    m_active = true;
    m_held = true;
    m_dragged = false;
    m_origin = origin;
    m_pointer = origin;
    m_carry = {};
    m_last = std::chrono::steady_clock::now();
    KWin::input()->pointer()->setEffectsOverrideCursor(Qt::SizeAllCursor);
    m_timer.start();
}

void Autoscroll::stop()
{
    m_timer.stop();
    // A zero step ends the scroll the way lifting fingers off a touchpad
    // does, so no app carries it on with momentum of its own.
    if (m_scrolled && KWin::input()) {
        const auto time = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch());
        KWin::PointerInputRedirection *pointer = KWin::input()->pointer();
        m_sending = true;
        pointer->processAxis(KWin::PointerAxis::Vertical, 0, 0, KWin::PointerAxisSource::Continuous, false, time);
        pointer->processAxis(KWin::PointerAxis::Horizontal, 0, 0, KWin::PointerAxisSource::Continuous, false, time);
        pointer->processFrame();
        m_sending = false;
    }
    m_scrolled = false;
    m_active = false;
    m_held = false;
    m_window.clear();
    if (KWin::input()) {
        KWin::input()->pointer()->removeEffectsOverrideCursor();
    }
}

void Autoscroll::tick()
{
    if (!m_window || m_window->isDeleted()) {
        stop();
        return;
    }
    const auto now = std::chrono::steady_clock::now();
    const qreal seconds = std::chrono::duration<qreal>(now - m_last).count();
    m_last = now;

    const QPointF offset = m_pointer - m_origin;
    const QPointF move = QPointF(along(offset.x()), along(offset.y())) * seconds + m_carry;
    const QPointF whole(std::trunc(move.x()), std::trunc(move.y()));
    m_carry = move - whole;
    if (whole.isNull()) {
        return;
    }

    // Continuous scrolling in pixels, as a touchpad sends: apps scroll by
    // exactly this much instead of a whole wheel notch at a time.
    const auto time = std::chrono::duration_cast<std::chrono::microseconds>(now.time_since_epoch());
    KWin::PointerInputRedirection *pointer = KWin::input()->pointer();
    m_sending = true;
    if (whole.y() != 0) {
        pointer->processAxis(KWin::PointerAxis::Vertical, whole.y(), 0, KWin::PointerAxisSource::Continuous, false, time);
    }
    if (whole.x() != 0) {
        pointer->processAxis(KWin::PointerAxis::Horizontal, whole.x(), 0, KWin::PointerAxisSource::Continuous, false, time);
    }
    pointer->processFrame();
    m_sending = false;
    m_scrolled = true;
}

bool Autoscroll::pointerMotion(KWin::PointerMotionEvent *event)
{
    if (m_active) {
        m_pointer = event->position;
        if (m_held && QLineF(m_origin, m_pointer).length() > dragSlop) {
            m_dragged = true;
        }
    }
    return false;
}

bool Autoscroll::pointerButton(KWin::PointerButtonEvent *event)
{
    if (event->state == KWin::PointerButtonState::Released) {
        if (!(m_swallow & event->button)) {
            return false;
        }
        m_swallow &= ~Qt::MouseButtons(event->button);
        if (event->button == Qt::MiddleButton && m_active && m_held) {
            m_held = false;
            // Press, drag, let go: it ends with the wheel. A plain click
            // leaves it running until the next one.
            if (m_dragged) {
                stop();
            }
        }
        return true;
    }

    if (m_active) {
        // Any click ends it, and goes no further, as on Windows.
        stop();
        m_swallow |= event->button;
        return true;
    }

    // Only the wheel on its own; with another button held it is the app's.
    if (event->button != Qt::MiddleButton || (event->buttons & ~Qt::MouseButtons(Qt::MiddleButton))) {
        return false;
    }
    KWin::Window *window = KWin::input()->pointer()->hover();
    if (!wanted(window)) {
        return false;
    }
    m_window = window;
    m_swallow |= Qt::MiddleButton;
    start(event->position);
    return true;
}

bool Autoscroll::pointerAxis(KWin::PointerAxisEvent *event)
{
    Q_UNUSED(event)
    if (m_active && !m_sending) {
        stop();
        return true;
    }
    return false;
}

bool Autoscroll::keyboardKey(KWin::KeyboardKeyEvent *event)
{
    if (m_active && event->key == Qt::Key_Escape) {
        if (event->state == KWin::KeyboardKeyState::Pressed) {
            stop();
        }
        return true;
    }
    return false;
}

}
