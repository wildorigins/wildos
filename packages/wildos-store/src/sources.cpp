#include "sources.h"

#include "catalog.h"
#include "flatpakbackend.h"
#include "localpackage.h"

#include <QFile>
#include <QFileInfo>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QRegularExpression>

#include <glib.h>

#include <algorithm>

namespace
{
// A .flatpakrepo is a few kilobytes, its key included.
constexpr qint64 largestFile = 1024 * 1024;

QString shownAddress(const QString &url)
{
    QString text = url.trimmed();
    text.remove(QRegularExpression(QStringLiteral("^[a-z+]+://"), QRegularExpression::CaseInsensitiveOption));
    while (text.endsWith(QLatin1Char('/'))) {
        text.chop(1);
    }
    return text;
}

QString sameUrl(const QString &url)
{
    QString text = url.trimmed().toLower();
    while (text.endsWith(QLatin1Char('/'))) {
        text.chop(1);
    }
    return text;
}

QString keyText(GKeyFile *file, const char *key)
{
    char *value = g_key_file_get_string(file, "Flatpak Repo", key, nullptr);
    const QString text = QString::fromUtf8(value).trimmed();
    g_free(value);
    return text;
}

// flatpak's rules for a remote's name, made from the file's name or title.
QString remoteName(const QString &from)
{
    QString name = from.toLower();
    name.replace(QRegularExpression(QStringLiteral("\\s+")), QStringLiteral("-"));
    name.remove(QRegularExpression(QStringLiteral("[^a-z0-9._-]")));
    while (name.startsWith(QLatin1Char('.')) || name.startsWith(QLatin1Char('-'))) {
        name.remove(0, 1);
    }
    return name.left(64);
}
}

Sources::Sources(QObject *parent)
    : QObject(parent)
{
    Catalog *catalog = Catalog::instance();
    FlatpakBackend *flatpak = catalog->flatpakBackend();
    connect(flatpak, &FlatpakBackend::sourcesChanged, this, &Sources::changed);
    connect(flatpak, &FlatpakBackend::installedChanged, this, &Sources::changed);
    connect(catalog, &Catalog::catalogRevisionChanged, this, &Sources::changed);
    connect(this, &Sources::changed, this, &Sources::readTabs);
    readTabs();
    connect(flatpak, &FlatpakBackend::sourceFinished, this, [this](const QString &op, const QString &name, bool ok, const QString &error) {
        if (op == QLatin1String("add")) {
            if (name != m_name || m_previewState != QLatin1String("adding")) {
                return;
            }
            if (ok) {
                m_previewState = QStringLiteral("added");
            } else {
                m_previewState = QStringLiteral("problem");
                m_preview.insert(QStringLiteral("problem"), error);
            }
            Q_EMIT previewChanged();
            return;
        }
        if (!m_busy.isEmpty() && name == m_busy.section(QLatin1Char('/'), 1)) {
            m_busy.clear();
        }
        m_message = ok ? QString() : error;
        Q_EMIT changed();
    });
}

Sources *Sources::create(QQmlEngine *engine, QJSEngine *js)
{
    Catalog::create(engine, js);
    auto sources = new Sources;
    QJSEngine::setObjectOwnership(sources, QJSEngine::JavaScriptOwnership);
    return sources;
}

namespace
{
QString sourceKey(const FlatpakSource &s)
{
    return (s.system ? QStringLiteral("system/") : QStringLiteral("user/")) + s.name;
}

// The names in a sentence: "A", "A and B", "A, B and C".
QString namesText(const QStringList &names)
{
    if (names.size() < 2) {
        return names.value(0);
    }
    return Sources::tr("%1 and %2").arg(names.mid(0, names.size() - 1).join(QStringLiteral(", ")), names.constLast());
}
}

QVariantList Sources::list() const
{
    Catalog *catalog = Catalog::instance();
    const FlatpakBackend *flatpak = catalog->flatpakBackend();
    const FlatpakSources sources = flatpak->sources();
    const FlatpakDeployedList deployed = flatpak->deployedApps();
    // Flathub for everyone is the same Flathub: one row, which counts the
    // apps installed from either.
    const bool userFlathub = std::any_of(sources.cbegin(), sources.cend(), [](const FlatpakSource &s) {
        return s.flathub && !s.system;
    });
    QVariantList listed;
    QVariantList fromFiles;
    // Apps from .flatpak files that name no address.
    QVariantList noUpdates;
    QStringList noUpdateApps;
    for (const FlatpakSource &s : sources) {
        if (s.flathub && s.system && userFlathub) {
            continue;
        }
        const int installed = int(std::count_if(deployed.cbegin(), deployed.cend(), [&s](const FlatpakDeployed &d) {
            return d.origin == s.name && (d.system == s.system || s.flathub);
        }));
        const bool updatable = !s.url.isEmpty();
        QVariantMap row{
            {QStringLiteral("key"), sourceKey(s)},
            {QStringLiteral("name"), s.name},
            {QStringLiteral("address"), shownAddress(s.url)},
            {QStringLiteral("homepage"), s.homepage},
            {QStringLiteral("everyone"), s.system},
            {QStringLiteral("updatable"), updatable},
            {QStringLiteral("enabled"), s.enabled},
            {QStringLiteral("installed"), installed},
        };
        if (s.leftover) {
            // Nothing to switch, only something to tidy away.
            row.insert(QStringLiteral("kind"), QStringLiteral("file"));
            row.insert(QStringLiteral("leftover"), true);
            row.insert(QStringLiteral("title"), s.title);
            row.insert(QStringLiteral("comment"), tr("Left behind by an app installed from a file, which is no longer on this PC. Nothing uses it now."));
            row.insert(QStringLiteral("locked"), true);
            row.insert(QStringLiteral("removable"), true);
            row.insert(QStringLiteral("installed"), 0);
            row.insert(QStringLiteral("apps"), -1);
            row.insert(QStringLiteral("only"), -1);
            fromFiles << row;
            continue;
        }
        if (s.fromFile) {
            // Named after its apps, which are what people know it by.
            const QString apps = namesText(s.apps);
            row.insert(QStringLiteral("kind"), QStringLiteral("file"));
            row.insert(QStringLiteral("title"), apps.isEmpty() ? s.title : apps);
            row.insert(QStringLiteral("comment"),
                       updatable ? tr("Added when %1 was installed from a file. Only its updates come from here.").arg(apps)
                                 : tr("Installed from a file that names no place for updates, so Flatpak can't update it. "
                                      "Opening a newer file from its maker updates it, and some apps update themselves."));
            // Off stops the app's updates; removing it goes with the app.
            row.insert(QStringLiteral("locked"), !updatable);
            row.insert(QStringLiteral("removable"), false);
            row.insert(QStringLiteral("apps"), -1);
            row.insert(QStringLiteral("only"), -1);
            if (updatable) {
                fromFiles << row;
            } else {
                noUpdates << row;
                noUpdateApps << (s.apps.isEmpty() ? QStringList{s.title} : s.apps);
            }
            continue;
        }
        row.insert(QStringLiteral("kind"), QStringLiteral("flatpak"));
        row.insert(QStringLiteral("title"), s.title);
        row.insert(QStringLiteral("comment"), s.flathub ? tr("Apps from their makers and the community, checked by Flathub and run in a sandbox") : s.comment);
        // The Store is built round Flathub; it stays on and stays.
        row.insert(QStringLiteral("locked"), s.flathub);
        row.insert(QStringLiteral("removable"), !s.flathub);
        // The Store's catalogue reads the person's own sources only.
        const bool counted = s.enabled && !s.system;
        row.insert(QStringLiteral("apps"), counted ? catalog->remoteAppCount(s.name) : -1);
        row.insert(QStringLiteral("only"), counted ? catalog->remoteOnlyCount(s.name) : -1);
        listed << row;
    }
    // Flatpak makes a source for every such file, with nothing in it to
    // switch or remove, so several share a row that names their apps.
    if (noUpdates.size() > 1) {
        const bool everyone = std::all_of(noUpdates.cbegin(), noUpdates.cend(), [](const QVariant &row) {
            return row.toMap().value(QStringLiteral("everyone")).toBool();
        });
        noUpdateApps.removeDuplicates();
        noUpdateApps.sort(Qt::CaseInsensitive);
        QVariantMap row = noUpdates.constFirst().toMap();
        row.insert(QStringLiteral("key"), QStringLiteral("@files"));
        row.insert(QStringLiteral("name"), QStringLiteral("@files"));
        row.insert(QStringLiteral("title"), tr("Apps installed from files"));
        row.insert(QStringLiteral("comment"), tr("From .flatpak files that don't say where to get updates. The app that installed them may update them, or you can open a newer file."));
        row.insert(QStringLiteral("names"), namesText(noUpdateApps));
        row.insert(QStringLiteral("everyone"), everyone);
        row.insert(QStringLiteral("installed"), int(noUpdateApps.size()));
        noUpdates = {row};
    }
    QVariantList out = listed + fromFiles + noUpdates;
    // Wild OS's own repositories, which Wild OS keeps and updates itself.
    out << QVariantMap{
        {QStringLiteral("key"), QStringLiteral("@wildos")},
        {QStringLiteral("name"), QStringLiteral("@wildos")},
        {QStringLiteral("title"), QStringLiteral("Wild OS")},
        {QStringLiteral("address"), QStringLiteral("deb.wildos.io")},
        {QStringLiteral("comment"), tr("Wild OS itself, the apps we make and their updates")},
        {QStringLiteral("kind"), QStringLiteral("system")},
        {QStringLiteral("everyone"), true},
        {QStringLiteral("updatable"), true},
        {QStringLiteral("enabled"), true},
        {QStringLiteral("locked"), true},
        {QStringLiteral("removable"), false},
        {QStringLiteral("apps"), int(catalog->wildosApps().size())},
        {QStringLiteral("only"), -1},
        {QStringLiteral("installed"), -1},
    };
    out << QVariantMap{
        {QStringLiteral("key"), QStringLiteral("@debian")},
        {QStringLiteral("name"), QStringLiteral("@debian")},
        {QStringLiteral("title"), QStringLiteral("Debian")},
        {QStringLiteral("address"), QStringLiteral("deb.debian.org")},
        {QStringLiteral("comment"), tr("The system Wild OS is built on, and thousands of apps tested with it")},
        {QStringLiteral("kind"), QStringLiteral("system")},
        {QStringLiteral("everyone"), true},
        {QStringLiteral("updatable"), true},
        {QStringLiteral("enabled"), true},
        {QStringLiteral("locked"), true},
        {QStringLiteral("removable"), false},
        {QStringLiteral("apps"), catalog->aptAppCount()},
        {QStringLiteral("only"), -1},
        {QStringLiteral("installed"), -1},
    };
    return out;
}

void Sources::readTabs()
{
    QVariantList tabs;
    for (const auto &[name, title] : Catalog::instance()->sourceTabs()) {
        tabs << QVariantMap{{QStringLiteral("name"), name}, {QStringLiteral("title"), title}};
    }
    if (tabs != m_tabs) {
        m_tabs = tabs;
        Q_EMIT tabsChanged();
    }
}

void Sources::setEnabled(const QString &key, bool enabled)
{
    const bool system = key.startsWith(QLatin1String("system/"));
    const QString name = key.section(QLatin1Char('/'), 1);
    if (!m_busy.isEmpty() || name.isEmpty() || (name == QLatin1String(flathubRemote) && !system)) {
        return;
    }
    m_busy = key;
    m_message.clear();
    Q_EMIT changed();
    Catalog::instance()->flatpakBackend()->setSourceEnabled(name, enabled, system);
}

void Sources::remove(const QString &key, bool uninstallApps)
{
    const bool system = key.startsWith(QLatin1String("system/"));
    const QString name = key.section(QLatin1Char('/'), 1);
    if (!m_busy.isEmpty() || name.isEmpty() || (name == QLatin1String(flathubRemote) && !system)) {
        return;
    }
    m_busy = key;
    m_message.clear();
    Q_EMIT changed();
    Catalog::instance()->flatpakBackend()->removeSource(name, uninstallApps, system);
}

void Sources::refresh()
{
    Catalog::instance()->flatpakBackend()->refreshSources();
}

bool Sources::isSourceFile(const QString &argument)
{
    const QString file = LocalPackage::fileArgument(argument);
    if (file.startsWith(QLatin1String("https://"))) {
        return file.endsWith(QLatin1String(".flatpakrepo"), Qt::CaseInsensitive) && !LocalPackage::isFlathubAddress(QUrl(file));
    }
    return LocalPackage::isRepoFile(file) && !LocalPackage::isFlathubRepo(file);
}

void Sources::clearPreview()
{
    ++m_generation;
    m_previewState.clear();
    m_preview.clear();
    m_data.clear();
    m_name.clear();
    Q_EMIT previewChanged();
}

void Sources::fail(const QString &problem, const QString &address)
{
    m_previewState = QStringLiteral("problem");
    m_preview = {{QStringLiteral("address"), address}, {QStringLiteral("problem"), problem}};
    m_data.clear();
    Q_EMIT previewChanged();
}

void Sources::look(const QString &address)
{
    clearPreview();
    QString text = address.trimmed();
    if (text.isEmpty()) {
        return;
    }
    if (text.startsWith(QLatin1String("flatpak+"), Qt::CaseInsensitive)) {
        text = text.mid(8);
    }
    const QUrl url = QUrl::fromUserInput(text);
    const bool local = url.isLocalFile() || text.startsWith(QLatin1Char('/'));
    if (!local) {
        if (url.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) != 0 || url.host().isEmpty()) {
            fail(tr("Only secure addresses can be added. They start with https://."), text);
            return;
        }
        m_previewState = QStringLiteral("reading");
        m_preview = {{QStringLiteral("address"), url.toString()}};
        Q_EMIT previewChanged();
        if (!m_network) {
            m_network = new QNetworkAccessManager(this);
        }
        QNetworkRequest request(url);
        // Never on to a plain http: address.
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
        request.setTransferTimeout(30000);
        QNetworkReply *reply = m_network->get(request);
        const int generation = m_generation;
        connect(reply, &QNetworkReply::downloadProgress, reply, [reply](qint64 received, qint64) {
            if (received > largestFile) {
                reply->abort();
            }
        });
        connect(reply, &QNetworkReply::finished, this, [this, reply, url, generation] {
            reply->deleteLater();
            if (generation != m_generation) {
                return;
            }
            if (reply->error() != QNetworkReply::NoError) {
                fail(tr("Couldn't download the source's details from %1. Check you're online and the address is right.").arg(url.host()),
                     url.toString());
                return;
            }
            read(reply->readAll(), QFileInfo(url.path()).completeBaseName(), url.toString());
        });
        return;
    }
    const QString path = url.isLocalFile() ? url.toLocalFile() : text;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.size() > largestFile) {
        fail(tr("This file can't be read. It may have been moved, or be only partly downloaded."), path);
        return;
    }
    read(file.readAll(), QFileInfo(path).completeBaseName(), path);
}

Sources::Parsed Sources::parse(const QByteArray &data, const QString &nameHint, const QStringList &takenNames, const QStringList &takenUrls)
{
    Parsed out;
    GKeyFile *file = g_key_file_new();
    const bool loaded = g_key_file_load_from_data(file, data.constData(), gsize(data.size()), G_KEY_FILE_NONE, nullptr)
        && g_key_file_has_group(file, "Flatpak Repo");
    const QString key = loaded ? keyText(file, "GPGKey") : QString();
    if (loaded) {
        out.url = keyText(file, "Url");
        out.title = keyText(file, "Title");
        out.homepage = keyText(file, "Homepage");
        out.comment = keyText(file, "Comment");
        out.description = keyText(file, "Description");
    }
    g_key_file_free(file);

    // Sources kept as OCI images (oci+https:, as ArtCraft's) are read over
    // the same https and signed the same way.
    const bool oci = out.url.startsWith(QLatin1String("oci+"), Qt::CaseInsensitive);
    const QUrl url(oci ? out.url.mid(4) : out.url);
    if (!loaded || out.url.isEmpty() || !url.isValid()) {
        out.problem = tr("This isn't a source of apps the Store can read. A source's file ends in .flatpakrepo.");
        return out;
    }
    if (out.title.isEmpty()) {
        out.title = url.host();
    }
    if (LocalPackage::isFlathubAddress(url)) {
        out.problem = tr("Flathub is already set up. Every app on it is in the Store.");
        return out;
    }
    if (url.scheme().compare(QLatin1String("https"), Qt::CaseInsensitive) != 0) {
        out.problem = tr("%1 doesn't use a secure connection, so it can't be added.").arg(out.title);
        return out;
    }
    if (key.isEmpty() || QByteArray::fromBase64(key.toLatin1()).size() < 32) {
        out.problem = tr("%1 doesn't sign its apps, so it can't be added. Wild OS only adds sources that do.").arg(out.title);
        return out;
    }
    if (takenUrls.contains(sameUrl(out.url))) {
        out.problem = tr("%1 is already a source.").arg(out.title);
        return out;
    }
    QString base = remoteName(nameHint);
    if (base.isEmpty()) {
        base = remoteName(out.title);
    }
    if (base.isEmpty()) {
        base = remoteName(url.host());
    }
    QString name = base;
    for (int n = 2; takenNames.contains(name) || name == QLatin1String(flathubRemote); ++n) {
        name = QStringLiteral("%1-%2").arg(base).arg(n);
    }
    out.name = name;
    return out;
}

void Sources::read(const QByteArray &data, const QString &nameHint, const QString &address)
{
    QStringList names;
    QStringList urls;
    for (const FlatpakSource &s : Catalog::instance()->flatpakBackend()->sources()) {
        // A new source goes in the person's own installation, beside these.
        if (s.system) {
            continue;
        }
        names << s.name;
        // A file's source only updates its own app, so adding the full
        // source at the same address is no duplicate.
        if (!s.fromFile) {
            urls << sameUrl(s.url);
        }
    }
    const Parsed p = parse(data, nameHint, names, urls);
    m_preview = {
        {QStringLiteral("title"), p.title},
        {QStringLiteral("homepage"), p.homepage},
        {QStringLiteral("comment"), p.comment},
        {QStringLiteral("description"), p.description},
        {QStringLiteral("url"), shownAddress(p.url)},
        {QStringLiteral("address"), address},
        {QStringLiteral("problem"), p.problem},
    };
    m_data = p.problem.isEmpty() ? data : QByteArray();
    m_name = p.name;
    m_previewState = p.problem.isEmpty() ? QStringLiteral("ready") : QStringLiteral("problem");
    Q_EMIT previewChanged();
}

void Sources::add()
{
    if (m_previewState != QLatin1String("ready") || m_data.isEmpty() || m_name.isEmpty()) {
        return;
    }
    m_previewState = QStringLiteral("adding");
    Q_EMIT previewChanged();
    Catalog::instance()->flatpakBackend()->addSource(m_name, m_data);
}
