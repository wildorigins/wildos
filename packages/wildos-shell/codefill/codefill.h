/*
    SPDX-FileCopyrightText: 2027 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#pragma once

#include <input_event_spy.h>
#include <plugin.h>

#include <QDBusContext>
#include <QDBusMessage>
#include <QElapsedTimer>
#include <QPointer>
#include <QTimer>

namespace KWin
{
class TextInputV3Interface;
class Window;
}

namespace WildOS
{

// Types a sign-in code into the empty text box that has the cursor, for the
// two programs that Messages' texts and chats come through. Wayland lets no
// app see into another, and KWin is the one that is told which box has the
// cursor, whether it is empty and what it is for. The code goes in the way a
// typing method writes, one character after another, as many sites have a box
// for each. Enter follows, unless the page has gone on by itself or the
// person has touched the mouse or a key since.
//
// org.wildos.CodeFill at /org/wildos/CodeFill: Fill(code) answers whether it
// was typed, which can take as long as patience: the page that asks for the
// code may still be loading.
class CodeFill : public KWin::Plugin, public KWin::InputEventSpy, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.CodeFill")

public:
    CodeFill();
    ~CodeFill() override;

    void pointerMotion(KWin::PointerMotionEvent *event) override;
    void pointerButton(KWin::PointerButtonEvent *event) override;
    void keyboardKey(KWin::KeyboardKeyEvent *event) override;
    void touchDown(qint32 id, const QPointF &pos, std::chrono::microseconds time) override;

public Q_SLOTS:
    Q_SCRIPTABLE bool Fill(const QString &code);

private:
    bool mayAsk() const;
    bool boxFits() const;
    void look();
    void type();
    void enter();
    void end(bool typed);

    QString m_code;
    QString m_typedCode;
    QDBusMessage m_call;
    QTimer m_look;
    QTimer m_type;
    QTimer m_enter;
    QElapsedTimer m_since;
    QElapsedTimer m_lastUsed;
    QElapsedTimer m_boxless;
    QPointer<KWin::Window> m_window;
    qsizetype m_typed = 0;
    bool m_waited = false;
    // Clicked since the typing began: no Enter.
    bool m_clicked = false;
};

}
