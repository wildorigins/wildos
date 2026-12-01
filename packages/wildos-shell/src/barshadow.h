#pragma once

#include <QColor>
#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QTimer>
#include <QWindow>

#include <KWindowShadow>

// The soft shadow the top bar casts on the desktop (boards 4.15 and 4.20:
// "0 10px 28px" black, red in Overclock). It falls outside the panel's
// window, so only KWin can draw it, from tiles handed over with the
// window. Plasma gives a panel the theme's shadow only while it draws the
// theme's background, which the top bar never does.
//
// The bar runs from one screen edge to the other, so only the side facing
// the desktop has a shadow, and that side is a straight edge: one strip of
// the blurred fall-off is enough.
class BarShadow : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QWindow *window READ window WRITE setWindow NOTIFY windowChanged)
    // The screen edge the bar sits along: "top", "left" or "right".
    Q_PROPERTY(QString edge READ edge WRITE setEdge NOTIFY edgeChanged)
    Q_PROPERTY(QColor color READ color WRITE setColor NOTIFY colorChanged)
    // CSS box-shadow figures, in pixels: how far the shadow is pushed away
    // from the bar, and its blur radius.
    Q_PROPERTY(int offset READ offset WRITE setOffset NOTIFY offsetChanged)
    Q_PROPERTY(int blur READ blur WRITE setBlur NOTIFY blurChanged)
    Q_PROPERTY(bool enabled READ enabled WRITE setEnabled NOTIFY enabledChanged)

public:
    explicit BarShadow(QObject *parent = nullptr);
    ~BarShadow() override;

    QWindow *window() const { return m_window; }
    void setWindow(QWindow *window);
    QString edge() const { return m_edge; }
    void setEdge(const QString &edge);
    QColor color() const { return m_color; }
    void setColor(const QColor &color);
    int offset() const { return m_offset; }
    void setOffset(int offset);
    int blur() const { return m_blur; }
    void setBlur(int blur);
    bool enabled() const { return m_enabled; }
    void setEnabled(bool enabled);

    // The shadow's strength at each pixel away from the bar's edge, as the
    // browser draws a box-shadow: a Gaussian blur of the edge, sigma half
    // the blur radius. Public for the tests.
    static QList<qreal> falloff(int offset, int blur);

Q_SIGNALS:
    void windowChanged();
    void edgeChanged();
    void colorChanged();
    void offsetChanged();
    void blurChanged();
    void enabledChanged();

private:
    void scheduleUpdate();
    void update();

    QPointer<QWindow> m_window;
    QString m_edge = QStringLiteral("top");
    QColor m_color = QColor(0, 0, 0, 51);
    int m_offset = 10;
    int m_blur = 28;
    bool m_enabled = true;
    KWindowShadow m_shadow;
    // Plasma takes a panel's shadow away whenever it reconsiders its own
    // (size, place, theme), which removes this one too; it is put back
    // after every such change.
    QTimer m_timer;
    QList<QMetaObject::Connection> m_windowConnections;
};
