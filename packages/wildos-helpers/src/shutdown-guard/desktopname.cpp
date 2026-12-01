#include "desktopname.h"

#include <QByteArrayList>
#include <QFile>
#include <QHash>
#include <QStringDecoder>

#include <sys/stat.h>
#include <unistd.h>

namespace {

bool asciiSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' || c == '\r';
}

std::optional<QString> validUtf8(const QByteArray &bytes)
{
    QStringDecoder decoder(QStringDecoder::Utf8, QStringDecoder::Flag::Stateless);
    QString text = decoder(bytes);
    if (decoder.hasError())
        return std::nullopt;
    return text;
}

QByteArray envOr(const char *name, const QByteArray &fallback)
{
    const QByteArray value = qgetenv(name);
    return value.isEmpty() ? fallback : value;
}

QByteArray homeDir()
{
    return qgetenv("HOME");
}

// GLib's locale.alias handling, which turns names such as "english" into
// a real locale before the variants are worked out.
QHash<QByteArray, QByteArray> readAliases()
{
    QHash<QByteArray, QByteArray> table;
    QFile file(QStringLiteral("/usr/share/locale/locale.alias"));
    if (!file.open(QIODevice::ReadOnly))
        return table;
    while (!file.atEnd()) {
        QByteArray line = file.readLine(256).trimmed();
        if (line.isEmpty() || line[0] == '#')
            continue;
        qsizetype split = -1;
        for (qsizetype i = 0; i < line.size(); ++i) {
            if (line[i] == '\t' || line[i] == ' ' || line[i] == ':') {
                split = i;
                break;
            }
        }
        if (split < 0)
            continue;
        const QByteArray alias = line.left(split);
        qsizetype q = split + 1;
        while (q < line.size() && (line[q] == '\t' || line[q] == ' '))
            ++q;
        if (q >= line.size())
            continue;
        qsizetype end = q;
        while (end < line.size() && line[end] != '\t' && line[end] != ' ')
            ++end;
        if (!table.contains(alias))
            table.insert(alias, line.mid(q, end - q));
    }
    return table;
}

QByteArray unalias(QByteArray lang)
{
    static const QHash<QByteArray, QByteArray> aliases = readAliases();
    for (int i = 0;; ++i) {
        const auto it = aliases.constFind(lang);
        if (it == aliases.constEnd() || *it == lang)
            return lang;
        lang = *it;
        if (i == 30)
            return lang;
    }
}

void appendVariants(QByteArrayList &out, const QByteArray &locale)
{
    const qsizetype uscore = locale.indexOf('_');
    const qsizetype dot = locale.indexOf('.', uscore < 0 ? 0 : uscore);
    const qsizetype at = locale.indexOf('@', dot >= 0 ? dot : (uscore >= 0 ? uscore : 0));
    QByteArray language, territory, codeset, modifier;
    enum { Codeset = 1, Territory = 2, Modifier = 4 };
    int mask = 0;
    qsizetype end = locale.size();
    if (at >= 0) {
        modifier = locale.mid(at);
        end = at;
        mask |= Modifier;
    }
    if (dot >= 0) {
        codeset = locale.mid(dot, end - dot);
        end = dot;
        mask |= Codeset;
    }
    if (uscore >= 0) {
        territory = locale.mid(uscore, end - uscore);
        end = uscore;
        mask |= Territory;
    }
    language = locale.left(end);
    for (int j = 0; j <= mask; ++j) {
        const int i = mask - j;
        if (i & ~mask)
            continue;
        out.append(language + ((i & Territory) ? territory : QByteArray())
                   + ((i & Codeset) ? codeset : QByteArray()) + ((i & Modifier) ? modifier : QByteArray()));
    }
}

// g_get_language_names(): LANGUAGE first, as GLib does even when the
// locale is C, then LC_ALL, LC_MESSAGES and LANG.
const QByteArrayList &languageNames()
{
    static const QByteArrayList names = [] {
        QByteArray value;
        for (const char *name : {"LANGUAGE", "LC_ALL", "LC_MESSAGES", "LANG"}) {
            value = qgetenv(name);
            if (!value.isEmpty())
                break;
        }
        if (value.isEmpty())
            value = "C";
        QByteArrayList list;
        for (const QByteArray &lang : value.split(':'))
            appendVariants(list, unalias(lang));
        list.append("C");
        return list;
    }();
    return names;
}

struct KeyFile {
    QByteArray startGroup;
    QHash<QByteArray, QHash<QByteArray, QByteArray>> groups;

    std::optional<QByteArray> raw(const QByteArray &group, const QByteArray &key) const
    {
        const auto g = groups.constFind(group);
        if (g == groups.constEnd())
            return std::nullopt;
        const auto v = g->constFind(key);
        if (v == g->constEnd())
            return std::nullopt;
        return *v;
    }

    std::optional<QString> string(const QByteArray &group, const QByteArray &key) const
    {
        const auto value = raw(group, key);
        if (!value)
            return std::nullopt;
        QByteArray out;
        for (qsizetype i = 0; i < value->size(); ++i) {
            const char c = value->at(i);
            if (c != '\\') {
                out.append(c);
                continue;
            }
            if (++i >= value->size())
                return std::nullopt;
            switch (value->at(i)) {
            case 's': out.append(' '); break;
            case 'n': out.append('\n'); break;
            case 't': out.append('\t'); break;
            case 'r': out.append('\r'); break;
            case '\\': out.append('\\'); break;
            default: return std::nullopt;
            }
        }
        if (!validUtf8(*value))
            return std::nullopt;
        return QString::fromUtf8(out);
    }

    bool boolean(const QByteArray &group, const QByteArray &key) const
    {
        QByteArray value = raw(group, key).value_or(QByteArray());
        while (!value.isEmpty() && asciiSpace(value.back()))
            value.chop(1);
        return value == "true" || value == "1";
    }

    std::optional<QString> localeString(const QByteArray &group, const QByteArray &key) const
    {
        for (const QByteArray &lang : languageNames()) {
            if (auto value = string(group, key + '[' + lang + ']'))
                return value;
        }
        return string(group, key);
    }
};

bool groupName(const QByteArray &name)
{
    if (name.isEmpty())
        return false;
    for (const char c : name) {
        if (c == '[' || c == ']' || uchar(c) < 32 || uchar(c) == 127)
            return false;
    }
    return true;
}

bool keyName(const QByteArray &key)
{
    qsizetype q = 0;
    while (q < key.size() && key[q] != '=' && key[q] != '[' && key[q] != ']')
        ++q;
    if (q == 0 || key[0] == ' ' || key[q - 1] == ' ')
        return false;
    if (q < key.size() && key[q] == '[') {
        const qsizetype close = key.indexOf(']', q + 1);
        const QByteArray locale = key.mid(q + 1, close < 0 ? -1 : close - q - 1);
        const auto text = validUtf8(locale);
        if (close < 0 || !text)
            return false;
        for (const QChar c : *text) {
            if (!c.isLetterOrNumber() && c != u'-' && c != u'_' && c != u'.' && c != u'@')
                return false;
        }
        q = close + 1;
    }
    return q == key.size();
}

bool groupLine(const QByteArray &line)
{
    if (!line.startsWith('['))
        return false;
    const qsizetype close = line.indexOf(']');
    if (close < 0)
        return false;
    for (qsizetype i = close + 1; i < line.size(); ++i) {
        if (line[i] != ' ' && line[i] != '\t')
            return false;
    }
    return true;
}

// GKeyFile's parser, down to what makes it give up on a file.
std::optional<KeyFile> parseKeyFile(const QByteArray &data)
{
    KeyFile file;
    QByteArray current;
    bool inGroup = false;
    qsizetype start = 0;
    while (start < data.size()) {
        qsizetype newline = data.indexOf('\n', start);
        QByteArray line = data.mid(start, (newline < 0 ? data.size() : newline) - start);
        if (newline >= 0 && line.endsWith('\r'))
            line.chop(1);
        start = newline < 0 ? data.size() : newline + 1;

        qsizetype i = 0;
        while (i < line.size() && asciiSpace(line[i]))
            ++i;
        line = line.mid(i);
        if (line.isEmpty() || line[0] == '#')
            continue;
        if (groupLine(line)) {
            const QByteArray name = line.mid(1, line.lastIndexOf(']') - 1);
            if (!groupName(name))
                return std::nullopt;
            if (!inGroup)
                file.startGroup = name;
            current = name;
            inGroup = true;
            file.groups[current];
            continue;
        }
        const qsizetype eq = line.indexOf('=');
        if (eq <= 0 || !inGroup)
            return std::nullopt;
        QByteArray key = line.left(eq);
        while (!key.isEmpty() && asciiSpace(key.back()))
            key.chop(1);
        if (!keyName(key))
            return std::nullopt;
        qsizetype v = eq + 1;
        while (v < line.size() && asciiSpace(line[v]))
            ++v;
        const QByteArray value = line.mid(v);
        if (current == file.startGroup && key == "Encoding" && value.toUpper() != "UTF-8")
            return std::nullopt;
        file.groups[current][key] = value;
    }
    return file;
}

// g_shell_parse_argv(), as far as finding the program an Exec line runs,
// including the cases where GLib gives up on the whole line.
std::optional<QByteArray> shellProgram(const QByteArray &line)
{
    QByteArrayList tokens;
    QByteArray token;
    bool haveToken = false;
    char quote = '\0';
    bool escaped = false;
    auto delimit = [&] {
        if (haveToken)
            tokens.append(token);
        token.clear();
        haveToken = false;
    };
    auto add = [&](char c) {
        haveToken = true;
        token.append(c);
    };
    for (qsizetype p = 0; p < line.size(); ++p) {
        const char c = line[p];
        if (quote == '\\') {
            if (c != '\n') {
                add('\\');
                add(c);
            }
            quote = '\0';
        } else if (quote == '#') {
            while (p < line.size() && line[p] != '\n')
                ++p;
            quote = '\0';
            if (p >= line.size())
                break;
        } else if (quote) {
            if (c == quote && !(quote == '"' && escaped))
                quote = '\0';
            add(c);
        } else {
            switch (c) {
            case '\n':
                delimit();
                break;
            case ' ':
            case '\t':
                if (haveToken && !token.isEmpty())
                    delimit();
                break;
            case '\'':
            case '"':
                add(c);
                quote = c;
                break;
            case '\\':
                quote = c;
                break;
            case '#':
                if (p == 0 || line[p - 1] == ' ' || line[p - 1] == '\n' || line[p - 1] == '\0')
                    quote = c;
                else
                    add(c);
                break;
            default:
                add(c);
                break;
            }
        }
        if (p < line.size())
            escaped = line[p] == '\\' ? !escaped : false;
    }
    delimit();
    if (quote || tokens.isEmpty())
        return std::nullopt;

    const QByteArray &first = tokens.first();
    QByteArray out;
    for (qsizetype i = 0; i < first.size();) {
        const char c = first[i];
        if (c == '\\') {
            ++i;
            if (i < first.size()) {
                if (first[i] != '\n')
                    out.append(first[i]);
                ++i;
            }
        } else if (c == '\'') {
            const qsizetype close = first.indexOf('\'', i + 1);
            if (close < 0)
                return std::nullopt;
            out.append(first.mid(i + 1, close - i - 1));
            i = close + 1;
        } else if (c == '"') {
            ++i;
            bool closed = false;
            while (i < first.size()) {
                const char d = first[i];
                if (d == '"') {
                    ++i;
                    closed = true;
                    break;
                }
                if (d == '\\') {
                    ++i;
                    if (i < first.size() && (first[i] == '"' || first[i] == '\\' || first[i] == '`'
                                             || first[i] == '$' || first[i] == '\n')) {
                        out.append(first[i]);
                        ++i;
                    } else {
                        out.append('\\');
                    }
                } else {
                    out.append(d);
                    ++i;
                }
            }
            if (!closed)
                return std::nullopt;
        } else {
            out.append(c);
            ++i;
        }
    }
    return out;
}

bool runnable(const QByteArray &path)
{
    struct stat st;
    if (::access(path.constData(), X_OK) != 0 || ::stat(path.constData(), &st) != 0)
        return false;
    if (S_ISDIR(st.st_mode))
        return false;
    // access() says yes to root for any file; GLib then wants an x bit.
    return ::getuid() != 0 || (st.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH));
}

bool findProgram(const QByteArray &program)
{
    if (program.startsWith('/'))
        return runnable(program);
    if (program.contains('/')) {
        char cwd[4096];
        if (!::getcwd(cwd, sizeof(cwd)))
            return false;
        return runnable(QByteArray(cwd) + '/' + program);
    }
    QByteArray path = qgetenv("PATH");
    if (!qEnvironmentVariableIsSet("PATH"))
        path = "/bin:/usr/bin:.";
    for (const QByteArray &dir : path.split(':')) {
        if (runnable(dir.isEmpty() ? program : dir + '/' + program))
            return true;
    }
    return false;
}

std::optional<QString> loadName(const QByteArray &path)
{
    struct stat st;
    if (::stat(path.constData(), &st) != 0 || !S_ISREG(st.st_mode))
        return std::nullopt;
    QFile file(QString::fromUtf8(path));
    if (!file.open(QIODevice::ReadOnly))
        return std::nullopt;
    const auto keys = parseKeyFile(file.readAll());
    if (!keys || keys->startGroup != "Desktop Entry")
        return std::nullopt;
    const QByteArray group = "Desktop Entry";
    if (keys->string(group, "Type") != QStringLiteral("Application"))
        return std::nullopt;
    const auto tryExec = keys->string(group, "TryExec");
    if (tryExec && !tryExec->isEmpty() && !findProgram(tryExec->toUtf8()))
        return std::nullopt;
    const auto exec = keys->string(group, "Exec");
    if (exec && !exec->isEmpty()) {
        const auto program = shellProgram(exec->toUtf8());
        if (!program || !findProgram(*program))
            return std::nullopt;
    }
    if (keys->boolean(group, "Hidden"))
        return std::nullopt;
    return keys->localeString(group, "Name").value_or(QStringLiteral("Unnamed"));
}

// GIO indexes a folder's files by id, a file in a subfolder taking the
// folder's name and a dash as a prefix: kde/kate.desktop is kde-kate.desktop.
std::optional<QByteArray> findInDir(const QByteArray &dir, const QByteArray &id)
{
    const QByteArray direct = dir + '/' + id;
    if (::access(direct.constData(), F_OK) == 0)
        return direct;
    for (qsizetype dash = id.indexOf('-'); dash > 0; dash = id.indexOf('-', dash + 1)) {
        const QByteArray sub = dir + '/' + id.left(dash);
        struct stat st;
        if (::stat(sub.constData(), &st) == 0 && S_ISDIR(st.st_mode)) {
            if (auto found = findInDir(sub, id.mid(dash + 1)))
                return found;
        }
    }
    return std::nullopt;
}

} // namespace

std::optional<QString> desktopAppName(const QString &desktopId)
{
    const QByteArray id = desktopId.toUtf8();
    if (id.contains('/') || id.contains('\0'))
        return std::nullopt;
    QByteArrayList dirs {envOr("XDG_DATA_HOME", homeDir() + "/.local/share")};
    dirs += envOr("XDG_DATA_DIRS", "/usr/local/share/:/usr/share/").split(':');
    for (const QByteArray &dir : dirs) {
        // The first folder that has the id decides, even when GIO then
        // refuses the file: a broken or hidden copy masks the others.
        if (const auto path = findInDir(dir.isEmpty() ? QByteArray("applications") : dir + "/applications", id))
            return loadName(*path);
    }
    return std::nullopt;
}
