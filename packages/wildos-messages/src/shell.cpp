#include "shell.h"

#include <KWindowSystem>
#include <LayerShellQt/Window>

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QFile>
#include <QSettings>

using namespace Qt::StringLiterals;

namespace
{
QDBusMessage windowMenu(const QString &method)
{
    return QDBusMessage::createMethodCall(u"org.wildos.WindowMenu"_s, u"/WindowMenu"_s, u"org.wildos.WindowMenu"_s, method);
}
}

Shell::Shell(QObject *parent)
    : QObject(parent)
    , m_last(QSettings().value("last"_L1, u"slide"_s).toString())
{
    // Long enough that opening it again soon is instant, short enough that
    // it does not sit in memory all day: wildos-link brings the texts.
    m_end.setSingleShot(true);
    connect(&m_end, &QTimer::timeout, qApp, &QCoreApplication::quit);
    m_end.start(std::chrono::minutes(2));
}

Shell *Shell::instance()
{
    static auto *shell = new Shell(qApp);
    return shell;
}

Shell *Shell::create(QQmlEngine *, QJSEngine *)
{
    QJSEngine::setObjectOwnership(instance(), QJSEngine::CppOwnership);
    return instance();
}

void Shell::setLast(const QString &last)
{
    if (m_last != last) {
        m_last = last;
        QSettings().setValue("last"_L1, last);
        Q_EMIT lastChanged();
    }
}

void Shell::setShown(bool shown)
{
    if (m_shown == shown) {
        return;
    }
    m_shown = shown;
    rest();
    Q_EMIT shownChanged();
}

void Shell::setStay(bool stay)
{
    if (m_stay != stay) {
        m_stay = stay;
        rest();
        Q_EMIT stayChanged();
    }
}

bool Shell::replaced()
{
    return QFile::symLinkTarget(u"/proc/self/exe"_s).endsWith(" (deleted)"_L1);
}

void Shell::rest()
{
    // After an update, opening it again has to bring the new version and not
    // this one. The moment is for the panel to leave.
    const bool old = replaced();
    if (m_shown || (m_stay && !old)) {
        m_end.stop();
    } else {
        m_end.start(old ? std::chrono::seconds(1) : std::chrono::minutes(2));
    }
}

void Shell::prepare(QQuickWindow *panel)
{
    if (!KWindowSystem::isPlatformWayland()) {
        return;
    }
    using Layer = LayerShellQt::Window;
    Layer *layer = Layer::get(panel);
    layer->setScope(u"wildos-messages"_s);
    layer->setLayer(Layer::LayerTop);
    layer->setAnchors(Layer::Anchors(Layer::AnchorTop | Layer::AnchorBottom | Layer::AnchorLeft | Layer::AnchorRight));
    layer->setExclusiveZone(0);
    layer->setKeyboardInteractivity(Layer::KeyboardInteractivityOnDemand);
    layer->setScreenConfiguration(Layer::ScreenFromCompositor);
    layer->setCloseOnDismissed(false);
}

void Shell::setReach(QQuickWindow *panel, const QRectF &rect)
{
    panel->setMask(QRegion(rect.toAlignedRect()));
    // The new shape goes with the next frame.
    panel->update();
}

void Shell::activate(QQuickWindow *window)
{
    KWindowSystem::updateStartupId(window);
    window->raise();
    window->requestActivate();
}

void Shell::givePlace(const QJSValue &answer)
{
    const QDBusPendingCall call = QDBusConnection::sessionBus().asyncCall(windowMenu(u"GivePlace"_s), 400);
    auto *watcher = new QDBusPendingCallWatcher(call, this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, answer](QDBusPendingCallWatcher *done) {
        const QDBusPendingReply<QList<double>> reply = *done;
        const QList<double> n = reply.isValid() ? reply.value() : QList<double>();
        QRectF rect;
        QSizeF area;
        if (n.size() == 6 && n.at(4) > 0) {
            rect = QRectF(n.at(0), n.at(1), n.at(2), n.at(3));
            area = QSizeF(n.at(4), n.at(5));
        }
        if (QJSEngine *engine = qjsEngine(this)) {
            answer.call({engine->toScriptValue(rect), engine->toScriptValue(area)});
        }
        done->deleteLater();
    });
}

void Shell::takePlace(qreal x, qreal y, const QJSValue &then)
{
    QDBusMessage call = windowMenu(u"TakePlace"_s);
    call.setArguments({double(x), double(y)});
    // Waited for, as the window's own way to the desktop could be quicker.
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(call, 400), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [then](QDBusPendingCallWatcher *done) {
        then.call();
        done->deleteLater();
    });
}

void Shell::ask(const QStringList &arguments)
{
    const qsizetype open = arguments.indexOf("--open"_L1);
    if (open >= 0 && open + 1 < arguments.size()) {
        Q_EMIT conversationWanted(arguments.at(open + 1));
    } else if (!arguments.contains("--service"_L1)) {
        Q_EMIT toggled();
    }
}
