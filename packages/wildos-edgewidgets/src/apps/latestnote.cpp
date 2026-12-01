#include "latestnote.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QRegularExpression>
#include <QStandardPaths>

namespace
{
// More than either shape of the widget shows.
constexpr int kMaxLines = 6;
// A note's opening is all the widget needs.
constexpr qint64 kReadBytes = 64 * 1024;

// Markdown's marks taken out of a line, as Notes' list preview does:
// emphasis, code and links keep only their words.
QString plain(QString text)
{
    static const QRegularExpression link(QStringLiteral("!?\\[([^\\]]*)\\]\\([^)]*\\)"));
    static const QRegularExpression marks(QStringLiteral("(\\*\\*|__|~~|`|\\*|(?<!\\w)_|_(?!\\w))"));
    text.replace(link, QStringLiteral("\\1"));
    text.remove(marks);
    return text.trimmed();
}
}

LatestNote::LatestNote(QObject *parent)
    : QObject(parent)
    , m_root(QDir::homePath() + QStringLiteral("/Notes"))
{
    m_rescan.setSingleShot(true);
    // Notes saves by writing a new file over the old one, which arrives as
    // a burst of changes.
    m_rescan.setInterval(300);
    connect(&m_rescan, &QTimer::timeout, this, &LatestNote::scan);
    connect(&m_watcher, &QFileSystemWatcher::directoryChanged, &m_rescan, qOverload<>(&QTimer::start));
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, &m_rescan, qOverload<>(&QTimer::start));
}

bool LatestNote::available() const
{
    return !QStandardPaths::findExecutable(QStringLiteral("wildos-notes")).isEmpty();
}

void LatestNote::setActive(bool active)
{
    if (active == m_active) {
        return;
    }
    m_active = active;
    Q_EMIT activeChanged();
    if (active) {
        scan();
    } else {
        m_rescan.stop();
        const QStringList watched = m_watcher.files() + m_watcher.directories();
        if (!watched.isEmpty()) {
            m_watcher.removePaths(watched);
        }
    }
}

void LatestNote::open() const
{
    QProcess::startDetached(QStringLiteral("wildos-notes"), {});
}

void LatestNote::scan()
{
    if (!m_active) {
        return;
    }
    QStringList watch;
    QString newest;
    QDateTime newestTime;
    const QDir root(m_root);
    if (root.exists()) {
        watch << m_root;
        const QStringList notebooks = root.entryList(QDir::Dirs | QDir::NoDotAndDotDot);
        for (const QString &notebook : notebooks) {
            if (notebook.startsWith(QLatin1Char('.'))) {
                continue;
            }
            const QDir dir(root.filePath(notebook));
            watch << dir.absolutePath();
            const QFileInfoList notes = dir.entryInfoList({QStringLiteral("*.md")}, QDir::Files | QDir::Readable);
            for (const QFileInfo &info : notes) {
                if (!newestTime.isValid() || info.lastModified() > newestTime) {
                    newestTime = info.lastModified();
                    newest = info.absoluteFilePath();
                }
            }
        }
    } else if (QFileInfo(QDir::homePath()).isDir()) {
        // Notes makes the folder on first use; the home folder says when.
        watch << QDir::homePath();
    }
    if (!newest.isEmpty()) {
        watch << newest;
    }
    const QStringList watched = m_watcher.files() + m_watcher.directories();
    for (const QString &path : watched) {
        if (!watch.contains(path)) {
            m_watcher.removePath(path);
        }
    }
    for (const QString &path : std::as_const(watch)) {
        if (!watched.contains(path)) {
            m_watcher.addPath(path);
        }
    }
    read(newest);
}

void LatestNote::read(const QString &path)
{
    QString title;
    QVariantList lines;
    QFile file(path);
    if (!path.isEmpty() && file.open(QIODevice::ReadOnly)) {
        QString text = QString::fromUtf8(file.read(kReadBytes));
        if (text.startsWith(QChar(0xfeff))) {
            text.remove(0, 1);
        }
        text.replace(QLatin1String("\r\n"), QLatin1String("\n"));
        QStringList all = text.split(QLatin1Char('\n'));
        // Front matter (Notes keeps pinned and colour there) is not text.
        if (!all.isEmpty() && all.first().trimmed() == QLatin1String("---")) {
            for (int i = 1; i < all.size(); ++i) {
                const QString fence = all.at(i).trimmed();
                if (fence == QLatin1String("---") || fence == QLatin1String("...")) {
                    all = all.mid(i + 1);
                    break;
                }
            }
        }
        static const QRegularExpression heading(QStringLiteral("^#{1,6}\\s+(.*)$"));
        static const QRegularExpression check(QStringLiteral("^[-*+]\\s+\\[([ xX])\\]\\s*(.*)$"));
        static const QRegularExpression bullet(QStringLiteral("^(?:[-*+]|\\d+[.)])\\s+(.*)$"));
        bool fenced = false;
        for (const QString &raw : std::as_const(all)) {
            const QString line = raw.trimmed();
            if (line.startsWith(QLatin1String("```"))) {
                fenced = !fenced;
                continue;
            }
            if (fenced || line.isEmpty()) {
                continue;
            }
            // Notes takes the first heading as the title, else the file name.
            if (title.isEmpty() && lines.isEmpty()) {
                const auto h = heading.match(line);
                if (h.hasMatch()) {
                    title = plain(h.captured(1));
                    continue;
                }
            }
            QString kind = QStringLiteral("text");
            QString words = line;
            if (const auto c = check.match(line); c.hasMatch()) {
                kind = c.captured(1).trimmed().isEmpty() ? QStringLiteral("todo") : QStringLiteral("done");
                words = c.captured(2);
            } else if (const auto b = bullet.match(line); b.hasMatch()) {
                kind = QStringLiteral("bullet");
                words = b.captured(1);
            } else if (const auto h = heading.match(line); h.hasMatch()) {
                words = h.captured(1);
            } else if (line.startsWith(QLatin1Char('>'))) {
                words = line.mid(1);
            }
            words = plain(words);
            if (words.isEmpty()) {
                continue;
            }
            lines.append(QVariantMap{{QStringLiteral("text"), words}, {QStringLiteral("kind"), kind}});
            if (lines.size() >= kMaxLines) {
                break;
            }
        }
        if (title.isEmpty()) {
            title = QFileInfo(path).completeBaseName();
        }
    }
    const QString shownPath = file.isOpen() ? path : QString();
    if (shownPath == m_path && title == m_title && lines == m_lines) {
        return;
    }
    m_path = shownPath;
    m_title = title;
    m_lines = lines;
    Q_EMIT changed();
}
