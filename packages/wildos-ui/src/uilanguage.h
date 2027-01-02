#pragma once

// The display language outside a QML app: what wildos-text and boot-words
// speak, and which translation file that is.

#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QStandardPaths>
#include <QString>
#include <QStringList>

namespace UiLanguage
{

// A key's value in a file of KEY=value lines, in [group] when one is named.
inline QString valueIn(const QString &path, const QString &group, const QString &wanted)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return {};
    bool inGroup = group.isEmpty();
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.startsWith(QLatin1Char('[')))
            inGroup = line == QLatin1Char('[') + group + QLatin1Char(']');
        else if (inGroup && line.startsWith(wanted + QLatin1Char('=')))
            return line.section(QLatin1Char('='), 1).remove(QLatin1Char('"')).trimmed();
    }
    return {};
}

inline bool means(const QString &language)
{
    const QString bare = language.section(QLatin1Char('.'), 0, 0);
    return !bare.isEmpty() && bare != QLatin1String("C") && bare != QLatin1String("POSIX");
}

// The session's own, then what Settings saved for this account (a root
// helper that runs something as the person has no session to go by), then the
// computer's. LC_ALL is left out on purpose: scripts set it to C to read
// other programs' output, never to speak English.
inline QStringList chosen()
{
    const QString config = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation) + QStringLiteral("/plasma-localerc");
    const QString system = QStringLiteral("/etc/default/locale");
    for (const QString &value : {qEnvironmentVariable("LANGUAGE"), valueIn(config, QStringLiteral("Translations"), QStringLiteral("LANGUAGE")),
                                 qEnvironmentVariable("LANG"), valueIn(system, {}, QStringLiteral("LANGUAGE")),
                                 valueIn(system, {}, QStringLiteral("LANG"))}) {
        if (means(value))
            return value.split(QLatin1Char(':'), Qt::SkipEmptyParts);
    }
    return {};
}

// "pt_BR.UTF-8" reads pt_BR, then pt. Empty for English, which the text
// already is but for American spelling, and for a language Wild OS doesn't
// have.
inline QStringList codes(const QStringList &languages)
{
    QStringList list;
    for (const QString &language : languages) {
        QString code = language.section(QLatin1Char('.'), 0, 0).section(QLatin1Char('@'), 0, 0);
        if (code.startsWith(QLatin1String("en"))) {
            if (code == QLatin1String("en_US"))
                list << code;
            break;
        }
        list << code;
        if (code.contains(QLatin1Char('_')))
            list << code.section(QLatin1Char('_'), 0, 0);
    }
    return list;
}

inline QString directory()
{
    const QString other = qEnvironmentVariable("WILDOS_TRANSLATIONS");
    return other.isEmpty() ? QStringLiteral("/usr/share/wildos/translations") : other;
}

}
