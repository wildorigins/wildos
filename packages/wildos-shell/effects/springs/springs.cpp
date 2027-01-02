/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "springs.h"

#include "../openfrom.h"

#include <core/output.h>
#include <core/rendertarget.h>
#include <core/renderviewport.h>
#include <effect/effecthandler.h>
#include <opengl/glshadermanager.h>
#include <opengl/openglcontext.h>
#include <wayland/layershell_v1.h>
#include <wayland/surface.h>
#include <wayland_server.h>
#include <window.h>
#include <workspace.h>

#include <QDBusConnection>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLoggingCategory>
#include <QVector2D>

Q_LOGGING_CATEGORY(WILDOS_SPRINGS, "wildos.springs", QtWarningMsg)

static void ensureResources()
{
    Q_INIT_RESOURCE(springs);
}

using namespace KWin;

namespace WildOS
{

namespace
{
const QString objectPath = QStringLiteral("/org/wildos/Springs");
const QString quickSettings = QStringLiteral("Wild OS quick settings");
const QString toastScope = QStringLiteral("wildos-toast-");

// The desktop's half of the springs in wildos-ui's Style.qml, which QML
// can't share with the compositor.
constexpr Feel windowOpen{0.42, 0.84};
constexpr Feel windowMinimise{0.36, 1};
constexpr Feel windowClose{0.22, 1};
constexpr Feel quickOpen{0.38, 0.8};
constexpr Feel quickClose{0.28, 1};
constexpr Feel quickThrown{0.30, 1};
constexpr Feel quickBack{0.36, 0.78};
constexpr Feel toastOpen{0.44, 0.78};
constexpr Feel toastClose{0.36, 1};
constexpr Feel toastThrown{0.32, 1};
constexpr Feel toastBack{0.36, 0.72};

// How far each gives when pulled away from its edge.
constexpr double quickGive = 50;
constexpr double toastGive = 40;

// What a window looks like in its taskbar button, and how round it is.
constexpr double homeWidth = 36;
constexpr double homeHeight = 32;
constexpr double homeRadius = 220;
// Out of something larger than a button, which is the app's icon in the
// middle of the screen: solid sooner, as the icon is already going.
constexpr double iconWidth = 60;
constexpr double iconFade = 6;
constexpr double windowRadius = 12;
constexpr double closeScale = 0.94;

// A frame that took longer than this counts as this long, so a PC busy
// starting an app shows the movement late rather than skipping it.
constexpr std::chrono::milliseconds longestFrame{50};

QString appName(QString id)
{
    if (id.endsWith(QLatin1String(".desktop"))) {
        id.chop(8);
    }
    return id.toLower();
}

double advance(std::chrono::milliseconds &last, std::chrono::milliseconds now)
{
    if (last.count() < 0) {
        last = now;
    }
    // Two screens take turns, each with its own idea of now.
    const auto passed = std::clamp(now - last, std::chrono::milliseconds(0), longestFrame);
    last = std::max(last, now);
    return double(passed.count()) / 1000;
}
}

SpringsEffect::SpringsEffect()
{
    // A layer surface's scope is the one name its window doesn't carry on.
    if (auto *shell = waylandServer() ? waylandServer()->findChild<LayerShellV1Interface *>() : nullptr) {
        connect(shell, &LayerShellV1Interface::surfaceCreated, this, [this](LayerSurfaceV1Interface *layer) {
            SurfaceInterface *surface = layer->surface();
            m_scopes.insert(surface, layer->scope());
            connect(surface, &QObject::destroyed, this, [this, surface] {
                m_scopes.remove(surface);
            });
        });
    }
    connect(effects, &EffectsHandler::windowAdded, this, &SpringsEffect::windowAdded);
    connect(effects, &EffectsHandler::windowClosed, this, &SpringsEffect::windowClosed);
    connect(effects, &EffectsHandler::windowDeleted, this, &SpringsEffect::windowDeleted);
    connect(effects, &EffectsHandler::windowDataChanged, this, &SpringsEffect::dataChanged);
    connect(effects, &EffectsHandler::screenLockingChanged, this, &SpringsEffect::stopAll);
    connect(effects, &EffectsHandler::desktopChanged, this, &SpringsEffect::stopAll);
    connect(effects, &EffectsHandler::activeFullScreenEffectChanged, this, &SpringsEffect::stopAll);
    const auto windows = effects->stackingOrder();
    for (EffectWindow *w : windows) {
        watch(w);
    }
    m_registered = QDBusConnection::sessionBus().registerObject(objectPath, this, QDBusConnection::ExportScriptableSlots);
    if (!m_registered) {
        qCWarning(WILDOS_SPRINGS) << "Something else answers" << objectPath;
    }
}

SpringsEffect::~SpringsEffect()
{
    if (m_registered) {
        QDBusConnection::sessionBus().unregisterObject(objectPath);
    }
    stopAll();
    if (effects->isOpenGLCompositing()) {
        effects->makeOpenGLContextCurrent();
    }
    m_shader.reset();
}

// Reduce motion, or animations off.
bool SpringsEffect::still() const
{
    return effects->animationTimeFactor() < 0.01;
}

Feel SpringsEffect::paced(Feel feel) const
{
    return {feel.response * effects->animationTimeFactor(), feel.damping};
}

// The windows people think of as windows: those with a taskbar button. The
// panels KWin draws itself, such as the layouts under the maximise button,
// say they are normal windows too, but have no button to fly out of.
bool SpringsEffect::flies(EffectWindow *w) const
{
    return w->window() && !w->internalWindow() && w->isManaged() && w->isNormalWindow() && !w->isPopupWindow() && !w->window()->skipTaskbar()
        && !w->transientFor() && panelName(w).isEmpty();
}

QString SpringsEffect::panelName(EffectWindow *w) const
{
    if (SurfaceInterface *surface = w->surface()) {
        const QString scope = m_scopes.value(surface);
        if (scope.startsWith(toastScope)) {
            return scope;
        }
    }
    return w->caption().startsWith(quickSettings) ? quickSettings : QString();
}

void SpringsEffect::watch(EffectWindow *w)
{
    connect(w, &EffectWindow::minimizedChanged, this, &SpringsEffect::minimisedChanged);
}

QRectF SpringsEffect::homeOf(EffectWindow *w) const
{
    QRectF button = w->iconGeometry();
    if (button.isEmpty() && w->screen()) {
        const auto here = m_buttons.value(w->screen()->name());
        button = here.value(appName(w->window()->desktopFileName()));
        if (button.isEmpty()) {
            button = here.value(appName(w->windowClass().section(QLatin1Char(' '), -1)));
        }
        if (button.isEmpty()) {
            button = here.value(QString());
        }
    }
    QPointF at = button.center();
    if (button.isEmpty()) {
        const QRectF screen = w->screen() ? w->screen()->geometryF() : effects->virtualScreenGeometry().toRectF();
        at = QPointF(screen.center().x(), screen.bottom());
    }
    return QRectF(at - QPointF(homeWidth / 2, homeHeight / 2), QSizeF(homeWidth, homeHeight));
}

void SpringsEffect::aim(Flight &f, const QRectF &home, bool atOnce)
{
    const auto go = [&](SpringValue &v, double to) {
        v.to = to;
        v.feel = f.place.feel;
        if (atOnce) {
            v.value = to;
            v.velocity = 0;
        }
    };
    go(f.homeX, home.center().x());
    go(f.homeY, home.center().y());
    go(f.homeWidth, home.width());
    go(f.homeHeight, home.height());
}

SpringsEffect::Flight &SpringsEffect::flight(EffectWindow *w, double from)
{
    const auto found = m_flights.find(w);
    if (found != m_flights.end()) {
        return found->second;
    }
    Flight &f = m_flights[w];
    f.place.value = from;
    f.left = SpringValue{1, 0, 1, windowClose};
    aim(f, homeOf(w), true);
    if (effects->isOpenGLCompositing() && OffscreenEffect::supported()) {
        effects->makeOpenGLContextCurrent();
        if (ensureShader()) {
            redirect(w);
            setShader(w, m_shader.get());
            f.redirected = true;
        }
    }
    return f;
}

void SpringsEffect::land(EffectWindow *w)
{
    const auto found = m_flights.find(w);
    if (found == m_flights.end()) {
        return;
    }
    if (found->second.redirected) {
        unredirect(w);
    }
    // Kept until the end: letting go of a closed window can delete it.
    const auto gone = m_flights.extract(found);
    if (!w->isDeleted() && w->data(WindowAddedGrabRole).value<void *>() == this) {
        w->setData(WindowAddedGrabRole, QVariant());
    }
    w->addRepaintFull();
}

void SpringsEffect::stopAll()
{
    while (!m_flights.empty()) {
        land(m_flights.begin()->first);
    }
    for (auto it = m_panels.begin(); it != m_panels.end();) {
        EffectWindow *w = it->first;
        w->addRepaintFull();
        if (it->second.closing) {
            const auto gone = m_panels.extract(it++);
            continue;
        }
        it->second.away = SpringValue{};
        it->second.moving = false;
        it->second.held = false;
        ++it;
    }
}

void SpringsEffect::windowAdded(EffectWindow *w)
{
    watch(w);
    const QString name = panelName(w);
    if (!name.isEmpty()) {
        Panel &panel = m_panels[w];
        panel.name = name;
        panel.toast = name != quickSettings;
        if (panel.toast) {
            panel.edge = Edge::Right;
        } else {
            // The flyout's title says which side its taskbar is on.
            const QString side = w->caption().section(QLatin1Char(' '), -1);
            panel.edge = side == QLatin1String("left") ? Edge::Left
                : side == QLatin1String("top")         ? Edge::Top
                : side == QLatin1String("right")       ? Edge::Right
                                                       : Edge::Bottom;
        }
        w->setData(WindowAddedGrabRole, QVariant::fromValue(static_cast<void *>(this)));
        w->setData(WindowClosedGrabRole, QVariant::fromValue(static_cast<void *>(this)));
        if (still() || effects->activeFullScreenEffect() || effects->isScreenLocked()) {
            return;
        }
        panel.away.value = travel(w, panel);
        // Opened again while it was still leaving: it turns round where it
        // is, and the one on its way out makes way for it.
        for (auto it = m_panels.begin(); it != m_panels.end(); ++it) {
            if (it->first != w && it->second.closing && it->second.name == name) {
                panel.away.value = it->second.away.value;
                panel.away.velocity = it->second.away.velocity;
                const auto gone = m_panels.extract(it);
                break;
            }
        }
        panel.away.to = 0;
        panel.away.feel = paced(panel.toast ? toastOpen : quickOpen);
        panel.moving = true;
        w->setData(WindowForceBlurRole, true);
        w->setData(WindowForceBackgroundContrastRole, true);
        w->addRepaintFull();
        return;
    }
    if (still() || !flies(w) || w->isMinimized() || !w->isOnCurrentDesktop() || effects->activeFullScreenEffect()
        || effects->isScreenLocked() || w->data(WindowAddedGrabRole).value<void *>()) {
        return;
    }
    w->setData(WindowAddedGrabRole, QVariant::fromValue(static_cast<void *>(this)));
    Flight &f = flight(w, 0);
    f.place.to = 1;
    f.place.feel = paced(windowOpen);
    openFrom(w);
    w->addRepaintFull();
    effects->addRepaintFull();
}

// The two effects hear of a new window in either order, so this runs both
// as it is added and when the place is given.
void SpringsEffect::openFrom(EffectWindow *w)
{
    const auto found = m_flights.find(w);
    const QRectF from = w->data(OpenFromRole).toRectF();
    if (found == m_flights.end() || from.isEmpty() || found->second.closing || found->second.place.to < 1) {
        return;
    }
    aim(found->second, from, found->second.last.count() < 0);
    if (from.width() > iconWidth) {
        found->second.fade = iconFade;
    }
}

void SpringsEffect::dataChanged(EffectWindow *w, int role)
{
    if (role == OpenFromRole) {
        openFrom(w);
        return;
    }
    // Another effect wants this window's opening.
    if (role != WindowAddedGrabRole || !m_flights.contains(w)) {
        return;
    }
    void *by = w->data(WindowAddedGrabRole).value<void *>();
    if (by && by != this) {
        land(w);
    }
}

void SpringsEffect::minimisedChanged(EffectWindow *w)
{
    if (still() || !w->isOnCurrentDesktop() || effects->activeFullScreenEffect() || effects->isScreenLocked() || w->isDeleted()) {
        land(w);
        return;
    }
    const bool down = w->isMinimized();
    const bool flying = m_flights.contains(w);
    Flight &f = flight(w, down ? 1 : 0);
    f.place.to = down ? 0 : 1;
    f.place.feel = paced(down ? windowMinimise : windowOpen);
    aim(f, homeOf(w), !flying);
    // A minimised window isn't drawn unless someone still needs it.
    f.visible = down ? EffectWindowVisibleRef(w, EffectWindow::PAINT_DISABLED_BY_MINIMIZE) : EffectWindowVisibleRef();
    effects->addRepaintFull();
}

void SpringsEffect::windowClosed(EffectWindow *w)
{
    if (const auto found = m_panels.find(w); found != m_panels.end()) {
        Panel &panel = found->second;
        if (still() || effects->activeFullScreenEffect() || effects->isScreenLocked()) {
            const auto gone = m_panels.extract(found);
            return;
        }
        panel.deleted = EffectWindowDeletedRef(w);
        panel.closing = true;
        panel.held = false;
        panel.moving = true;
        panel.away.to = travel(w, panel);
        if (!panel.thrown) {
            panel.away.feel = paced(panel.toast ? toastClose : quickClose);
        }
        w->addRepaintFull();
        return;
    }
    const bool flying = m_flights.contains(w);
    if (!flying && !flies(w)) {
        return;
    }
    if (still() || effects->activeFullScreenEffect() || effects->isScreenLocked() || !w->isOnCurrentDesktop() || (!flying && w->isMinimized())) {
        land(w);
        return;
    }
    if (void *by = w->data(WindowClosedGrabRole).value<void *>(); by && by != this) {
        land(w);
        return;
    }
    w->setData(WindowClosedGrabRole, QVariant::fromValue(static_cast<void *>(this)));
    Flight &f = flight(w, 1);
    if (!flying) {
        f.place.to = 1;
    }
    f.deleted = EffectWindowDeletedRef(w);
    f.closing = true;
    f.left.to = 0;
    f.left.feel = paced(windowClose);
    effects->addRepaintFull();
}

void SpringsEffect::windowDeleted(EffectWindow *w)
{
    m_flights.erase(w);
    m_panels.erase(w);
}

void SpringsEffect::Buttons(const QString &screen, const QString &buttons)
{
    const QJsonObject all = QJsonDocument::fromJson(buttons.toUtf8()).object();
    QHash<QString, QRectF> here;
    for (auto it = all.begin(); it != all.end(); ++it) {
        const QJsonArray r = it->toArray();
        if (r.size() == 4) {
            here.insert(appName(it.key()), QRectF(r[0].toDouble(), r[1].toDouble(), r[2].toDouble(), r[3].toDouble()));
        }
    }
    m_buttons.insert(screen, here);
}

void SpringsEffect::Hold(const QString &panel, double offset)
{
    for (auto &[w, p] : m_panels) {
        if (p.name == panel && !p.closing) {
            p.held = true;
            p.moving = true;
            p.away.value = rubber(offset, p.toast ? toastGive : quickGive);
            p.away.velocity = 0;
            w->addRepaintFull();
            effects->addRepaintFull();
        }
    }
}

void SpringsEffect::LetGo(const QString &panel, double velocity, bool away)
{
    for (auto &[w, p] : m_panels) {
        if (p.name != panel || (!p.held && !p.closing)) {
            continue;
        }
        p.held = false;
        p.last = std::chrono::milliseconds(-1);
        // The speed belongs to the finger, not to the little it gives past
        // its place.
        p.away.velocity = p.away.value < 0 ? 0 : velocity;
        p.thrown = away;
        p.away.to = away ? travel(w, p) : 0;
        p.away.feel = paced(away ? (p.toast ? toastThrown : quickThrown) : (p.toast ? toastBack : quickBack));
        if (still()) {
            p.away.value = p.away.to;
            p.away.velocity = 0;
        }
        effects->addRepaintFull();
    }
}

// Where the edge a panel comes from starts: the taskbar's, or the screen's.
double SpringsEffect::edgeLine(EffectWindow *w, Edge edge) const
{
    const QRectF screen = w->screen() ? w->screen()->geometryF() : effects->virtualScreenGeometry().toRectF();
    double line = edge == Edge::Left ? screen.left() : edge == Edge::Top ? screen.top() : edge == Edge::Right ? screen.right() : screen.bottom();
    const QRectF own = w->frameGeometry();
    const auto windows = effects->stackingOrder();
    for (EffectWindow *bar : windows) {
        if (!bar->isDock() || bar->isDeleted() || bar->screen() != w->screen()) {
            continue;
        }
        const QRectF g = bar->frameGeometry();
        const bool along = edge == Edge::Top || edge == Edge::Bottom ? g.width() > g.height() : g.height() > g.width();
        if (!along) {
            continue;
        }
        if (edge == Edge::Bottom && g.top() >= own.bottom() - 1) {
            line = std::min(line, g.top());
        } else if (edge == Edge::Top && g.bottom() <= own.top() + 1) {
            line = std::max(line, g.bottom());
        } else if (edge == Edge::Left && g.right() <= own.left() + 1) {
            line = std::max(line, g.right());
        } else if (edge == Edge::Right && g.left() >= own.right() - 1) {
            line = std::min(line, g.left());
        }
    }
    return line;
}

// How far a panel goes until it, its shadow included, is out of sight.
double SpringsEffect::travel(EffectWindow *w, const Panel &panel) const
{
    const QRectF own = w->expandedGeometry();
    const Edge edge = panel.edge;
    // A notification leaves the screen itself, over a taskbar at the side.
    const QRectF screen = w->screen() ? w->screen()->geometryF() : effects->virtualScreenGeometry().toRectF();
    const double line = panel.toast ? screen.right() : edgeLine(w, edge);
    switch (edge) {
    case Edge::Left:
        return std::max(0.0, own.right() - line);
    case Edge::Top:
        return std::max(0.0, own.bottom() - line);
    case Edge::Right:
        return std::max(0.0, line - own.left());
    case Edge::Bottom:
        break;
    }
    return std::max(0.0, line - own.top());
}

bool SpringsEffect::isActive() const
{
    if (effects->isScreenLocked()) {
        return false;
    }
    return !m_flights.empty() || std::any_of(m_panels.cbegin(), m_panels.cend(), [](const auto &p) {
        return p.second.moving;
    });
}

int SpringsEffect::requestedEffectChainPosition() const
{
    // As wildos_opening: outside the rounded corners, outline and blur, so
    // the picture that travels is the finished window.
    return 9;
}

void SpringsEffect::prePaintScreen(ScreenPrePaintData &data, std::chrono::milliseconds presentTime)
{
    for (auto &[w, f] : m_flights) {
        const double seconds = advance(f.last, presentTime);
        for (SpringValue *v : {&f.place, &f.homeX, &f.homeY, &f.homeWidth, &f.homeHeight}) {
            v->step(seconds);
        }
        if (f.closing) {
            f.left.step(seconds);
        }
        qCDebug(WILDOS_SPRINGS) << "window" << w->caption() << f.place.value << f.place.velocity << f.left.value << f.homeX.value << f.homeY.value;
    }
    for (auto &[w, p] : m_panels) {
        if (p.moving && !p.held) {
            p.away.step(advance(p.last, presentTime));
            qCDebug(WILDOS_SPRINGS) << "panel" << p.name << p.away.value << p.away.velocity;
        }
    }
    data.mask |= PAINT_SCREEN_WITH_TRANSFORMED_WINDOWS;
    effects->prePaintScreen(data, presentTime);
}

void SpringsEffect::prePaintWindow(EffectWindow *w, WindowPrePaintData &data, std::chrono::milliseconds presentTime)
{
    if (m_flights.contains(w)) {
        data.setTransformed();
        data.setTranslucent();
    } else if (const auto found = m_panels.find(w); found != m_panels.end() && found->second.moving) {
        data.setTransformed();
    }
    effects->prePaintWindow(w, data, presentTime);
}

void SpringsEffect::paintWindow(const RenderTarget &renderTarget, const RenderViewport &viewport, EffectWindow *w, int mask, QRegion region, WindowPaintData &data)
{
    if (const auto found = m_panels.find(w); found != m_panels.end() && found->second.moving) {
        const Panel &p = found->second;
        const double by = p.away.value;
        // Cut off at the edge it comes from, so it doesn't run over the
        // taskbar or onto the next screen.
        QRectF seen = w->screen() ? w->screen()->geometryF() : effects->virtualScreenGeometry().toRectF();
        const double line = p.toast ? seen.right() : edgeLine(w, p.edge);
        switch (p.edge) {
        case Edge::Left:
            data.translate(-by);
            seen.setLeft(line);
            break;
        case Edge::Top:
            data.translate(0, -by);
            seen.setTop(line);
            break;
        case Edge::Right:
            data.translate(by);
            seen.setRight(line);
            break;
        case Edge::Bottom:
            data.translate(0, by);
            seen.setBottom(line);
            break;
        }
        region &= seen.toAlignedRect();
        effects->paintWindow(renderTarget, viewport, w, mask, region, data);
        return;
    }
    const auto found = m_flights.find(w);
    if (found == m_flights.end()) {
        effects->paintWindow(renderTarget, viewport, w, mask, region, data);
        return;
    }
    const Flight &f = found->second;
    const double x = f.place.value;
    const double left = f.closing ? std::clamp(f.left.value, 0.0, 1.0) : 1.0;
    const QRectF frame = w->frameGeometry();
    if (frame.width() > 0 && frame.height() > 0) {
        const double shrink = closeScale + (1 - closeScale) * left;
        const double sx = shrink * std::max(0.01, (f.homeWidth.value + (frame.width() - f.homeWidth.value) * x) / frame.width());
        const double sy = shrink * std::max(0.01, (f.homeHeight.value + (frame.height() - f.homeHeight.value) * x) / frame.height());
        const QPointF home(f.homeX.value, f.homeY.value);
        const QPointF c = home + (frame.center() - home) * x;
        data.setXScale(data.xScale() * sx);
        data.setYScale(data.yScale() * sy);
        data += QPointF(c.x() - frame.width() * sx / 2 - frame.x(), c.y() - frame.height() * sy / 2 - frame.y());
    }
    data.multiplyOpacity(std::clamp(x * f.fade, 0.0, 1.0) * left);
    if (f.redirected) {
        const double scale = viewport.scale();
        const QRectF expanded = w->expandedGeometry();
        const double grown = std::clamp(x, 0.0, 1.0);
        // Full screen and maximised windows have square corners, unless a gap
        // is kept round them (effects/gaps.h).
        const bool gaps = workspace()->property("wildosSnapGap").toDouble() > 0;
        const double end = w->isFullScreen() || (w->window() && w->window()->maximizeMode() == MaximizeFull && !gaps) ? 0 : windowRadius;
        const double most = std::min(frame.width(), frame.height()) / 2;
        ShaderBinder binder(m_shader.get());
        m_shader->setUniform(m_origin, QVector2D((expanded.topLeft() - frame.topLeft()) * scale));
        m_shader->setUniform(m_size, QVector2D(float(expanded.width() * scale), float(expanded.height() * scale)));
        m_shader->setUniform(m_frame, QVector2D(float(frame.width() * scale), float(frame.height() * scale)));
        m_shader->setUniform(m_radius, float(std::min(most, homeRadius + (end - homeRadius) * grown) * scale));
        m_shader->setUniform(m_shadow, float(grown));
    }
    effects->paintWindow(renderTarget, viewport, w, mask, region, data);
}

void SpringsEffect::postPaintScreen()
{
    QList<EffectWindow *> landed;
    for (const auto &[w, f] : m_flights) {
        const bool gone = f.closing && f.left.value < 0.004;
        const bool home = f.place.to == 0 && f.place.value < 0.004;
        if (gone || home || (!f.closing && f.place.settled(0.0008))) {
            landed.append(w);
        }
    }
    for (EffectWindow *w : std::as_const(landed)) {
        land(w);
    }
    for (auto it = m_panels.begin(); it != m_panels.end();) {
        Panel &p = it->second;
        EffectWindow *w = it->first;
        if (p.moving && !p.held && (p.closing ? p.away.value >= p.away.to - 1 : p.away.settled(0.3))) {
            effects->addRepaintFull();
            if (p.closing) {
                const auto gone = m_panels.extract(it++);
                continue;
            }
            // Thrown, but its owner hasn't closed it: it waits out of sight
            // for the little that takes.
            if (!p.thrown) {
                p.moving = false;
                p.last = std::chrono::milliseconds(-1);
                p.away = SpringValue{};
                w->setData(WindowForceBlurRole, QVariant());
                w->setData(WindowForceBackgroundContrastRole, QVariant());
            }
        }
        ++it;
    }
    if (isActive()) {
        effects->addRepaintFull();
    }
    effects->postPaintScreen();
}

bool SpringsEffect::ensureShader()
{
    if (m_shader || m_shaderFailed) {
        return m_shader != nullptr;
    }
    ensureResources();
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
        header += QByteArrayLiteral("#define IN in\n#define TEXTURE texture\n#define FRAG_COLOR fragColor\nout vec4 fragColor;\n");
    } else {
        header += QByteArrayLiteral("#define IN varying\n#define TEXTURE texture2D\n#define FRAG_COLOR gl_FragColor\n");
    }
    QFile file(QStringLiteral(":/wildos/springs/window.frag"));
    if (file.open(QIODevice::ReadOnly)) {
        m_shader = ShaderManager::instance()->generateCustomShader(
            ShaderTrait::MapTexture | ShaderTrait::Modulate | ShaderTrait::AdjustSaturation | ShaderTrait::TransformColorspace, QByteArray(),
            header + file.readAll());
    }
    if (!m_shader || !m_shader->isValid()) {
        qCWarning(WILDOS_SPRINGS) << "window.frag failed to build";
        m_shader.reset();
        m_shaderFailed = true;
        return false;
    }
    m_origin = m_shader->uniformLocation("expandedOrigin");
    m_size = m_shader->uniformLocation("expandedSize");
    m_frame = m_shader->uniformLocation("frameSize");
    m_radius = m_shader->uniformLocation("radius");
    m_shadow = m_shader->uniformLocation("shadow");
    return true;
}

}

KWIN_EFFECT_FACTORY(WildOS::SpringsEffect, "metadata.json")

#include "springs.moc"
