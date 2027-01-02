/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "ring.h"

#include "../gaps.h"

#include <core/pixelgrid.h>
#include <core/rendertarget.h>
#include <core/renderviewport.h>
#include <effect/effect.h>
#include <effect/effecthandler.h>
#include <opengl/glplatform.h>
#include <opengl/glshader.h>
#include <opengl/glshadermanager.h>
#include <opengl/glvertexbuffer.h>
#include <opengl/openglcontext.h>
#include <window.h>

#include <QFile>
#include <QVector2D>

#include <cmath>

Q_LOGGING_CATEGORY(WILDOS_RING, "wildos.ring", QtWarningMsg)

static void ensureResources()
{
    Q_INIT_RESOURCE(ring);
}

namespace KWin::WildOS
{

bool isMaximisedOrSnapped(EffectWindow *w)
{
    const Window *window = w->window();
    return window && (window->maximizeMode() == MaximizeFull || window->tile() || window->quickTileMode() != QuickTileMode(QuickTileFlag::None))
        && !standsClear(window);
}

void makeRoom(EffectWindow *w, WindowPrePaintData &data, const QRectF &ring)
{
    if (!w->expandedGeometry().toAlignedRect().contains(ring.toAlignedRect())) {
        data.mask |= Effect::PAINT_WINDOW_TRANSFORMED;
    }
}

RingPainter::RingPainter() = default;

RingPainter::~RingPainter()
{
    if (m_shader) {
        effects->makeOpenGLContextCurrent();
        m_shader.reset();
    }
}

bool RingPainter::ensureShader()
{
    if (m_shader) {
        return true;
    }
    if (m_shaderFailed) {
        return false;
    }
    ensureResources();
    QFile file(QStringLiteral(":/wildos/ring/ring.frag"));
    if (!file.open(QIODevice::ReadOnly)) {
        qCWarning(WILDOS_RING) << "Could not read the ring shader";
        m_shaderFailed = true;
        return false;
    }
    // Same choice of dialect as KWin's own generated shaders.
    const auto context = OpenGlContext::currentContext();
    QByteArray header;
    bool modern;
    if (context->isOpenGLES()) {
        modern = context->glslVersion() >= Version(3, 0);
        header = modern ? QByteArrayLiteral("#version 300 es\n") : QByteArray();
        header += QByteArrayLiteral("precision highp float;\n");
    } else {
        modern = context->glslVersion() >= Version(1, 40);
        header = modern ? QByteArrayLiteral("#version 140\n") : QByteArray();
    }
    if (modern) {
        header += QByteArrayLiteral("#define IN in\n#define FRAG_COLOR fragColor\nout vec4 fragColor;\n");
    } else {
        header += QByteArrayLiteral("#define IN varying\n#define FRAG_COLOR gl_FragColor\n");
    }
    // MapTexture only for the generated vertex shader's texcoord, which
    // carries each point's place relative to the frame.
    m_shader = ShaderManager::instance()->generateCustomShader(ShaderTrait::MapTexture | ShaderTrait::TransformColorspace, QByteArray(), header + file.readAll());
    if (!m_shader || !m_shader->isValid()) {
        qCWarning(WILDOS_RING) << "The ring shader failed to build";
        m_shader.reset();
        m_shaderFailed = true;
        return false;
    }
    m_frameSizeLocation = m_shader->uniformLocation("frameSize");
    m_radiusLocation = m_shader->uniformLocation("radius");
    m_insetLocation = m_shader->uniformLocation("inset");
    m_offsetLocation = m_shader->uniformLocation("offset");
    m_mainWidthLocation = m_shader->uniformLocation("mainWidth");
    m_edgeWidthLocation = m_shader->uniformLocation("edgeWidth");
    m_mainColourLocation = m_shader->uniformLocation("mainColour");
    m_edgeColourLocation = m_shader->uniformLocation("edgeColour");
    m_devicePixelLocation = m_shader->uniformLocation("devicePixel");
    return true;
}

static void appendRect(GLVertex2D *map, int &index, const QRectF &r, qreal scale)
{
    if (r.width() <= 0 || r.height() <= 0) {
        return;
    }
    const QVector2D tl(r.left(), r.top());
    const QVector2D tr(r.right(), r.top());
    const QVector2D br(r.right(), r.bottom());
    const QVector2D bl(r.left(), r.bottom());
    const float s = scale;
    for (const QVector2D &p : {tl, br, bl, tl, tr, br}) {
        map[index++] = GLVertex2D{.position = p * s, .texcoord = p};
    }
}

void RingPainter::draw(const RenderTarget &renderTarget, const RenderViewport &viewport, EffectWindow *w, const QRegion &region, const WindowPaintData &data, const Ring &ring)
{
    if (!ensureShader()) {
        return;
    }

    const qreal scale = viewport.scale();
    const QRectF frame = snapToPixels(w->frameGeometry(), scale);
    const qreal reach = ring.offset + ring.width + ring.edgeWidth + 1.0;

    // Four strips round the frame, so the shader runs only where the ring
    // can be and never across the window itself. Outside the frame they
    // reach in as far as the corner radius, where the ring curves in.
    const QRectF local(0, 0, frame.width(), frame.height());
    const QRectF outer = ring.inset ? local : local.adjusted(-reach, -reach, reach, reach);
    const qreal in = ring.inset ? reach : ring.radius;
    const QRectF inner = local.adjusted(in, in, -in, -in);

    GLVertexBuffer *vbo = GLVertexBuffer::streamingBuffer();
    vbo->reset();
    vbo->setAttribLayout(std::span(GLVertexBuffer::GLVertex2DLayout), sizeof(GLVertex2D));
    const auto map = vbo->map<GLVertex2D>(24);
    if (!map) {
        return;
    }
    int count = 0;
    appendRect(map->data(), count, QRectF(outer.left(), outer.top(), outer.width(), inner.top() - outer.top()), scale);
    appendRect(map->data(), count, QRectF(outer.left(), inner.bottom(), outer.width(), outer.bottom() - inner.bottom()), scale);
    appendRect(map->data(), count, QRectF(outer.left(), inner.top(), inner.left() - outer.left(), inner.height()), scale);
    appendRect(map->data(), count, QRectF(inner.right(), inner.top(), outer.right() - inner.right(), inner.height()), scale);
    vbo->unmap();
    vbo->bindArrays();

    ShaderBinder binder(m_shader.get());
    QMatrix4x4 mvp = viewport.projectionMatrix();
    mvp.translate(std::round(frame.x() * scale), std::round(frame.y() * scale));
    m_shader->setUniform(GLShader::Mat4Uniform::ModelViewProjectionMatrix, mvp * data.toMatrix(scale));
    m_shader->setColorspaceUniforms(ColorDescription::sRGB, renderTarget.colorDescription(), RenderingIntent::Perceptual);
    m_shader->setUniform(m_frameSizeLocation, QVector2D(frame.width(), frame.height()));
    m_shader->setUniform(m_radiusLocation, float(ring.radius));
    m_shader->setUniform(m_insetLocation, ring.inset ? 1.0f : 0.0f);
    m_shader->setUniform(m_offsetLocation, float(ring.offset));
    m_shader->setUniform(m_mainWidthLocation, float(ring.width));
    m_shader->setUniform(m_edgeWidthLocation, float(ring.edgeWidth));
    m_shader->setUniform(m_mainColourLocation, ring.colour);
    m_shader->setUniform(m_edgeColourLocation, ring.edgeColour);
    m_shader->setUniform(m_devicePixelLocation, float(1.0 / scale));

    const bool clipping = region != infiniteRegion();
    const QRegion clipRegion = clipping ? viewport.mapToRenderTarget(region) : infiniteRegion();
    if (clipping) {
        glEnable(GL_SCISSOR_TEST);
    }
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
    vbo->draw(clipRegion, GL_TRIANGLES, 0, count, clipping);
    glDisable(GL_BLEND);
    if (clipping) {
        glDisable(GL_SCISSOR_TEST);
    }
    vbo->unbindArrays();
}

}
