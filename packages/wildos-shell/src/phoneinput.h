#pragma once

#include <QDBusPendingCallWatcher>
#include <QObject>
#include <QPointF>
#include <QQmlEngine>
#include <QQueue>
#include <QTimer>

#include <functional>

// Using the phone from here: the mouse and keyboard over its picture, as the
// Bluetooth touchscreen and keyboard wildos-link is to it
// (org.wildos.Link.Control). Places are 0 to 1 across the picture as shown.
class PhoneInput : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString device READ device WRITE setDevice NOTIFY deviceChanged)
    // Offered to the phone; only while its screen is showing or being set up.
    Q_PROPERTY(bool active READ active WRITE setActive NOTIFY activeChanged)
    // none, off, unpaired, pairing, code, connecting, lost, ready, failed or
    // idle, as the link puts it. Empty until it has said.
    Q_PROPERTY(QString state READ state NOTIFY stateChanged)
    Q_PROPERTY(QString code READ code NOTIFY stateChanged)
    // The phone wants the code typed in, rather than compared.
    Q_PROPERTY(bool typed READ typed NOTIFY stateChanged)
    // Quarter turns of the phone's screen, from PhoneScreen.
    Q_PROPERTY(int rotation MEMBER m_rotation)

public:
    explicit PhoneInput(QObject *parent = nullptr);
    ~PhoneInput() override;

    QString device() const { return m_device; }
    void setDevice(const QString &device);
    bool active() const { return m_active; }
    void setActive(bool active);
    QString state() const { return m_state; }
    QString code() const { return m_code; }
    bool typed() const { return m_typed; }

    Q_INVOKABLE void look();
    Q_INVOKABLE void pair();
    Q_INVOKABLE void answer(bool same);
    Q_INVOKABLE void turnOn();

    Q_INVOKABLE void press(qreal x, qreal y);
    Q_INVOKABLE void move(qreal x, qreal y);
    Q_INVOKABLE void release();
    // The wheel, as parts of the picture's width and height.
    Q_INVOKABLE void scroll(qreal x, qreal y, qreal dx, qreal dy);
    // back, home or recent.
    Q_INVOKABLE void button(const QString &name);
    // A key as QML's Keys gives it. False leaves it to whoever is next.
    Q_INVOKABLE bool key(int key, const QString &text, int modifiers);

Q_SIGNALS:
    void deviceChanged();
    void activeChanged();
    void stateChanged();
    // The person did something with the phone.
    void used();
    // Text the phone's keyboard cannot make, to put on its clipboard. It is
    // pasted a moment after.
    void clip(const QString &text);

private Q_SLOTS:
    void onState(const QString &id, const QString &state, const QString &code, bool typed);

private:
    void call(const QString &method, const QVariantList &arguments = {}, bool withDevice = true);
    void touch(bool down, QPointF at);
    void endScroll();
    void tap(quint8 modifiers, quint8 usage);
    void paste(const QString &text);
    void then(int waitMs, std::function<void()> step);
    void next();

    struct Step {
        int wait;
        std::function<void()> run;
    };

    QString m_device;
    bool m_active = false;
    QString m_state;
    QString m_code;
    bool m_typed = false;
    int m_rotation = 0;

    bool m_down = false;
    bool m_moved = false;
    QPointF m_at;
    QTimer m_moves;

    bool m_scrolling = false;
    QPointF m_left;
    int m_still = 0;
    QTimer m_wheel;

    QQueue<Step> m_steps;
    QTimer m_step;
};
