#pragma once

#include <QColor>
#include <QObject>
#include <QQmlEngine>
#include <QUrl>
#include <QVariantList>

#include <KConfigWatcher>

#include "themefile.h"

#include <utility>

class QProcess;

// Settings > Personalisation > Themes (SettingsThemes.dc). A theme is one
// of /usr/share/wildos/themes/<id>.json (wildos-branding): the wallpaper,
// light or dark, the accent and the glass tint in one go. Applying one
// writes the choice to wildosrc [Theme] Id, which WildOS.UI's Theme reads
// for the glass and wildos-auto-theme for the Plasma style, and sets the
// scheme, accent and wallpaper through System like the pages for each.
//
// It also holds the taskbar underglow and RGB lighting settings, which the
// underglow renderer (KWin) and the OpenRGB mirroring read from wildosrc:
//   [Underglow] Enabled, Colour=accent|custom|rgb, Custom=#rrggbb,
//               Effect=steady|breathing|flowing
//   [Lighting]  Rgb
// [Underglow] FromTheme marks underglow that is on only because a theme
// turned it on, so the next theme can turn it off again.
class Themes : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // Every installed theme in its order: {id, name, description, mode,
    // accent, accentName, textOnAccent, glass, taskbarGlass, wallpaper,
    // moreWallpaperNames, underglow, isDefault}.
    // A theme of their own also has isMine, and comes after the built-in ones.
    Q_PROPERTY(QVariantList themes READ themes NOTIFY themesChanged)
    Q_PROPERTY(QString current READ current NOTIFY currentChanged)
    Q_PROPERTY(QVariantMap currentTheme READ currentTheme NOTIFY currentChanged)

    Q_PROPERTY(bool underglow READ underglow NOTIFY underglowChanged)
    Q_PROPERTY(QString underglowColour READ underglowColour NOTIFY underglowChanged)
    Q_PROPERTY(QColor underglowCustom READ underglowCustom NOTIFY underglowChanged)
    Q_PROPERTY(QString underglowEffect READ underglowEffect NOTIFY underglowChanged)
    Q_PROPERTY(bool lightingRgb READ lightingRgb NOTIFY underglowChanged)
    // Keyboards, mice and other lighting OpenRGB can drive; 0 when there
    // are none or the counting tool is missing.
    Q_PROPERTY(int rgbDevices READ rgbDevices NOTIFY rgbDevicesChanged)

public:
    explicit Themes(QObject *parent = nullptr);

    QVariantList themes() const { return m_themes; }
    QString current() const { return m_current; }
    QVariantMap currentTheme() const;

    static void restartStaleAutoTheme();

    bool underglow() const { return m_underglow; }
    QString underglowColour() const { return m_underglowColour; }
    QColor underglowCustom() const { return m_underglowCustom; }
    QString underglowEffect() const { return m_underglowEffect; }
    bool lightingRgb() const { return m_lightingRgb; }
    int rgbDevices() const { return m_rgbDevices; }

    Q_INVOKABLE void apply(const QString &id);

    // Themes of their own (themefile.h). Each says what went wrong, or
    // nothing when it worked.
    Q_INVOKABLE QString saveCurrent(const QString &name);
    Q_INVOKABLE QString rename(const QString &id, const QString &name);
    Q_INVOKABLE void remove(const QString &id);
    Q_INVOKABLE QString exportTo(const QString &id, const QUrl &file);
    // Adds the theme in a file and puts it on.
    Q_INVOKABLE QString importFrom(const QUrl &file);
    // The same for a file opened from outside. The page says how it went
    // with takeProblem(), which may be before it's there or after.
    void openFile(const QString &path);
    Q_INVOKABLE QString takeProblem() { return std::exchange(m_problem, QString()); }
    // A name for the next one that isn't taken.
    Q_INVOKABLE QString freeName() const;

    Q_INVOKABLE void setUnderglow(bool on);
    // accent, custom or rgb; the effect follows (rgb flows, the others are
    // steady unless breathing was chosen).
    Q_INVOKABLE void setUnderglowColour(const QString &colour);
    Q_INVOKABLE void setUnderglowCustom(const QColor &colour);
    Q_INVOKABLE void setUnderglowEffect(const QString &effect);
    Q_INVOKABLE void setLightingRgb(bool on);
    Q_INVOKABLE void refreshRgbDevices();

    // A theme accent's name ("Neon"), or "" for any other colour.
    Q_INVOKABLE QString accentName(const QColor &colour) const;

Q_SIGNALS:
    void themesChanged();
    void fileOpened();
    void currentChanged();
    void underglowChanged();
    void rgbDevicesChanged();

private:
    void loadThemes();
    QString freeName(const QString &wanted) const;
    QJsonObject builtIn(const QString &id) const;
    // Writes a theme of their own, with its picture, and gives its id.
    QString store(ThemeFile::Choices choices, const QImage &picture);
    void applyChoices(const ThemeFile::Choices &choices);
    void read();
    void writeUnderglow(const QString &key, const QVariant &value);

    QVariantList m_themes;
    QString m_current;
    QString m_problem;
    bool m_underglow = false;
    bool m_underglowFromTheme = false;
    QString m_underglowColour;
    QColor m_underglowCustom;
    QString m_underglowEffect;
    bool m_lightingRgb = false;
    int m_rgbDevices = 0;
    QProcess *m_rgbProbe = nullptr;
    KConfigWatcher::Ptr m_watcher;
};
