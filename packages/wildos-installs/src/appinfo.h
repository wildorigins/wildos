#pragma once

#include <QHash>
#include <QObject>
#include <QString>
#include <QStringList>

#include <functional>

struct AppInfo {
    QString name;
    QString icon;
    QString desktopId;
    bool isApp() const { return !name.isEmpty(); }
};

// Names a package the way the person knows it: the app it brings (from the
// app catalogue, or the launcher it put in Start once unpacked), otherwise
// the package's own one-line description.
class AppInfoLookup : public QObject
{
    Q_OBJECT

public:
    static AppInfoLookup *instance();

    AppInfo forPackage(const QString &package);
    // The first of these that is an app, in the order given.
    AppInfo best(const QStringList &packages);
    // The package's description, looked up in the background.
    void describe(const QString &package, QObject *context, std::function<void(const QString &)> done);
    // Forgets the catalogue, which is only worth its memory while an
    // install is being named.
    void release();

    static QString bareName(const QString &package);
    // Of the packages in an install, the one most likely asked for when none
    // is an app: not a library, data or development package.
    static QString mainPackage(const QStringList &packages);

private:
    explicit AppInfoLookup(QObject *parent = nullptr);
    void loadCatalogue();
    AppInfo fromInstalled(const QString &package) const;

    bool m_loaded = false;
    QHash<QString, AppInfo> m_catalogue;
    QHash<QString, QString> m_descriptions;
};
