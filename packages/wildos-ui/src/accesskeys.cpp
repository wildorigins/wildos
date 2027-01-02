#include "accesskeys.h"

#include <QGuiApplication>
#include <QKeyEvent>
#include <QWindow>

namespace
{
// isSignalConnected() is for an object's own use otherwise.
struct Connected : QObject {
    using QObject::isSignalConnected;
};

// Asked as the key arrives: what the field does may move the keyboard on
// before a dialog hears of it.
bool usesEnter(const QObject *field)
{
    const int accepted = field ? field->metaObject()->indexOfSignal("accepted()") : -1;
    return accepted >= 0 && (field->*(&Connected::isSignalConnected))(field->metaObject()->method(accepted));
}

struct Parsed {
    QString plain;
    int at = -1;
};

Parsed parse(const QString &text)
{
    Parsed out;
    if (!text.contains(QLatin1Char('&'))) {
        out.plain = text;
        return out;
    }
    out.plain.reserve(text.size());
    for (qsizetype i = 0; i < text.size(); ++i) {
        const QChar c = text.at(i);
        if (c != QLatin1Char('&') || i + 1 >= text.size()) {
            out.plain += c;
            continue;
        }
        const QChar next = text.at(i + 1);
        if (next == QLatin1Char('&')) {
            out.plain += next;
            ++i;
        } else if (next.isLetterOrNumber() && out.at < 0) {
            out.at = int(out.plain.size());
        } else {
            out.plain += c;
        }
    }
    return out;
}

QString escaped(const QString &text)
{
    return text.toHtmlEscaped();
}
}

AccessKeys::AccessKeys(QObject *parent)
    : QObject(parent)
{
    qGuiApp->installEventFilter(this);
}

QString AccessKeys::plain(const QString &text) const
{
    return parse(text).plain;
}

int AccessKeys::index(const QString &text) const
{
    return parse(text).at;
}

QString AccessKeys::marked(const QString &text, int at) const
{
    const Parsed parsed = parse(text);
    const int key = parsed.at >= 0 ? parsed.at : at;
    if (key < 0 || key >= parsed.plain.size()) {
        return escaped(parsed.plain);
    }
    return escaped(parsed.plain.left(key)) + QStringLiteral("<u>") + escaped(parsed.plain.mid(key, 1)) + QStringLiteral("</u>")
        + escaped(parsed.plain.mid(key + 1));
}

int AccessKeys::pick(const QString &text, const QString &taken) const
{
    const QString lower = text.toLower();
    const auto free = [&](qsizetype i) {
        return lower.at(i).isLetterOrNumber() && !taken.contains(lower.at(i));
    };
    for (qsizetype i = 0; i < lower.size(); ++i) {
        const bool wordStart = i == 0 || !lower.at(i - 1).isLetterOrNumber();
        if (wordStart && free(i)) {
            return int(i);
        }
    }
    for (qsizetype i = 0; i < lower.size(); ++i) {
        if (free(i)) {
            return int(i);
        }
    }
    return -1;
}

void AccessKeys::setShown(bool shown)
{
    if (shown != m_shown) {
        m_shown = shown;
        Q_EMIT shownChanged();
    }
}

bool AccessKeys::eventFilter(QObject *watched, QEvent *event)
{
    switch (event->type()) {
    case QEvent::KeyPress:
    case QEvent::KeyRelease: {
        // Every key goes to the window first and then to each item; the
        // window's copy is enough.
        const auto window = qobject_cast<QWindow *>(watched);
        if (!window) {
            break;
        }
        const auto key = static_cast<QKeyEvent *>(event);
        if (event->type() == QEvent::KeyPress) {
            m_enterUsed = (key->key() == Qt::Key_Return || key->key() == Qt::Key_Enter) && usesEnter(window->focusObject());
        }
        if (key->key() == Qt::Key_Alt) {
            setShown(event->type() == QEvent::KeyPress);
        } else if (m_shown && !(key->modifiers() & Qt::AltModifier)) {
            // Alt was let go somewhere this window never heard about.
            setShown(false);
        }
        break;
    }
    // Alt+Tab and anything else that takes the keyboard away mid-press.
    case QEvent::FocusOut:
    case QEvent::ApplicationStateChange:
        if (m_shown && (event->type() == QEvent::ApplicationStateChange || qobject_cast<QWindow *>(watched))) {
            setShown(false);
        }
        break;
    default:
        break;
    }
    return QObject::eventFilter(watched, event);
}
