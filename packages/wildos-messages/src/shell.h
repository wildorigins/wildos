#pragma once

#include <QJSValue>
#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QQuickWindow>
#include <QTimer>

// What the QML cannot do for its two windows: put the panel at the side on
// the desktop's own layer, find out where the app's window is, and hear
// what the taskbar and the pop-ups ask for.
class Shell : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    // "slide" or "window", what was used last.
    Q_PROPERTY(QString last READ last WRITE setLast NOTIFY lastChanged)
    // Something is on the screen. Hidden for a while, the app ends.
    Q_PROPERTY(bool shown READ shown WRITE setShown NOTIFY shownChanged)
    // Something in it goes on while it is hidden, so it does not end.
    Q_PROPERTY(bool stay READ stay WRITE setStay NOTIFY stayChanged)

public:
    static Shell *create(QQmlEngine *, QJSEngine *);
    static Shell *instance();

    QString last() const { return m_last; }
    void setLast(const QString &last);
    bool shown() const { return m_shown; }
    void setShown(bool shown);
    bool stay() const { return m_stay; }
    void setStay(bool stay);
    // Whether an update put another version in place of this one.
    static bool replaced();

    // Covers the work area above the windows. To be called before the
    // window is first shown.
    Q_INVOKABLE void prepare(QQuickWindow *panel);
    // Only this part of the panel's window takes the pointer; the rest
    // lets clicks through to what is behind.
    Q_INVOKABLE void setReach(QQuickWindow *panel, const QRectF &rect);
    Q_INVOKABLE void activate(QQuickWindow *window);
    // answer(rect, area): where the app's window is in the work area. Both
    // are empty when nothing can tell.
    Q_INVOKABLE void givePlace(const QJSValue &answer);
    Q_INVOKABLE void takePlace(qreal x, qreal y, const QJSValue &then);

    // From the command line or D-Bus.
    void ask(const QStringList &arguments);

Q_SIGNALS:
    void lastChanged();
    void shownChanged();
    void stayChanged();
    // The app was started or its taskbar button clicked.
    void toggled();
    void conversationWanted(const QString &conversation);

private:
    // Not public, or QML makes one of its own instead of asking create().
    explicit Shell(QObject *parent);
    QString m_last;
    void rest();
    bool m_shown = false;
    bool m_stay = false;
    QTimer m_end;
};
