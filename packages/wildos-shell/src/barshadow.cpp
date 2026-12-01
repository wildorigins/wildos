#include "barshadow.h"

#include <QImage>
#include <QMargins>
#include <cmath>

#include <KWindowShadowTile>

BarShadow::BarShadow(QObject *parent)
    : QObject(parent)
{
    m_timer.setSingleShot(true);
    m_timer.setInterval(250);
    connect(&m_timer, &QTimer::timeout, this, &BarShadow::update);
}

BarShadow::~BarShadow()
{
    if (m_shadow.isCreated()) {
        m_shadow.destroy();
    }
}

void BarShadow::setWindow(QWindow *window)
{
    if (m_window == window) {
        return;
    }
    for (const auto &c : std::as_const(m_windowConnections)) {
        disconnect(c);
    }
    m_windowConnections.clear();
    if (m_shadow.isCreated()) {
        m_shadow.destroy();
    }
    m_window = window;
    if (m_window) {
        m_windowConnections << connect(m_window, &QWindow::widthChanged, this, &BarShadow::scheduleUpdate)
                            << connect(m_window, &QWindow::heightChanged, this, &BarShadow::scheduleUpdate)
                            << connect(m_window, &QWindow::visibleChanged, this, &BarShadow::scheduleUpdate)
                            << connect(m_window, &QWindow::screenChanged, this, &BarShadow::scheduleUpdate);
    }
    Q_EMIT windowChanged();
    scheduleUpdate();
}

void BarShadow::setEdge(const QString &edge)
{
    if (m_edge != edge) {
        m_edge = edge;
        Q_EMIT edgeChanged();
        scheduleUpdate();
    }
}

void BarShadow::setColor(const QColor &color)
{
    if (m_color != color) {
        m_color = color;
        Q_EMIT colorChanged();
        scheduleUpdate();
    }
}

void BarShadow::setOffset(int offset)
{
    if (m_offset != offset) {
        m_offset = offset;
        Q_EMIT offsetChanged();
        scheduleUpdate();
    }
}

void BarShadow::setBlur(int blur)
{
    if (m_blur != blur) {
        m_blur = blur;
        Q_EMIT blurChanged();
        scheduleUpdate();
    }
}

void BarShadow::setEnabled(bool enabled)
{
    if (m_enabled != enabled) {
        m_enabled = enabled;
        Q_EMIT enabledChanged();
        scheduleUpdate();
    }
}

QList<qreal> BarShadow::falloff(int offset, int blur)
{
    // The shadow is the bar moved `offset` away and blurred; past the bar's
    // edge the blurred edge of that copy is all that shows.
    const int length = std::max(1, offset + blur);
    const qreal sigma = std::max<qreal>(0.5, blur / 2.0);
    QList<qreal> out;
    out.reserve(length);
    for (int d = 0; d < length; ++d) {
        // Sampled at the pixel's centre.
        const qreal x = (offset - (d + 0.5)) / sigma;
        out << 0.5 * std::erfc(-x / std::sqrt(2.0));
    }
    return out;
}

void BarShadow::scheduleUpdate()
{
    m_timer.start();
}

void BarShadow::update()
{
    if (m_shadow.isCreated()) {
        m_shadow.destroy();
    }
    if (!m_enabled || !m_window || !m_window->isVisible() || m_color.alpha() == 0) {
        return;
    }

    // A bar moved from one edge to another must not keep the old side.
    const KWindowShadowTile::Ptr none;
    m_shadow.setTopTile(none);
    m_shadow.setTopLeftTile(none);
    m_shadow.setTopRightTile(none);
    m_shadow.setLeftTile(none);
    m_shadow.setRightTile(none);
    m_shadow.setBottomTile(none);
    m_shadow.setBottomLeftTile(none);
    m_shadow.setBottomRightTile(none);

    const QList<qreal> f = falloff(m_offset, m_blur);
    const int length = f.size();
    const bool horizontal = m_edge == QLatin1String("top");
    QImage image(horizontal ? 1 : length, horizontal ? length : 1, QImage::Format_ARGB32_Premultiplied);
    for (int i = 0; i < length; ++i) {
        // Leftward shadows (a bar on the right) run from the far end in.
        const int at = m_edge == QLatin1String("right") ? length - 1 - i : i;
        QColor c = m_color;
        c.setAlphaF(m_color.alphaF() * f[i]);
        const QRgb pixel = qPremultiply(c.rgba());
        if (horizontal) {
            image.setPixel(0, at, pixel);
        } else {
            image.setPixel(at, 0, pixel);
        }
    }

    auto tile = KWindowShadowTile::Ptr::create();
    tile->setImage(image);

    // The corner tiles carry the same strip so the shadow reaches the
    // screen's corners.
    if (horizontal) {
        m_shadow.setBottomTile(tile);
        m_shadow.setBottomLeftTile(tile);
        m_shadow.setBottomRightTile(tile);
        m_shadow.setPadding(QMargins(0, 0, 0, length));
    } else if (m_edge == QLatin1String("left")) {
        m_shadow.setRightTile(tile);
        m_shadow.setTopRightTile(tile);
        m_shadow.setBottomRightTile(tile);
        m_shadow.setPadding(QMargins(0, 0, length, 0));
    } else {
        m_shadow.setLeftTile(tile);
        m_shadow.setTopLeftTile(tile);
        m_shadow.setBottomLeftTile(tile);
        m_shadow.setPadding(QMargins(length, 0, 0, 0));
    }
    m_shadow.setWindow(m_window);
    m_shadow.create();
}
