#include "hid.h"

#include <algorithm>
#include <cmath>

namespace
{
constexpr int Most = 32767;

void put16(QByteArray &out, int value)
{
    out.append(char(value & 0xff));
    out.append(char(value >> 8));
}

int scaled(double part)
{
    return int(std::lround(std::clamp(part, 0.0, 1.0) * Most));
}
}

namespace Hid
{
QByteArray descriptor()
{
    // One finger: tip switch, contact id, X and Y.
    static const char finger[] = "0922a102"
                                 "09421500250175019501 8102"
                                 "750395018103"
                                 "0951250f750495018102"
                                 "0501150026ff7f751095010930810209318102"
                                 "050dc0";
    static const QByteArray all = QByteArray::fromHex(QByteArray("050d0904a1018501") + finger + finger
                                                      // How many fingers, and how many there can be.
                                                      + "09541500250275089501 8102"
                                                      + "85040955250275089501b102c0"
                                                      // Keyboard: modifiers, a spare byte, six keys.
                                                      + "05010906a1018502"
                                                        "050719e029e715002501750195088102"
                                                        "750895018103"
                                                        "150026ff00050719002aff00750895068100c0"
                                                      // Buttons: one usage at a time.
                                                      + "050c0901a1018503150026ff0319002aff03751095018100c0");
    return all;
}

int size(Report report)
{
    switch (report) {
    case Touch:
        return 11;
    case Keyboard:
        return 8;
    case Consumer:
        return 2;
    case MaxContacts:
        return 1;
    }
    return 0;
}

QByteArray touch(const QList<Finger> &fingers)
{
    QByteArray out;
    for (int i = 0; i < 2; ++i) {
        const Finger finger = i < fingers.size() ? fingers[i] : Finger{};
        out.append(char((finger.down ? 1 : 0) | (i < fingers.size() ? i << 4 : 0)));
        put16(out, scaled(finger.x));
        put16(out, scaled(finger.y));
    }
    out.append(char(std::min<qsizetype>(fingers.size(), 2)));
    return out;
}

QByteArray keyboard(quint8 modifiers, const QByteArray &keys)
{
    return QByteArray(1, char(modifiers)) + '\0' + keys.left(6).leftJustified(6, '\0');
}

QByteArray consumer(quint16 button)
{
    QByteArray out;
    put16(out, button);
    return out;
}
}
