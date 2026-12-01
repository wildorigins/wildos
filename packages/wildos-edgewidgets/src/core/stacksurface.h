#pragma once

#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QQmlParserStatus>
#include <QRect>
#include <QWindow>

// Makes a window a layer-shell surface along one edge of its screen, the
// way the taskbar is one: anchored across the full length of the edge, so
// the compositor sizes it along the edge and places it inside the space
// other surfaces' exclusive zones leave free. That is what puts a stack on
// the taskbar's edge against the taskbar, without the taskbar knowing.
//
// Whole anchors to all four edges, for the edit overlay. Must be set up
// before the window is first shown: declare it `visible: false`.
class StackSurface : public QObject, public QQmlParserStatus
{
    Q_OBJECT
    Q_INTERFACES(QQmlParserStatus)
    QML_ELEMENT

    Q_PROPERTY(QWindow *window READ window WRITE setWindow NOTIFY changed)
    Q_PROPERTY(Edge edge READ edge WRITE setEdge NOTIFY changed)
    // 0: windows go over the stack. More: the space windows keep clear of.
    Q_PROPERTY(int exclusiveZone READ exclusiveZone WRITE setExclusiveZone NOTIFY changed)
    // Along the edge: from the top (Left, Right) or the left (Top, Bottom).
    Q_PROPERTY(int marginStart READ marginStart WRITE setMarginStart NOTIFY changed)
    Q_PROPERTY(int marginEnd READ marginEnd WRITE setMarginEnd NOTIFY changed)
    // Above windows (the edit overlay) rather than below them.
    Q_PROPERTY(bool above READ above WRITE setAbove NOTIFY changed)
    // Takes keys while the pointer is on it (Escape in edit mode).
    Q_PROPERTY(bool keyboard READ keyboard WRITE setKeyboard NOTIFY changed)
    // Where the window takes the pointer; elsewhere clicks fall through to
    // the desktop. An empty rect means the whole window.
    Q_PROPERTY(QRect inputRect READ inputRect WRITE setInputRect NOTIFY changed)
    // False while the compositor shows none of the window: a maximised
    // window over the stack, another virtual desktop's full-screen game.
    // Qt stops drawing an unexposed window, and widgets stop animating.
    Q_PROPERTY(bool exposed READ exposed NOTIFY exposedChanged)

public:
    enum Edge {
        Top,
        Bottom,
        Left,
        Right,
        Whole,
    };
    Q_ENUM(Edge)

    explicit StackSurface(QObject *parent = nullptr);

    void classBegin() override {}
    void componentComplete() override;

    QWindow *window() const { return m_window; }
    void setWindow(QWindow *window);
    Edge edge() const { return m_edge; }
    void setEdge(Edge edge);
    int exclusiveZone() const { return m_exclusiveZone; }
    void setExclusiveZone(int zone);
    int marginStart() const { return m_marginStart; }
    void setMarginStart(int margin);
    int marginEnd() const { return m_marginEnd; }
    void setMarginEnd(int margin);
    bool above() const { return m_above; }
    void setAbove(bool above);
    bool keyboard() const { return m_keyboard; }
    void setKeyboard(bool keyboard);
    QRect inputRect() const { return m_inputRect; }
    void setInputRect(const QRect &rect);
    bool exposed() const { return m_exposed; }

Q_SIGNALS:
    void changed();
    void exposedChanged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void apply();
    void applyMask();
    void placeOnX11();
    void setExposed(bool exposed);

    QPointer<QWindow> m_window;
    Edge m_edge = Right;
    int m_exclusiveZone = 0;
    int m_marginStart = 0;
    int m_marginEnd = 0;
    bool m_above = false;
    bool m_keyboard = false;
    QRect m_inputRect;
    bool m_exposed = false;
    bool m_complete = false;
};
