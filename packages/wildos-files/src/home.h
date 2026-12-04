#pragma once

#include <KIO/UDSEntry>
#include <QDateTime>
#include <QFutureWatcher>
#include <QHash>
#include <QObject>
#include <QQmlEngine>
#include <QSet>
#include <QTimer>
#include <QUrl>
#include <QVariantList>

class QFileSystemWatcher;

// What Files' Home page shows, as File Explorer's Home does: Quick access
// (the folders pinned to the sidebar, the standard ones and the folders
// opened most), Favourites (files starred from their menu) and Recent (the
// files opened lately, newest first).
//
// Recent is read from recently-used.xbel, the freedesktop list that every
// app opening a file through KIO (KRecentDocument::add in KProcessRunner),
// KDE's and GTK's file dialogs and GTK apps write to; kactivitymanagerd
// imports the same list for Start. Everything is read and checked on a
// worker thread, so a slow or missing drive never holds up the window.
class Home : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QVariantList quickAccess READ quickAccess NOTIFY changed)
    Q_PROPERTY(bool loaded READ loaded NOTIFY changed)
    // Folder Options > Privacy on Windows: "Show recently used files" and
    // "Show frequently used folders".
    Q_PROPERTY(bool showRecent READ showRecent WRITE setShowRecent NOTIFY optionsChanged)
    Q_PROPERTY(bool showFrequent READ showFrequent WRITE setShowFrequent NOTIFY optionsChanged)

public:
    struct File {
        QUrl url;
        KIO::UDSEntry entry;
        // When it was last opened, for Recent.
        QDateTime when;
    };

    static Home *instance();
    static Home *create(QQmlEngine *, QJSEngine *);
    static QUrl pageUrl();

    QVariantList quickAccess() const { return m_quickAccess; }
    bool loaded() const { return m_loaded; }
    QList<File> favourites() const { return m_favourites; }
    QList<File> recent() const { return m_recent; }
    bool showRecent() const;
    void setShowRecent(bool on);
    bool showFrequent() const;
    void setShowFrequent(bool on);

    Q_INVOKABLE bool isFavourite(const QUrl &url) const;
    // Only files: folders pin to Quick access from their own menu.
    Q_INVOKABLE bool canFavourite(const QList<QUrl> &urls) const;
    Q_INVOKABLE void addFavourites(const QList<QUrl> &urls);
    Q_INVOKABLE void removeFavourites(const QList<QUrl> &urls);
    // Remove from list: takes files off Recent here and in Start.
    Q_INVOKABLE void forget(const QList<QUrl> &urls);
    // Remove from Quick access, for a folder there because it is opened
    // often.
    Q_INVOKABLE void forgetFolder(const QUrl &url);
    // Folder Options' Clear: the recent files and the folders opened.
    Q_INVOKABLE void clearHistory();
    Q_INVOKABLE void refresh();

    // Called for every folder a window opens.
    void recordVisit(const QUrl &url);
    // A window showing Home; only then are changes to the lists watched.
    void attach(const void *user);
    void detach(const void *user);

Q_SIGNALS:
    void changed();
    void optionsChanged();

private:
    struct Result {
        QList<File> favourites;
        QList<File> recent;
        QVariantList quickAccess;
    };

    explicit Home(QObject *parent = nullptr);
    void scheduleSave();
    static Result load(const QStringList &favourites, const QStringList &pinned, const QHash<QString, QPair<int, qint64>> &visits, bool recent,
                       bool frequent);

    QList<File> m_favourites;
    QList<File> m_recent;
    QVariantList m_quickAccess;
    bool m_loaded = false;
    bool m_again = false;
    QFutureWatcher<Result> m_watcher;
    QHash<QString, QPair<int, qint64>> m_visits;
    QTimer m_save;
    QTimer m_settle;
    QSet<const void *> m_users;
    QFileSystemWatcher *m_files = nullptr;
    QDateTime m_listStamp;
};
