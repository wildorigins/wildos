#pragma once

#include <QObject>
#include <QPointer>
#include <QQmlEngine>
#include <QTimer>

// One kind of reading of this PC: the processor's load, the network's
// speed and so on. It reads once a second while at least one shown widget
// holds it, and not at all otherwise, so widgets that are hidden, or not
// placed, cost nothing.
class SystemReading : public QObject
{
    Q_OBJECT
    QML_ANONYMOUS

    Q_PROPERTY(bool active READ active NOTIFY activeChanged)

public:
    void hold();
    void release();
    bool active() const { return m_holders > 0; }

Q_SIGNALS:
    void changed();
    void activeChanged();

protected:
    explicit SystemReading(QObject *parent = nullptr);

    virtual void start() { }
    virtual void stop() { }
    virtual void read() = 0;

    // Readings that compare two samples (load, speed) wait this long after
    // start() for the first, so the first figure is a real one instead of
    // a wait of a whole second showing nothing.
    int m_firstReadAfter = 0;

private:
    QTimer m_timer;
    int m_holders = 0;
};

// What a widget declares to say it uses a reading while it is shown:
//
//     Uses { reading: Processor; when: widget.shown }
class ReadingUse : public QObject
{
    Q_OBJECT
    QML_NAMED_ELEMENT(Uses)

    Q_PROPERTY(SystemReading *reading READ reading WRITE setReading NOTIFY readingChanged)
    Q_PROPERTY(bool when READ when WRITE setWhen NOTIFY whenChanged)

public:
    explicit ReadingUse(QObject *parent = nullptr);
    ~ReadingUse() override;

    SystemReading *reading() const { return m_reading; }
    void setReading(SystemReading *reading);
    bool when() const { return m_when; }
    void setWhen(bool when);

Q_SIGNALS:
    void readingChanged();
    void whenChanged();

private:
    void apply();

    QPointer<SystemReading> m_reading;
    QPointer<SystemReading> m_held;
    bool m_when = true;
};
