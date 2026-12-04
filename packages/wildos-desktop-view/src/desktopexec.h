#pragma once

#include <KConfigGroup>
#include <KDesktopFile>
#include <KShell>

#include <QFile>
#include <QFileInfo>
#include <QStringList>

// App shortcuts (.desktop files) whose Exec line KDE refuses but GNOME runs.
// The desktop entry spec wants $, ` and " escaped inside quoted arguments,
// so KDE stops at "bash -c \"exec bash \\\"$(dirname ...)\"" with "Syntax
// error in command". GNOME reads the line as the shell would split it,
// without expanding anything, and game launchers generated for GNOME rely on
// that. This reads such a line the same way, for the shortcut to start the
// program directly; nothing in it is expanded by a shell here.
// The same file is in wildos-files and wildos-desktop-view.
namespace DesktopExec
{
struct Command {
    QStringList argv;
    QString workdir;
    bool terminal = false;
};

// Splits as g_shell_parse_argv does: whitespace between words, single quotes
// literal, double quotes literal except for \ before $ ` " \ or a newline,
// and a backslash outside quotes taking the next character as it is.
inline bool split(const QString &line, QStringList *out)
{
    QStringList words;
    QString word;
    bool inWord = false;
    for (int i = 0; i < line.size(); ++i) {
        const QChar c = line[i];
        if (c == QLatin1Char('\'')) {
            const int end = line.indexOf(QLatin1Char('\''), i + 1);
            if (end < 0) {
                return false;
            }
            word += line.mid(i + 1, end - i - 1);
            inWord = true;
            i = end;
        } else if (c == QLatin1Char('"')) {
            int j = i + 1;
            for (; j < line.size() && line[j] != QLatin1Char('"'); ++j) {
                if (line[j] == QLatin1Char('\\') && j + 1 < line.size() && QStringLiteral("$`\"\\\n").contains(line[j + 1])) {
                    ++j;
                }
                word += line[j];
            }
            if (j >= line.size()) {
                return false;
            }
            inWord = true;
            i = j;
        } else if (c == QLatin1Char('\\') && i + 1 < line.size()) {
            word += line[++i];
            inWord = true;
        } else if (c.isSpace()) {
            if (inWord) {
                words << word;
                word.clear();
                inWord = false;
            }
        } else {
            word += c;
            inWord = true;
        }
    }
    if (inWord) {
        words << word;
    }
    *out = words;
    return !words.isEmpty();
}

// The Exec line as written in the file, with only the escapes the desktop
// entry spec defines for values undone (a backslash before s, n, t, r or
// another backslash). KConfig treats any other backslash pair as a mistake
// and drops it, so the \" pairs inside a quoted argument, which GNOME keeps,
// came out as a different command.
inline QString rawExec(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return {};
    }
    bool inEntry = false;
    while (!file.atEnd()) {
        const QString line = QString::fromUtf8(file.readLine()).trimmed();
        if (line.startsWith(QLatin1Char('['))) {
            inEntry = line == QLatin1String("[Desktop Entry]");
        } else if (inEntry && line.startsWith(QLatin1String("Exec")) && line.mid(4).trimmed().startsWith(QLatin1Char('='))) {
            const QString value = line.mid(line.indexOf(QLatin1Char('=')) + 1).trimmed();
            QString out;
            for (int i = 0; i < value.size(); ++i) {
                if (value[i] == QLatin1Char('\\') && i + 1 < value.size()) {
                    const QChar n = value[i + 1];
                    QChar known;
                    if (n == QLatin1Char('s')) {
                        known = QLatin1Char(' ');
                    } else if (n == QLatin1Char('n')) {
                        known = QLatin1Char('\n');
                    } else if (n == QLatin1Char('t')) {
                        known = QLatin1Char('\t');
                    } else if (n == QLatin1Char('r')) {
                        known = QLatin1Char('\r');
                    } else if (n == QLatin1Char('\\')) {
                        known = QLatin1Char('\\');
                    }
                    if (!known.isNull()) {
                        out += known;
                        ++i;
                        continue;
                    }
                }
                out += value[i];
            }
            return out;
        }
    }
    return {};
}

// The command for a shortcut KDE can't read as written, or an empty argv
// when KDE reads it fine (or nobody could).
inline Command lenient(const QString &path)
{
    Command command;
    KDesktopFile desktop(path);
    const KConfigGroup entry = desktop.desktopGroup();
    if (entry.readEntry("Type") != QLatin1String("Application")) {
        return command;
    }
    const QString exec = rawExec(path);
    KShell::Errors error = KShell::NoError;
    KShell::splitArgs(exec, KShell::AbortOnMeta | KShell::TildeExpand, &error);
    if (exec.isEmpty() || (exec == entry.readEntry("Exec") && error == KShell::NoError)) {
        return command;
    }
    QStringList words;
    if (!split(exec, &words)) {
        return command;
    }
    // Field codes, as the spec lists them. Nothing is opened with the
    // shortcut, so the file and address ones drop out.
    static const QStringList dropped = {QStringLiteral("%f"), QStringLiteral("%F"), QStringLiteral("%u"), QStringLiteral("%U"),
                                        QStringLiteral("%d"), QStringLiteral("%D"), QStringLiteral("%n"), QStringLiteral("%N"),
                                        QStringLiteral("%v"), QStringLiteral("%m"), QStringLiteral("%i")};
    for (QString word : std::as_const(words)) {
        if (dropped.contains(word)) {
            continue;
        }
        word.replace(QStringLiteral("%k"), path);
        word.replace(QStringLiteral("%c"), desktop.readName());
        word.replace(QStringLiteral("%%"), QStringLiteral("%"));
        command.argv << word;
    }
    // Where the shortcut says to start, else its own folder, so a launcher
    // kept beside its game finds the files next to it.
    command.workdir = entry.readEntry("Path");
    if (command.workdir.isEmpty() || !QFileInfo(command.workdir).isDir()) {
        command.workdir = QFileInfo(path).absolutePath();
    }
    command.terminal = entry.readEntry("Terminal", false);
    return command;
}
}
