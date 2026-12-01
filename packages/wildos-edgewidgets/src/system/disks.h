#pragma once

#include "reading.h"

#include <QVariantList>

// Space on the disks a person would recognise: the system disk, a separate
// home, and drives they mounted or plugged in. The system's own (the live
// image, /boot, memory-backed folders, Windows mode's and containers'
// insides) are left out.
class Disks : public SystemReading
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Each {name, total, free} in bytes, the system disk first.
    Q_PROPERTY(QVariantList disks READ disks NOTIFY changed)

public:
    static Disks *instance();
    static Disks *create(QQmlEngine *, QJSEngine *engine);

    QVariantList disks() const { return m_disks; }

protected:
    void read() override;

private:
    explicit Disks(QObject *parent = nullptr);

    QVariantList m_disks;
};
