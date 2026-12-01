/*
    SPDX-FileCopyrightText: 2026 Wild OS Developers <dev@wildos.io>

    SPDX-License-Identifier: GPL-2.0-or-later
*/

#include "docked.h"
#include "dockedbus.h"

#include <core/output.h>
#include <effect/effecthandler.h>
#include <input_event.h>
#include <main.h>
#include <pointer_input.h>
#include <virtualdesktops.h>
#include <window.h>
#include <workspace.h>

#include <KConfigGroup>
#include <KSharedConfig>

#include <QAction>
#include <QDBusConnection>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickImageProvider>
#include <QQuickWindow>
#include <QSaveFile>
#include <QStandardPaths>

#include <algorithm>
#include <cmath>

Q_LOGGING_CATEGORY(WILDOS_DOCKED, "wildos.docked", QtWarningMsg)

namespace WildOS
{

using namespace Docked;

namespace
{
const QString configGroup = QStringLiteral("Effect-wildos_docked");
const QString busService = QStringLiteral("org.wildos.Docked");
// The model's gaps: wallpaper showing between windows, or a hairline.
constexpr double gapOn = 8;
constexpr double gapOff = 2;
// The model's timings.
constexpr int zoomMs = 420;
constexpr int holdGroupMs = 750;
constexpr int holdTrailMs = 480;
constexpr qreal dragStart = 5;
// After signing in, how long a saved layout keeps a place for each window
// that has not come back yet, for session restore and for apps people open
// again themselves. A place that waits takes no room meanwhile.
constexpr int restoreGraceMs = 10 * 60 * 1000;
// A 2 px gap is too thin to catch; the pointer may be this close to it.
constexpr double gutterReach = 4;

QString layoutFile()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/wildos/docked-windows.json");
}

// Apps that never join the layout: the shell, the sign-out screen, the
// password and permission prompts, the screenshot tool and the clipboard
// panel. They are surfaces of the desktop, not windows to arrange.
bool shellApp(const QString &id)
{
    static const QStringList ids = {
        QStringLiteral("plasmashell"),
        QStringLiteral("org.kde.plasmashell"),
        QStringLiteral("org.kde.krunner"),
        QStringLiteral("krunner"),
        QStringLiteral("ksmserver-logout-greeter"),
        QStringLiteral("org.kde.ksmserver"),
        QStringLiteral("org.kde.polkit-kde-authentication-agent-1"),
        QStringLiteral("polkit-kde-authentication-agent-1"),
        QStringLiteral("org.kde.kwin.killer"),
        QStringLiteral("org.kde.xwaylandvideobridge"),
        QStringLiteral("xwaylandvideobridge"),
        QStringLiteral("org.wildos.security"),
        QStringLiteral("wildos-dialogs"),
        QStringLiteral("org.wildos.screenshot"),
        QStringLiteral("org.wildos.clipboard"),
        QStringLiteral("org.wildos.edgewidgets"),
        QStringLiteral("org.wildos.portal"),
    };
    return ids.contains(id);
}

// Windows mode's apps arrive through FreeRDP as RemoteApp windows whose
// place and size Windows itself sets and keeps re-sending; docking them
// would fight it, and they draw their own Windows frames.
bool windowsModeApp(KWin::Window *window)
{
    const QString cls = window->resourceClass().toLower();
    return cls.startsWith(QLatin1String("wildos-winmode-")) || cls.startsWith(QLatin1String("rail:"));
}

class IconProvider : public QQuickImageProvider
{
public:
    explicit IconProvider(std::function<QIcon(const QString &)> lookup)
        : QQuickImageProvider(QQuickImageProvider::Pixmap)
        , m_lookup(std::move(lookup))
    {
    }

    QPixmap requestPixmap(const QString &id, QSize *size, const QSize &requestedSize) override
    {
        const QSize want = requestedSize.isValid() ? requestedSize : QSize(32, 32);
        const QIcon icon = m_lookup(id.section(QLatin1Char('/'), 0, 0));
        QPixmap pixmap = icon.isNull() ? QIcon::fromTheme(QStringLiteral("application-x-executable")).pixmap(want) : icon.pixmap(want);
        if (size) {
            *size = pixmap.size();
        }
        return pixmap;
    }

private:
    std::function<QIcon(const QString &)> m_lookup;
};

QVariantMap rectMap(const QRectF &r)
{
    return {{QStringLiteral("x"), r.x()}, {QStringLiteral("y"), r.y()}, {QStringLiteral("width"), r.width()}, {QStringLiteral("height"), r.height()}};
}
}

DockedBus::DockedBus(DockedEffect *effect)
    : m_effect(effect)
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.registerObject(QStringLiteral("/Docked"), this, QDBusConnection::ExportScriptableContents);
    bus.registerService(busService);
    connect(effect, &DockedEffect::trailsChanged, this, [this] {
        Q_EMIT TrailsChanged(Trails());
    });
    connect(effect, &DockedEffect::trailHot, this, &DockedBus::TrailHot);
}

DockedBus::~DockedBus()
{
    QDBusConnection bus = QDBusConnection::sessionBus();
    bus.unregisterService(busService);
    bus.unregisterObject(QStringLiteral("/Docked"));
}

QString DockedBus::Trails() const
{
    return QString::fromUtf8(QJsonDocument(QJsonObject::fromVariantMap(m_effect->trails())).toJson(QJsonDocument::Compact));
}

void DockedBus::StepIn()
{
    m_effect->stepIn();
}

void DockedBus::StepOut()
{
    m_effect->stepOut();
}

void DockedBus::StepTo(const QString &screen, int depth)
{
    m_effect->stepTo(screen, depth);
}

void DockedBus::SetTrailGeometry(const QString &screen, double panelWidth, double panelHeight, const QString &rects)
{
    QList<QPair<QRectF, int>> list;
    for (const auto &value : QJsonDocument::fromJson(rects.toUtf8()).array()) {
        const QJsonArray a = value.toArray();
        if (a.size() == 5) {
            list.append({QRectF(a[0].toDouble(), a[1].toDouble(), a[2].toDouble(), a[3].toDouble()), a[4].toInt()});
        }
    }
    m_effect->setTrailGeometry(screen, QSizeF(panelWidth, panelHeight), list);
}

DockedEffect::DockedEffect()
    // Ahead of the global shortcuts, so Super + Page Up and Page Down step
    // out and in while this is on instead of KWin's maximise and minimise.
    : KWin::InputEventFilter(KWin::InputFilterOrder::TabBox)
    , m_easing(QEasingCurve::BezierSpline)
{
    // The model's cubic-bezier(.22, 1, .3, 1): fast out, settling without
    // passing its mark.
    m_easing.addCubicBezierSegment(QPointF(0.22, 1), QPointF(0.3, 1), QPointF(1, 1));

    m_relayoutTimer.setSingleShot(true);
    m_relayoutTimer.setInterval(0);
    connect(&m_relayoutTimer, &QTimer::timeout, this, &DockedEffect::relayout);
    m_saveTimer.setSingleShot(true);
    m_saveTimer.setInterval(1000);
    connect(&m_saveTimer, &QTimer::timeout, this, &DockedEffect::save);
    m_restoreTimer.setSingleShot(true);
    m_restoreTimer.setInterval(restoreGraceMs);
    connect(&m_restoreTimer, &QTimer::timeout, this, [this] {
        m_model.dropPlaceholders();
        m_model.clean(keptGroups());
        relayout();
        save();
    });
    m_dwell.setSingleShot(true);
    connect(&m_dwell, &QTimer::timeout, this, [this] {
        auto action = std::move(m_dwellAction);
        m_dwellAction = nullptr;
        if (action) {
            action();
        }
    });

    reconfigure(ReconfigureAll);
    load();

    KWin::Workspace *ws = KWin::workspace();
    connect(ws, &KWin::Workspace::windowAdded, this, &DockedEffect::windowAdded);
    connect(ws, &KWin::Workspace::windowRemoved, this, &DockedEffect::windowRemoved);
    connect(ws, &KWin::Workspace::windowActivated, this, &DockedEffect::windowActivated);
    connect(ws, &KWin::Workspace::currentDesktopChanged, this, [this] {
        dockCurrentDesktop();
        relayout();
    });
    connect(ws, &KWin::Workspace::outputsChanged, this, &DockedEffect::scheduleRelayout);
    // The room windows have changes with everything that reserves an edge
    // (the taskbar's size, place and hiding, edge widgets that windows stop
    // at, any panel). KWin recomputes it in a rearrange and has no signal
    // after, so the areas are read again just after one starts.
    connect(ws, &KWin::Workspace::aboutToRearrange, this, [this] {
        QTimer::singleShot(0, this, &DockedEffect::checkWorkAreas);
    });
    connect(ws, &KWin::Workspace::stackingOrderChanged, this, [this] {
        if (!m_restacking) {
            QTimer::singleShot(0, this, &DockedEffect::restack);
        }
    });
    connect(KWin::effects, &KWin::EffectsHandler::sessionStateChanged, this, &DockedEffect::sessionStateChanged);
    KWin::input()->installInputEventFilter(this);
    m_bus = std::make_unique<DockedBus>(this);
    // The workspace makes its shortcuts as it starts and effects may load
    // first; the keys try again when they are used.
    QTimer::singleShot(0, this, &DockedEffect::takeOverActions);

    bool anyOpen = false;
    for (KWin::Window *window : ws->windows()) {
        watch(window);
        anyOpen = anyOpen || dockable(window);
    }
    dockCurrentDesktop();
    if (anyOpen) {
        // Turned on in a running session: the windows that are open have
        // found their saved places; places nobody came back to go now.
        m_model.dropPlaceholders();
        m_model.clean(keptGroups());
    } else {
        m_restoreTimer.start();
    }
    relayout();
}

DockedEffect::~DockedEffect()
{
    KWin::input()->uninstallInputEventFilter(this);
    giveBackActions();
    clearOverrideCursor();
    m_relayoutTimer.stop();
    const bool leaving = m_quitting || KWin::kwinApp()->isTerminating() || QCoreApplication::closingDown();
    if (!leaving) {
        save();
    }
    m_visibleRefs.clear();
    for (auto &[key, frame] : m_frames) {
        delete frame.view;
    }
    m_frames.clear();
    delete m_overlay;
    m_overlay = nullptr;
    // Turned off: every window goes back where it was before it docked. At
    // the end of a session the windows are left alone; the saved layout is
    // what matters then.
    if (!leaving) {
        const auto docked = m_docked;
        for (const auto &[window, tracked] : docked) {
            undock(window, true);
        }
    }
    for (auto &[window, connections] : m_watched) {
        for (const auto &c : connections) {
            disconnect(c);
        }
    }
    m_engine.reset();
}

void DockedEffect::reconfigure(ReconfigureFlags)
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("kwinrc"));
    config->reparseConfiguration();
    const bool gaps = config->group(configGroup).readEntry("Gaps", true);
    if (gaps != m_gaps) {
        m_gaps = gaps;
        scheduleRelayout();
    }
}

double DockedEffect::gap() const
{
    return m_gaps ? gapOn : gapOff;
}

// Joins the layout: normal, resizable windows that belong to one desktop.
// Floats: dialogs and anything with a parent (KWin keeps them over it, and
// they follow it when it is tucked away), pop-ups, fixed-size windows,
// windows kept on top or below, ones on every desktop or left off the
// taskbar, windows that open full screen (games), the desktop's own
// surfaces and Windows mode's RemoteApp windows. A docked window that goes
// full screen keeps its place and returns to it.
bool DockedEffect::dockable(KWin::Window *window) const
{
    if (!window || window->isDeleted() || window->isInternal() || window->isUnmanaged() || !window->isClient()) {
        return false;
    }
    if (!window->isNormalWindow() || window->isTransient() || window->isModal() || window->isSpecialWindow() || window->isPopupWindow()) {
        return false;
    }
    if (window->skipTaskbar() || window->isOnAllDesktops() || window->desktops().size() != 1 || window->keepAbove() || window->keepBelow()) {
        return false;
    }
    if (!window->isResizable()) {
        return false;
    }
    const QSizeF min = window->minSize();
    const QSizeF max = window->maxSize();
    if (max.width() > 0 && max.height() > 0 && max.width() < 32767 && min == max) {
        return false;
    }
    if (shellApp(appIdOf(window)) || shellApp(window->resourceName()) || windowsModeApp(window)) {
        return false;
    }
    return true;
}

QString DockedEffect::appIdOf(KWin::Window *window) const
{
    const QString desktop = window->desktopFileName();
    return desktop.isEmpty() ? window->resourceClass() : desktop;
}

QString DockedEffect::treeKey(KWin::VirtualDesktop *desktop, KWin::Output *output) const
{
    return desktop->id() + QLatin1Char('|') + output->name();
}

DockedEffect::Tree *DockedEffect::treeFor(KWin::VirtualDesktop *desktop, KWin::Output *output, bool create)
{
    if (!desktop || !output) {
        return nullptr;
    }
    const QString key = treeKey(desktop, output);
    auto it = m_trees.find(key);
    if (it == m_trees.end()) {
        if (!create && !m_model.isRoot(key)) {
            return nullptr;
        }
        m_model.addRoot(key, QCoreApplication::translate("DockedWindows", "Desktop"));
        it = m_trees.emplace(key, Tree{key, desktop, output, {key}}).first;
    }
    it->second.desktop = desktop;
    it->second.output = output;
    return &it->second;
}

DockedEffect::Tree *DockedEffect::treeOf(const QString &rootId)
{
    const auto it = m_trees.find(rootId);
    return it == m_trees.end() ? nullptr : &it->second;
}

DockedEffect::Tree *DockedEffect::activeTree()
{
    return treeFor(KWin::VirtualDesktopManager::self()->currentDesktop(), KWin::workspace()->activeOutput(), true);
}

DockedEffect::Tree *DockedEffect::treeAt(const QPointF &pos)
{
    return treeFor(KWin::VirtualDesktopManager::self()->currentDesktop(), KWin::workspace()->outputAt(pos), true);
}

QRectF DockedEffect::workArea(const Tree &tree) const
{
    return KWin::workspace()->clientArea(KWin::MaximizeArea, tree.output, tree.desktop);
}

QString DockedEffect::focusLevel(const Tree &tree) const
{
    return tree.path.isEmpty() ? tree.rootId : tree.path.last();
}

QStringList DockedEffect::keptGroups() const
{
    QStringList keep;
    for (const auto &[key, tree] : m_trees) {
        keep += tree.path;
    }
    return keep;
}

DockedEffect::Tracked *DockedEffect::trackedOf(KWin::Window *window)
{
    const auto it = m_docked.find(window);
    return it == m_docked.end() ? nullptr : &it->second;
}

KWin::Window *DockedEffect::windowOf(const QString &entryId) const
{
    for (const auto &[window, tracked] : m_docked) {
        if (tracked.entryId == entryId) {
            return window;
        }
    }
    return nullptr;
}

QString DockedEffect::titleOf(const QString &entryId) const
{
    if (KWin::Window *window = windowOf(entryId)) {
        const QString caption = window->captionNormal();
        return caption.isEmpty() ? window->caption() : caption;
    }
    const Entry *e = m_model.entry(entryId);
    return e ? e->title : QString();
}

QString DockedEffect::iconUrl(const QString &entryId) const
{
    KWin::Window *window = windowOf(entryId);
    // The icon's cache key changes with the icon, so a new one is fetched.
    const qint64 key = window ? window->icon().cacheKey() : 0;
    return QStringLiteral("image://dockedicon/%1/%2").arg(entryId).arg(key);
}

void DockedEffect::watch(KWin::Window *window)
{
    if (m_watched.count(window) || window->isInternal()) {
        return;
    }
    QList<QMetaObject::Connection> c;
    const auto changed = [this, window] {
        recheck(window);
    };
    c << connect(window, &KWin::Window::fullScreenChanged, this, changed);
    c << connect(window, &KWin::Window::keepAboveChanged, this, changed);
    c << connect(window, &KWin::Window::keepBelowChanged, this, changed);
    c << connect(window, &KWin::Window::desktopsChanged, this, changed);
    c << connect(window, &KWin::Window::outputChanged, this, changed);
    c << connect(window, &KWin::Window::skipTaskbarChanged, this, changed);
    c << connect(window, &KWin::Window::captionChanged, this, [this, window] {
        reclaim(window);
        scheduleRelayout();
    });
    c << connect(window, &KWin::Window::desktopFileNameChanged, this, [this, window] {
        reclaim(window);
    });
    c << connect(window, &KWin::Window::iconChanged, this, &DockedEffect::scheduleRelayout);
    c << connect(window, &KWin::Window::minimizedChanged, this, &DockedEffect::scheduleRelayout);
    c << connect(window, &KWin::Window::maximizedChanged, this, [this, window] {
        if (m_docked.count(window) && !m_applying) {
            scheduleRelayout();
        }
    });
    c << connect(window, &KWin::Window::frameGeometryChanged, this, [this, window] {
        // Something other than the layout moved a docked window (a snap
        // key, the app itself): it goes back.
        if (m_docked.count(window) && !m_applying && !window->isFullScreen() && !(window->isInteractiveMove() || window->isInteractiveResize())) {
            scheduleRelayout();
        }
    });
    c << connect(window, &KWin::Window::interactiveMoveResizeStarted, this, [this, window] {
        Tracked *tracked = trackedOf(window);
        if (!tracked || !window->isInteractiveMove()) {
            return;
        }
        // Moving a docked window by its own title bar or Alt and drag carries
        // it like its tab, so it docks where it is dropped.
        const bool byPointer = (KWin::input()->qtButtonStates() & Qt::LeftButton);
        const QString entry = tracked->entryId;
        QTimer::singleShot(0, this, [this, window, entry, byPointer] {
            if (window->isInteractiveMove() || window->isInteractiveResize()) {
                window->cancelInteractiveMoveResize();
            }
            if (byPointer) {
                beginDrag(entry);
            }
        });
    });
    c << connect(window, &KWin::Window::interactiveMoveResizeFinished, this, &DockedEffect::scheduleRelayout);
    m_watched[window] = c;
}

void DockedEffect::windowAdded(KWin::Window *window)
{
    watch(window);
    if (dockable(window) && !window->isFullScreen()) {
        dock(window);
        return;
    }
    // A dialog for a window that is tucked away in a tab or a group brings
    // that window forward, so the dialog is seen with what it belongs to.
    KWin::Window *parent = window->transientFor();
    while (parent && parent->transientFor()) {
        parent = parent->transientFor();
    }
    if (parent && m_docked.count(parent) && parent->isHidden()) {
        navigateTo(parent);
    }
}

void DockedEffect::windowRemoved(KWin::Window *window)
{
    if (auto it = m_watched.find(window); it != m_watched.end()) {
        for (const auto &c : it->second) {
            disconnect(c);
        }
        m_watched.erase(it);
    }
    releaseRef(window);
    auto it = m_docked.find(window);
    if (it == m_docked.end()) {
        return;
    }
    const QString entry = it->second.entryId;
    m_docked.erase(it);
    if (m_quitting || KWin::kwinApp()->isTerminating()) {
        // Signing out, or KWin itself going: the window keeps its place for
        // when it comes back.
        m_model.park(entry);
        return;
    }
    if (m_restoreTimer.isActive()) {
        // Just after signing in, apps that session restore starts can close
        // and open again; the place waits for the window, taking no room.
        m_model.park(entry);
        relayout();
        return;
    }
    // Not saved: signing out closes every window one by one before KWin
    // goes, and KWin 6.3 does not say a Wayland session is ending, so the
    // saved layout only changes for what the person does. A window closed
    // now leaves a place in it that takes no room and is let go later.
    m_model.remove(entry);
    m_model.clean(keptGroups());
    relayout();
}

void DockedEffect::releaseRef(KWin::Window *window)
{
    if (KWin::EffectWindow *ew = window ? window->effectWindow() : nullptr) {
        m_visibleRefs.erase(ew);
        m_placements.remove(ew);
        m_panes.remove(ew);
        m_damageWatched.remove(ew);
    }
}

void DockedEffect::windowActivated(KWin::Window *window)
{
    if (m_applying || !window) {
        return;
    }
    if (m_docked.count(window)) {
        navigateTo(window);
    }
}

void DockedEffect::navigateTo(KWin::Window *window)
{
    Tracked *tracked = trackedOf(window);
    if (!tracked) {
        return;
    }
    const QStringList chain = m_model.levelPath(tracked->entryId);
    if (chain.isEmpty()) {
        return;
    }
    Tree *tree = treeOf(chain.first());
    if (!tree) {
        return;
    }
    // Each group on the way down is the tab its row shows, so the zoom has
    // a picture to grow from.
    for (int i = 1; i < chain.size(); i++) {
        m_model.activate(chain[i]);
    }
    const Model::Location where = m_model.locate(tracked->entryId);
    const bool switchesTab = where.stack && m_model.shownTab(where.stack) != tracked->entryId;
    m_model.activate(tracked->entryId);
    if (tree->path != chain) {
        // One level in or out zooms as stepping does; further jumps cut.
        const bool near = std::abs(chain.size() - tree->path.size()) == 1
            && (chain.mid(0, tree->path.size()) == tree->path || tree->path.mid(0, chain.size()) == chain);
        setPath(*tree, chain, near);
    } else if (switchesTab || window->isHidden()) {
        relayout();
    }
}

void DockedEffect::recheck(KWin::Window *window)
{
    if (m_applying) {
        return;
    }
    Tracked *tracked = trackedOf(window);
    if (!tracked) {
        if (dockable(window) && !window->isFullScreen()) {
            dock(window);
        }
        return;
    }
    if (window->isFullScreen()) {
        // Full screen over everything; its place waits for it.
        return;
    }
    if (window->keepAbove() || window->keepBelow() || window->isOnAllDesktops() || window->skipTaskbar() || window->desktops().size() != 1) {
        undock(window, true);
        return;
    }
    // Moved to another desktop or screen: it opens in that one's layout.
    const QString key = treeKey(window->desktops().constFirst(), window->output());
    if (m_model.rootOf(tracked->entryId) != key && !m_drag) {
        Tree *tree = treeFor(window->desktops().constFirst(), window->output(), true);
        if (tree && tree->desktop != m_trees[m_model.rootOf(tracked->entryId)].desktop) {
            m_model.open(focusLevel(*tree), tracked->entryId);
            tracked->rootId = tree->rootId;
            m_model.clean(keptGroups());
        }
    }
    scheduleRelayout();
}

void DockedEffect::dock(KWin::Window *window)
{
    if (m_docked.count(window)) {
        return;
    }
    Tree *tree = treeFor(window->desktops().constFirst(), window->output(), true);
    if (!tree) {
        return;
    }
    Tracked tracked;
    tracked.window = window;
    tracked.rootId = tree->rootId;
    tracked.floating = window->moveResizeGeometry();
    tracked.noBorder = window->noBorder();
    tracked.maximize = int(window->requestedMaximizeMode());
    const QString appId = appIdOf(window);
    const QString caption = window->captionNormal();
    const QString claimed = m_model.claim(tree->rootId, appId, caption);
    if (!claimed.isEmpty()) {
        Entry *e = m_model.entry(claimed);
        e->placeholder = false;
        e->title = caption;
        tracked.entryId = claimed;
        if (m_model.rootOf(claimed) != tree->rootId) {
            m_model.open(focusLevel(*tree), claimed);
        }
        // Back in its place, and the tab its row shows, as a window that
        // has just opened is in front.
        m_model.activate(claimed);
    } else {
        Entry *e = m_model.addWindow(appId, caption);
        tracked.entryId = e->id;
        tracked.fresh = true;
        m_model.open(focusLevel(*tree), e->id);
    }
    // The tab row is the title bar now. Apps that draw their own keep it.
    if (window->userCanSetNoBorder()) {
        window->setNoBorder(true);
    }
    m_docked[window] = tracked;
    m_model.clean(keptGroups());
    relayout();
    scheduleSave();
}

// Some apps name themselves a moment after their window appears (Calendar
// starts as its launcher and becomes Mail). A window that found no saved
// place at first looks again then, and moves into the place it had.
void DockedEffect::reclaim(KWin::Window *window)
{
    Tracked *tracked = trackedOf(window);
    if (!tracked || !tracked->fresh || m_model.placeholders().isEmpty()) {
        return;
    }
    const QString claimed = m_model.claim(tracked->rootId, appIdOf(window), window->captionNormal());
    if (claimed.isEmpty()) {
        return;
    }
    const QString old = tracked->entryId;
    Entry *e = m_model.entry(claimed);
    e->placeholder = false;
    e->title = window->captionNormal();
    tracked->entryId = claimed;
    tracked->fresh = false;
    m_model.remove(old);
    m_model.clean(keptGroups());
    relayout();
    scheduleSave();
}

void DockedEffect::undock(KWin::Window *window, bool restoreGeometry)
{
    auto it = m_docked.find(window);
    if (it == m_docked.end()) {
        return;
    }
    const Tracked tracked = it->second;
    m_docked.erase(it);
    releaseRef(window);
    m_model.remove(tracked.entryId);
    if (!window || window->isDeleted()) {
        return;
    }
    const bool wasApplying = m_applying;
    m_applying = true;
    window->setHidden(false);
    if (restoreGeometry) {
        if (window->userCanSetNoBorder()) {
            window->setNoBorder(tracked.noBorder);
        }
        if (!window->isFullScreen()) {
            if (tracked.maximize != int(KWin::MaximizeRestore)) {
                window->maximize(KWin::MaximizeMode(tracked.maximize));
            } else {
                window->moveResize(tracked.floating);
            }
        }
    }
    m_applying = wasApplying;
    if (!wasApplying && KWin::workspace()) {
        m_model.clean(keptGroups());
        scheduleRelayout();
        scheduleSave();
    }
}

void DockedEffect::dockCurrentDesktop()
{
    KWin::VirtualDesktop *current = KWin::VirtualDesktopManager::self()->currentDesktop();
    for (KWin::Window *window : KWin::workspace()->windows()) {
        if (!m_docked.count(window) && dockable(window) && !window->isFullScreen() && window->desktops().contains(current)) {
            dock(window);
        }
    }
}

void DockedEffect::checkWorkAreas()
{
    for (const auto &[key, tree] : m_trees) {
        if (tree.desktop && tree.output && m_workAreas.value(key) != workArea(tree)) {
            scheduleRelayout();
            return;
        }
    }
}

void DockedEffect::scheduleRelayout()
{
    if (!m_relayoutTimer.isActive()) {
        m_relayoutTimer.start();
    }
}

void DockedEffect::forEachLevel(const QString &levelId, const std::function<void(const QString &)> &visit) const
{
    const Entry *level = m_model.entry(levelId);
    if (!level || !level->group) {
        return;
    }
    visit(levelId);
    m_model.forEachStack(level->root.get(), [&](Node *stack) {
        for (const QString &tab : std::as_const(stack->tabs)) {
            const Entry *e = m_model.entry(tab);
            if (e && e->group) {
                forEachLevel(tab, visit);
            }
        }
    });
}

void DockedEffect::relayout()
{
    if (m_zoom.running) {
        // The zoom finishes first; the layout is applied as it lands.
        return;
    }
    m_relayoutTimer.stop();
    KWin::Workspace *ws = KWin::workspace();
    if (!ws) {
        return;
    }
    m_applying = true;
    QList<KWin::Window *> show;
    QList<KWin::Window *> hide;
    QSet<QString> liveFrames;
    for (auto &[key, tree] : m_trees) {
        if (!tree.desktop || !tree.output) {
            continue;
        }
        // A path through a group that has gone ends where it went.
        QStringList valid{tree.rootId};
        for (int i = 1; i < tree.path.size(); i++) {
            const Model::Location where = m_model.locate(tree.path[i]);
            if (!where.group || where.group->id != valid.last()) {
                break;
            }
            valid.append(tree.path[i]);
        }
        if (valid != tree.path) {
            tree.path = valid;
        }
        m_workAreas[key] = workArea(tree);
        forEachLevel(tree.rootId, [&](const QString &level) {
            placeLevel(tree, level, show, hide, liveFrames);
        });
    }
    // Shown first, so hiding the window in use hands focus to one in view
    // rather than to one tucked away.
    for (KWin::Window *window : std::as_const(show)) {
        window->setHidden(false);
    }
    for (KWin::Window *window : std::as_const(hide)) {
        window->setHidden(true);
    }
    for (auto it = m_frames.begin(); it != m_frames.end();) {
        if (!liveFrames.contains(it->first)) {
            destroyFrame(it->second);
            it = m_frames.erase(it);
        } else {
            ++it;
        }
    }
    m_applying = false;
    restack();
    updateVisibleRefs();
    computePlacements();
    KWin::effects->addRepaintFull();
    emitTrails();
}

void DockedEffect::placeLevel(Tree &tree, const QString &levelId, QList<KWin::Window *> &show, QList<KWin::Window *> &hide, QSet<QString> &frames)
{
    const bool current = levelId == focusLevel(tree);
    const LevelLayout layout = m_model.layout(levelId, workArea(tree), gap());
    for (const StackPlace &place : layout.stacks) {
        const Node *stack = m_model.node(place.stackId);
        if (!stack) {
            continue;
        }
        const QString shown = m_model.shownTab(stack);
        for (const QString &tab : stack->tabs) {
            KWin::Window *window = windowOf(tab);
            if (!window) {
                continue;
            }
            if (!window->isFullScreen() && !(window->isInteractiveMove() || window->isInteractiveResize())) {
                if (window->requestedMaximizeMode() != KWin::MaximizeRestore) {
                    window->maximize(KWin::MaximizeRestore);
                }
                if (window->requestedTile()) {
                    window->requestTile(nullptr);
                }
                // An app held at its minimum size is left there, or asking
                // again would go back and forth with it.
                const QRectF held(place.body.topLeft(), place.body.size().expandedTo(window->minSize()));
                if (window->moveResizeGeometry() != place.body && window->frameGeometry() != held) {
                    window->moveResize(place.body);
                }
            }
            if (current && tab == shown && !window->isMinimized()) {
                show.append(window);
            } else {
                hide.append(window);
            }
        }
        syncFrame(tree, levelId, place, current, show, hide, frames);
    }
}

void DockedEffect::ensureEngine()
{
    if (m_engine) {
        return;
    }
    m_engine = std::make_unique<QQmlEngine>();
    m_engine->addImageProvider(QStringLiteral("dockedicon"), new IconProvider([this](const QString &entryId) {
        KWin::Window *window = windowOf(entryId);
        return window ? window->icon() : QIcon();
    }));
}

DockedEffect::Frame *DockedEffect::frameFor(const QString &stackId, const QString &rootId)
{
    auto it = m_frames.find(stackId);
    if (it != m_frames.end()) {
        return &it->second;
    }
    ensureEngine();
    QQmlComponent component(m_engine.get(), QUrl(QStringLiteral("qrc:/wildos/docked/TabRow.qml")));
    QObject *object = component.create();
    auto view = qobject_cast<QQuickWindow *>(object);
    if (!view) {
        qCWarning(WILDOS_DOCKED) << "Tab row did not load:" << component.errors();
        delete object;
        return nullptr;
    }
    view->setProperty("controller", QVariant::fromValue<QObject *>(this));
    view->setProperty("stackId", stackId);
    // KWin puts its own windows over everything, menus and dialogs too; an
    // outline sits with ordinary windows, where the tab row belongs.
    view->setProperty("__kwin_outline", true);
    view->setProperty("KWIN_SKIP_CLOSE_ANIMATION", true);
    Frame frame;
    frame.stackId = stackId;
    frame.rootId = rootId;
    frame.view = view;
    return &m_frames.emplace(stackId, std::move(frame)).first->second;
}

void DockedEffect::destroyFrame(Frame &frame)
{
    if (frame.window) {
        releaseRef(frame.window);
    }
    // Often this row's own button asked for the change that ends it, and
    // its click is still being handled.
    if (frame.view) {
        frame.view->hide();
        frame.view->deleteLater();
    }
    frame.view = nullptr;
}

QVariantMap DockedEffect::frameModel(const QString &stackId) const
{
    const Node *stack = m_model.node(stackId);
    QVariantMap model;
    if (!stack) {
        return model;
    }
    const QString shown = m_model.shownTab(stack);
    QVariantList tabs;
    for (const QString &tab : m_model.shownTabs(stack)) {
        const Entry *e = m_model.entry(tab);
        KWin::Window *window = windowOf(tab);
        tabs.append(QVariantMap{
            {QStringLiteral("id"), tab},
            {QStringLiteral("title"), titleOf(tab)},
            {QStringLiteral("icon"), e && e->group ? QString() : iconUrl(tab)},
            {QStringLiteral("group"), e && e->group},
            {QStringLiteral("minimised"), window && window->isMinimized()},
        });
    }
    const Entry *active = m_model.entry(shown);
    KWin::Window *activeWindow = windowOf(shown);
    QString kind = QStringLiteral("app");
    if (tabs.isEmpty()) {
        kind = QStringLiteral("empty");
    } else if (active && active->group) {
        kind = QStringLiteral("group");
    } else if (activeWindow && activeWindow->isMinimized()) {
        kind = QStringLiteral("minimised");
    }
    model[QStringLiteral("tabs")] = tabs;
    model[QStringLiteral("active")] = shown;
    model[QStringLiteral("kind")] = kind;
    model[QStringLiteral("activeTitle")] = titleOf(shown);
    model[QStringLiteral("activeIcon")] = active && !active->group ? iconUrl(shown) : QString();
    return model;
}

void DockedEffect::syncFrame(Tree &tree, const QString &levelId, const StackPlace &place, bool current, QList<KWin::Window *> &show,
                             QList<KWin::Window *> &hide, QSet<QString> &frames)
{
    const Node *stack = m_model.node(place.stackId);
    const QStringList shown = m_model.shownTabs(stack);
    // A row whose windows have not come back yet stays empty wallpaper; an
    // empty group someone is looking at says so.
    const bool emptyHere = shown.isEmpty() && current && levelId != tree.rootId;
    if (shown.isEmpty() && !emptyHere) {
        return;
    }
    Frame *frame = frameFor(place.stackId, tree.rootId);
    if (!frame) {
        return;
    }
    frames.insert(place.stackId);
    const QVariantMap model = frameModel(place.stackId);
    const bool tall = model[QStringLiteral("kind")].toString() != QLatin1String("app");
    const QRectF rect = tall ? place.rect : QRectF(place.rect.topLeft(), QSizeF(place.rect.width(), Model::tabRowHeight));
    frame->view->setProperty("model", model);
    frame->view->setProperty("level", levelId);
    if (frame->view->geometry() != rect.toRect()) {
        frame->view->setGeometry(rect.toRect());
    }
    frame->rect = rect;
    frame->tall = tall;
    if (!frame->view->isVisible()) {
        frame->view->show();
    }
    if (!frame->window) {
        frame->window = KWin::workspace()->findInternal(frame->view);
        if (frame->window) {
            frame->window->setSkipTaskbar(true);
            frame->window->setSkipSwitcher(true);
            frame->window->setSkipPager(true);
        }
    }
    if (frame->window) {
        if (frame->window->desktops() != QList<KWin::VirtualDesktop *>{tree.desktop}) {
            frame->window->setDesktops({tree.desktop});
        }
        (current ? show : hide).append(frame->window);
    }
}

// Tab rows sit under every window and floating windows over the docked
// ones, so a dialog, a fixed-size tool or a picture in picture is never
// lost behind the layout.
void DockedEffect::restack()
{
    KWin::Workspace *ws = KWin::workspace();
    if (!ws || m_restacking) {
        return;
    }
    const QList<KWin::Window *> order = ws->stackingOrder();
    KWin::VirtualDesktop *current = KWin::VirtualDesktopManager::self()->currentDesktop();
    int firstDocked = -1;
    int lastDocked = -1;
    int lastFrame = -1;
    // A group's pane is drawn over by what is inside it, so tab rows go
    // from the top level at the bottom up to the deepest group.
    bool framesInOrder = true;
    int previousDepth = -1;
    QList<KWin::Window *> floaters;
    QList<QPair<int, KWin::Window *>> frames;
    for (int i = 0; i < order.size(); i++) {
        KWin::Window *w = order[i];
        if (m_docked.count(w)) {
            if (firstDocked < 0) {
                firstDocked = i;
            }
            lastDocked = i;
        } else if (w->isInternal()) {
            for (const auto &[id, frame] : m_frames) {
                if (frame.window == w) {
                    const Entry *level = m_model.levelOf(id);
                    const int depth = !level || m_model.isRoot(level->id) ? 0 : int(m_model.levelPath(level->id).size());
                    framesInOrder = framesInOrder && depth >= previousDepth;
                    previousDepth = depth;
                    frames.append({depth, w});
                    lastFrame = i;
                }
            }
        }
    }
    if (firstDocked < 0) {
        return;
    }
    for (int i = 0; i < lastDocked; i++) {
        KWin::Window *w = order[i];
        if (!m_docked.count(w) && !w->isInternal() && w->isClient() && w->isNormalWindow() && !w->isTransient() && w->isShown()
            && w->isOnDesktop(current) && w->layer() == KWin::NormalLayer && !w->isFullScreen()) {
            floaters.append(w);
        }
    }
    if (lastFrame < firstDocked && framesInOrder && floaters.isEmpty()) {
        return;
    }
    // Each lowered window goes under the rest, so the deepest goes first.
    std::stable_sort(frames.begin(), frames.end(), [](const auto &a, const auto &b) {
        return a.first > b.first;
    });
    m_restacking = true;
    {
        KWin::StackingUpdatesBlocker blocker(ws);
        for (const auto &[depth, frame] : std::as_const(frames)) {
            ws->lowerWindow(frame);
        }
        for (KWin::Window *w : std::as_const(floaters)) {
            ws->raiseWindow(w);
        }
    }
    m_restacking = false;
}

QList<KWin::Window *> DockedEffect::windowsOfLevel(const QString &levelId, bool shownOnly) const
{
    QList<KWin::Window *> out;
    const Entry *level = m_model.entry(levelId);
    if (!level) {
        return out;
    }
    m_model.forEachStack(level->root.get(), [&](Node *stack) {
        const QStringList tabs = shownOnly ? QStringList{m_model.shownTab(stack)} : stack->tabs;
        for (const QString &tab : tabs) {
            if (KWin::Window *w = windowOf(tab)) {
                out.append(w);
            }
        }
    });
    return out;
}

DockedEffect::Affine DockedEffect::paneTransform(const Tree &tree, const QRectF &body) const
{
    // The group's level fitted whole inside the pane, a little in from its
    // edge so the pane's outline stays clear.
    const QRectF area = workArea(tree);
    const QRectF box = body.adjusted(3, 3, -3, -3);
    if (area.isEmpty() || box.isEmpty()) {
        return {};
    }
    const qreal s = std::min(box.width() / area.width(), box.height() / area.height());
    const QPointF topLeft = box.center() - QPointF(area.width() * s, area.height() * s) / 2;
    return {s, topLeft - area.topLeft() * s};
}

DockedEffect::Affine DockedEffect::levelChain(const Tree &tree, const QString &levelId) const
{
    const QStringList chain = m_model.levelPath(levelId) << levelId;
    Affine a;
    for (int i = 1; i < chain.size(); i++) {
        const QString parent = chain[i - 1];
        const Model::Location where = m_model.locate(chain[i]);
        if (!where.stack) {
            break;
        }
        const LevelLayout layout = m_model.layout(parent, workArea(tree), gap());
        for (const StackPlace &place : layout.stacks) {
            if (place.stackId == where.stack->id) {
                a = a.after(paneTransform(tree, place.body));
                break;
            }
        }
    }
    return a;
}

DockedEffect::Affine DockedEffect::camera(const Tree &tree, const QString &levelId) const
{
    if (levelId == tree.rootId) {
        return {};
    }
    const Affine chain = levelChain(tree, levelId);
    return {1 / chain.scale, -chain.offset / chain.scale};
}

KWin::EffectWindow *DockedEffect::desktopWindow(KWin::Output *output) const
{
    for (KWin::Window *w : KWin::workspace()->windows()) {
        if (w->isDesktop() && w->output() == output && w->effectWindow()) {
            return w->effectWindow();
        }
    }
    return nullptr;
}

void DockedEffect::visitPainted(const Tree &tree, const QString &levelId, const Affine &affine, const QRectF &clip, QSet<KWin::EffectWindow *> *painted)
{
    const LevelLayout layout = m_model.layout(levelId, workArea(tree), gap());
    const bool plain = affine.identity() && clip.isNull();
    for (const StackPlace &place : layout.stacks) {
        const Node *stack = m_model.node(place.stackId);
        const auto frameIt = m_frames.find(place.stackId);
        KWin::EffectWindow *frameWindow = nullptr;
        if (frameIt != m_frames.end() && frameIt->second.window) {
            frameWindow = frameIt->second.window->effectWindow();
        }
        if (frameWindow) {
            if (painted) {
                painted->insert(frameWindow);
            } else if (!plain) {
                m_placements.insert(frameWindow, {affine, clip});
            }
        }
        const QString shown = m_model.shownTab(stack);
        const Entry *e = m_model.entry(shown);
        if (!e) {
            continue;
        }
        if (!e->group) {
            KWin::Window *w = windowOf(shown);
            if (w && w->effectWindow() && !w->isMinimized()) {
                // An app that will not shrink to its place (a minimum size
                // larger than it) is cut off at its edge rather than drawn
                // over its neighbour.
                const bool overflows = !w->isFullScreen() && !place.body.adjusted(-1, -1, 1, 1).contains(w->frameGeometry());
                QRectF windowClip = clip;
                if (overflows) {
                    const QRectF tile = affine.map(place.body);
                    windowClip = clip.isNull() ? tile : clip.intersected(tile);
                }
                if (painted) {
                    painted->insert(w->effectWindow());
                } else if (!plain || overflows) {
                    m_placements.insert(w->effectWindow(), {affine, windowClip});
                }
            }
            continue;
        }
        const Affine inner = affine.after(paneTransform(tree, place.body));
        QRectF innerClip = affine.map(place.body);
        if (!clip.isNull()) {
            innerClip = innerClip.intersected(clip);
        }
        if (frameWindow && !painted) {
            m_panes.insert(frameWindow, {inner, inner.map(workArea(tree)).intersected(innerClip), tree.output});
        }
        visitPainted(tree, shown, inner, innerClip, painted);
    }
}

QSet<KWin::EffectWindow *> DockedEffect::paintedWindows()
{
    QSet<KWin::EffectWindow *> painted;
    KWin::VirtualDesktop *current = KWin::VirtualDesktopManager::self()->currentDesktop();
    for (const auto &[key, tree] : m_trees) {
        if (tree.desktop != current) {
            continue;
        }
        const bool zooming = m_zoom.running && m_zoom.rootId == key;
        visitPainted(tree, zooming ? tree.rootId : focusLevel(tree), {}, {}, &painted);
    }
    return painted;
}

void DockedEffect::updateVisibleRefs()
{
    const QSet<KWin::EffectWindow *> painted = paintedWindows();
    for (auto it = m_visibleRefs.begin(); it != m_visibleRefs.end();) {
        if (!painted.contains(it->first)) {
            it = m_visibleRefs.erase(it);
        } else {
            ++it;
        }
    }
    for (KWin::EffectWindow *w : painted) {
        if (!m_visibleRefs.count(w)) {
            // Shown in a group's picture while tucked away: KWin keeps
            // drawing it and keeps the app drawing, so the picture is live.
            m_visibleRefs.emplace(w, std::make_unique<KWin::EffectWindowVisibleRef>(w, KWin::EffectWindow::PAINT_DISABLED));
        }
        if (!m_damageWatched.contains(w)) {
            m_damageWatched.insert(w);
            connect(w, &KWin::EffectWindow::windowDamaged, this, [this](KWin::EffectWindow *damaged) {
                const auto it = m_placements.constFind(damaged);
                if (it != m_placements.constEnd()) {
                    QRectF r = it->affine.map(damaged->expandedGeometry());
                    if (!it->clip.isNull()) {
                        r = r.intersected(it->clip);
                    }
                    KWin::effects->addRepaint(r.toAlignedRect());
                }
            });
        }
    }
}

void DockedEffect::computePlacements()
{
    m_placements.clear();
    m_panes.clear();
    KWin::VirtualDesktop *current = KWin::VirtualDesktopManager::self()->currentDesktop();
    for (const auto &[key, tree] : m_trees) {
        if (tree.desktop != current || !tree.output) {
            continue;
        }
        if (m_zoom.running && m_zoom.rootId == key) {
            // The model's zoom: the scale and the shift each move straight
            // from where they were to where they end, eased.
            const qreal e = m_easing.valueForProgress(m_zoom.progress);
            const QRectF area = workArea(tree);
            const auto shift = [&](const Affine &cam) {
                return (area.topLeft() * (1 - cam.scale) - cam.offset) / cam.scale;
            };
            const qreal k = m_zoom.from.scale + (m_zoom.to.scale - m_zoom.from.scale) * e;
            const QPointF x = shift(m_zoom.from) + (shift(m_zoom.to) - shift(m_zoom.from)) * e;
            const Affine cam{k, area.topLeft() * (1 - k) - x * k};
            visitPainted(tree, tree.rootId, cam, tree.output->geometryF(), nullptr);
        } else {
            visitPainted(tree, focusLevel(tree), {}, {}, nullptr);
        }
    }
}

void DockedEffect::prePaintScreen(KWin::ScreenPrePaintData &data, std::chrono::milliseconds presentTime)
{
    if (m_zoom.running) {
        if (m_zoom.start.count() < 0) {
            m_zoom.start = presentTime;
        }
        const qreal duration = std::max(1.0, zoomMs * KWin::effects->animationTimeFactor());
        m_zoom.progress = std::clamp(qreal((presentTime - m_zoom.start).count()) / duration, 0.0, 1.0);
        computePlacements();
    }
    if (!m_placements.isEmpty() || !m_panes.isEmpty() || m_zoom.running) {
        data.mask |= PAINT_SCREEN_WITH_TRANSFORMED_WINDOWS;
    }
    KWin::effects->prePaintScreen(data, presentTime);
}

void DockedEffect::postPaintScreen()
{
    if (m_zoom.running) {
        if (m_zoom.progress >= 1) {
            finishZoom();
        } else {
            KWin::effects->addRepaintFull();
        }
    }
    KWin::effects->postPaintScreen();
}

void DockedEffect::prePaintWindow(KWin::EffectWindow *w, KWin::WindowPrePaintData &data, std::chrono::milliseconds presentTime)
{
    if (m_placements.contains(w)) {
        data.setTransformed();
    }
    KWin::effects->prePaintWindow(w, data, presentTime);
}

void DockedEffect::paintWindow(const KWin::RenderTarget &renderTarget, const KWin::RenderViewport &viewport, KWin::EffectWindow *w, int mask, QRegion region,
                               KWin::WindowPaintData &data)
{
    const auto it = m_placements.constFind(w);
    const Placement placement = it == m_placements.constEnd() ? Placement{} : *it;
    const Affine &a = placement.affine;
    if (!a.identity()) {
        // After whatever earlier effects did to the window (the minimise
        // animation, a glide), so the whole of it moves into the picture.
        const QPointF pos = w->pos();
        const QPointF moved(data.xTranslation(), data.yTranslation());
        const QPointF target = a.map(pos + moved);
        data.setXScale(data.xScale() * a.scale);
        data.setYScale(data.yScale() * a.scale);
        data.setXTranslation(target.x() - pos.x());
        data.setYTranslation(target.y() - pos.y());
    }
    if (!placement.clip.isNull()) {
        const QRegion clip(placement.clip.toAlignedRect());
        region = (mask & PAINT_WINDOW_TRANSFORMED) ? clip : region & clip;
    }
    KWin::effects->paintWindow(renderTarget, viewport, w, mask, region, data);

    // A group's pane: the desktop picture behind its windows, as the little
    // screen it is.
    const auto pane = m_panes.constFind(w);
    if (pane != m_panes.constEnd()) {
        KWin::EffectWindow *desktop = desktopWindow(pane->output);
        if (desktop) {
            KWin::WindowPaintData d;
            const QPointF pos = desktop->pos();
            const QPointF target = pane->desktop.map(pos);
            d.setXScale(pane->desktop.scale);
            d.setYScale(pane->desktop.scale);
            d.setXTranslation(target.x() - pos.x());
            d.setYTranslation(target.y() - pos.y());
            const QRectF picture = pane->picture;
            KWin::effects->drawWindow(renderTarget, viewport, desktop, mask | PAINT_WINDOW_TRANSFORMED, QRegion(picture.toAlignedRect()), d);
        }
    }
}

bool DockedEffect::isActive() const
{
    return !m_placements.isEmpty() || !m_panes.isEmpty() || m_zoom.running;
}

// After the effects that move single windows (the minimise animation, the
// glide), so a window in a group's picture carries their motion with it.
int DockedEffect::requestedEffectChainPosition() const
{
    return 60;
}

bool DockedEffect::blocksDirectScanout() const
{
    return m_zoom.running;
}

void DockedEffect::setPath(Tree &tree, const QStringList &path, bool animate)
{
    if (path == tree.path || path.isEmpty()) {
        return;
    }
    for (int i = 1; i < path.size(); i++) {
        m_model.activate(path[i]);
    }
    const qreal factor = KWin::effects->animationTimeFactor();
    if (!animate || factor <= 0 || m_zoom.running) {
        if (m_zoom.running) {
            finishZoom();
        }
        tree.path = path;
        m_model.clean(keptGroups());
        relayout();
        focusLevelWindow(tree);
        return;
    }
    // Every level from the top is drawn for the zoom; the tab rows of all
    // of them already exist.
    relayout();
    m_zoom.running = true;
    m_zoom.rootId = tree.rootId;
    m_zoom.start = std::chrono::milliseconds(-1);
    m_zoom.from = camera(tree, focusLevel(tree));
    m_zoom.to = camera(tree, path.last());
    m_zoom.finalPath = path;
    m_zoom.progress = 0;
    tree.path = path;
    updateVisibleRefs();
    computePlacements();
    emitTrails();
    KWin::effects->addRepaintFull();
}

void DockedEffect::finishZoom()
{
    if (!m_zoom.running) {
        return;
    }
    m_zoom.running = false;
    Tree *tree = treeOf(m_zoom.rootId);
    m_model.clean(keptGroups());
    relayout();
    if (tree) {
        focusLevelWindow(*tree);
    }
    KWin::effects->addRepaintFull();
}

void DockedEffect::focusLevelWindow(Tree &tree)
{
    const Entry *level = m_model.entry(focusLevel(tree));
    if (!level) {
        return;
    }
    Node *stack = level->lastStack.isEmpty() ? nullptr : m_model.node(level->lastStack);
    if (!stack || m_model.levelOf(stack->id) != level) {
        stack = m_model.firstStack(level->root.get());
    }
    KWin::Window *target = stack ? windowOf(m_model.shownTab(stack)) : nullptr;
    if (!target) {
        // A row showing a group: the first window shown anywhere here.
        const QList<KWin::Window *> shown = windowsOfLevel(level->id, true);
        target = shown.isEmpty() ? nullptr : shown.first();
    }
    if (target && !target->isHidden()) {
        m_applying = true;
        KWin::workspace()->activateWindow(target);
        m_applying = false;
    }
}

void DockedEffect::stepIn()
{
    Tree *tree = activeTree();
    if (!tree || m_zoom.running) {
        return;
    }
    const Entry *level = m_model.entry(focusLevel(*tree));
    if (!level) {
        return;
    }
    // The group in the row last used, else the first group in view.
    QString group;
    if (Node *stack = level->lastStack.isEmpty() ? nullptr : m_model.node(level->lastStack)) {
        const Entry *e = m_model.entry(m_model.shownTab(stack));
        if (e && e->group) {
            group = e->id;
        }
    }
    if (group.isEmpty()) {
        const LevelLayout layout = m_model.layout(level->id, workArea(*tree), gap());
        for (const StackPlace &place : layout.stacks) {
            const Entry *e = m_model.entry(m_model.shownTab(m_model.node(place.stackId)));
            if (e && e->group) {
                group = e->id;
                break;
            }
        }
    }
    if (!group.isEmpty()) {
        setPath(*tree, tree->path + QStringList{group}, true);
        scheduleSave();
    }
}

void DockedEffect::stepOut()
{
    Tree *tree = activeTree();
    if (tree && tree->path.size() > 1 && !m_zoom.running) {
        setPath(*tree, tree->path.mid(0, tree->path.size() - 1), true);
        scheduleSave();
    }
}

void DockedEffect::stepTo(const QString &outputName, int depth)
{
    KWin::VirtualDesktop *current = KWin::VirtualDesktopManager::self()->currentDesktop();
    for (auto &[key, tree] : m_trees) {
        if (tree.desktop == current && tree.output && tree.output->name() == outputName) {
            if (depth >= 0 && depth < tree.path.size() - 1) {
                setPath(tree, tree.path.mid(0, depth + 1), true);
                scheduleSave();
            }
            return;
        }
    }
}

QVariantMap DockedEffect::trails() const
{
    QVariantMap out;
    KWin::VirtualDesktop *current = KWin::VirtualDesktopManager::self()->currentDesktop();
    for (const auto &[key, tree] : m_trees) {
        if (tree.desktop != current || !tree.output) {
            continue;
        }
        QStringList names;
        for (const QString &id : tree.path) {
            const Entry *e = m_model.entry(id);
            names.append(e ? e->title : QString());
        }
        out[tree.output->name()] = names;
    }
    return out;
}

void DockedEffect::emitTrails()
{
    Q_EMIT trailsChanged();
}

void DockedEffect::setTrailGeometry(const QString &outputName, const QSizeF &panelSize, const QList<QPair<QRectF, int>> &rects)
{
    m_trailGeometry[outputName] = {panelSize, rects};
}

int DockedEffect::trailIndexAt(KWin::Output *output, const QPointF &pos) const
{
    if (!output) {
        return -1;
    }
    const auto it = m_trailGeometry.constFind(output->name());
    if (it == m_trailGeometry.constEnd() || it->rects.isEmpty()) {
        return -1;
    }
    for (KWin::Window *w : KWin::workspace()->windows()) {
        if (!w->isDock() || w->output() != output) {
            continue;
        }
        const QRectF frame = w->frameGeometry();
        if (std::abs(frame.width() - it->panelSize.width()) > 2 || std::abs(frame.height() - it->panelSize.height()) > 2) {
            continue;
        }
        for (const auto &[rect, depth] : it->rects) {
            if (rect.translated(frame.topLeft()).contains(pos)) {
                return depth;
            }
        }
    }
    return -1;
}

void DockedEffect::activateTab(const QString &entryId)
{
    const Model::Location where = m_model.locate(entryId);
    if (!where.stack) {
        return;
    }
    m_model.activate(entryId);
    if (KWin::Window *window = windowOf(entryId)) {
        relayout();
        if (window->isMinimized()) {
            window->setMinimized(false);
        }
        m_applying = true;
        KWin::workspace()->activateWindow(window);
        m_applying = false;
    } else {
        relayout();
    }
    scheduleSave();
}

void DockedEffect::useRow(const QString &stackId)
{
    m_model.setLastStack(stackId);
}

void DockedEffect::restore(const QString &entryId)
{
    if (KWin::Window *window = windowOf(entryId)) {
        window->setMinimized(false);
        KWin::workspace()->activateWindow(window);
    }
}

void DockedEffect::closeTab(const QString &entryId)
{
    const Entry *e = m_model.entry(entryId);
    if (!e) {
        return;
    }
    QList<KWin::Window *> windows;
    if (e->group) {
        forEachLevel(entryId, [&](const QString &level) {
            for (KWin::Window *w : windowsOfLevel(level, false)) {
                windows.append(w);
            }
        });
    } else if (KWin::Window *w = windowOf(entryId)) {
        windows.append(w);
    }
    // Each app is asked, as a title bar's close button would; one with
    // unsaved work can still say no.
    for (KWin::Window *w : std::as_const(windows)) {
        if (w->isCloseable()) {
            w->closeWindow();
        }
    }
}

void DockedEffect::groupRow(const QString &stackId)
{
    if (m_model.makeGroup(stackId, m_model.nextGroupName()).isEmpty()) {
        return;
    }
    m_model.setLastStack(stackId);
    relayout();
    scheduleSave();
}

void DockedEffect::ungroupRow(const QString &stackId)
{
    if (!m_model.ungroup(stackId)) {
        return;
    }
    m_model.clean(keptGroups());
    relayout();
    scheduleSave();
}

void DockedEffect::stepIntoRow(const QString &stackId)
{
    const Node *stack = m_model.node(stackId);
    const Entry *level = m_model.levelOf(stackId);
    const Entry *group = stack ? m_model.entry(m_model.shownTab(stack)) : nullptr;
    if (!group || !group->group || !level || m_zoom.running) {
        return;
    }
    Tree *tree = treeOf(m_model.rootOf(level->id));
    if (tree && focusLevel(*tree) == level->id) {
        m_model.setLastStack(stackId);
        setPath(*tree, tree->path + QStringList{group->id}, true);
        scheduleSave();
    }
}

void DockedEffect::beginDrag(const QString &entryId)
{
    if (!m_model.entry(entryId) || m_drag || m_zoom.running) {
        return;
    }
    Drag drag;
    drag.entryId = entryId;
    drag.title = titleOf(entryId);
    drag.iconUrl = m_model.entry(entryId)->group ? QString() : iconUrl(entryId);
    m_drag = drag;
    setOverrideCursor(Qt::ClosedHandCursor);
    const QPointF pos = KWin::input()->pointer()->pos();
    showOverlay(KWin::workspace()->outputAt(pos));
    updateDrag(pos);
}

void DockedEffect::setOverrideCursor(Qt::CursorShape shape)
{
    KWin::input()->pointer()->setEffectsOverrideCursor(shape);
    m_cursorOverridden = true;
}

void DockedEffect::clearOverrideCursor()
{
    if (m_cursorOverridden && KWin::input()) {
        KWin::input()->pointer()->removeEffectsOverrideCursor();
    }
    m_cursorOverridden = false;
}

void DockedEffect::setDwell(const QString &key, int ms, std::function<void()> action)
{
    if (m_drag && m_drag->dwellKey == key) {
        return;
    }
    m_dwell.stop();
    if (m_drag) {
        m_drag->dwellKey = key;
    }
    m_dwellAction = std::move(action);
    m_dwell.start(ms);
}

void DockedEffect::clearDwell()
{
    m_dwell.stop();
    m_dwellAction = nullptr;
    if (m_drag) {
        m_drag->dwellKey.clear();
        if (m_drag->hotCrumb >= 0) {
            m_drag->hotCrumb = -1;
            if (Tree *tree = activeTree(); tree && tree->output) {
                Q_EMIT trailHot(tree->output->name(), -1);
            }
        }
    }
}

void DockedEffect::updateDrag(const QPointF &pos)
{
    if (!m_drag) {
        return;
    }
    m_drag->pos = pos;
    m_drag->hit = {};
    KWin::Output *output = KWin::workspace()->outputAt(pos);
    if (output != m_overlayOutput) {
        showOverlay(output);
    }
    Tree *tree = treeAt(pos);
    if (!tree || m_zoom.running) {
        updateOverlay();
        return;
    }
    const int crumb = trailIndexAt(output, pos);
    if (crumb >= 0 && crumb < tree->path.size() - 1) {
        // Held over a name in the trail: out to that level.
        if (m_drag->hotCrumb != crumb) {
            clearDwell();
            m_drag->hotCrumb = crumb;
            Q_EMIT trailHot(output->name(), crumb);
        }
        const QString outputName = output->name();
        setDwell(QStringLiteral("c%1").arg(crumb), holdTrailMs, [this, outputName, crumb] {
            stepTo(outputName, crumb);
            if (m_drag) {
                m_drag->hotCrumb = -1;
                m_drag->dwellKey.clear();
            }
            Q_EMIT trailHot(outputName, -1);
        });
        updateOverlay();
        return;
    }
    if (m_drag->hotCrumb >= 0) {
        clearDwell();
    }
    const LevelLayout layout = m_model.layout(focusLevel(*tree), workArea(*tree), gap());
    m_drag->hit = m_model.hit(layout, pos, m_drag->entryId);
    if (m_drag->hit.zone == Zone::Into) {
        // Held over a group: into it, carrying the window.
        const QString group = m_drag->hit.groupId;
        const QString rootId = tree->rootId;
        setDwell(QStringLiteral("g") + group, holdGroupMs, [this, rootId, group] {
            Tree *t = treeOf(rootId);
            if (t && m_model.rootOf(group) == rootId && m_drag) {
                m_drag->hit = {};
                updateOverlay();
                setPath(*t, m_model.levelPath(group) << group, true);
                scheduleSave();
            }
        });
    } else {
        clearDwell();
    }
    updateOverlay();
}

void DockedEffect::finishDrag(bool drop)
{
    if (!m_drag) {
        return;
    }
    const Drag drag = *m_drag;
    clearDwell();
    m_drag.reset();
    clearOverrideCursor();
    hideOverlay();
    if (!drop || drag.hit.zone == Zone::None) {
        relayout();
        return;
    }
    if (m_model.drop(drag.entryId, drag.hit.zone, drag.hit.stackId)) {
        m_model.clean(keptGroups());
        if (drag.hit.zone != Zone::Into) {
            m_model.activate(drag.entryId);
        }
        // The window now belongs to the layout of the screen it went to.
        if (KWin::Window *w = windowOf(drag.entryId)) {
            if (Tracked *t = trackedOf(w)) {
                t->rootId = m_model.rootOf(drag.entryId);
            }
        }
        relayout();
        if (KWin::Window *w = windowOf(drag.entryId); w && !w->isHidden()) {
            m_applying = true;
            KWin::workspace()->activateWindow(w);
            m_applying = false;
        }
        scheduleSave();
    } else {
        relayout();
    }
}

std::optional<Gutter> DockedEffect::gutterAt(const QPointF &pos)
{
    Tree *tree = treeAt(pos);
    if (!tree || m_zoom.running) {
        return std::nullopt;
    }
    const LevelLayout layout = m_model.layout(focusLevel(*tree), workArea(*tree), gap());
    const double reach = std::max(0.0, (gutterReach * 2 - gap()) / 2);
    for (const Gutter &g : layout.gutters) {
        const QRectF zone = g.orientation == Qt::Horizontal ? g.rect.adjusted(-reach, 0, reach, 0) : g.rect.adjusted(0, -reach, 0, reach);
        if (!zone.contains(pos)) {
            continue;
        }
        // Only where nothing floats over the gap.
        KWin::Window *top = KWin::input()->findToplevel(pos);
        if (top && !top->isDesktop() && !m_docked.count(top)) {
            bool frame = false;
            for (const auto &[id, f] : m_frames) {
                frame = frame || f.window == top;
            }
            if (!frame) {
                return std::nullopt;
            }
        }
        return g;
    }
    return std::nullopt;
}

bool DockedEffect::pointerMotion(KWin::PointerMotionEvent *event)
{
    const QPointF pos = event->position;
    if (m_resize) {
        const bool row = m_resize->gutter.orientation == Qt::Horizontal;
        const double length = row ? m_resize->gutter.splitRect.width() : m_resize->gutter.splitRect.height();
        const double moved = row ? pos.x() - m_resize->start.x() : pos.y() - m_resize->start.y();
        if (length > 0) {
            m_model.resize(m_resize->gutter.splitId, m_resize->gutter.before, m_resize->gutter.after, m_resize->before, m_resize->after, moved / length);
        }
        if (Tree *tree = treeAt(m_resize->start)) {
            const LevelLayout layout = m_model.layout(focusLevel(*tree), workArea(*tree), gap());
            for (const Gutter &g : layout.gutters) {
                if (g.splitId == m_resize->gutter.splitId && g.after == m_resize->gutter.after) {
                    m_hoverGutter = g;
                }
            }
        }
        relayout();
        updateOverlay();
        return true;
    }
    if (m_drag) {
        updateDrag(pos);
        return true;
    }
    if (event->buttons != Qt::NoButton) {
        return false;
    }
    const std::optional<Gutter> g = gutterAt(pos);
    if (g) {
        const bool changed = !m_hoverGutter || m_hoverGutter->splitId != g->splitId || m_hoverGutter->after != g->after;
        m_hoverGutter = g;
        setOverrideCursor(g->orientation == Qt::Horizontal ? Qt::SizeHorCursor : Qt::SizeVerCursor);
        if (changed) {
            showOverlay(KWin::workspace()->outputAt(pos));
        }
    } else if (m_hoverGutter) {
        m_hoverGutter.reset();
        clearOverrideCursor();
        hideOverlay();
    }
    return false;
}

bool DockedEffect::pointerButton(KWin::PointerButtonEvent *event)
{
    const bool pressed = event->state == KWin::PointerButtonState::Pressed;
    if (m_drag) {
        if (!pressed && event->button == Qt::LeftButton) {
            finishDrag(true);
        } else if (pressed) {
            finishDrag(false);
        }
        return true;
    }
    if (m_resize) {
        if (!pressed && event->button == Qt::LeftButton) {
            m_resize.reset();
            m_hoverGutter.reset();
            clearOverrideCursor();
            hideOverlay();
            scheduleSave();
        }
        return true;
    }
    if (pressed && event->button == Qt::LeftButton) {
        if (const std::optional<Gutter> g = gutterAt(event->position)) {
            const Node *split = m_model.node(g->splitId);
            if (!split) {
                return false;
            }
            m_resize = Resize{*g, event->position, split->sizes[g->before], split->sizes[g->after]};
            m_hoverGutter = g;
            setOverrideCursor(g->orientation == Qt::Horizontal ? Qt::SizeHorCursor : Qt::SizeVerCursor);
            showOverlay(KWin::workspace()->outputAt(event->position));
            return true;
        }
    }
    return false;
}

bool DockedEffect::keyboardKey(KWin::KeyboardKeyEvent *event)
{
    if (m_swallowKeyRelease && event->key == m_swallowedKey && event->state == KWin::KeyboardKeyState::Released) {
        m_swallowKeyRelease = false;
        return true;
    }
    if (event->state == KWin::KeyboardKeyState::Released) {
        return false;
    }
    if (m_drag && event->key == Qt::Key_Escape) {
        finishDrag(false);
        m_swallowKeyRelease = true;
        m_swallowedKey = event->key;
        return true;
    }
    if (event->modifiersRelevantForGlobalShortcuts != Qt::MetaModifier || event->state != KWin::KeyboardKeyState::Pressed
        || (event->key != Qt::Key_PageDown && event->key != Qt::Key_PageUp)) {
        return false;
    }
    // The key goes on to the shortcut service, which alone knows whether
    // Super was tapped by itself (Start) or with a key. KWin's maximise and
    // minimise actions, which hold these keys, then step out and in; with
    // the keys given to something else, the step happens here instead.
    if (m_takenActions.isEmpty()) {
        takeOverActions();
    }
    m_pendingStep = event->key == Qt::Key_PageDown ? 1 : -1;
    QTimer::singleShot(0, this, [this] {
        runPendingStep();
    });
    return false;
}

void DockedEffect::runPendingStep()
{
    const int step = m_pendingStep;
    m_pendingStep = 0;
    if (step > 0) {
        stepIn();
    } else if (step < 0) {
        stepOut();
    }
}

void DockedEffect::takeOverActions()
{
    KWin::Workspace *ws = KWin::workspace();
    for (const auto &[name, step] : {std::pair{QStringLiteral("Window Maximize"), -1}, std::pair{QStringLiteral("Window Minimize"), 1}}) {
        QAction *action = ws->findChild<QAction *>(name);
        if (!action) {
            continue;
        }
        disconnect(action, &QAction::triggered, ws, nullptr);
        connect(action, &QAction::triggered, this, [this, ws, step] {
            if (m_pendingStep == step) {
                runPendingStep();
            } else if (step < 0) {
                ws->slotWindowMaximize();
            } else {
                ws->slotWindowMinimize();
            }
        });
        m_takenActions.append(action);
    }
}

void DockedEffect::giveBackActions()
{
    KWin::Workspace *ws = KWin::workspace();
    for (QAction *action : std::as_const(m_takenActions)) {
        if (!action || !ws) {
            continue;
        }
        disconnect(action, &QAction::triggered, this, nullptr);
        if (action->objectName() == QLatin1String("Window Maximize")) {
            connect(action, &QAction::triggered, ws, &KWin::Workspace::slotWindowMaximize);
        } else {
            connect(action, &QAction::triggered, ws, &KWin::Workspace::slotWindowMinimize);
        }
    }
    m_takenActions.clear();
}

void DockedEffect::showOverlay(KWin::Output *output)
{
    if (!output) {
        return;
    }
    if (!m_overlay) {
        ensureEngine();
        QQmlComponent component(m_engine.get(), QUrl(QStringLiteral("qrc:/wildos/docked/Overlay.qml")));
        QObject *object = component.create();
        m_overlay = qobject_cast<QQuickWindow *>(object);
        if (!m_overlay) {
            qCWarning(WILDOS_DOCKED) << "Overlay did not load:" << component.errors();
            delete object;
            return;
        }
        m_overlay->setProperty("KWIN_SKIP_CLOSE_ANIMATION", true);
    }
    m_overlayOutput = output;
    m_overlay->setGeometry(output->geometry());
    updateOverlay();
    if (!m_overlay->isVisible()) {
        m_overlay->show();
    }
}

void DockedEffect::hideOverlay()
{
    if (m_overlay && !m_drag && !m_resize && !m_hoverGutter) {
        m_overlay->hide();
        m_overlay->setProperty("previewVisible", false);
    }
}

void DockedEffect::updateOverlay()
{
    if (!m_overlay || !m_overlayOutput) {
        return;
    }
    const QPointF origin = m_overlayOutput->geometryF().topLeft();
    QVariantMap state;
    state[QStringLiteral("dragging")] = bool(m_drag);
    if (m_drag) {
        state[QStringLiteral("pointer")] = QPointF(m_drag->pos - origin);
        state[QStringLiteral("title")] = m_drag->title;
        state[QStringLiteral("icon")] = m_drag->iconUrl;
        state[QStringLiteral("group")] = m_drag->iconUrl.isEmpty();
        state[QStringLiteral("preview")] = m_drag->hit.zone != Zone::None;
        if (m_drag->hit.zone != Zone::None) {
            state[QStringLiteral("previewRect")] = rectMap(m_drag->hit.preview.translated(-origin));
        }
    }
    state[QStringLiteral("grip")] = bool(m_hoverGutter) && !m_drag;
    if (m_hoverGutter) {
        state[QStringLiteral("gripRect")] = rectMap(m_hoverGutter->rect.translated(-origin));
        state[QStringLiteral("gripRow")] = m_hoverGutter->orientation == Qt::Horizontal;
        state[QStringLiteral("gripActive")] = bool(m_resize);
    }
    m_overlay->setProperty("drawn", state);
}

void DockedEffect::sessionStateChanged()
{
    const bool quitting = KWin::effects->sessionState() != KWin::SessionState::Normal;
    if (quitting == m_quitting) {
        return;
    }
    m_quitting = quitting;
    if (m_quitting) {
        save();
    } else {
        // Signing out was called off. Windows that closed on the way have
        // left places behind; they go after the usual wait.
        m_restoreTimer.start();
    }
}

void DockedEffect::scheduleSave()
{
    m_saveTimer.start(1000);
}

void DockedEffect::save()
{
    m_saveTimer.stop();
    // Captions as they are now, so a window finds its own place next time.
    for (const auto &[window, tracked] : m_docked) {
        if (Entry *e = m_model.entry(tracked.entryId); e && window) {
            e->title = window->captionNormal();
            e->appId = appIdOf(window);
        }
    }
    QJsonObject paths;
    for (const auto &[key, tree] : m_trees) {
        paths[key] = QJsonArray::fromStringList(tree.path);
    }
    QJsonObject json;
    json[QStringLiteral("layout")] = m_model.save();
    json[QStringLiteral("paths")] = paths;
    const QString file = layoutFile();
    QDir().mkpath(QFileInfo(file).absolutePath());
    QSaveFile out(file);
    if (out.open(QIODevice::WriteOnly)) {
        out.write(QJsonDocument(json).toJson(QJsonDocument::Indented));
        out.commit();
    }
}

void DockedEffect::load()
{
    QFile in(layoutFile());
    if (!in.open(QIODevice::ReadOnly)) {
        return;
    }
    const QJsonObject json = QJsonDocument::fromJson(in.readAll()).object();
    m_model.load(json[QStringLiteral("layout")].toObject());
    m_loaded = true;
}

}
