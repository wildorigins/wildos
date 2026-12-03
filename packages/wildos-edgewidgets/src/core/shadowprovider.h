#pragma once

#include <QQuickImageProvider>

// Soft card shadows as one small nine-patch image per look, made once and
// shared by every card (image://edgeshadow/AARRGGBB/blur/radius). Each card
// used to draw its shadow through a layer and MultiEffect, which kept an
// offscreen copy of the card and its blur passes at the screen's scale for
// as long as it was shown. A BorderImage stretching this needs neither.
class ShadowProvider : public QQuickImageProvider
{
public:
    ShadowProvider();
    QImage requestImage(const QString &id, QSize *size, const QSize &requestedSize) override;
};
