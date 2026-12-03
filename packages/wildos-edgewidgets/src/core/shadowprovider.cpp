#include "shadowprovider.h"

#include <QColor>
#include <QPainter>
#include <QPainterPath>

#include <algorithm>
#include <cmath>
#include <vector>

namespace
{
// One pass of a running-sum box blur over every channel of a premultiplied
// image, along rows or columns. Three passes come close to a Gaussian.
void boxBlur(QImage &image, int radius, bool horizontal)
{
    if (radius < 1) {
        return;
    }
    const int w = image.width();
    const int h = image.height();
    const int lines = horizontal ? h : w;
    const int length = horizontal ? w : h;
    const int window = radius * 2 + 1;
    std::vector<QRgb> line(length);
    for (int l = 0; l < lines; ++l) {
        for (int i = 0; i < length; ++i) {
            line[i] = horizontal ? image.pixel(i, l) : image.pixel(l, i);
        }
        int sum[4] = {0, 0, 0, 0};
        const auto add = [&](int i, int sign) {
            if (i < 0 || i >= length) {
                return;
            }
            const QRgb p = line[i];
            sum[0] += sign * qAlpha(p);
            sum[1] += sign * qRed(p);
            sum[2] += sign * qGreen(p);
            sum[3] += sign * qBlue(p);
        };
        for (int i = -radius; i <= radius; ++i) {
            add(i, 1);
        }
        for (int i = 0; i < length; ++i) {
            const QRgb out = qRgba(sum[1] / window, sum[2] / window, sum[3] / window, sum[0] / window);
            if (horizontal) {
                image.setPixel(i, l, out);
            } else {
                image.setPixel(l, i, out);
            }
            add(i - radius, -1);
            add(i + radius + 1, 1);
        }
    }
}
}

ShadowProvider::ShadowProvider()
    : QQuickImageProvider(QQuickImageProvider::Image)
{
}

QImage ShadowProvider::requestImage(const QString &id, QSize *size, const QSize &)
{
    const QStringList parts = id.split(QLatin1Char('/'));
    const QColor colour = QColor::fromString(QLatin1Char('#') + parts.value(0));
    const int blur = std::clamp(parts.value(1).toInt(), 0, 64);
    const int radius = std::clamp(parts.value(2).toInt(), 0, std::max(0, blur));

    // The fixed edges (2 x blur each: the blur's reach outside the card and
    // its fade inside, which also holds the corner) around a plain middle
    // that BorderImage stretches to the card's length. With the fade wholly
    // in the edges, stretching the middle can't draw lines across the card
    // (a one pixel middle did, at the screen's scale). Matches the QML
    // border, 2 x blur.
    const int pad = blur;
    const int middle = 16;
    const int side = 4 * blur + middle;
    QImage image(side, side, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::transparent);
    {
        QPainter painter(&image);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(Qt::NoPen);
        painter.setBrush(colour);
        painter.drawRoundedRect(QRectF(pad, pad, side - 2 * pad, side - 2 * pad), radius, radius);
    }
    // MultiEffect's blur reaches about its blurMax; three box passes of a
    // third of that each spread about as far.
    const int box = std::max(1, int(std::lround(blur / 3.0)));
    for (int pass = 0; pass < 3; ++pass) {
        boxBlur(image, box, true);
        boxBlur(image, box, false);
    }
    if (size) {
        *size = image.size();
    }
    return image;
}
