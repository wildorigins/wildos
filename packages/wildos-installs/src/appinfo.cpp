#include "appinfo.h"
#include "text.h"

#include <AppStreamQt/component.h>
#include <AppStreamQt/icon.h>
#include <AppStreamQt/launchable.h>
#include <AppStreamQt/pool.h>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLocale>
#include <QPointer>
#include <QProcess>
#include <QRegularExpression>
#include <QTextStream>

AppInfoLookup *AppInfoLookup::instance()
{
    static AppInfoLookup *lookup = new AppInfoLookup;
    return lookup;
}

AppInfoLookup::AppInfoLookup(QObject *parent)
    : QObject(parent)
{
}

QString AppInfoLookup::bareName(const QString &package)
{
    return package.section(QLatin1Char(':'), 0, 0);
}

void AppInfoLookup::loadCatalogue()
{
    if (m_loaded) {
        return;
    }
    m_loaded = true;
    AppStream::Pool pool;
    pool.setFlags(AppStream::Pool::Flags(AppStream::Pool::FlagLoadOsCatalog) | AppStream::Pool::FlagLoadOsMetainfo);
    if (!pool.load()) {
        return;
    }
    const auto box = pool.components();
    for (const AppStream::Component &c : box.toList()) {
        if (c.kind() != AppStream::Component::KindDesktopApp && c.kind() != AppStream::Component::KindConsoleApp
            && c.kind() != AppStream::Component::KindDriver && c.kind() != AppStream::Component::KindCodec) {
            continue;
        }
        AppInfo info;
        info.name = c.name();
        const QStringList desktop = c.launchable(AppStream::Launchable::KindDesktopId).entries();
        info.desktopId = desktop.value(0);
        // A themed icon name follows the person's icon theme; otherwise the
        // catalogue's cached picture.
        QString cached;
        for (const AppStream::Icon &icon : c.icons()) {
            if (icon.kind() == AppStream::Icon::KindStock && info.icon.isEmpty()) {
                info.icon = icon.name();
            } else if ((icon.kind() == AppStream::Icon::KindCached || icon.kind() == AppStream::Icon::KindLocal) && icon.url().isLocalFile()
                       && QFileInfo::exists(icon.url().toLocalFile())) {
                if (cached.isEmpty() || icon.width() == 64) {
                    cached = icon.url().toLocalFile();
                }
            }
        }
        if (info.icon.isEmpty()) {
            info.icon = cached;
        }
        for (const QString &package : c.packageNames()) {
            auto it = m_catalogue.find(package);
            // Desktop apps first: a driver or codec component sharing the
            // package does not rename it.
            if (it == m_catalogue.end() || (c.kind() == AppStream::Component::KindDesktopApp && it->desktopId.isEmpty())) {
                m_catalogue.insert(package, info);
            }
        }
    }
}

void AppInfoLookup::release()
{
    m_catalogue.clear();
    m_catalogue.squeeze();
    m_loaded = false;
}

namespace
{
// Name, icon and whether it is shown, from a .desktop file, in the PC's
// language where the file has it.
AppInfo readDesktop(const QString &path)
{
    QFile f(path);
    AppInfo info;
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return info;
    }
    const QString lang = QLocale().name();
    const QString shortLang = lang.section(QLatin1Char('_'), 0, 0);
    QString name, localName, shortName;
    bool inEntry = false;
    bool hidden = false;
    QTextStream in(&f);
    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.startsWith(QLatin1Char('['))) {
            inEntry = line == QLatin1String("[Desktop Entry]");
            continue;
        }
        if (!inEntry) {
            continue;
        }
        const int eq = line.indexOf(QLatin1Char('='));
        if (eq < 0) {
            continue;
        }
        const QString key = line.left(eq).trimmed();
        const QString value = line.mid(eq + 1).trimmed();
        if (key == QLatin1String("Name")) {
            name = value;
        } else if (key == QStringLiteral("Name[%1]").arg(lang)) {
            localName = value;
        } else if (key == QStringLiteral("Name[%1]").arg(shortLang)) {
            shortName = value;
        } else if (key == QLatin1String("Icon")) {
            info.icon = value;
        } else if ((key == QLatin1String("NoDisplay") || key == QLatin1String("Hidden")) && value == QLatin1String("true")) {
            hidden = true;
        }
    }
    if (hidden) {
        return {};
    }
    info.name = !localName.isEmpty() ? localName : !shortName.isEmpty() ? shortName : name;
    info.desktopId = QFileInfo(path).fileName();
    return info;
}
}

AppInfo AppInfoLookup::fromInstalled(const QString &package) const
{
    // dpkg's file list for the package, with or without its architecture.
    const QString bare = bareName(package);
    QStringList lists = QDir(QStringLiteral("/var/lib/dpkg/info")).entryList({bare + QStringLiteral(".list"), bare + QStringLiteral(":*.list")}, QDir::Files);
    for (const QString &list : lists) {
        QFile f(QStringLiteral("/var/lib/dpkg/info/") + list);
        if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
            continue;
        }
        while (!f.atEnd()) {
            const QString path = QString::fromUtf8(f.readLine()).trimmed();
            if (path.startsWith(QLatin1String("/usr/share/applications/")) && path.endsWith(QLatin1String(".desktop"))) {
                const AppInfo info = readDesktop(path);
                if (info.isApp()) {
                    return info;
                }
            }
        }
    }
    return {};
}

AppInfo AppInfoLookup::forPackage(const QString &package)
{
    const QString bare = bareName(package);
    if (bare.isEmpty()) {
        return {};
    }
    loadCatalogue();
    const AppInfo info = m_catalogue.value(bare);
    if (info.isApp()) {
        return info;
    }
    return fromInstalled(bare);
}

AppInfo AppInfoLookup::best(const QStringList &packages)
{
    for (const QString &p : packages) {
        const AppInfo info = forPackage(p);
        if (info.isApp()) {
            return info;
        }
    }
    return {};
}

void AppInfoLookup::describe(const QString &package, QObject *context, std::function<void(const QString &)> done)
{
    const QString bare = bareName(package);
    if (m_descriptions.contains(bare)) {
        done(m_descriptions.value(bare));
        return;
    }
    auto *process = new QProcess(this);
    QPointer<QObject> guard(context);
    process->setProcessChannelMode(QProcess::SeparateChannels);
    connect(process, &QProcess::finished, this, [this, process, bare, guard, done] {
        QString summary;
        const QStringList lines = QString::fromUtf8(process->readAllStandardOutput()).split(QLatin1Char('\n'));
        for (const QString &line : lines) {
            if (line.startsWith(QLatin1String("Description-en: ")) || line.startsWith(QLatin1String("Description: "))) {
                summary = line.section(QLatin1Char(':'), 1).trimmed();
                break;
            }
        }
        summary = Text::titleCase(summary.isEmpty() ? bare : summary);
        m_descriptions.insert(bare, summary);
        process->deleteLater();
        if (guard) {
            done(summary);
        }
    });
    process->start(QStringLiteral("apt-cache"), {QStringLiteral("show"), QStringLiteral("--no-all-versions"), package});
}

QString AppInfoLookup::mainPackage(const QStringList &packages)
{
    static const QRegularExpression supporting(QStringLiteral("^lib|-(common|data|dev|doc|bin|core|l10n|locale|fonts?)$|^fonts-|^python3-|^perl-|^gir1\.2-"));
    for (const QString &p : packages) {
        if (!supporting.match(bareName(p)).hasMatch()) {
            return p;
        }
    }
    return packages.value(0);
}
