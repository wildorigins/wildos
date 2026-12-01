#pragma once

#include "reading.h"

// Memory in use, as Windows counts it: everything but what the system could
// hand to a program straight away (MemAvailable).
class Memory : public SystemReading
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Bytes.
    Q_PROPERTY(qint64 used READ used NOTIFY changed)
    Q_PROPERTY(qint64 total READ total NOTIFY changed)

public:
    static Memory *instance();
    static Memory *create(QQmlEngine *, QJSEngine *engine);

    qint64 used() const { return m_used; }
    qint64 total() const { return m_total; }

protected:
    void read() override;

private:
    explicit Memory(QObject *parent = nullptr);

    qint64 m_used = 0;
    qint64 m_total = 0;
};
