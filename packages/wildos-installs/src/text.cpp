#include "text.h"

#include <QCoreApplication>
#include <QLocale>
#include <QRegularExpression>

namespace Text
{
QString tr(const char *text)
{
    return QCoreApplication::translate("Installs", text);
}

QString size(quint64 bytes)
{
    // As File Explorer counts: 1024 to the kilobyte, one decimal below 10.
    const char *units[] = {QT_TRANSLATE_NOOP("Installs", "%1 bytes"), QT_TRANSLATE_NOOP("Installs", "%1 KB"),
                           QT_TRANSLATE_NOOP("Installs", "%1 MB"), QT_TRANSLATE_NOOP("Installs", "%1 GB")};
    double value = double(bytes);
    int unit = 0;
    while (value >= 1024 && unit < 3) {
        value /= 1024;
        ++unit;
    }
    const QLocale locale;
    const QString number = unit == 0 || value >= 10 ? locale.toString(qRound64(value)) : locale.toString(value, 'f', 1);
    return tr(units[unit]).arg(number);
}

QString sizeOf(quint64 done, quint64 total)
{
    return tr("%1 of %2").arg(size(done), size(total));
}

QString speed(quint64 bytesPerSecond)
{
    return tr("%1/s").arg(size(bytesPerSecond));
}

QString count(uint n, uint total)
{
    return tr("%1 of %2").arg(n).arg(total);
}

QString titleCase(const QString &text)
{
    if (text.isEmpty()) {
        return text;
    }
    return text.at(0).toUpper() + text.mid(1);
}

QString plain(const QString &text)
{
    static const QRegularExpression csi(QStringLiteral("\x1b\\[[0-?]*[ -/]*[@-~]"));
    static const QRegularExpression osc(QStringLiteral("\x1b\\][^\x07\x1b]*(\x07|\x1b\\\\)?"));
    static const QRegularExpression other(QStringLiteral("\x1b[()*+][0-9A-Za-z]|\x1b[=>78DEHMNOZc]"));
    QString s = text;
    s.remove(csi);
    s.remove(osc);
    s.remove(other);
    QString out;
    out.reserve(s.size());
    for (const QChar c : s) {
        if (c == QLatin1Char('\n') || c == QLatin1Char('\r') || c == QLatin1Char('\t') || c.unicode() >= 0x20) {
            if (c != QChar(0x7f)) {
                out.append(c);
            }
        } else if (c == QChar(0x08) && !out.isEmpty() && !out.endsWith(QLatin1Char('\n'))) {
            out.chop(1);
        }
    }
    return out;
}
}
