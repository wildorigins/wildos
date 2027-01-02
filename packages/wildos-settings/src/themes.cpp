#include "themes.h"

#include "system.h"
#include "wallpaperpair.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSaveFile>
#include <QStandardPaths>
#include <QTimer>

#include <algorithm>

#include <csignal>
#include <unistd.h>

namespace
{
const QString rgbTool = QStringLiteral("/usr/libexec/wildos/rgb-devices");
const QString defaultTheme = QStringLiteral("dawn");
// The underglow renderer's default custom colour, Overclock's neon.
const QColor defaultCustom(0x3d, 0xff, 0x7a);
// The glass of a theme with none of its own, as WildOS.UI's Theme has it.
const QColor darkGlass(24, 26, 34, 242);
const QColor lightGlass(243, 243, 243, 245);
const QString minePrefix = QStringLiteral("mine-");

bool isMine(const QString &id)
{
    static const QRegularExpression pattern(QStringLiteral("^mine-[0-9a-f]{8}$"));
    return pattern.match(id).hasMatch();
}

QString mineFolder()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation) + QStringLiteral("/wildos/themes");
}

QJsonObject readJson(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QJsonDocument::fromJson(file.readAll()).object();
}

ThemeFile::Choices choicesOf(const QString &id)
{
    return ThemeFile::fromJson(readJson(mineFolder() + QLatin1Char('/') + id + QStringLiteral(".json")).value(QStringLiteral("choices")).toObject());
}

bool writeJson(const QString &path, const QJsonObject &object)
{
    QSaveFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(QJsonDocument(object).toJson()) > 0 && file.commit();
}

QColor jsonColour(const QJsonValue &value)
{
    if (value.isString()) {
        return QColor(value.toString());
    }
    const QJsonObject object = value.toObject();
    QColor colour(object.value(QStringLiteral("colour")).toString());
    if (colour.isValid()) {
        colour.setAlphaF(object.value(QStringLiteral("alpha")).toDouble(1.0));
    }
    return colour;
}

QString wallpaperName(const QString &path)
{
    const QString name = readJson(path + QStringLiteral("/metadata.json"))
                             .value(QStringLiteral("KPlugin")).toObject()
                             .value(QStringLiteral("Name")).toString();
    return name.isEmpty() ? QFileInfo(path).completeBaseName() : name;
}
}

Themes::Themes(QObject *parent)
    : QObject(parent)
{
    loadThemes();
    read();
    refreshRgbDevices();

    // Another Settings window, or the underglow pausing itself, can change
    // these too.
    m_watcher = KConfigWatcher::create(KSharedConfig::openConfig(QStringLiteral("wildosrc")));
    if (m_watcher) {
        connect(m_watcher.data(), &KConfigWatcher::configChanged, this, [this](const KConfigGroup &group) {
            const QString name = group.name();
            if (name == QLatin1String("Theme") || name == QLatin1String("Underglow") || name == QLatin1String("Lighting")) {
                read();
            }
        });
    }
}

void Themes::loadThemes()
{
    m_themes.clear();
    QMap<QString, QJsonObject> found;
    const QStringList dirs = QStandardPaths::locateAll(QStandardPaths::GenericDataLocation, QStringLiteral("wildos/themes"), QStandardPaths::LocateDirectory);
    for (const QString &dir : dirs) {
        const auto entries = QDir(dir).entryInfoList({QStringLiteral("*.json")}, QDir::Files);
        for (const QFileInfo &info : entries) {
            // The first location wins, as for any XDG data file.
            if (!found.contains(info.completeBaseName())) {
                found.insert(info.completeBaseName(), readJson(info.absoluteFilePath()));
            }
        }
    }

    QList<QJsonObject> sorted = found.values();
    std::stable_sort(sorted.begin(), sorted.end(), [](const QJsonObject &a, const QJsonObject &b) {
        return a.value(QStringLiteral("order")).toInt(1000) < b.value(QStringLiteral("order")).toInt(1000);
    });

    for (const QJsonObject &theme : std::as_const(sorted)) {
        const QString id = theme.value(QStringLiteral("id")).toString();
        if (id.isEmpty()) {
            continue;
        }
        const QJsonObject accent = theme.value(QStringLiteral("accent")).toObject();
        QStringList more;
        const QJsonArray extra = theme.value(QStringLiteral("moreWallpapers")).toArray();
        for (const QJsonValue &path : extra) {
            if (QFileInfo::exists(path.toString())) {
                more << wallpaperName(path.toString());
            }
        }
        const bool light = theme.value(QStringLiteral("mode")).toString() == QLatin1String("light");
        const QColor colour = jsonColour(accent.value(QStringLiteral("colour")));
        const QColor ink = jsonColour(theme.value(QStringLiteral("textOnAccent")));
        const QColor glass = jsonColour(theme.value(QStringLiteral("glass")));
        m_themes << QVariantMap{
            {QStringLiteral("id"), id},
            {QStringLiteral("isMine"), isMine(id)},
            {QStringLiteral("name"), theme.value(QStringLiteral("name")).toString()},
            {QStringLiteral("description"), theme.value(QStringLiteral("description")).toString()},
            {QStringLiteral("mode"), theme.value(QStringLiteral("mode")).toString()},
            {QStringLiteral("accent"), colour},
            {QStringLiteral("accentName"), accent.value(QStringLiteral("name")).toString()},
            {QStringLiteral("textOnAccent"), ink.isValid() ? ink : ThemeFile::inkOn(colour)},
            {QStringLiteral("glass"), glass.isValid() ? glass : light ? lightGlass : darkGlass},
            {QStringLiteral("taskbarGlass"), jsonColour(theme.value(QStringLiteral("taskbarGlass")))},
            {QStringLiteral("wallpaper"), theme.value(QStringLiteral("wallpaper")).toString()},
            {QStringLiteral("moreWallpaperNames"), more},
            {QStringLiteral("underglow"), theme.value(QStringLiteral("underglow")).toBool()},
            {QStringLiteral("isDefault"), theme.value(QStringLiteral("default")).toBool()},
        };
    }
}

QVariantMap Themes::currentTheme() const
{
    for (const QVariant &theme : m_themes) {
        if (theme.toMap().value(QStringLiteral("id")).toString() == m_current) {
            return theme.toMap();
        }
    }
    return {};
}

void Themes::read()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();

    const QString current = config->group(QStringLiteral("Theme")).readEntry("Id", defaultTheme);
    if (current != m_current) {
        m_current = current;
        Q_EMIT currentChanged();
    }

    const KConfigGroup underglow = config->group(QStringLiteral("Underglow"));
    m_underglow = underglow.readEntry("Enabled", false);
    m_underglowFromTheme = underglow.readEntry("FromTheme", false);
    m_underglowColour = underglow.readEntry("Colour", QStringLiteral("accent"));
    if (m_underglowColour != QLatin1String("custom") && m_underglowColour != QLatin1String("rgb")) {
        m_underglowColour = QStringLiteral("accent");
    }
    m_underglowCustom = QColor(underglow.readEntry("Custom", defaultCustom.name()));
    if (!m_underglowCustom.isValid()) {
        m_underglowCustom = defaultCustom;
    }
    m_underglowEffect = underglow.readEntry("Effect", QString());
    if (m_underglowColour == QLatin1String("rgb")) {
        m_underglowEffect = QStringLiteral("flowing");
    } else if (m_underglowEffect != QLatin1String("breathing")) {
        m_underglowEffect = QStringLiteral("steady");
    }
    m_lightingRgb = config->group(QStringLiteral("Lighting")).readEntry("Rgb", false);
    Q_EMIT underglowChanged();
}

// wildos-auto-theme keeps Start and the flyouts' Plasma style in step with
// the theme. It starts with the session, so after an update the one running
// is the old program until the next sign-in, and a version from before
// themes never switches the style. A running copy whose program file has
// been replaced is swapped for the new one.
void Themes::restartStaleAutoTheme()
{
    bool stale = false;
    const QStringList pids = QDir(QStringLiteral("/proc")).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &pid : pids) {
        bool number = false;
        const int value = pid.toInt(&number);
        if (!number || QFileInfo(QStringLiteral("/proc/") + pid).ownerId() != getuid()) {
            continue;
        }
        const QString exe = QFile::symLinkTarget(QStringLiteral("/proc/%1/exe").arg(pid));
        if (exe.startsWith(QStringLiteral("/usr/bin/wildos-auto-theme")) && exe.endsWith(QStringLiteral(" (deleted)"))) {
            ::kill(value, SIGTERM);
            stale = true;
        }
    }
    if (stale) {
        QProcess::startDetached(QStringLiteral("wildos-auto-theme"), {});
    }
}

void Themes::apply(const QString &id)
{
    QVariantMap theme;
    for (const QVariant &entry : std::as_const(m_themes)) {
        if (entry.toMap().value(QStringLiteral("id")).toString() == id) {
            theme = entry.toMap();
        }
    }
    if (theme.isEmpty()) {
        return;
    }

    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    config->group(QStringLiteral("Theme")).writeEntry("Id", id, KConfig::Notify);

    // Underglow that came on with a theme goes off with it; underglow the
    // person turned on stays. A theme with underglow brings its own look.
    KConfigGroup underglow = config->group(QStringLiteral("Underglow"));
    if (theme.value(QStringLiteral("underglow")).toBool()) {
        const bool theirs = m_underglow && !m_underglowFromTheme;
        underglow.writeEntry("Enabled", true, KConfig::Notify);
        underglow.writeEntry("Colour", QStringLiteral("accent"), KConfig::Notify);
        underglow.writeEntry("Effect", QStringLiteral("steady"), KConfig::Notify);
        underglow.writeEntry("FromTheme", !theirs, KConfig::Notify);
    } else if (m_underglow && m_underglowFromTheme) {
        underglow.writeEntry("Enabled", false, KConfig::Notify);
        underglow.writeEntry("FromTheme", false, KConfig::Notify);
    }
    config->sync();
    read();
    restartStaleAutoTheme();

    QQmlEngine *engine = qmlEngine(this);
    auto system = engine ? engine->singletonInstance<System *>("WildOS.Settings", "System") : nullptr;
    if (!system) {
        return;
    }
    const QString scheme = theme.value(QStringLiteral("mode")).toString() == QLatin1String("light") ? QStringLiteral("WildOSLight") : QStringLiteral("WildOS");
    const QColor accent = theme.value(QStringLiteral("accent")).value<QColor>();
    const ThemeFile::Choices mine = theme.value(QStringLiteral("isMine")).toBool() ? choicesOf(id) : ThemeFile::Choices();
    if (mine.shell.isEmpty()) {
        system->setColours(scheme, accent);
    } else {
        system->setColoursApart(scheme, accent, mine.shell);
    }
    const QString wallpaper = theme.value(QStringLiteral("wallpaper")).toString();
    if (QFileInfo::exists(wallpaper)) {
        system->setWallpaper(wallpaper);
    }
    if (theme.value(QStringLiteral("isMine")).toBool()) {
        applyChoices(mine);
    }
}

// What only a theme of their own holds. A built-in one leaves these as the
// person has them.
void Themes::applyChoices(const ThemeFile::Choices &c)
{
    auto system = qmlEngine(this)->singletonInstance<System *>("WildOS.Settings", "System");
    system->setTaskbarBackground(c.taskbarBackground);
    system->setTaskbarTransparency(c.taskbarTransparency);
    if (system->transparency() != c.transparency) {
        system->setTransparency(c.transparency);
    }
    if (c.underglow) {
        KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
        config->reparseConfiguration();
        KConfigGroup underglow = config->group(QStringLiteral("Underglow"));
        underglow.writeEntry("Colour", c.underglowColour, KConfig::Notify);
        underglow.writeEntry("Effect", c.underglowEffect, KConfig::Notify);
        if (c.underglowCustom.isValid()) {
            underglow.writeEntry("Custom", c.underglowCustom.name(), KConfig::Notify);
        }
        config->sync();
        read();
    }
}

QJsonObject Themes::builtIn(const QString &id) const
{
    const QStringList dirs = QStandardPaths::standardLocations(QStandardPaths::GenericDataLocation);
    for (const QString &name : {id, defaultTheme}) {
        for (const QString &dir : dirs) {
            const QJsonObject theme = isMine(name) ? QJsonObject() : readJson(dir + QStringLiteral("/wildos/themes/") + name + QStringLiteral(".json"));
            if (!theme.isEmpty()) {
                return theme;
            }
        }
    }
    return {};
}

QString Themes::freeName(const QString &wanted) const
{
    QStringList taken;
    for (const QVariant &theme : m_themes) {
        taken << theme.toMap().value(QStringLiteral("name")).toString().toLower();
    }
    QString name = wanted;
    for (int n = 2; taken.contains(name.toLower()); ++n) {
        name = QStringLiteral("%1 %2").arg(wanted).arg(n);
    }
    return name;
}

QString Themes::freeName() const
{
    return freeName(tr("My theme"));
}

QString Themes::store(ThemeFile::Choices choices, const QImage &picture)
{
    const QString folder = mineFolder();
    QString id;
    do {
        id = minePrefix + QStringLiteral("%1").arg(QRandomGenerator::global()->generate(), 8, 16, QLatin1Char('0'));
    } while (QFileInfo::exists(folder + QLatin1Char('/') + id + QStringLiteral(".json")));
    if (!QDir().mkpath(folder)) {
        return {};
    }
    const QJsonObject base = builtIn(choices.base);
    QString wallpaper = base.value(QStringLiteral("wallpaper")).toString();
    if (!picture.isNull()) {
        wallpaper = folder + QLatin1Char('/') + id + QStringLiteral(".jpg");
        if (!ThemeFile::fitted(picture).save(wallpaper, "JPEG", 92)) {
            QFile::remove(wallpaper);
            return {};
        }
    } else if (!choices.wallpaperName.isEmpty()) {
        const QString named = QStringLiteral("/usr/share/wallpapers/") + choices.wallpaperName;
        if (QFileInfo::exists(named)) {
            wallpaper = named;
        }
    }
    QJsonObject theme = ThemeFile::full(id, choices, base, wallpaper);
    // After the built-in ones, in the order they were made.
    theme.insert(QStringLiteral("order"), QDateTime::currentSecsSinceEpoch() / 10);
    if (!writeJson(folder + QLatin1Char('/') + id + QStringLiteral(".json"), theme)) {
        QFile::remove(folder + QLatin1Char('/') + id + QStringLiteral(".jpg"));
        return {};
    }
    loadThemes();
    Q_EMIT themesChanged();
    return id;
}

QString Themes::saveCurrent(const QString &name)
{
    auto system = qmlEngine(this)->singletonInstance<System *>("WildOS.Settings", "System");
    ThemeFile::Choices c;
    c.name = name.simplified().left(40);
    c.base = m_current;
    if (isMine(m_current)) {
        c.base = choicesOf(m_current).base;
    }
    c.light = system->lightMode();
    c.shell = system->customTheme() ? system->shellTheme() : QString();
    c.accent = system->accent();
    c.taskbarBackground = system->taskbarBackground();
    c.taskbarTransparency = system->taskbarTransparency();
    c.transparency = system->transparency();
    c.underglow = m_underglow;
    c.underglowColour = m_underglowColour;
    c.underglowCustom = m_underglowCustom;
    c.underglowEffect = m_underglowEffect;
    QImage picture;
    const QString wallpaper = WallpaperPair::plainPath(system->wallpaper());
    if (wallpaper.startsWith(QLatin1String("/usr/share/wallpapers/WildOS"))) {
        c.wallpaperName = QFileInfo(wallpaper).fileName();
    } else {
        // Any other set of sizes or video is shown by its largest still.
        picture = ThemeFile::readPicture(QFileInfo(wallpaper).isDir() ? system->largestPicture(wallpaper) : wallpaper);
        if (picture.isNull()) {
            return tr("The wallpaper couldn't be saved with the theme. Choose a picture as your wallpaper and try again.");
        }
    }
    const QString id = store(c, picture);
    if (id.isEmpty()) {
        return tr("The theme couldn't be saved.");
    }
    // The look is already on, so only the name of it changes.
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    config->group(QStringLiteral("Theme")).writeEntry("Id", id, KConfig::Notify);
    config->sync();
    read();
    return {};
}

QString Themes::rename(const QString &id, const QString &name)
{
    const QString path = mineFolder() + QLatin1Char('/') + id + QStringLiteral(".json");
    QJsonObject theme = isMine(id) ? readJson(path) : QJsonObject();
    const QString clean = name.simplified().left(40);
    if (theme.isEmpty() || clean.isEmpty()) {
        return tr("The theme couldn't be saved.");
    }
    QJsonObject choices = theme.value(QStringLiteral("choices")).toObject();
    choices.insert(QStringLiteral("name"), clean);
    theme.insert(QStringLiteral("choices"), choices);
    theme.insert(QStringLiteral("name"), clean);
    if (!writeJson(path, theme)) {
        return tr("The theme couldn't be saved.");
    }
    loadThemes();
    Q_EMIT themesChanged();
    Q_EMIT currentChanged();
    return {};
}

void Themes::remove(const QString &id)
{
    if (!isMine(id)) {
        return;
    }
    const QString path = mineFolder() + QLatin1Char('/') + id;
    // The look stays as it is, on the theme this one was made from.
    if (id == m_current) {
        const QString base = choicesOf(id).base;
        KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
        config->reparseConfiguration();
        config->group(QStringLiteral("Theme")).writeEntry("Id", builtIn(base).value(QStringLiteral("id")).toString(), KConfig::Notify);
        config->sync();
    }
    QFile::remove(path + QStringLiteral(".json"));
    // Its picture may still be the wallpaper, on the lock screen too.
    auto system = qmlEngine(this)->singletonInstance<System *>("WildOS.Settings", "System");
    const QString picture = path + QStringLiteral(".jpg");
    if (WallpaperPair::plainPath(system->wallpaper()) != picture && WallpaperPair::plainPath(system->lockWallpaper()) != picture) {
        QFile::remove(picture);
    }
    loadThemes();
    Q_EMIT themesChanged();
    read();
}

QString Themes::exportTo(const QString &id, const QUrl &file)
{
    const QJsonObject theme = isMine(id) ? readJson(mineFolder() + QLatin1Char('/') + id + QStringLiteral(".json")) : QJsonObject();
    ThemeFile::Shared shared;
    shared.choices = ThemeFile::fromJson(theme.value(QStringLiteral("choices")).toObject());
    QString path = file.toLocalFile();
    if (theme.isEmpty() || path.isEmpty()) {
        return tr("The theme couldn't be saved.");
    }
    if (!path.endsWith(QLatin1String(".wildostheme"))) {
        path += QStringLiteral(".wildostheme");
    }
    if (shared.choices.wallpaperName.isEmpty()) {
        shared.wallpaper = ThemeFile::readPicture(theme.value(QStringLiteral("wallpaper")).toString());
    }
    return ThemeFile::write(path, shared) ? QString() : tr("The theme couldn't be saved.");
}

void Themes::openFile(const QString &path)
{
    m_problem = importFrom(QUrl::fromLocalFile(path));
    Q_EMIT fileOpened();
}

QString Themes::importFrom(const QUrl &file)
{
    ThemeFile::Shared shared;
    if (!file.isLocalFile() || !ThemeFile::read(file.toLocalFile(), &shared)) {
        return tr("This isn't a Wild OS theme, or the file is damaged.");
    }
    shared.choices.name = freeName(shared.choices.name);
    const QString id = store(shared.choices, shared.wallpaper);
    if (id.isEmpty()) {
        return tr("The theme couldn't be saved.");
    }
    apply(id);
    return {};
}

// A change made on this page makes the underglow the person's own, so a
// later theme without underglow leaves it on.
void Themes::writeUnderglow(const QString &key, const QVariant &value)
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    KConfigGroup group = config->group(QStringLiteral("Underglow"));
    group.writeEntry(key.toUtf8().constData(), value, KConfig::Notify);
    group.writeEntry("FromTheme", false, KConfig::Notify);
    config->sync();
    read();
}

void Themes::setUnderglow(bool on)
{
    writeUnderglow(QStringLiteral("Enabled"), on);
}

void Themes::setUnderglowColour(const QString &colour)
{
    if (colour != QLatin1String("accent") && colour != QLatin1String("custom") && colour != QLatin1String("rgb")) {
        return;
    }
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    KConfigGroup group = config->group(QStringLiteral("Underglow"));
    group.writeEntry("Colour", colour, KConfig::Notify);
    // RGB only flows; a single colour is steady or breathing.
    if (colour == QLatin1String("rgb")) {
        group.writeEntry("Effect", QStringLiteral("flowing"), KConfig::Notify);
    } else if (m_underglowEffect == QLatin1String("flowing")) {
        group.writeEntry("Effect", QStringLiteral("steady"), KConfig::Notify);
    }
    if (colour == QLatin1String("custom") && !group.hasKey("Custom")) {
        group.writeEntry("Custom", m_underglowCustom.name(), KConfig::Notify);
    }
    group.writeEntry("FromTheme", false, KConfig::Notify);
    config->sync();
    read();
}

void Themes::setUnderglowCustom(const QColor &colour)
{
    if (!colour.isValid()) {
        return;
    }
    writeUnderglow(QStringLiteral("Custom"), colour.name(QColor::HexRgb));
}

void Themes::setUnderglowEffect(const QString &effect)
{
    const bool rgb = m_underglowColour == QLatin1String("rgb");
    if (rgb ? effect != QLatin1String("flowing") : effect != QLatin1String("steady") && effect != QLatin1String("breathing")) {
        return;
    }
    writeUnderglow(QStringLiteral("Effect"), effect);
}

void Themes::setLightingRgb(bool on)
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    config->group(QStringLiteral("Lighting")).writeEntry("Rgb", on, KConfig::Notify);
    config->sync();
    read();
}

void Themes::refreshRgbDevices()
{
    if (m_rgbProbe) {
        return;
    }
    if (!QFileInfo(rgbTool).isExecutable()) {
        if (m_rgbDevices != 0) {
            m_rgbDevices = 0;
            Q_EMIT rgbDevicesChanged();
        }
        return;
    }
    m_rgbProbe = new QProcess(this);
    // Looking for lighting can mean waking USB devices; a probe that hangs
    // counts as none rather than holding the row back for ever.
    QTimer::singleShot(15000, m_rgbProbe, [probe = m_rgbProbe] {
        probe->kill();
    });
    connect(m_rgbProbe, &QProcess::finished, this, [this](int code, QProcess::ExitStatus status) {
        const int count = status == QProcess::NormalExit && code == 0 ? QString::fromUtf8(m_rgbProbe->readAllStandardOutput()).trimmed().toInt() : 0;
        m_rgbProbe->deleteLater();
        m_rgbProbe = nullptr;
        if (count != m_rgbDevices) {
            m_rgbDevices = qMax(0, count);
            Q_EMIT rgbDevicesChanged();
        }
    });
    connect(m_rgbProbe, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart && m_rgbProbe) {
            m_rgbProbe->deleteLater();
            m_rgbProbe = nullptr;
        }
    });
    m_rgbProbe->start(rgbTool, {});
}

QString Themes::accentName(const QColor &colour) const
{
    for (const QVariant &theme : m_themes) {
        const QVariantMap map = theme.toMap();
        if (map.value(QStringLiteral("accent")).value<QColor>().rgb() == colour.rgb()) {
            return map.value(QStringLiteral("accentName")).toString();
        }
    }
    return {};
}
