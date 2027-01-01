/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "codefill.h"

#include "box.h"

#include <input.h>
#include <input_event.h>
#include <wayland/seat.h>
#include <wayland/textinput_v3.h>
#include <wayland_server.h>
#include <window.h>
#include <workspace.h>

#include <QDBusConnection>
#include <QDBusConnectionInterface>

using namespace std::chrono_literals;

namespace WildOS
{

namespace
{
const QString service = QStringLiteral("org.wildos.CodeFill");
const QString path = QStringLiteral("/org/wildos/CodeFill");
constexpr auto patience = 60s;
constexpr auto between = 300ms;
// A page moves the cursor on to its next box after each character, and says
// so a moment later.
constexpr auto perCharacter = 70ms;
constexpr qint64 nextBoxMs = 800;
// The same text reaches each of a person's PCs. Only the one in use fills in.
constexpr qint64 inUseMs = 2 * 60 * 1000;

KWin::TextInputV3Interface *box()
{
    KWin::TextInputV3Interface *input = KWin::waylandServer()->seat()->textInputV3();
    return input && input->isEnabled() ? input : nullptr;
}

Box::Kind kindOf(const KWin::TextInputV3Interface *input)
{
    switch (input->contentPurpose()) {
    case KWin::TextInputContentPurpose::Digits:
    case KWin::TextInputContentPurpose::Number:
    case KWin::TextInputContentPurpose::Phone:
    case KWin::TextInputContentPurpose::Pin:
        return Box::Figures;
    case KWin::TextInputContentPurpose::Url:
    case KWin::TextInputContentPurpose::Email:
    case KWin::TextInputContentPurpose::Name:
    case KWin::TextInputContentPurpose::Password:
        return Box::Other;
    case KWin::TextInputContentPurpose::Terminal:
        return Box::Terminal;
    default:
        return Box::Words;
    }
}
}

CodeFill::CodeFill()
{
    m_look.setInterval(between);
    connect(&m_look, &QTimer::timeout, this, &CodeFill::look);
    m_type.setInterval(perCharacter);
    connect(&m_type, &QTimer::timeout, this, &CodeFill::type);
    KWin::input()->installInputEventSpy(this);
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.registerObject(path, this, QDBusConnection::ExportScriptableSlots);
    bus.registerService(service);
}

CodeFill::~CodeFill()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.unregisterService(service);
    bus.unregisterObject(path);
}

void CodeFill::pointerMotion(KWin::PointerMotionEvent *)
{
    m_lastUsed.start();
}

void CodeFill::pointerButton(KWin::PointerButtonEvent *)
{
    m_lastUsed.start();
}

void CodeFill::touchDown(qint32, const QPointF &, std::chrono::microseconds)
{
    m_lastUsed.start();
}

void CodeFill::keyboardKey(KWin::KeyboardKeyEvent *)
{
    m_lastUsed.start();
    // The person is typing it after all, or something else.
    if (m_type.isActive()) {
        end(false);
    }
}

// Any program may ask over the bus, and only these two have codes.
bool CodeFill::mayAsk() const
{
    const QString who = message().service();
    QDBusConnectionInterface *bus = connection().interface();
    return bus->serviceOwner(QStringLiteral("org.wildos.Link")).value() == who || bus->serviceOwner(QStringLiteral("org.wildos.Messages.Accounts")).value() == who;
}

bool CodeFill::Fill(const QString &code)
{
    if (!calledFromDBus() || !mayAsk()) {
        if (calledFromDBus()) {
            sendErrorReply(QDBusError::AccessDenied, QStringLiteral("Only for Messages"));
        }
        return false;
    }
    if (!Box::isCode(code) || KWin::waylandServer()->isScreenLocked() || !m_lastUsed.isValid() || m_lastUsed.elapsed() > inUseMs) {
        return false;
    }
    // A newer code takes the place of one still waiting.
    if (!m_code.isEmpty()) {
        end(false);
    }
    setDelayedReply(true);
    m_call = message();
    m_code = code;
    m_typed = 0;
    m_waited = false;
    m_since.start();
    look();
    return false;
}

bool CodeFill::boxFits() const
{
    const KWin::TextInputV3Interface *input = box();
    const KWin::Window *window = KWin::workspace()->activeWindow();
    return input && window && Box::takesCode(kindOf(input), input->surroundingText(), window->desktopFileName(), m_waited ? m_since.elapsed() : 0);
}

void CodeFill::look()
{
    if (KWin::waylandServer()->isScreenLocked() || m_since.durationElapsed() > patience) {
        end(false);
        return;
    }
    if (!boxFits()) {
        m_waited = true;
        m_look.start();
        return;
    }
    m_look.stop();
    m_window = KWin::workspace()->activeWindow();
    m_boxless.invalidate();
    m_type.start();
}

void CodeFill::type()
{
    if (!m_window || KWin::workspace()->activeWindow() != m_window || KWin::waylandServer()->isScreenLocked()) {
        end(false);
        return;
    }
    KWin::TextInputV3Interface *input = box();
    if (!input) {
        if (!m_boxless.isValid()) {
            m_boxless.start();
        } else if (m_boxless.elapsed() > nextBoxMs) {
            end(false);
        }
        return;
    }
    m_boxless.invalidate();
    input->commitString(m_code.mid(m_typed, 1));
    input->done();
    if (++m_typed == m_code.size()) {
        end(true);
    }
}

void CodeFill::end(bool typed)
{
    m_look.stop();
    m_type.stop();
    m_code.clear();
    if (m_call.type() == QDBusMessage::MethodCallMessage) {
        QDBusConnection::sessionBus().send(m_call.createReply(typed));
    }
    m_call = {};
}

}
