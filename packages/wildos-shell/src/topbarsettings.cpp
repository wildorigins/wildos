#include "topbarsettings.h"

#include <KConfigGroup>
#include <KSharedConfig>

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocale>
#include <QMimeDatabase>
#include <QScreen>
#include <QStandardPaths>
#include <QTimeZone>
#include <QUrl>

#include <algorithm>

namespace
{
const QString groupName = QStringLiteral("TopBar");

KSharedConfigPtr config()
{
    return KSharedConfig::openConfig(QStringLiteral("wildosrc"));
}

QString oneOf(const QString &value, const QStringList &allowed)
{
    const QString v = value.trimmed().toLower();
    return allowed.contains(v) ? v : allowed.first();
}

// Shared by every copy in plasmashell: the desktop and the bar may each have
// a QML engine, and so a singleton, of their own.
bool pale = false;
QList<TopBarSettings *> all;

const QStringList sizes = {QStringLiteral("standard"), QStringLiteral("compact")};
const QStringList positions = {QStringLiteral("top"), QStringLiteral("left"), QStringLiteral("right")};
const QStringList displayChoices = {QStringLiteral("same"), QStringLiteral("each")};
const QStringList looks = {QStringLiteral("glass"), QStringLiteral("clear"), QStringLiteral("taskbar")};
}

TopBarSettings::TopBarSettings(QObject *parent)
    : QObject(parent)
    , m_watcher(KConfigWatcher::create(config()))
{
    all.append(this);
    connect(this, &QObject::destroyed, [](QObject *gone) {
        all.removeIf([gone](TopBarSettings *each) { return static_cast<QObject *>(each) == gone; });
    });
    connect(m_watcher.data(), &KConfigWatcher::configChanged, this, [this](const KConfigGroup &group) {
        // [TopBar][Screen eDP-1] arrives as "Screen eDP-1" under TopBar.
        if (group.name() == groupName || group.parent().name() == groupName) {
            read();
        }
    });
    if (auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance())) {
        connect(app, &QGuiApplication::primaryScreenChanged, this, [this] {
            Q_EMIT primaryScreenChanged();
            ++m_revision;
            Q_EMIT revisionChanged();
        });
    }
    keepFirstLayout();
    read();
}

// A bar nobody has edited has no layout saved and follows the default, which
// had a clock for Tokyo at first (#892). Bars already in use keep it: the
// first default becomes their own layout, once.
void TopBarSettings::keepFirstLayout()
{
    KSharedConfigPtr c = config();
    KConfigGroup g = c->group(groupName);
    if (g.readEntry("DefaultLayout", 1) >= 2) {
        return;
    }
    if (g.readEntry("Enabled", false) && g.readEntry("Layout", QString()).trimmed().isEmpty()) {
        const auto item = [](const char *type) { return QJsonObject{{QStringLiteral("type"), QLatin1String(type)}}; };
        const QJsonObject layout{
            {QStringLiteral("left"),
             QJsonArray{item("search"),
                        QJsonObject{{QStringLiteral("type"), QStringLiteral("path")}, {QStringLiteral("path"), defaultProjectsPath()}},
                        item("clipboard"),
                        item("capture")}},
            {QStringLiteral("middle"), QJsonArray{item("media")}},
            {QStringLiteral("right"),
             QJsonArray{item("cpu"),
                        item("memory"),
                        item("gpu"),
                        item("network"),
                        QJsonObject{{QStringLiteral("type"), QStringLiteral("clock")},
                                    {QStringLiteral("zone"), QStringLiteral("Asia/Tokyo")},
                                    {QStringLiteral("city"), QStringLiteral("Tokyo")}}}},
        };
        g.writeEntry("Layout", QString::fromUtf8(QJsonDocument(layout).toJson(QJsonDocument::Compact)));
    }
    g.writeEntry("DefaultLayout", 2);
    c->sync();
}

void TopBarSettings::read()
{
    KSharedConfigPtr c = config();
    c->reparseConfiguration();
    const KConfigGroup g = c->group(groupName);

    const bool enabled = g.readEntry("Enabled", false);
    const QString size = oneOf(g.readEntry("Size", QString()), sizes);
    const QString position = oneOf(g.readEntry("Position", QString()), positions);
    const bool autoHide = g.readEntry("AutoHide", false);
    const QString displays = oneOf(g.readEntry("Displays", QString()), displayChoices);
    const QString look = oneOf(g.readEntry("Look", QString()), looks);
    if (enabled != m_enabled || size != m_size || position != m_position || autoHide != m_autoHide || displays != m_displays
        || look != m_look) {
        m_enabled = enabled;
        m_size = size;
        m_position = position;
        m_autoHide = autoHide;
        m_displays = displays;
        m_look = look;
        Q_EMIT settingsChanged();
    }

    const double requested = g.readEntry("EditRequested", QString()).toDouble();
    if (requested != m_editRequested) {
        m_editRequested = requested;
        Q_EMIT editRequestedChanged();
    }

    // Layouts are parsed when asked for; any change may have touched one.
    ++m_revision;
    Q_EMIT revisionChanged();
}

void TopBarSettings::setEditingScreen(const QString &screen)
{
    if (screen == m_editingScreen) {
        return;
    }
    m_editingScreen = screen;
    Q_EMIT editingScreenChanged();
}

bool TopBarSettings::onPale() const
{
    return pale;
}

void TopBarSettings::setOnPale(bool now)
{
    if (now == pale) {
        return;
    }
    pale = now;
    for (TopBarSettings *each : std::as_const(all)) {
        Q_EMIT each->onPaleChanged();
    }
}

QString TopBarSettings::primaryScreen() const
{
    const QScreen *screen = QGuiApplication::primaryScreen();
    return screen ? screen->name() : QString();
}

QString TopBarSettings::screenGroupName(const QString &screen)
{
    return QStringLiteral("Screen ") + screen;
}

QVariant TopBarSettings::parseLayout(const QString &json)
{
    if (json.trimmed().isEmpty()) {
        return {};
    }
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(json.toUtf8(), &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        return {};
    }
    return doc.object().toVariantMap();
}

QVariant TopBarSettings::layoutFor(const QString &screen) const
{
    const KConfigGroup g = config()->group(groupName);
    if (m_displays == QLatin1String("each") && !screen.isEmpty() && screen != primaryScreen()) {
        const KConfigGroup own = g.group(screenGroupName(screen));
        const QVariant layout = parseLayout(own.readEntry("Layout", QString()));
        if (layout.isValid()) {
            return layout;
        }
        // A display that has not been given a layout of its own yet starts
        // from the main display's.
    }
    return parseLayout(g.readEntry("Layout", QString()));
}

void TopBarSettings::setLayout(const QString &screen, const QVariant &layout)
{
    const QJsonObject object = QJsonObject::fromVariantMap(layout.toMap());
    const QString json = QString::fromUtf8(QJsonDocument(object).toJson(QJsonDocument::Compact));
    KSharedConfigPtr c = config();
    KConfigGroup g = c->group(groupName);
    if (m_displays == QLatin1String("each") && !screen.isEmpty() && screen != primaryScreen()) {
        KConfigGroup own = g.group(screenGroupName(screen));
        own.writeEntry("Layout", json, KConfig::Notify);
    } else {
        g.writeEntry("Layout", json, KConfig::Notify);
    }
    c->sync();
    ++m_revision;
    Q_EMIT revisionChanged();
}

QString TopBarSettings::positionFor(const QString &screen) const
{
    if (m_displays == QLatin1String("each") && !screen.isEmpty() && screen != primaryScreen()) {
        const KConfigGroup own = config()->group(groupName).group(screenGroupName(screen));
        const QString position = own.readEntry("Position", QString());
        if (!position.isEmpty()) {
            return oneOf(position, positions);
        }
    }
    return m_position;
}

int TopBarSettings::thicknessFor(const QString &screen) const
{
    if (!m_editingScreen.isEmpty() && screen == m_editingScreen) {
        return 42;
    }
    return m_size == QLatin1String("compact") ? 24 : 32;
}

QString TopBarSettings::defaultProjectsPath() const
{
    const QString home = QDir::homePath();
    const QString projects = home + QStringLiteral("/Projects");
    if (QFileInfo(projects).isDir()) {
        return projects;
    }
    const QString documents = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    return documents.isEmpty() ? home + QStringLiteral("/Documents") : documents;
}

QVariantMap TopBarSettings::pathInfo(const QString &path) const
{
    QString local = path;
    if (local.startsWith(QLatin1String("file:"))) {
        local = QUrl(local).toLocalFile();
    }
    const QFileInfo info(local);
    QString name = info.fileName();
    if (name.isEmpty()) {
        name = local == QLatin1String("/") ? local : QDir(local).dirName();
    }
    static const QMimeDatabase mimes;
    const QString icon = info.isDir() ? QStringLiteral("folder") : mimes.mimeTypeForFile(info).iconName();
    return {
        {QStringLiteral("name"), name},
        {QStringLiteral("exists"), info.exists()},
        {QStringLiteral("folder"), info.isDir()},
        {QStringLiteral("icon"), icon},
        {QStringLiteral("url"), QUrl::fromLocalFile(local).toString()},
    };
}

QString TopBarSettings::timeIn(const QString &zone, const QString &format) const
{
    const QTimeZone tz(zone.toUtf8());
    const QDateTime now = QDateTime::currentDateTime();
    const QDateTime there = tz.isValid() ? now.toTimeZone(tz) : now;
    return QLocale().toString(there.time(), format);
}

QVariantList TopBarSettings::cities() const
{
    struct Zone {
        int offset;
        QString zone;
        QString city;
        QString region;
    };
    QList<Zone> zones;
    const QDateTime now = QDateTime::currentDateTimeUtc();
    const auto ids = QTimeZone::availableTimeZoneIds();
    for (const QByteArray &raw : ids) {
        const QString id = QString::fromUtf8(raw);
        // Region/City names only, as Settings' time zone list: the old
        // aliases (EST5EDT, Etc/GMT+3) are the same zones under names
        // nobody looks for.
        if (!id.contains(QLatin1Char('/')) || id.startsWith(QLatin1String("Etc/")) || id.startsWith(QLatin1String("SystemV/"))) {
            continue;
        }
        QString city = id.section(QLatin1Char('/'), -1);
        city.replace(QLatin1Char('_'), QLatin1Char(' '));
        zones.append({QTimeZone(raw).offsetFromUtc(now) / 60, id, city, id.section(QLatin1Char('/'), 0, 0)});
    }
    std::sort(zones.begin(), zones.end(), [](const Zone &a, const Zone &b) {
        return a.offset != b.offset ? a.offset < b.offset : a.city < b.city;
    });
    QVariantList list;
    list.reserve(zones.size());
    for (const Zone &z : std::as_const(zones)) {
        const int minutes = std::abs(z.offset);
        const QString offset = QStringLiteral("UTC%1%2:%3")
                                   .arg(z.offset < 0 ? QLatin1Char('-') : QLatin1Char('+'))
                                   .arg(minutes / 60, 2, 10, QLatin1Char('0'))
                                   .arg(minutes % 60, 2, 10, QLatin1Char('0'));
        list.append(QVariantMap{
            {QStringLiteral("zone"), z.zone},
            {QStringLiteral("city"), z.city},
            {QStringLiteral("region"), z.region},
            {QStringLiteral("offset"), z.offset},
            {QStringLiteral("text"), offset},
        });
    }
    return list;
}
