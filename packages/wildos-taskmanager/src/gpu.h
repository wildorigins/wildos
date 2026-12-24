#pragma once

#include <QString>
#include <QtGlobal>

// A graphics card's own figures, read straight from the kernel's files, as a
// stand-in for ksystemstats' sensors. ksystemstats' AMD backend wires only
// the temperature and never the power, and a second card's sensors can stay
// dead, so a card whose sensors say nothing is read here instead: /sys/class/
// drm/cardN (busy, memory) and its hwmon chip (temperature, power, clock).
// The files are the same ones ksystemstats reads, so the figures agree where
// both work.
//
// One reader covers every card: each is given the DRM device ("card0") and
// its PCI slot ("0000:03:00.0"); the hwmon chip is found by following
// /sys/class/hwmon/*/device back to that slot.
class GpuReader
{
public:
    struct Reading {
        bool valid = false;
        double usage = 0;
        double temperature = 0;
        double clock = 0;
        double power = 0;
        qint64 usedVram = 0;
        qint64 totalVram = 0;
    };

    GpuReader(const QString &card, const QString &slot);

    Reading read();

private:
    // The hwmon chip for this card's PCI slot, found once. Empty when the
    // card has no chip of its own.
    QString hwmon() const;

    QString m_card;
    QString m_slot;
    mutable QString m_hwmon;
    mutable bool m_hwmonFound = false;
};
