#include "phoneinput.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QHash>

#include <algorithm>

namespace
{
const QString Service = QStringLiteral("org.wildos.Link");
const QString Path = QStringLiteral("/org/wildos/Link/Control");
const QString Interface = QStringLiteral("org.wildos.Link.Control");
// As often as the phone takes one. A mouse moves many times as often.
constexpr int ReportMs = 12;
// The clipboard goes over the network and the keys over Bluetooth.
constexpr int PasteMs = 250;

enum Modifier : quint8 { Control = 1, Shift = 2, Alt = 4, Meta = 8 };

struct Stroke {
    quint8 modifiers = 0;
    quint8 usage = 0;
};

// A phone takes an unknown keyboard for an American one, whatever this PC's is.
Stroke strokeFor(char16_t letter)
{
    static const QHash<char16_t, Stroke> strokes = [] {
        QHash<char16_t, Stroke> all{{u' ', {0, 0x2c}}};
        for (int i = 0; i < 26; ++i) {
            all.insert(char16_t(u'a' + i), {0, quint8(4 + i)});
            all.insert(char16_t(u'A' + i), {Shift, quint8(4 + i)});
        }
        static constexpr char16_t plain[] = u"1234567890-=[]\\;'`,./";
        static constexpr char16_t shifted[] = u"!@#$%^&*()_+{}|:\"~<>?";
        static constexpr quint8 usages[] = {0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x2d,
                                            0x2e, 0x2f, 0x30, 0x31, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38};
        for (size_t i = 0; i < std::size(usages); ++i) {
            all.insert(plain[i], {0, usages[i]});
            all.insert(shifted[i], {Shift, usages[i]});
        }
        return all;
    }();
    return strokes.value(letter);
}

quint8 usageFor(int key)
{
    switch (key) {
    case Qt::Key_Return:
    case Qt::Key_Enter:
        return 0x28;
    case Qt::Key_Backspace:
        return 0x2a;
    case Qt::Key_Tab:
        return 0x2b;
    case Qt::Key_Home:
        return 0x4a;
    case Qt::Key_PageUp:
        return 0x4b;
    case Qt::Key_Delete:
        return 0x4c;
    case Qt::Key_End:
        return 0x4d;
    case Qt::Key_PageDown:
        return 0x4e;
    case Qt::Key_Right:
        return 0x4f;
    case Qt::Key_Left:
        return 0x50;
    case Qt::Key_Down:
        return 0x51;
    case Qt::Key_Up:
        return 0x52;
    }
    return 0;
}
}

PhoneInput::PhoneInput(QObject *parent)
    : QObject(parent)
{
    QDBusConnection::sessionBus().connect(Service, Path, Interface, QStringLiteral("StateChanged"), this, SLOT(onState(QString, QString, QString, bool)));
    auto *service = new QDBusServiceWatcher(Service, QDBusConnection::sessionBus(), QDBusServiceWatcher::WatchForOwnerChange, this);
    connect(service, &QDBusServiceWatcher::serviceRegistered, this, [this] {
        if (m_active) {
            call(QStringLiteral("Start"));
        }
    });
    connect(service, &QDBusServiceWatcher::serviceUnregistered, this, [this] {
        onState(m_device, {}, {}, false);
    });

    m_moves.setInterval(ReportMs);
    connect(&m_moves, &QTimer::timeout, this, [this] {
        if (m_moved) {
            m_moved = false;
            touch(true, m_at);
        }
    });
    m_wheel.setInterval(ReportMs);
    connect(&m_wheel, &QTimer::timeout, this, [this] {
        if (m_left.manhattanLength() < 0.002) {
            // Held still before it lifts, or the phone carries on by itself.
            if (++m_still > 6) {
                endScroll();
            }
            return;
        }
        m_still = 0;
        const QPointF part = m_left * 0.35;
        const QPointF to = m_at + part;
        if (to.x() < 0.03 || to.x() > 0.97 || to.y() < 0.06 || to.y() > 0.94) {
            // Out of room: lift, and carry on from the middle.
            touch(false, m_at);
            m_at = {0.5, 0.5};
            touch(true, m_at);
            return;
        }
        m_left -= part;
        m_at = to;
        touch(true, m_at);
    });
    m_step.setSingleShot(true);
    connect(&m_step, &QTimer::timeout, this, &PhoneInput::next);
}

PhoneInput::~PhoneInput()
{
    setActive(false);
}

void PhoneInput::call(const QString &method, const QVariantList &arguments, bool withDevice)
{
    QDBusMessage message = QDBusMessage::createMethodCall(Service, Path, Interface, method);
    message.setArguments(withDevice ? QVariantList{m_device} + arguments : arguments);
    QDBusConnection::sessionBus().send(message);
}

void PhoneInput::setDevice(const QString &device)
{
    if (device == m_device) {
        return;
    }
    setActive(false);
    m_device = device;
    m_state.clear();
    Q_EMIT deviceChanged();
    Q_EMIT stateChanged();
    look();
}

void PhoneInput::setActive(bool active)
{
    if (active == m_active || (active && m_device.isEmpty())) {
        return;
    }
    m_active = active;
    if (active) {
        call(QStringLiteral("Start"));
    } else {
        release();
        endScroll();
        m_steps.clear();
        m_step.stop();
        call(QStringLiteral("Stop"));
    }
    Q_EMIT activeChanged();
}

void PhoneInput::look()
{
    if (m_device.isEmpty() || m_active) {
        return;
    }
    QDBusMessage message = QDBusMessage::createMethodCall(Service, Path, Interface, QStringLiteral("Look"));
    message << m_device;
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(message), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, device = m_device](QDBusPendingCallWatcher *w) {
        w->deleteLater();
        const QDBusPendingReply<QString> reply = *w;
        if (reply.isValid() && device == m_device && !m_active) {
            onState(device, reply.value(), {}, false);
        }
    });
}

void PhoneInput::onState(const QString &id, const QString &state, const QString &code, bool typed)
{
    if (id != m_device || (state == m_state && code == m_code && typed == m_typed)) {
        return;
    }
    m_state = state;
    m_code = code;
    m_typed = typed;
    Q_EMIT stateChanged();
}

void PhoneInput::pair()
{
    setActive(true);
    call(QStringLiteral("Pair"));
}

void PhoneInput::answer(bool same)
{
    call(QStringLiteral("Answer"), {same});
}

void PhoneInput::turnOn()
{
    call(QStringLiteral("TurnOn"), {}, false);
}

void PhoneInput::touch(bool down, QPointF at)
{
    // The phone takes places on its screen as it is held upright.
    const qreal u = std::clamp(at.x(), 0.0, 1.0);
    const qreal v = std::clamp(at.y(), 0.0, 1.0);
    qreal x = u;
    qreal y = v;
    switch (m_rotation & 3) {
    case 1:
        x = 1 - v;
        y = u;
        break;
    case 2:
        x = 1 - u;
        y = 1 - v;
        break;
    case 3:
        x = v;
        y = 1 - u;
        break;
    }
    call(QStringLiteral("Touch"), {QVariant::fromValue(QList<double>{down ? 1.0 : 0.0, x, y})});
}

void PhoneInput::press(qreal x, qreal y)
{
    endScroll();
    m_down = true;
    m_moved = false;
    m_at = {x, y};
    touch(true, m_at);
    m_moves.start();
    Q_EMIT used();
}

void PhoneInput::move(qreal x, qreal y)
{
    if (m_down) {
        m_at = {x, y};
        m_moved = true;
        Q_EMIT used();
    }
}

void PhoneInput::release()
{
    if (!m_down) {
        return;
    }
    m_moves.stop();
    if (m_moved) {
        m_moved = false;
        touch(true, m_at);
    }
    m_down = false;
    touch(false, m_at);
}

void PhoneInput::scroll(qreal x, qreal y, qreal dx, qreal dy)
{
    if (m_down) {
        return;
    }
    if (!m_scrolling) {
        m_scrolling = true;
        m_left = {};
        m_at = {std::clamp(x, 0.05, 0.95), std::clamp(y, 0.1, 0.9)};
        touch(true, m_at);
        m_wheel.start();
    }
    m_still = 0;
    m_left += QPointF(dx, dy);
    Q_EMIT used();
}

void PhoneInput::endScroll()
{
    if (m_scrolling) {
        m_scrolling = false;
        m_wheel.stop();
        touch(false, m_at);
    }
}

void PhoneInput::button(const QString &name)
{
    call(QStringLiteral("Button"), {name});
    Q_EMIT used();
}

void PhoneInput::then(int waitMs, std::function<void()> step)
{
    m_steps.enqueue({waitMs, std::move(step)});
    if (!m_step.isActive()) {
        next();
    }
}

void PhoneInput::next()
{
    while (!m_steps.isEmpty()) {
        const Step step = m_steps.dequeue();
        step.run();
        if (step.wait > 0) {
            m_step.start(step.wait);
            return;
        }
    }
}

// Down and up together, so that no key can stay down on the phone. Held here,
// it repeats here.
void PhoneInput::tap(quint8 modifiers, quint8 usage)
{
    then(0, [this, modifiers, usage] {
        call(QStringLiteral("Keys"), {QVariant::fromValue(uchar(modifiers)), QByteArray(1, char(usage))});
        call(QStringLiteral("Keys"), {QVariant::fromValue(uchar(0)), QByteArray()});
    });
}

void PhoneInput::paste(const QString &text)
{
    then(PasteMs, [this, text] {
        Q_EMIT clip(text);
    });
    tap(Control, strokeFor(u'v').usage);
    // The phone reads its clipboard as it pastes, so the next text waits.
    then(PasteMs, [] {});
}

bool PhoneInput::key(int key, const QString &text, int modifiers)
{
    if (m_state != QLatin1String("ready") || (modifiers & Qt::MetaModifier)) {
        return false;
    }
    quint8 held = 0;
    held |= modifiers & Qt::ControlModifier ? Control : 0;
    held |= modifiers & Qt::AltModifier ? Alt : 0;
    if (const quint8 usage = usageFor(key)) {
        tap(held | (modifiers & Qt::ShiftModifier ? Shift : 0), usage);
        Q_EMIT used();
        return true;
    }
    if (key == Qt::Key_Backtab) {
        tap(held | Shift, usageFor(Qt::Key_Tab));
        Q_EMIT used();
        return true;
    }
    const bool printable = !text.isEmpty() && text.at(0).isPrint();
    if (held && !(printable && (modifiers & Qt::ControlModifier) && (modifiers & Qt::AltModifier))) {
        // A shortcut: the key itself and not what it types.
        if (key < Qt::Key_Space || key > Qt::Key_AsciiTilde) {
            return false;
        }
        const Stroke stroke = strokeFor(QChar(key).toLower().unicode());
        tap(held | stroke.modifiers | (modifiers & Qt::ShiftModifier ? Shift : 0), stroke.usage);
        Q_EMIT used();
        return true;
    }
    if (!printable) {
        return false;
    }
    bool plain = true;
    for (const QChar letter : text) {
        plain = plain && strokeFor(letter.unicode()).usage;
    }
    if (plain) {
        for (const QChar letter : text) {
            const Stroke stroke = strokeFor(letter.unicode());
            tap(stroke.modifiers, stroke.usage);
        }
    } else {
        paste(text);
    }
    Q_EMIT used();
    return true;
}
