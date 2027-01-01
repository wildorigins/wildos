#pragma once

#include <QString>

// The sign-in code in a message ("Your verification code is 482 913"), for
// the Copy code button. wildos-link finds the ones in texts (onetimecode.h);
// a mail has far more numbers in it, so this one only takes a number close to
// a word for a code, and never an order, a voucher or a postcode.
namespace LoginCode
{
// Empty when none is certain. Without the gap it may be written with.
QString find(const QString &text);
// Whether the words are about a code at all, when the number itself may be
// further down the message.
bool isAbout(const QString &text);
// Onto the clipboard as passwords go there: kept out of its history and gone
// again shortly after. Works with no window open.
void copy(const QString &code);
}
