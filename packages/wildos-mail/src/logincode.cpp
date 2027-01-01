#include "logincode.h"

#include <QClipboard>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QGuiApplication>
#include <QMimeData>
#include <QRegularExpression>

#include <algorithm>

namespace
{
// Further from its word than this, a number is about something else. Four
// digits are as likely a street or a year, so they have to be closer.
constexpr qsizetype Near = 60;
constexpr qsizetype NearShort = 25;
// Codes come first in a message, and footers are all numbers.
constexpr qsizetype Looked = 4000;

const QRegularExpression &words()
{
    static const QRegularExpression all(
        QStringLiteral("\\b(?:code|codes|passcode|otp|m?tan|pin|one[- ]time|2fa"
                       "|c[oó]digo|codice|codi|cod(?:ul)?|k[oó]d(?:u|em|y|unuz|unu|ja|ot|om|it|i)?|koodi\\w{0,2}|kode\\w{0,2}|koden|kodas|kods|mã|kodea"
                       "|best[aä]tigungscode|sicherheitscode|κωδικ\\w+|код\\w{0,3})\\b"
                       "|验证码|驗證碼|校验码|动态码|認証コード|確認コード|コード|인증\\s?번호|인증\\s?코드|확인\\s?코드|รหัส|رمز|كود|کد|קוד|कोड|ओटीपी|কোড|குறியீடு"),
        QRegularExpression::CaseInsensitiveOption | QRegularExpression::UseUnicodePropertiesOption);
    return all;
}

// Codes that aren't for signing in, with the number that follows.
const QRegularExpression &others()
{
    static const QRegularExpression all(
        QStringLiteral("\\b(?:zip|post(?:al)?|area|country|discount|promo(?:tion(?:al)?)?|voucher|coupon|gift|offer|order|product|item|tracking|booking|reference|sort|dress|qr|bar)"
                       "[- ]?codes?\\b[^\\d\\n]{0,20}[\\d -]*"),
        QRegularExpression::CaseInsensitiveOption | QRegularExpression::UseUnicodePropertiesOption);
    return all;
}

QString relevant(const QString &text)
{
    return text.left(Looked).remove(others());
}
}

bool LoginCode::isAbout(const QString &text)
{
    return relevant(text).contains(words());
}

QString LoginCode::find(const QString &text)
{
    static const QRegularExpression numbers(
        QStringLiteral("(?<![\\d+.,/£$€#&=_%])(?<!\\d[: -])(?<![A-Za-z]{2})(?<![A-Za-z]{2}-)(?:\\d{3}[ -]\\d{3}|\\d{4,8})(?![\\d/:%_]|[.,]\\d|[ -]\\d|[A-Za-z])"));
    static const QRegularExpression year(QStringLiteral("^(?:19|20)\\d\\d$"));
    const QString about = relevant(text);

    QString best;
    qsizetype bestAway = -1;
    for (auto n = numbers.globalMatch(about); n.hasNext();) {
        const auto number = n.next();
        const QString digits = number.captured();
        if (year.match(digits).hasMatch()) {
            continue;
        }
        const qsizetype furthest = digits.size() > 4 ? Near : NearShort;
        for (auto w = words().globalMatch(about); w.hasNext();) {
            const auto word = w.next();
            const qsizetype away = std::max<qsizetype>(0, word.capturedStart() < number.capturedStart()
                                                              ? number.capturedStart() - word.capturedEnd()
                                                              : word.capturedStart() - number.capturedEnd());
            if (away <= furthest && (bestAway < 0 || away < bestAway)) {
                bestAway = away;
                best = digits;
            }
        }
    }
    static const QRegularExpression gap(QStringLiteral("[ -]"));
    return best.remove(gap);
}

void LoginCode::copy(const QString &code)
{
    if (code.isEmpty()) {
        return;
    }
    // The clipboard panel's end for programs with no window (linkedclipboard.h
    // in wildos-overlays).
    QDBusMessage call = QDBusMessage::createMethodCall(QStringLiteral("org.wildos.clipboard"), QStringLiteral("/org/wildos/clipboard/Linked"),
                                                       QStringLiteral("org.wildos.LinkedClipboard"), QStringLiteral("Set"));
    call << code.toUtf8() << true;
    auto *watcher = new QDBusPendingCallWatcher(QDBusConnection::sessionBus().asyncCall(call, 5000), qApp);
    QObject::connect(watcher, &QDBusPendingCallWatcher::finished, qApp, [watcher, code]() {
        watcher->deleteLater();
        const QDBusPendingReply<bool> reply = *watcher;
        if ((!reply.isError() && reply.value()) || !qobject_cast<QGuiApplication *>(qApp)) {
            return;
        }
        auto *data = new QMimeData;
        data->setText(code);
        data->setData(QStringLiteral("x-kde-passwordManagerHint"), QByteArrayLiteral("secret"));
        QGuiApplication::clipboard()->setMimeData(data);
    });
}
