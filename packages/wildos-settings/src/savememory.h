#pragma once

#include <QObject>
#include <QQmlEngine>

// Settings > Power > Memory: Speed first leaves memory alone; Save memory
// turns on the per-person wildos-save-memory.timer, which compresses idle
// memory into zram every few minutes.
class SaveMemory : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool available READ available CONSTANT)
    Q_PROPERTY(bool on READ on NOTIFY changed)

public:
    explicit SaveMemory(QObject *parent = nullptr);

    bool available() const;
    bool on() const;
    Q_INVOKABLE void setOn(bool on);

Q_SIGNALS:
    void changed();

private:
    bool m_on = false;
};
