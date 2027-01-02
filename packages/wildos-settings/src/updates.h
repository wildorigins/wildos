#pragma once

#include <QHash>
#include <QDBusObjectPath>
#include <QDateTime>
#include <QElapsedTimer>
#include <QObject>
#include <QQmlEngine>
#include <QVariantList>

#include <PackageKit/Transaction>

#include <functional>

// Checks for and installs system updates through PackageKit, the service the
// Store uses, so both always agree on what is waiting, and with them the
// Flatpak apps the Store lists.
class QFileSystemWatcher;
class QNetworkAccessManager;
class QTimer;

class Updates : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    // idle, checking, available, uptodate, installing, installed, error
    Q_PROPERTY(QString state READ state NOTIFY stateChanged)
    Q_PROPERTY(QVariantList updates READ updates NOTIFY updatesChanged)
    Q_PROPERTY(int securityCount READ securityCount NOTIFY updatesChanged)
    // Flatpak apps with an update, from both installations, by name:
    // {id, name, user, system} (FlatpakUpdates). Install installs them after
    // the system's updates.
    Q_PROPERTY(QVariantList apps READ apps NOTIFY updatesChanged)
    // Everything Install would install: system updates and apps.
    Q_PROPERTY(int count READ count NOTIFY updatesChanged)
    // What is still to download for them all, in words, such as "About 240 MB".
    // Empty until it is known, and when nothing is left to download.
    Q_PROPERTY(QString downloadSize READ downloadSize NOTIFY downloadSizeChanged)
    Q_PROPERTY(QDateTime lastChecked READ lastChecked NOTIFY lastCheckedChanged)
    // Newest first: {when, kind (update, install, remove or apps, a Flatpak
    // app update), succeeded, packages, versions (package to version),
    // build (the Wild OS build an update brought, 0 for none), auto, and for
    // Flatpak apps apps ({id, name, version})}.
    Q_PROPERTY(QVariantList history READ history NOTIFY historyChanged)
    Q_PROPERTY(int progress READ progress NOTIFY progressChanged)
    Q_PROPERTY(QString detail READ detail NOTIFY progressChanged)
    // While installing: "download", then "install" once the packages are
    // being unpacked and set up. stageProgress is that stage's own 0 to 100
    // (PackageKit's apt backend counts each from 0), -1 when unknown.
    Q_PROPERTY(QString stage READ stage NOTIFY progressChanged)
    Q_PROPERTY(int stageProgress READ stageProgress NOTIFY progressChanged)
    // Another install (usually the automatic security updates) holds the
    // package system, and the check or install waits for it.
    Q_PROPERTY(bool waiting READ waiting NOTIFY progressChanged)
    // The check is waiting for sdwdate to set the clock, which was this far
    // behind at least ("8 hours"; empty under a minute).
    Q_PROPERTY(bool clockWaiting READ clockWaiting NOTIFY progressChanged)
    Q_PROPERTY(QString clockBehind READ clockBehind NOTIFY progressChanged)
    Q_PROPERTY(QString error READ error NOTIFY stateChanged)
    // The error is an earlier install that was cut off: nothing installs
    // until Fix a problem has finished it.
    Q_PROPERTY(bool cutOff READ cutOff NOTIFY stateChanged)
    // An installed app misses something it needs, and apt does nothing until
    // Fix a problem has put that right.
    Q_PROPERTY(bool partsMissing READ partsMissing NOTIFY stateChanged)
    // The error is a check that failed rather than an install, so the page
    // says so even while updates from an earlier check are still listed.
    Q_PROPERTY(bool checkFailed READ checkFailed NOTIFY stateChanged)
    // PackageKit's error and apt's own lines for the last failed check, for
    // anyone helping to fix it. Never shown as the reason itself.
    Q_PROPERTY(QString errorDetails READ errorDetails NOTIFY stateChanged)
    // The failed check was the clock being wrong, so Date and time is where
    // to fix it.
    Q_PROPERTY(bool clockProblem READ clockProblem NOTIFY stateChanged)
    // Software sources added by other software that the last check could
    // not use, in a sentence, while everything else was checked. Empty when
    // none failed.
    Q_PROPERTY(QString skippedSources READ skippedSources NOTIFY stateChanged)
    // The last install left updates out because they would have removed
    // something installed on purpose, in a sentence naming it. Empty when
    // nothing was kept back.
    Q_PROPERTY(QString keptBack READ keptBack NOTIFY stateChanged)
    Q_PROPERTY(bool restartNeeded READ restartNeeded NOTIFY restartNeededChanged)
    // When this computer started. What was installed since is what a restart
    // finishes.
    Q_PROPERTY(QDateTime startedAt READ startedAt CONSTANT)
    Q_PROPERTY(bool available READ available CONSTANT)
    // Wild OS builds: the one installed and the one waiting, 0 when unknown
    // or nothing from Wild OS is waiting. A build is the +rN every Wild OS
    // package's version carries.
    Q_PROPERTY(int installedBuild READ installedBuild NOTIFY installedBuildChanged)
    Q_PROPERTY(int pendingBuild READ pendingBuild NOTIFY updatesChanged)
    // What each recent build changed, newest first, from notes.json on the
    // update site: {build, date, items: [{category, text}]}, category new,
    // improved or fixed, and for a line about a new setting the Settings
    // page it is on (settings) and its row there (setting). Empty when it
    // could never be fetched. A line translated into the language Wild OS is
    // shown in has that too (local).
    Q_PROPERTY(QVariantList notes READ notes NOTIFY notesChanged)

public:
    explicit Updates(QObject *parent = nullptr);

    QString state() const { return m_state; }
    QVariantList updates() const { return m_updates; }
    int securityCount() const;
    QVariantList apps() const { return m_apps; }
    int count() const { return int(m_updates.size() + m_apps.size()); }
    QString downloadSize() const;
    QDateTime lastChecked() const { return m_lastChecked; }
    QVariantList history() const { return m_history; }
    int progress() const { return m_progress; }
    QString detail() const { return m_detail; }
    QString stage() const { return m_stage; }
    int stageProgress() const { return m_stageProgress; }
    bool waiting() const { return m_waiting; }
    bool clockWaiting() const { return m_clockBehind > 0; }
    QString clockBehind() const;
    bool clockProblem() const { return m_clockProblem; }
    bool cutOff() const { return m_cutOff; }
    bool partsMissing() const { return m_partsMissing; }
    QString error() const { return m_error; }
    bool checkFailed() const { return m_checkFailed; }
    QString errorDetails() const { return m_errorDetails; }
    QString skippedSources() const { return m_skipped; }
    QString keptBack() const { return m_keptBack; }
    bool restartNeeded() const { return m_restartNeeded; }
    QDateTime startedAt() const;
    bool available() const;
    int installedBuild() const { return m_installedBuild; }
    int pendingBuild() const { return m_pendingBuild; }
    QVariantList notes() const { return m_notes; }

    Q_INVOKABLE void check();
    Q_INVOKABLE void listUpdates();
    // Reads the apps again from what Flatpak fetched last, after the Store
    // may have updated some.
    Q_INVOKABLE void refreshApps();
    Q_INVOKABLE void install();
    Q_INVOKABLE void loadHistory();
    Q_INVOKABLE void restart();
    // Update and shut down: the update is finished as the PC next starts.
    Q_INVOKABLE void shutDown();
    // What a package is to a person: {group, title}. group is one of
    // wildos, core, browser, desktop, app, library or other; title is the
    // app's own name for an app and empty otherwise.
    Q_INVOKABLE QVariantMap describe(const QString &package) const;
    // The notes of the builds after `after`, up to and including `upTo`.
    Q_INVOKABLE QVariantList notesBetween(int after, int upTo) const;
    // Those builds' changes in a few words: "3 fixes and 2 improvements".
    Q_INVOKABLE QString summary(int after, int upTo) const;
    Q_INVOKABLE void fetchNotes();
    void fetchNoteTranslations();
    bool readNoteTranslations(const QByteArray &json);

Q_SIGNALS:
    void stateChanged();
    void updatesChanged();
    void downloadSizeChanged();
    void lastCheckedChanged();
    void historyChanged();
    void progressChanged();
    void restartNeededChanged();
    void installedBuildChanged();
    void notesChanged();

private Q_SLOTS:
    void onOldTransaction(const QDBusObjectPath &tid, const QString &timespec, bool succeeded, uint role, uint duration, const QString &data,
                          uint uid, const QString &cmdline);
    void onHistoryFinished(uint exit, uint runtime);

private:
    void setState(const QString &state, const QString &error = {}, bool checkFailed = false);
    void readLastChecked();
    void watchProgress(PackageKit::Transaction *transaction);
    void installFailed(PackageKit::Transaction::Error error, const QString &details);
    void repairThenInstall();
    void installPackages(const QStringList &ids);
    // Splits ids into what installs now and what waits for the next restart
    // or shutdown (updates-at-restart), and starts with the first.
    void installSplit(const QStringList &ids);
    // Downloads m_later, then has it kept for the restart.
    void keepForRestart();
    void installed();
    static QString errorText(PackageKit::Transaction::Error error, bool installing);
    void startInstall();
    void refreshThenInstall();
    void refreshForCheck();
    void checkFailedWith(PackageKit::Transaction::Error error, const QString &details);
    bool retryQuietly(PackageKit::Transaction::Error error, const QString &details);
    static QString whyCheckFailed(PackageKit::Transaction::Error error, const QString &details);
    bool onlyOthersFailed(const QString &details);
    void readUpdates(bool quiet);
    void readApps(bool fetch);
    void readSize();
    void settle();
    void installApps();
    void installNextApps();
    bool lockHeld(PackageKit::Transaction::Error error);
    void retryAfterLock(const std::function<void()> &retry);
    void setWaiting(bool waiting);
    void setClockBehind(qint64 seconds);
    void waitForClock(qint64 behind);
    void readInstalledBuild();
    bool readNotes(const QByteArray &json);
    void wantNotes();
    void startOwnCheck();
    void finishOwnCheck(const QStringList &reasons = {}, const QString &details = {});
    void applyShared();
    static QVariantList recordedHistory();
    void mergeHistory();
    void freshenRecord();

    QString m_state = QStringLiteral("idle");
    QVariantList m_updates;
    QStringList m_pending;
    // What the update list says installing would remove (apt's full
    // upgrade). Not updates themselves, so never shown or asked for, except
    // when the check for what a removal takes cannot run: passed along then,
    // PackageKit keeps them, and refuses rather than removes.
    QStringList m_removals;
    // Updates this install only downloads, for the next restart.
    QStringList m_later;
    bool m_downloading = false;
    bool m_keptAgain = false;
    QVariantList m_apps;
    // Bytes for m_updates, or -1 while that isn't known.
    qint64 m_packageBytes = -1;
    int m_sizeRun = 0;
    bool m_appsBusy = false;
    bool m_appsFetchNext = false;
    // The system's list has been read since the check or read began, so
    // the answer waits only for the apps.
    bool m_packagesListed = false;
    // The installations still to update (--user, --system), how many there
    // were and whether any failed.
    QStringList m_appQueue;
    int m_appRuns = 0;
    bool m_appsFailed = false;
    // What flatpak said in each run that failed, for Copy technical details.
    QString m_appsFailure;
    QDateTime m_lastChecked;
    QVariantList m_history;
    QVariantList m_collected;
    QVariantList m_packageKitHistory;
    QFileSystemWatcher *m_recordWatch = nullptr;
    QTimer *m_recordSettle = nullptr;
    QString m_historyPath;
    int m_progress = 0;
    QString m_detail;
    QString m_stage = QStringLiteral("download");
    int m_stageProgress = -1;
    QString m_error;
    bool m_checkFailed = false;
    QString m_errorDetails;
    // The failure a check's refresh reported, kept until it finishes, when
    // a quiet retry or the reason is decided.
    bool m_checkErrored = false;
    PackageKit::Transaction::Error m_checkError = PackageKit::Transaction::ErrorUnknown;
    QString m_checkDetails;
    // A check that fails while the connection is still coming up (Tor
    // takes a minute or two after start-up) tries again by itself for a
    // while before it says anything.
    QElapsedTimer m_quietRetry;
    int m_retryDelayMs = 0;
    // sdwdate sets a clock that is hours off a few minutes after start-up;
    // until then the check waits for it (since m_clockWait), and says how
    // far behind the clock was at least in m_clockBehind, in seconds.
    QElapsedTimer m_clockWait;
    QTimer *m_clockTimer = nullptr;
    qint64 m_clockBehind = 0;
    bool m_clockProblem = false;
    bool m_cutOff = false;
    int m_cutOffLooks = 0;
    bool m_partsMissing = false;
    // The check result Settings shares with the taskbar's Updates icon
    // (update-status), so both always show the same state: this app is
    // running its own check, or showing one the icon is running.
    bool m_ownCheck = false;
    bool m_following = false;
    QFileSystemWatcher *m_sharedWatch = nullptr;
    QTimer *m_followTimer = nullptr;
    QString m_skipped;
    QString m_keptBack;
    bool m_partialRefresh = false;
    bool m_restartNeeded = false;
    QFileSystemWatcher *m_restartWatch = nullptr;
    void readRestartNeeded();
    // An install that failed because the update lists were out of date
    // (a package file the lists name is gone) checks again and retries
    // once by itself.
    bool m_staleRetrying = false;
    bool m_staleRetried = false;
    bool m_repaired = false;
    bool m_installAfterList = false;
    // Set by a transaction that failed only because the lock was held; it
    // runs again once the wait below allows.
    bool m_lockBlocked = false;
    QElapsedTimer m_lockWait;
    bool m_waiting = false;
    int m_installedBuild = 0;
    int m_pendingBuild = 0;
    QVariantList m_notes;
    // The English lines and their translations.
    QHash<QString, QString> m_noteLines;
    // The waiting build the notes were last fetched for, and how often.
    int m_notesFor = 0;
    int m_notesTries = 0;
    QNetworkAccessManager *m_network = nullptr;
};
