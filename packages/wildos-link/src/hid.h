#pragma once

#include <QByteArray>
#include <QList>

// The touchscreen and keyboard this PC is for a phone, as HID describes them.
// The same reports go over Bluetooth and over a cable.
namespace Hid
{
enum Report : quint8 { Touch = 1, Keyboard = 2, Consumer = 3, MaxContacts = 4 };
// The phone's own Back, Home and Recent apps.
enum Button : quint16 { Back = 0x224, Home = 0x223, Recent = 0x1a2 };

struct Finger {
    bool down = false;
    // 0 to 1 across the phone's screen as it is held upright.
    double x = 0;
    double y = 0;
};

QByteArray descriptor();
QByteArray touch(const QList<Finger> &fingers);
QByteArray keyboard(quint8 modifiers, const QByteArray &keys);
QByteArray consumer(quint16 button);
int size(Report report);
}
