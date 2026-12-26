#pragma once

#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QString>

#include <algorithm>

// Paths typed the way Windows writes them: Documents\Work, \\nas\Media,
// C:\Users\Name\Documents and %USERPROFILE%\Documents.
// The same file is in wildos-files, wildos-overlays and wildos-portal.
namespace WindowsPath
{
// The path with each folder's name in the case it really has, as Windows
// takes documents\work for Documents\Work. Unchanged when it is nowhere.
inline QString inItsCase(const QString &path)
{
    if (!path.startsWith(QLatin1Char('/')) || QFileInfo::exists(path)) {
        return path;
    }
    QString found = QStringLiteral("/");
    const QStringList parts = path.split(QLatin1Char('/'), Qt::SkipEmptyParts);
    for (const QString &part : parts) {
        QString name = part;
        if (!QFileInfo::exists(found + part)) {
            const QStringList names = QDir(found).entryList(QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot);
            const auto match = std::find_if(names.begin(), names.end(), [&part](const QString &n) {
                return n.compare(part, Qt::CaseInsensitive) == 0;
            });
            if (match == names.end()) {
                return path;
            }
            name = *match;
        }
        found += name + QLatin1Char('/');
    }
    return found.size() > 1 ? found.chopped(1) : found;
}

// A folder of the user's, by the name Windows gives it, wherever it is here
// and whatever it is called in the user's language.
inline QString inHome(const QString &rest)
{
    static const QHash<QString, QStandardPaths::StandardLocation> folders = {
        {QStringLiteral("desktop"), QStandardPaths::DesktopLocation},   {QStringLiteral("documents"), QStandardPaths::DocumentsLocation},
        {QStringLiteral("downloads"), QStandardPaths::DownloadLocation}, {QStringLiteral("music"), QStandardPaths::MusicLocation},
        {QStringLiteral("pictures"), QStandardPaths::PicturesLocation}, {QStringLiteral("videos"), QStandardPaths::MoviesLocation},
    };
    const QString first = rest.section(QLatin1Char('/'), 0, 0);
    const auto folder = folders.constFind(first.toLower());
    if (folder == folders.constEnd()) {
        return QDir::homePath() + (rest.isEmpty() ? QString() : QLatin1Char('/') + rest);
    }
    return QStandardPaths::writableLocation(*folder) + rest.mid(first.size());
}

inline bool looksLike(const QString &text)
{
    static const QRegularExpression drive(QStringLiteral("^[A-Za-z]:([\\\\/]|$)"));
    return text.contains(QLatin1Char('\\')) || drive.match(text).hasMatch();
}

// What the text means here: a path, an smb:// address, or the text itself
// when it isn't written as Windows does or names something as it stands
// (a file's name can hold a backslash here).
inline QString translated(const QString &typed)
{
    if (!looksLike(typed) || QFileInfo::exists(typed)) {
        return typed;
    }
    QString text = typed;
    if (text.size() > 1 && text.startsWith(QLatin1Char('"')) && text.endsWith(QLatin1Char('"'))) {
        text = text.mid(1, text.size() - 2);
    }
    text.replace(QLatin1Char('\\'), QLatin1Char('/'));
    if (text.startsWith(QLatin1String("//"))) {
        return text.size() > 2 ? QStringLiteral("smb:") + text : QStringLiteral("/");
    }
    static const QRegularExpression profile(QStringLiteral("^(?:%userprofile%|[a-z]:/+users/+[^/]+)(?:/+(.*))?$"), QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch match = profile.match(text);
    if (match.hasMatch()) {
        return inItsCase(QDir::cleanPath(inHome(match.captured(1))));
    }
    // C:\ is the top of the drive Wild OS is on. Another letter means
    // nothing here, as drives go by their names.
    if (text.startsWith(QLatin1String("c:"), Qt::CaseInsensitive)) {
        return inItsCase(QDir::cleanPath(QLatin1Char('/') + text.mid(2)));
    }
    return text.startsWith(QLatin1Char('/')) ? inItsCase(QDir::cleanPath(text)) : text;
}
}
