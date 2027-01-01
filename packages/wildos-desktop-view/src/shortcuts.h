#pragma once

#include "weblinks.h"

#include <KApplicationTrader>
#include <KDesktopFile>
#include <KIO/Global>
#include <KService>
#include <KShell>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMimeData>
#include <QMimeDatabase>
#include <QMimeType>
#include <QRegularExpression>
#include <QStandardPaths>

// What a shortcut points at and how it is written: the Create shortcut
// dialog's Location, Create shortcut in the menus, and a web address on the
// clipboard. Nothing here runs anything.
// The same file is in wildos-files and wildos-desktop-view.
namespace Shortcuts
{
enum class Error { None, Empty, Missing, Unknown };

struct Target {
    Error error = Error::None;
    // One of these three: a place or page, a program with its arguments, or
    // the .desktop file of an app or shortcut to make another of.
    QUrl url;
    QStringList argv;
    QString copyOf;
    QString name;
    QString icon;
    QString workdir;
    bool terminal = false;
    // Marked as trusted, so opening it does not ask first.
    bool trusted = false;
    // The address was read out of a .url file, which may be a stranger's:
    // no icon is fetched from it.
    bool fromFile = false;
};

// One argument as the desktop entry specification wants it on an Exec line,
// before the escaping every value in the file gets (WebLinks::escape).
inline QString quoteArgument(const QString &argument)
{
    static const QRegularExpression plain(QStringLiteral("^[A-Za-z0-9_@+:,./=%-]+$"));
    QString out = argument;
    out.replace(QLatin1Char('%'), QLatin1String("%%"));
    if (plain.match(argument).hasMatch()) {
        return out;
    }
    QString quoted;
    for (const QChar c : std::as_const(out)) {
        if (QStringLiteral("\"`$\\").contains(c)) {
            quoted += QLatin1Char('\\');
        }
        quoted += c;
    }
    return QLatin1Char('"') + quoted + QLatin1Char('"');
}

inline QString execLine(const QStringList &argv)
{
    QStringList words;
    for (const QString &argument : argv) {
        words.append(quoteArgument(argument));
    }
    return words.join(QLatin1Char(' '));
}

// The same .desktop file under another name. Everything else stays as it
// was written, Exec above all: reading it and writing it again could change
// what it runs.
inline QByteArray renamed(const QByteArray &data, const QString &name)
{
    static const QRegularExpression dropped(QStringLiteral("^(Name|DBusActivatable)\\s*(\\[[^\\]]*\\])?\\s*="));
    QByteArray out;
    bool inEntry = false;
    const QList<QByteArray> lines = data.split('\n');
    for (qsizetype i = 0; i < lines.size(); ++i) {
        const QByteArray &line = lines.at(i);
        const QByteArray trimmed = line.trimmed();
        if (trimmed.startsWith('[')) {
            inEntry = trimmed == "[Desktop Entry]";
            out += line + '\n';
            if (inEntry) {
                out += "Name=" + WebLinks::escape(name) + '\n';
            }
            continue;
        }
        // An app started over D-Bus is found by its file's name, which the
        // copy does not have, so it goes by its Exec line.
        if (inEntry && dropped.match(QString::fromUtf8(trimmed)).hasMatch()) {
            continue;
        }
        out += line;
        if (i < lines.size() - 1) {
            out += '\n';
        }
    }
    return out;
}

inline QByteArray entry(const Target &target, const QString &name)
{
    if (!target.copyOf.isEmpty()) {
        QFile file(target.copyOf);
        return file.open(QIODevice::ReadOnly) ? renamed(file.readAll(), name) : QByteArray();
    }
    if (target.argv.isEmpty()) {
        return WebLinks::desktopEntry({target.url, name}, target.icon);
    }
    QByteArray data = "[Desktop Entry]\nType=Application\n";
    data += "Name=" + WebLinks::escape(name) + '\n';
    data += "Exec=" + WebLinks::escape(execLine(target.argv)) + '\n';
    data += "Icon=" + WebLinks::escape(target.icon) + '\n';
    if (!target.workdir.isEmpty()) {
        data += "Path=" + WebLinks::escape(target.workdir) + '\n';
    }
    if (target.terminal) {
        data += "Terminal=true\n";
    }
    return data;
}

// The name as a file name: no slash, nothing that hides it, and short
// enough to leave room for a number and ".desktop".
inline QString fileBase(const QString &name)
{
    QString clean;
    for (const QChar c : name) {
        clean += c == QLatin1Char('/') ? QLatin1Char('-') : c.category() == QChar::Other_Control ? QLatin1Char(' ') : c;
    }
    clean = clean.simplified();
    while (clean.startsWith(QLatin1Char('.'))) {
        clean.remove(0, 1);
    }
    while (clean.toUtf8().size() > 220) {
        clean.chop(clean.size() > 1 && clean.back().isLowSurrogate() ? 2 : 1);
    }
    return clean.trimmed();
}

inline bool isDesktopFile(const QString &path)
{
    return QFileInfo(path).isFile() && QMimeDatabase().mimeTypeForFile(path).name() == QLatin1String("application/x-desktop");
}

// A shortcut to a file or folder, which its icon is marked as. One to an app
// or a web page isn't: what it opens is already plain from its icon.
inline bool pointsElsewhere(const QString &path, bool link, const QMimeType &mime)
{
    if (link) {
        return !path.endsWith(QLatin1String(".desktop"));
    }
    if (path.isEmpty() || mime.name() != QLatin1String("application/x-desktop")) {
        return false;
    }
    const KDesktopFile desktop(path);
    return desktop.hasLinkType() && QUrl::fromUserInput(desktop.readUrl()).isLocalFile();
}

inline bool installedProgram(const QString &path)
{
    return path.startsWith(QLatin1String("/usr/")) || path.startsWith(QLatin1String("/bin/")) || path.startsWith(QLatin1String("/sbin/"));
}

// The app in Start that starts this program. Programs that run other
// people's scripts and apps would match any of those apps.
inline KService::Ptr appFor(const QString &program)
{
    static const QStringList runners = {
        QStringLiteral("sh"), QStringLiteral("bash"), QStringLiteral("dash"), QStringLiteral("zsh"), QStringLiteral("python"),
        QStringLiteral("python3"), QStringLiteral("perl"), QStringLiteral("ruby"), QStringLiteral("node"), QStringLiteral("java"),
        QStringLiteral("flatpak"), QStringLiteral("wine"), QStringLiteral("env"), QStringLiteral("kstart"), QStringLiteral("pkexec"),
    };
    const QString name = QFileInfo(program).fileName();
    if (runners.contains(name)) {
        return {};
    }
    KService::Ptr best;
    int bestScore = -1;
    const auto services = KApplicationTrader::query([&name](const KService::Ptr &service) {
        const QStringList words = KShell::splitArgs(service->exec());
        return !words.isEmpty() && QFileInfo(words.constFirst()).fileName() == name;
    });
    for (const KService::Ptr &service : services) {
        // The app itself rather than one of its extra entries ("New
        // window", "Compress to"), which pass it something.
        const QStringList words = KShell::splitArgs(service->exec()).mid(1);
        const bool bare = std::all_of(words.cbegin(), words.cend(), [](const QString &word) {
            return word.startsWith(QLatin1Char('%'));
        });
        const int score = (bare && !service->noDisplay() ? 2 : 0) + (service->terminal() ? 0 : 1);
        if (score > bestScore) {
            best = service;
            bestScore = score;
        }
    }
    return best;
}

// An app typed as it is called in Start ("Firefox"), or by its id.
inline KService::Ptr appNamed(const QString &typed)
{
    const auto services = KApplicationTrader::query([&typed](const KService::Ptr &service) {
        return !service->noDisplay() && !service->exec().isEmpty()
            && (service->name().compare(typed, Qt::CaseInsensitive) == 0 || service->storageId() == typed || service->desktopEntryName() == typed);
    });
    return services.isEmpty() ? KService::Ptr() : services.constFirst();
}

inline Target forDesktopFile(const QString &path)
{
    const KDesktopFile desktop(path);
    Target target;
    target.copyOf = path;
    target.name = desktop.readName();
    target.icon = desktop.readIcon();
    // Another shortcut to the same app is trusted when the first one is; a
    // downloaded one still asks.
    target.trusted = desktop.hasApplicationType() && (QFileInfo(path).isExecutable() || KDesktopFile::isAuthorizedDesktopFile(path));
    return target;
}

inline Target forProgram(const QString &program, const QStringList &arguments)
{
    Target target;
    target.argv = QStringList{program} + arguments;
    target.trusted = true;
    const KService::Ptr app = appFor(program);
    target.name = app ? app->name() : QFileInfo(program).fileName();
    target.icon = app && !app->icon().isEmpty() ? app->icon() : KIO::iconNameForUrl(QUrl::fromLocalFile(program));
    if (installedProgram(program)) {
        // A command with no app of its own writes to a terminal.
        target.terminal = !app || app->terminal();
    } else {
        // Games and the like look for their files beside them.
        target.workdir = QFileInfo(program).absolutePath();
        target.terminal = !app && QMimeDatabase().mimeTypeForFile(program).inherits(QStringLiteral("application/x-shellscript"));
    }
    return target;
}

// A file, folder or place that exists. A program someone downloaded stays a
// link to the file, so it asks before it runs as the file itself does.
inline Target forUrl(const QUrl &url)
{
    if (url.isLocalFile()) {
        const QString path = url.toLocalFile();
        if (isDesktopFile(path)) {
            const KDesktopFile desktop(path);
            if (desktop.hasApplicationType() || desktop.hasLinkType()) {
                return forDesktopFile(path);
            }
        }
        if (installedProgram(path) && QFileInfo(path).isFile() && QFileInfo(path).isExecutable()) {
            return forProgram(path, {});
        }
    }
    Target target;
    target.url = url;
    if (WebLinks::isInternetShortcut(url)) {
        const QUrl page = WebLinks::internetShortcut(url.toLocalFile());
        if (!page.isEmpty()) {
            target.url = page;
            target.fromFile = true;
        }
    }
    target.icon = WebLinks::isWeb(target.url) ? QStringLiteral("text-html") : KIO::iconNameForUrl(target.url);
    const QString file = url.adjusted(QUrl::StripTrailingSlash).fileName();
    const QString suffix = url.isLocalFile() && QFileInfo(url.toLocalFile()).isDir() ? QString() : QMimeDatabase().suffixForFileName(file);
    target.name = suffix.isEmpty() ? file : file.chopped(suffix.size() + 1);
    if (target.name.isEmpty()) {
        target.name = file.isEmpty() ? url.toDisplayString(QUrl::PreferLocalFile) : file;
    }
    return target;
}

inline Target failure(Error error)
{
    Target target;
    target.error = error;
    return target;
}

// A web address as people type one: with or without https, a port allowed.
inline QUrl webAddress(const QString &text)
{
    static const QRegularExpression space(QStringLiteral("\\s"));
    if (text.contains(space)) {
        return {};
    }
    const QUrl url(text, QUrl::StrictMode);
    if (WebLinks::isWeb(url)) {
        return url;
    }
    static const QRegularExpression local(QStringLiteral("^localhost(:\\d+)?([/?#].*)?$"), QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression port(QStringLiteral("^[^/:@]+\\.[^/:@]+:\\d+([/?#].*)?$"));
    const bool isLocal = local.match(text).hasMatch();
    if (!isLocal && !port.match(text).hasMatch() && (!url.scheme().isEmpty() || !text.contains(QLatin1Char('.')) || text.startsWith(QLatin1Char('.')) || text.startsWith(QLatin1Char('/')))) {
        return {};
    }
    const QUrl typed((isLocal ? QStringLiteral("http://") : QStringLiteral("https://")) + text, QUrl::StrictMode);
    return WebLinks::isWeb(typed) ? typed : QUrl();
}

inline Target forWeb(const QUrl &url)
{
    Target target;
    target.url = url;
    target.icon = QStringLiteral("text-html");
    target.name = url.host();
    if (target.name.startsWith(QLatin1String("www."))) {
        target.name = target.name.mid(4);
    }
    return target;
}

// What was typed as Location: a path, a web or mail address, an app, or a
// program with its arguments.
inline Target resolve(const QString &typed)
{
    const QString line = typed.trimmed();
    QString text = line;
    if (text.size() >= 2 && text.startsWith(QLatin1Char('"')) && text.endsWith(QLatin1Char('"')) && text.count(QLatin1Char('"')) == 2) {
        text = text.mid(1, text.size() - 2);
    }
    if (text.isEmpty()) {
        return failure(Error::Empty);
    }
    for (const QChar c : std::as_const(text)) {
        if (c.category() == QChar::Other_Control) {
            return failure(Error::Unknown);
        }
    }
    if (text == QLatin1String("~") || text.startsWith(QLatin1String("~/"))) {
        text = QDir::homePath() + text.mid(1);
    } else if (text.startsWith(QLatin1String("\\\\")) && text.size() > 2) {
        // A network folder as Windows writes it, \\server\share.
        text = QLatin1String("smb:") + QString(text).replace(QLatin1Char('\\'), QLatin1Char('/'));
    }

    const QUrl asUrl(text, QUrl::StrictMode);
    const bool path = QDir::isAbsolutePath(text) || asUrl.isLocalFile();
    if (path) {
        const QFileInfo info(asUrl.isLocalFile() ? asUrl.toLocalFile() : text);
        if (info.exists()) {
            return forUrl(QUrl::fromLocalFile(info.absoluteFilePath()));
        }
    } else if (const KService::Ptr app = appNamed(text)) {
        const QString file = QStandardPaths::locate(QStandardPaths::ApplicationsLocation, app->entryPath());
        if (!file.isEmpty()) {
            return forDesktopFile(file);
        }
    }

    // Split as a shell would, but nothing in it is expanded or run.
    KShell::Errors errors = KShell::NoError;
    const QStringList argv = KShell::splitArgs(line, KShell::TildeExpand, &errors);
    if (errors == KShell::NoError && !argv.isEmpty()) {
        QString first = argv.constFirst();
        // In quotes a shell leaves ~ alone, which nobody typing a path means.
        if (first.startsWith(QLatin1String("~/"))) {
            first = QDir::homePath() + first.mid(1);
        }
        if (QDir::isAbsolutePath(first)) {
            const QFileInfo info(first);
            if (!info.exists()) {
                return failure(Error::Missing);
            }
            if (info.isFile() && info.isExecutable() && !isDesktopFile(first)) {
                return forProgram(info.absoluteFilePath(), argv.mid(1));
            }
        } else if (!first.isEmpty() && !first.contains(QLatin1Char('/')) && !first.contains(QLatin1Char(':'))) {
            const QString program = QStandardPaths::findExecutable(first);
            if (!program.isEmpty()) {
                return forProgram(program, argv.mid(1));
            }
        }
    }
    if (path) {
        return failure(Error::Missing);
    }

    const QUrl web = webAddress(text);
    if (!web.isEmpty()) {
        return forWeb(web);
    }
    const bool mail = text.startsWith(QLatin1String("mailto:"), Qt::CaseInsensitive);
    const QUrl url = mail ? QUrl(text, QUrl::TolerantMode) : asUrl;
    if (!url.isValid() || url.scheme().isEmpty() || (url.host().isEmpty() && (!mail || url.path().isEmpty()))) {
        return failure(Error::Unknown);
    }
    Target target;
    target.url = url;
    target.name = mail ? url.path() : url.host();
    target.icon = mail ? QStringLiteral("mail-message") : KIO::iconNameForUrl(url);
    return target;
}

// The file or page a shortcut leads to, so opening it does what opening
// that would: a downloaded program asks first, a Windows one goes to App
// Bridge. Anything else comes back as it is.
inline QUrl follow(const QUrl &url)
{
    QUrl at = url;
    for (int hops = 0; hops < 8 && at.isLocalFile() && isDesktopFile(at.toLocalFile()); ++hops) {
        const KDesktopFile desktop(at.toLocalFile());
        const QUrl next(desktop.hasLinkType() ? desktop.readUrl() : QString());
        if (!next.isLocalFile() || !QFileInfo::exists(next.toLocalFile())) {
            break;
        }
        at = next;
    }
    return at;
}

// The clipboard when all it holds is one web address, copied as text or as
// a link, with the page's title when the browser sent one. Pictures, files
// and any other text give nothing, and a password manager's copy is not
// looked at.
inline WebLinks::Link webLink(const QMimeData *data)
{
    if (!data || data->hasImage() || data->hasFormat(QStringLiteral("x-kde-passwordManagerHint"))) {
        return {};
    }
    const QString text = data->hasText() ? data->text().trimmed() : QString();
    if (data->hasUrls()) {
        const QList<QUrl> urls = data->urls();
        // A picture's address in a list of files is saved as a picture.
        if (urls.size() != 1 || !WebLinks::isWeb(urls.constFirst()) || WebLinks::isPicture(urls.constFirst())) {
            return {};
        }
    } else if (text.isEmpty() || text.size() > 8192) {
        return {};
    }
    WebLinks::Data raw;
    for (const QString &format : WebLinks::formats()) {
        if (data->hasFormat(format)) {
            raw.insert(format, data->data(format));
        }
    }
    const QList<WebLinks::Link> links = WebLinks::fromData(raw);
    if (links.size() == 1 && (data->hasUrls() || webAddress(text) == links.constFirst().url)) {
        return links.constFirst();
    }
    if (!data->hasUrls() && text.startsWith(QLatin1String("www."), Qt::CaseInsensitive)) {
        return {webAddress(text), QString()};
    }
    return {};
}

// What to offer as Location when the dialog opens: the web address, mail
// address or path the clipboard holds, when it holds exactly one.
inline WebLinks::Link location(const QMimeData *data, QString *text)
{
    const WebLinks::Link link = webLink(data);
    if (!link.url.isEmpty()) {
        *text = link.url.toString();
        return link;
    }
    if (!data || data->hasFormat(QStringLiteral("x-kde-passwordManagerHint"))) {
        return {};
    }
    if (data->hasUrls()) {
        const QList<QUrl> urls = data->urls();
        if (urls.size() == 1 && urls.constFirst().isLocalFile()) {
            *text = urls.constFirst().toLocalFile();
        }
        return {};
    }
    const QString copied = data->hasText() ? data->text().trimmed() : QString();
    if (copied.isEmpty() || copied.size() > 8192 || copied.contains(QLatin1Char('\n'))) {
        return {};
    }
    const bool place = copied.startsWith(QLatin1Char('/')) || copied.startsWith(QLatin1String("~/")) || copied.startsWith(QLatin1String("\"/"))
        || copied.startsWith(QLatin1String("file:/")) || copied.startsWith(QLatin1String("mailto:"), Qt::CaseInsensitive);
    // A lone slash is more likely a stray character than a place.
    if (place && copied.size() > 1) {
        const Target target = resolve(copied);
        if (target.error == Error::None && target.argv.size() < 2) {
            *text = copied;
        }
    }
    return {};
}
}
