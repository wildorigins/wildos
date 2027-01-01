#include "wallpaperpair.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QColor>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QUrl>

namespace WallpaperPair
{
namespace
{
const QString groupName = QStringLiteral("ModeWallpaper");
}

Pair read()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    const KConfigGroup group = config->group(groupName);
    Pair pair;
    pair.light = group.readEntry("Light");
    pair.dark = group.readEntry("Dark");
    pair.on = group.readEntry("Enabled", false) && !pair.light.isEmpty() && !pair.dark.isEmpty();
    pair.lightShown = group.readEntry("Shown") == QLatin1String("light");
    return pair;
}

void write(const Pair &pair)
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    config->reparseConfiguration();
    KConfigGroup group = config->group(groupName);
    group.writeEntry("Enabled", pair.on, KConfig::Notify);
    group.writeEntry("Light", pair.light, KConfig::Notify);
    group.writeEntry("Dark", pair.dark, KConfig::Notify);
    group.writeEntry("Shown", pair.lightShown ? QStringLiteral("light") : QStringLiteral("dark"), KConfig::Notify);
    config->sync();
}

bool lightMode()
{
    KSharedConfigPtr globals = KSharedConfig::openConfig(QStringLiteral("kdeglobals"));
    globals->reparseConfiguration();
    const QStringList rgb = globals->group(QStringLiteral("Colors:Window")).readEntry("BackgroundNormal").split(QLatin1Char(','));
    if (rgb.size() >= 3) {
        return QColor(rgb[0].trimmed().toInt(), rgb[1].trimmed().toInt(), rgb[2].trimmed().toInt()).lightnessF() >= 0.5;
    }
    return globals->group(QStringLiteral("General")).readEntry("ColorScheme").contains(QLatin1String("Light"));
}

QString plainPath(const QString &urlOrPath)
{
    QString path = urlOrPath.startsWith(QLatin1String("file:")) ? QUrl(urlOrPath).toLocalFile() : urlOrPath;
    const qsizetype size = path.indexOf(QLatin1String("/contents/images"));
    if (size > 0) {
        path.truncate(size);
    }
    while (path.length() > 1 && path.endsWith(QLatin1Char('/'))) {
        path.chop(1);
    }
    return path;
}

QString pluginFor(const QString &path)
{
    KSharedConfigPtr wildos = KSharedConfig::openConfig(QStringLiteral("wildosrc"));
    wildos->reparseConfiguration();
    const QString id = wildos->group(QStringLiteral("Theme")).readEntry("Id");
    if (id.isEmpty()) {
        return {};
    }
    QFile file(QStandardPaths::locate(QStandardPaths::GenericDataLocation, QStringLiteral("wildos/themes/%1.json").arg(id)));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const QJsonObject theme = QJsonDocument::fromJson(file.readAll()).object();
    const QString plugin = theme.value(QStringLiteral("wallpaperPlugin")).toString();
    if (plugin.isEmpty() || plainPath(theme.value(QStringLiteral("wallpaper")).toString()) != path) {
        return {};
    }
    // A missing plugin would leave the desktop black; the plain image is
    // the safe way to show the picture.
    if (QStandardPaths::locate(QStandardPaths::GenericDataLocation, QStringLiteral("plasma/wallpapers/%1/metadata.json").arg(plugin)).isEmpty()) {
        return {};
    }
    return plugin;
}

QString showScript(const QString &path)
{
    const QString plugin = pluginFor(path);
    const QString url = scriptString(QUrl::fromLocalFile(path).toString());
    if (plugin.isEmpty()) {
        // Written here rather than through plasma-apply-wallpaperimage,
        // which takes only a plain path, so a photo picked in the file
        // dialog (a file:// address) or named with an apostrophe never
        // reached the desktop.
        return QStringLiteral("desktops().forEach(function (d) {"
                              "d.wallpaperPlugin = 'org.kde.image';"
                              "d.currentConfigGroup = ['Wallpaper', 'org.kde.image', 'General'];"
                              "d.writeConfig('Image', '%1');"
                              "d.reloadConfig(); });")
            .arg(url);
    }
    // The image plugin's Image is written too: Settings, Welcome and the
    // plain image plugin's fallback all read the wallpaper from there.
    return QStringLiteral("desktops().forEach(function (d) {"
                          "d.currentConfigGroup = ['Wallpaper', 'org.kde.image', 'General'];"
                          "d.writeConfig('Image', '%1');"
                          "d.wallpaperPlugin = '%2';"
                          "d.currentConfigGroup = ['Wallpaper', '%2', 'General'];"
                          "d.writeConfig('Image', '%1');"
                          "d.reloadConfig(); });")
        .arg(url, scriptString(plugin));
}

void adopt(const QString &path)
{
    Pair pair = read();
    if (!pair.on) {
        return;
    }
    const bool light = lightMode();
    (light ? pair.light : pair.dark) = plainPath(path);
    pair.lightShown = light;
    write(pair);
}

void showOnLockScreen(const QString &file)
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"));
    KConfigGroup greeter = config->group(QStringLiteral("Greeter"));
    greeter.writeEntry("WallpaperPlugin", QStringLiteral("org.kde.image"));
    greeter.group(QStringLiteral("Wallpaper")).group(QStringLiteral("org.kde.image")).group(QStringLiteral("General"))
        .writeEntry("Image", QUrl::fromLocalFile(file).toString(), KConfig::Notify);
    config->sync();
}

QString scriptString(QString text)
{
    return text.replace(QLatin1Char('\\'), QStringLiteral("\\\\")).replace(QLatin1Char('\''), QStringLiteral("\\'"));
}

QString switchScript(const Pair &pair, bool toLight, bool leaving, const QString &plugin)
{
    // Multi-argument arg() so a %1 in a file's name is never filled in.
    return QStringLiteral(R"js((function () {
var pair = ['%1', '%2'];
var image = '%3';
var plugin = '%4';
var leaving = %5;
function plain(value) {
    var path = String(value || '');
    if (path.indexOf('file://') === 0) {
        try { path = decodeURIComponent(path.substring(7)); } catch (e) { path = path.substring(7); }
    }
    var size = path.indexOf('/contents/images');
    if (size > 0) path = path.substring(0, size);
    while (path.length > 1 && path.charAt(path.length - 1) === '/') path = path.substring(0, path.length - 1);
    return path || '/usr/share/wallpapers/WildOS';
}
var all = desktops();
var stills = [];
all.forEach(function (d) {
    if (d.wallpaperPlugin !== 'org.kde.image' && d.wallpaperPlugin.indexOf('org.wildos.') !== 0) return;
    d.currentConfigGroup = ['Wallpaper', 'org.kde.image', 'General'];
    stills.push({ desktop: d, path: plain(d.readConfig('Image')) });
});
var adopted = '';
if (leaving && stills.length && stills.length === all.length && pair.indexOf(stills[0].path) < 0
    && stills.every(function (s) { return s.path === stills[0].path; })) {
    adopted = stills[0].path;
    pair.push(adopted);
}
stills.forEach(function (s) {
    if (pair.indexOf(s.path) < 0) return;
    var d = s.desktop;
    d.currentConfigGroup = ['Wallpaper', 'org.kde.image', 'General'];
    d.writeConfig('Image', image);
    d.wallpaperPlugin = plugin;
    if (plugin !== 'org.kde.image') {
        d.currentConfigGroup = ['Wallpaper', plugin, 'General'];
        d.writeConfig('Image', image);
    }
    d.reloadConfig();
});
print(all.length + ' ' + adopted);
})();)js")
        .arg(scriptString(pair.light),
             scriptString(pair.dark),
             scriptString(QUrl::fromLocalFile(pair.picture(toLight)).toString()),
             scriptString(plugin.isEmpty() ? QStringLiteral("org.kde.image") : plugin),
             leaving ? QStringLiteral("true") : QStringLiteral("false"));
}

bool readAnswer(const QString &printed, QString *adopted)
{
    const QString answer = printed.trimmed();
    const qsizetype space = answer.indexOf(QLatin1Char(' '));
    if (answer.left(space).toInt() <= 0) {
        return false;
    }
    *adopted = space < 0 ? QString() : answer.mid(space + 1);
    return true;
}
}
