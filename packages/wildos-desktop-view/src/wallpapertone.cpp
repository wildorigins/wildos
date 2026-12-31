#include "wallpapertone.h"

#include <QQuickItemGrabResult>
#include <QQuickWindow>

#include <cmath>

namespace
{
constexpr QSize copySize(96, 54);
// White on a background this light has a contrast of about 2 to 1.
constexpr double paleFrom = 0.48;
// The dark ink on one this dark has no more.
constexpr double darkTo = 0.066;
// White may be hard to read on this much of a name before it changes.
constexpr double paleShare = 0.25;

double linear(int channel)
{
    const double c = channel / 255.0;
    return c <= 0.04045 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
}
}

WallpaperTone::WallpaperTone(QObject *parent)
    : QObject(parent)
{
    // A new wallpaper loads and fades in, so it is looked at twice.
    m_soon.setSingleShot(true);
    m_soon.setInterval(1200);
    m_later.setSingleShot(true);
    m_later.setInterval(5000);
    m_again.setInterval(60000);
    for (QTimer *timer : {&m_soon, &m_later, &m_again}) {
        connect(timer, &QTimer::timeout, this, &WallpaperTone::look);
    }
}

void WallpaperTone::setWallpaper(QQuickItem *wallpaper)
{
    if (m_wallpaper == wallpaper) {
        return;
    }
    if (m_wallpaper) {
        m_wallpaper->disconnect(this);
    }
    m_wallpaper = wallpaper;
    if (wallpaper) {
        connect(wallpaper, &QQuickItem::widthChanged, this, &WallpaperTone::refresh);
        connect(wallpaper, &QQuickItem::heightChanged, this, &WallpaperTone::refresh);
    }
    Q_EMIT wallpaperChanged();
    refresh();
}

void WallpaperTone::setChanging(bool changing)
{
    if (m_changing == changing) {
        return;
    }
    m_changing = changing;
    if (changing) {
        m_again.start();
    } else {
        m_again.stop();
    }
    Q_EMIT changingChanged();
}

void WallpaperTone::refresh()
{
    m_soon.start();
    m_later.start();
}

void WallpaperTone::look()
{
    if (!m_wallpaper || !m_wallpaper->window() || !m_wallpaper->window()->isVisible() || m_wallpaper->width() < 1 || m_wallpaper->height() < 1) {
        return;
    }
    m_grab = m_wallpaper->grabToImage(copySize);
    if (!m_grab) {
        return;
    }
    connect(m_grab.data(), &QQuickItemGrabResult::ready, this, [this] {
        const QImage copy = m_grab->image().convertToFormat(QImage::Format_RGB32);
        if (copy.isNull() || copy == m_copy) {
            return;
        }
        m_copy = copy;
        ++m_revision;
        Q_EMIT revisionChanged();
    });
}

bool WallpaperTone::pale(const QRectF &area) const
{
    if (m_copy.isNull() || !m_wallpaper || m_wallpaper->width() < 1 || m_wallpaper->height() < 1) {
        return false;
    }
    const double across = m_copy.width() / m_wallpaper->width();
    const double down = m_copy.height() / m_wallpaper->height();
    const QRect part = QRectF(area.x() * across, area.y() * down, area.width() * across, area.height() * down).toAlignedRect().intersected(m_copy.rect());
    if (part.isEmpty()) {
        return false;
    }
    // A name can lie across a pale sky and a dark hill. It takes the ink that
    // is lost on less of it: judged by the average, one mostly on the sky
    // stayed white (#898).
    int whiteLost = 0;
    int darkLost = 0;
    for (int y = part.top(); y <= part.bottom(); ++y) {
        for (int x = part.left(); x <= part.right(); ++x) {
            const QRgb pixel = m_copy.pixel(x, y);
            const double light = 0.2126 * linear(qRed(pixel)) + 0.7152 * linear(qGreen(pixel)) + 0.0722 * linear(qBlue(pixel));
            whiteLost += light > paleFrom;
            darkLost += light < darkTo;
        }
    }
    return whiteLost > darkLost && whiteLost > paleShare * part.width() * part.height();
}
