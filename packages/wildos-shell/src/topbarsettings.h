#pragma once

#include <KConfigWatcher>

#include <QObject>
#include <QQmlEngine>
#include <QVariant>

// The optional top bar's settings (Settings > Personalisation > Top bar)
// and its layout, from wildosrc:
//
//   [TopBar]
//   Enabled=false|true
//   Size=standard|compact
//   Position=top|left|right
//   AutoHide=false|true
//   Displays=same|each
//   Look=glass|clear|taskbar
//   Layout=<JSON>          the main display's layout, and every display's
//                          while Displays=same
//   EditRequested=<ms>     Settings' "Edit the top bar"; the bar on the
//                          main display starts editing when it changes
//
//   [TopBar][Screen <connector>]    only while Displays=each
//   Position=top|left|right
//   Layout=<JSON>
//
// Settings writes the same keys itself. Anything it does not recognise
// falls back to the default, as the taskbar settings do.
class TopBarSettings : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool enabled READ enabled NOTIFY settingsChanged)
    Q_PROPERTY(QString size READ size NOTIFY settingsChanged)
    Q_PROPERTY(QString position READ position NOTIFY settingsChanged)
    Q_PROPERTY(bool autoHide READ autoHide NOTIFY settingsChanged)
    Q_PROPERTY(QString displays READ displays NOTIFY settingsChanged)
    Q_PROPERTY(QString look READ look NOTIFY settingsChanged)
    // Milliseconds since the epoch, as a double: QML's int is 32 bits.
    Q_PROPERTY(double editRequested READ editRequested NOTIFY editRequestedChanged)
    // Bumped whenever any screen's layout or position may have changed;
    // bindings that call layoutFor() or positionFor() read it to follow.
    Q_PROPERTY(int revision READ revision NOTIFY revisionChanged)
    // The connector name of the screen whose bar is being edited, or empty.
    // The bar sets it; the panel reads it to make that bar 42px tall.
    Q_PROPERTY(QString editingScreen READ editingScreen WRITE setEditingScreen NOTIFY editingScreenChanged)
    // Whether the wallpaper behind a Clear bar is too light for white text.
    // The desktop says so; the bar's window can't see what is behind it.
    Q_PROPERTY(bool onPale READ onPale WRITE setOnPale NOTIFY onPaleChanged)
    Q_PROPERTY(QString primaryScreen READ primaryScreen NOTIFY primaryScreenChanged)

public:
    explicit TopBarSettings(QObject *parent = nullptr);

    bool enabled() const { return m_enabled; }
    QString size() const { return m_size; }
    QString position() const { return m_position; }
    bool autoHide() const { return m_autoHide; }
    QString displays() const { return m_displays; }
    QString look() const { return m_look; }
    double editRequested() const { return m_editRequested; }
    int revision() const { return m_revision; }
    QString editingScreen() const { return m_editingScreen; }
    void setEditingScreen(const QString &screen);
    QString primaryScreen() const;
    bool onPale() const;
    void setOnPale(bool pale);

    // The parsed layout for the bar on a screen, or null when there is none
    // or it cannot be read (the bar then uses its default layout).
    Q_INVOKABLE QVariant layoutFor(const QString &screen) const;
    // Saves a layout for the bar on a screen: to that screen's own group
    // while Displays=each and it is not the main display, otherwise to the
    // shared [TopBar] Layout.
    Q_INVOKABLE void setLayout(const QString &screen, const QVariant &layout);
    Q_INVOKABLE QString positionFor(const QString &screen) const;

    // The size the bar should be on a screen: 32 Standard, 24 Compact, 42
    // while that screen's bar is being edited. Upright bars use it as width.
    Q_INVOKABLE int thicknessFor(const QString &screen) const;

    // ~/Projects when it exists, otherwise ~/Documents, for the default
    // layout's folder.
    Q_INVOKABLE QString defaultProjectsPath() const;

    // For a pinned folder or file: { name, exists, folder, icon, url }.
    // icon is the theme name for its type.
    Q_INVOKABLE QVariantMap pathInfo(const QString &path) const;

    // The time now in a time zone, in a Qt time format ("HH:mm"), with the
    // system's regional settings.
    Q_INVOKABLE QString timeIn(const QString &zone, const QString &format) const;

    // Every city time zone for the clock's picker, sorted by UTC offset:
    // [{ zone, city, region, offset (minutes), text }].
    Q_INVOKABLE QVariantList cities() const;

    // The connector-name group for a screen while Displays=each.
    static QString screenGroupName(const QString &screen);
    // A layout as Settings and the bar write it, or null if it is not one.
    static QVariant parseLayout(const QString &json);

Q_SIGNALS:
    void settingsChanged();
    void editRequestedChanged();
    void revisionChanged();
    void editingScreenChanged();
    void primaryScreenChanged();
    void onPaleChanged();

private:
    void keepFirstLayout();
    void read();

    KConfigWatcher::Ptr m_watcher;
    bool m_enabled = false;
    QString m_size = QStringLiteral("standard");
    QString m_position = QStringLiteral("top");
    bool m_autoHide = false;
    QString m_displays = QStringLiteral("same");
    QString m_look = QStringLiteral("glass");
    double m_editRequested = 0;
    int m_revision = 0;
    QString m_editingScreen;
};
