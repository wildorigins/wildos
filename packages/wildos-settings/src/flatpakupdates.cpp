#include "flatpakupdates.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QObject>
#include <QProcess>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>

#include <algorithm>
#include <memory>

#include <glib.h>
#include <unistd.h>

namespace
{
// The apps someone held back with flatpak mask in one installation, as
// flatpak reads them (flatpak_filter_glob_to_regexp): "org.example.App",
// "org.example.*" or "app/org.example.App/x86_64/stable".
QList<QRegularExpression> flatpakMasks(const QString &repo)
{
    QList<QRegularExpression> out;
    QFile file(repo + QStringLiteral("/config"));
    if (!file.open(QIODevice::ReadOnly)) {
        return out;
    }
    bool core = false;
    for (const QByteArray &raw : file.readAll().split('\n')) {
        const QString line = QString::fromUtf8(raw).trimmed();
        if (line.startsWith(QLatin1Char('['))) {
            core = line == QLatin1String("[core]");
            continue;
        }
        if (!core || !line.startsWith(QLatin1String("xa.masked="))) {
            continue;
        }
        const QString part = QStringLiteral("[.\\-_a-zA-Z0-9]*");
        for (QString glob : line.mid(10).split(QLatin1Char(';'), Qt::SkipEmptyParts)) {
            glob = glob.trimmed();
            QString regexp;
            if (glob.startsWith(QLatin1String("app/"))) {
                regexp = QStringLiteral("app/");
                glob.remove(0, 4);
            } else if (glob.startsWith(QLatin1String("runtime/"))) {
                regexp = QStringLiteral("runtime/");
                glob.remove(0, 8);
            } else {
                regexp = QStringLiteral("(app|runtime)/");
            }
            const QStringList parts = glob.split(QLatin1Char('/'));
            if (glob.isEmpty() || parts.size() > 3) {
                continue;
            }
            for (int i = 0; i < 3; ++i) {
                if (i > 0) {
                    regexp += QLatin1Char('/');
                }
                const QString p = parts.value(i);
                if (p.isEmpty()) {
                    regexp += part;
                    continue;
                }
                for (const QChar c : p) {
                    regexp += c == QLatin1Char('*') ? part : c == QLatin1Char('.') ? QStringLiteral("\\.") : QRegularExpression::escape(QString(c));
                }
            }
            out << QRegularExpression(QRegularExpression::anchoredPattern(regexp));
        }
    }
    return out;
}

// To the millisecond: a fetch and an update can fall in the same second.
qint64 modified(const QString &path)
{
    const QFileInfo info(path);
    return info.exists() ? info.lastModified().toMSecsSinceEpoch() : 0;
}

// Where this account keeps what an installation's sources listed when they
// were last fetched. flatpak keeps the one for everyone's under the
// person's cache, as only root may write to the installation itself.
QString fetchedLists(const FlatpakUpdates::Installation &installation)
{
    if (installation.option == QLatin1String("--system") && getuid() != 0) {
        return QStandardPaths::writableLocation(QStandardPaths::GenericCacheLocation) + QStringLiteral("/flatpak/system-cache/summaries");
    }
    return installation.folder + QStringLiteral("/repo/tmp/cache/summaries");
}

// What was fetched last is worth asking again for: never fetched, six hours
// old, or older than the last change to what is installed. flatpak counts
// any commit other than the one installed as an update, so lists from
// before the overnight update of apps for everyone would show the update it
// just installed as still waiting. The taskbar's icon fetches by the same
// rule (update-status).
bool listsBehind(const FlatpakUpdates::Installation &installation)
{
    const QString lists = fetchedLists(installation);
    qint64 fetched = modified(lists);
    const QDir dir(lists);
    for (const QFileInfo &file : dir.entryInfoList(QDir::Files)) {
        fetched = std::max(fetched, file.lastModified().toMSecsSinceEpoch());
    }
    return fetched == 0 || modified(installation.folder + QStringLiteral("/.changed")) > fetched
        || QDateTime::currentMSecsSinceEpoch() - fetched >= 6 * 3600 * 1000;
}

// The image an app from an OCI source (one added with an oci+https address)
// was installed from, or empty. Such a source lists each app by its image,
// while what is installed is a commit flatpak made from it, so remote-ls
// --updates lists every one of them as having an update for good, though
// flatpak update, the Store and Flatpak itself see nothing to install.
QString deployedAltId(const QString &folder, const QString &ref)
{
    QFile file(folder + QLatin1Char('/') + ref + QStringLiteral("/active/deploy"));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const QByteArray data = file.readAll();
    GBytes *bytes = g_bytes_new(data.constData(), gsize(data.size()));
    GVariant *deploy = g_variant_ref_sink(g_variant_new_from_bytes(G_VARIANT_TYPE("(ssasta{sv})"), bytes, FALSE));
    g_bytes_unref(bytes);
    GVariant *metadata = g_variant_get_child_value(deploy, 4);
    gchar *altId = nullptr;
    QString out;
    if (g_variant_lookup(metadata, "alt-id", "s", &altId)) {
        out = QString::fromUtf8(altId);
        g_free(altId);
    }
    g_variant_unref(metadata);
    g_variant_unref(deploy);
    return out;
}

QStringList outputLines(QProcess *process)
{
    QStringList out;
    for (const QString &line : QString::fromUtf8(process->readAllStandardOutput()).split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
        if (!line.trimmed().isEmpty()) {
            out << line.trimmed();
        }
    }
    return out;
}

QProcess *startFlatpak(QObject *context, const QStringList &args)
{
    auto process = new QProcess(context);
    process->setStandardInputFile(QProcess::nullDevice());
    process->setStandardErrorFile(QProcess::nullDevice());
    if (args.first() == QLatin1String("remote-ls")) {
        // bytesOf reads its sizes.
        QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
        environment.insert(QStringLiteral("LC_ALL"), QStringLiteral("C.UTF-8"));
        environment.remove(QStringLiteral("LANGUAGE"));
        process->setProcessEnvironment(environment);
    }
    process->start(QStringLiteral("flatpak"), args);
    return process;
}

// "685.2 MB", as flatpak prints a size in English, in bytes. 0 when it isn't one.
qint64 bytesOf(const QString &text)
{
    static const QHash<QString, double> units{{QStringLiteral("byte"), 1}, {QStringLiteral("bytes"), 1}, {QStringLiteral("kB"), 1e3},
                                              {QStringLiteral("MB"), 1e6}, {QStringLiteral("GB"), 1e9}};
    const QStringList parts = text.simplified().replace(QChar::Nbsp, QLatin1Char(' ')).split(QLatin1Char(' '), Qt::SkipEmptyParts);
    return parts.size() == 2 ? qint64(parts.first().toDouble() * units.value(parts.last())) : 0;
}

// The apps with an update in one installation, and what each downloads, fetched again first when
// what was fetched last is behind. Each source is asked on
// its own, as one whose list was never fetched (the Flathub source
// Kicksecure adds for everyone, say) makes a single remote-ls fail for all
// of them. A source that cannot be reached while fetching still counts what
// was fetched from it before.
void listInstallation(QObject *context, const FlatpakUpdates::Installation &installation, bool fetch,
                      const std::function<void(bool, const QHash<QString, qint64> &)> &done)
{
    fetch = fetch || listsBehind(installation);
    QProcess *remotes = startFlatpak(context, {QStringLiteral("remotes"), installation.option, QStringLiteral("--columns=name")});
    QObject::connect(remotes, &QProcess::finished, context, [context, remotes, installation, fetch, done](int code, QProcess::ExitStatus status) {
        remotes->deleteLater();
        if (status != QProcess::NormalExit || code != 0) {
            done(false, {});
            return;
        }
        const QStringList names = outputLines(remotes);
        if (names.isEmpty()) {
            done(true, {});
            return;
        }
        struct Pending {
            qsizetype left = 0;
            QHash<QString, qint64> apps;
        };
        auto pending = std::make_shared<Pending>();
        pending->left = names.size();
        const QList<QRegularExpression> masks = flatpakMasks(installation.folder + QStringLiteral("/repo"));
        const QStringList base{QStringLiteral("remote-ls"), installation.option, QStringLiteral("--updates"), QStringLiteral("--app"),
                               QStringLiteral("--columns=ref,commit,download-size")};
        const QString folder = installation.folder;
        auto take = [pending, masks, folder, done](const QStringList &lines) {
            for (const QString &line : lines) {
                const QString ref = line.section(QLatin1Char('\t'), 0, 0).trimmed();
                // flatpak shows the first 12 characters of the commit.
                const QString commit = line.section(QLatin1Char('\t'), 1, 1).trimmed();
                const QString id = ref.section(QLatin1Char('/'), 1, 1);
                const bool masked = std::any_of(masks.cbegin(), masks.cend(), [&ref](const QRegularExpression &m) {
                    return m.match(ref).hasMatch();
                });
                if (id.isEmpty() || masked || (!commit.isEmpty() && deployedAltId(folder, ref).startsWith(commit))) {
                    continue;
                }
                pending->apps.insert(id, bytesOf(line.section(QLatin1Char('\t'), 2, 2)));
            }
            if (--pending->left == 0) {
                done(true, pending->apps);
            }
        };
        for (const QString &name : names) {
            QProcess *process = startFlatpak(context, base + (fetch ? QStringList{} : QStringList{QStringLiteral("--cached")}) + QStringList{name});
            QObject::connect(process, &QProcess::finished, context, [context, process, base, name, fetch, take](int code, QProcess::ExitStatus status) {
                process->deleteLater();
                if (status == QProcess::NormalExit && code == 0) {
                    take(outputLines(process));
                    return;
                }
                if (!fetch) {
                    take({});
                    return;
                }
                QProcess *cached = startFlatpak(context, base + QStringList{QStringLiteral("--cached"), name});
                QObject::connect(cached, &QProcess::finished, context, [cached, take](int code, QProcess::ExitStatus status) {
                    cached->deleteLater();
                    take(status == QProcess::NormalExit && code == 0 ? outputLines(cached) : QStringList{});
                });
            });
        }
    });
}

// Each installed app's own name, by ID.
void appNames(QObject *context, const FlatpakUpdates::Installation &installation, const std::function<void(const QHash<QString, QString> &)> &done)
{
    QProcess *list = startFlatpak(context, {QStringLiteral("list"), QStringLiteral("--app"), installation.option, QStringLiteral("--columns=application,name")});
    QObject::connect(list, &QProcess::finished, context, [list, done](int code, QProcess::ExitStatus status) {
        list->deleteLater();
        QHash<QString, QString> names;
        if (status == QProcess::NormalExit && code == 0) {
            for (const QString &line : outputLines(list)) {
                const QString id = line.section(QLatin1Char('\t'), 0, 0).trimmed();
                const QString name = line.section(QLatin1Char('\t'), 1).trimmed();
                if (!id.isEmpty()) {
                    names.insert(id, name.isEmpty() ? id : name);
                }
            }
        }
        done(names);
    });
}

struct Found {
    QHash<QString, qint64> user;
    QHash<QString, qint64> system;
    QHash<QString, QString> names;
};

void listFrom(QObject *context, const QList<FlatpakUpdates::Installation> &left, bool fetch, const std::shared_ptr<Found> &found,
              const std::function<void(bool, const QVariantList &)> &done)
{
    if (left.isEmpty()) {
        QVariantList apps;
        QSet<QString> all(found->user.keyBegin(), found->user.keyEnd());
        all.unite(QSet<QString>(found->system.keyBegin(), found->system.keyEnd()));
        for (const QString &id : all) {
            apps.append(QVariantMap{
                {QStringLiteral("id"), id},
                {QStringLiteral("name"), found->names.value(id, id)},
                {QStringLiteral("user"), found->user.contains(id)},
                {QStringLiteral("system"), found->system.contains(id)},
                {QStringLiteral("size"), found->user.value(id) + found->system.value(id)},
            });
        }
        std::sort(apps.begin(), apps.end(), [](const QVariant &a, const QVariant &b) {
            return a.toMap().value(QStringLiteral("name")).toString().compare(b.toMap().value(QStringLiteral("name")).toString(), Qt::CaseInsensitive) < 0;
        });
        done(true, apps);
        return;
    }
    const FlatpakUpdates::Installation here = left.first();
    const QList<FlatpakUpdates::Installation> rest = left.mid(1);
    listInstallation(context, here, fetch, [context, here, rest, fetch, found, done](bool ok, const QHash<QString, qint64> &apps) {
        if (!ok) {
            done(false, {});
            return;
        }
        (here.option == QLatin1String("--system") ? found->system : found->user) = apps;
        if (apps.isEmpty()) {
            listFrom(context, rest, fetch, found, done);
            return;
        }
        appNames(context, here, [context, rest, fetch, found, done](const QHash<QString, QString> &names) {
            for (auto it = names.cbegin(); it != names.cend(); ++it) {
                if (!found->names.contains(it.key())) {
                    found->names.insert(it.key(), it.value());
                }
            }
            listFrom(context, rest, fetch, found, done);
        });
    });
}
}

QList<FlatpakUpdates::Installation> FlatpakUpdates::installations()
{
    QList<Installation> out;
    if (QStandardPaths::findExecutable(QStringLiteral("flatpak")).isEmpty()) {
        return out;
    }
    const QString user = qEnvironmentVariable("FLATPAK_USER_DIR", QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/flatpak"));
    const QString system = qEnvironmentVariable("FLATPAK_SYSTEM_DIR", QStringLiteral("/var/lib/flatpak"));
    if (QFileInfo::exists(user + QStringLiteral("/repo"))) {
        out.append({QStringLiteral("--user"), user});
    }
    if (QFileInfo::exists(system + QStringLiteral("/repo"))) {
        out.append({QStringLiteral("--system"), system});
    }
    return out;
}

void FlatpakUpdates::list(QObject *context, bool fetch, const std::function<void(bool, const QVariantList &)> &done)
{
    listFrom(context, installations(), fetch, std::make_shared<Found>(), done);
}
