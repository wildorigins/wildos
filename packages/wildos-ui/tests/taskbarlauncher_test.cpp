#include "system.h"

#include <KService>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTest>
#include <QUrl>

class TaskbarLauncherTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir m_desktop;
    QString m_apps;

    static QByteArray desktopEntry(const QString &name)
    {
        return "[Desktop Entry]\nType=Application\nName=" + name.toUtf8() + "\nExec=/bin/true\nIcon=applications-system\n";
    }

    static QString writeFile(const QString &dir, const QString &name, const QByteArray &contents)
    {
        if (!QDir().mkpath(dir)) {
            return {};
        }
        const QString path = dir + QLatin1Char('/') + name;
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            return {};
        }
        if (file.write(contents) != contents.size()) {
            return {};
        }
        return path;
    }

    static QString desktopUrl(const QString &path)
    {
        return QUrl::fromLocalFile(path).toString();
    }

    static void clearDirectory(const QString &path)
    {
        const QDir dir(path);
        const QStringList entries = dir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden | QDir::System);
        for (const QString &entry : entries) {
            const QString full = path + QLatin1Char('/') + entry;
            const QFileInfo info(full);
            if (info.isDir() && !info.isSymLink()) {
                QDir(full).removeRecursively();
            } else {
                QFile::remove(full);
            }
        }
    }

private Q_SLOTS:
    void initTestCase()
    {
        QStandardPaths::setTestModeEnabled(true);
        QVERIFY(m_desktop.isValid());
        m_apps = QStandardPaths::writableLocation(QStandardPaths::ApplicationsLocation);
        QVERIFY(!m_apps.isEmpty());
        QVERIFY(QDir().mkpath(m_apps));
    }

    void init()
    {
        clearDirectory(m_apps);
        clearDirectory(m_desktop.path());
    }

    // Other launcher addresses pass through, and a program file is its own
    // launcher rather than something copied into the applications folder.
    void leavesOtherLaunchersAlone()
    {
        System system;
        const QString app = QStringLiteral("applications:wildos-taskbar-existing.desktop");
        QCOMPARE(system.taskbarLauncher(app), app);
        QCOMPARE(system.taskbarLauncher(QStringLiteral("preferred://browser")), QStringLiteral("preferred://browser"));

        const QString program = writeFile(m_desktop.path(), QStringLiteral("wildos-taskbar-program.AppImage"), "program");
        QVERIFY(!program.isEmpty());
        QCOMPARE(system.taskbarLauncher(program), program);
        QCOMPARE(system.taskbarLauncher(desktopUrl(program)), desktopUrl(program));
    }

    // A desktop file already in an applications folder, including one in a
    // subfolder, is pinned by its id.
    void installedDesktopUsesItsId()
    {
        System system;
        const QString installed = writeFile(m_apps, QStringLiteral("wildos-taskbar-installed.desktop"), desktopEntry(QStringLiteral("Installed")));
        QVERIFY(!installed.isEmpty());
        QCOMPARE(system.taskbarLauncher(installed), QStringLiteral("applications:wildos-taskbar-installed.desktop"));
        QCOMPARE(system.taskbarLauncher(desktopUrl(installed)), QStringLiteral("applications:wildos-taskbar-installed.desktop"));

        const QString nested = writeFile(m_apps + QStringLiteral("/wildos-taskbar-folder"),
                                         QStringLiteral("wildos-taskbar-nested.desktop"), desktopEntry(QStringLiteral("Nested")));
        QVERIFY(!nested.isEmpty());
        QCOMPARE(system.taskbarLauncher(nested), QStringLiteral("applications:wildos-taskbar-folder-wildos-taskbar-nested.desktop"));
    }

    // A link in an applications folder goes by its own name, as KService
    // sees it; a shortcut link elsewhere that points to an installed app
    // becomes that app.
    void linksFollowApplicationsRules()
    {
        System system;
        const QString target = writeFile(m_desktop.path(), QStringLiteral("wildos-taskbar-real.desktop"), desktopEntry(QStringLiteral("Real")));
        QVERIFY(!target.isEmpty());
        const QString linked = m_apps + QStringLiteral("/wildos-taskbar-linked.desktop");
        QVERIFY(QFile::link(target, linked));
        QCOMPARE(system.taskbarLauncher(linked), QStringLiteral("applications:wildos-taskbar-linked.desktop"));

        const QString installed = writeFile(m_apps, QStringLiteral("wildos-taskbar-target.desktop"), desktopEntry(QStringLiteral("Target")));
        QVERIFY(!installed.isEmpty());
        const QString outside = m_desktop.path() + QStringLiteral("/wildos-taskbar-alias.desktop");
        QVERIFY(QFile::link(installed, outside));
        QCOMPARE(system.taskbarLauncher(desktopUrl(outside)), QStringLiteral("applications:wildos-taskbar-target.desktop"));
    }

    // A copy of an installed shortcut on the desktop (such as dragging it
    // out of Start and copying it there) becomes the installed app rather
    // than another launcher.
    void matchingInstalledShortcutUsesInstalledApp()
    {
        System system;
        const QByteArray entry = desktopEntry(QStringLiteral("Matching"));
        QVERIFY(!writeFile(m_apps, QStringLiteral("wildos-taskbar-match.desktop"), entry).isEmpty());
        const QString shortcut = writeFile(m_desktop.path(), QStringLiteral("wildos-taskbar-match.desktop"), entry);
        QVERIFY(!shortcut.isEmpty());
        QCOMPARE(system.taskbarLauncher(shortcut), QStringLiteral("applications:wildos-taskbar-match.desktop"));
        QCOMPARE(system.taskbarLauncher(desktopUrl(shortcut)), QStringLiteral("applications:wildos-taskbar-match.desktop"));
        QVERIFY(!QFileInfo::exists(m_apps + QStringLiteral("/wildos-taskbar-match-pinned.desktop")));
    }

    // A shortcut that lives only on the desktop and differs from every
    // installed app is copied to the user's applications folder, so the pin
    // keeps working after the desktop file is deleted. Resolving it again
    // reuses the same copy rather than adding another.
    void customShortcutIsKeptIndependently()
    {
        System system;
        const QString shortcut = writeFile(m_desktop.path(), QStringLiteral("wildos-taskbar-custom.desktop"),
                                           desktopEntry(QStringLiteral("Custom")));
        QVERIFY(!shortcut.isEmpty());
        const QString url = desktopUrl(shortcut);
        const QString launcher = QStringLiteral("applications:wildos-taskbar-custom-pinned.desktop");
        QCOMPARE(system.taskbarLauncher(url), launcher);
        QCOMPARE(system.taskbarLauncher(shortcut), launcher);

        const QString kept = m_apps + QStringLiteral("/wildos-taskbar-custom-pinned.desktop");
        QVERIFY(QFileInfo::exists(kept));
        // KService, which Plasma looks the pin up with, sees it straight away.
        QVERIFY(KService::serviceByStorageId(QStringLiteral("wildos-taskbar-custom-pinned.desktop")));
        QFile original(shortcut);
        QFile copy(kept);
        QVERIFY(original.open(QIODevice::ReadOnly));
        QVERIFY(copy.open(QIODevice::ReadOnly));
        QCOMPARE(copy.readAll(), original.readAll());

        QCOMPARE(system.taskbarLauncher(url), launcher);
        QVERIFY(!QFileInfo::exists(m_apps + QStringLiteral("/wildos-taskbar-custom-pinned-2.desktop")));

        QVERIFY(QFile::remove(shortcut));
        QVERIFY(QFileInfo::exists(kept));
    }

    // Shortcuts with the same file name but different contents each keep
    // their own copy, instead of overwriting an earlier pin.
    void customShortcutsWithSameNameGetOwnCopies()
    {
        System system;
        const QString first = writeFile(m_desktop.path(), QStringLiteral("wildos-taskbar-same.desktop"),
                                        desktopEntry(QStringLiteral("First")));
        QVERIFY(!first.isEmpty());
        QCOMPARE(system.taskbarLauncher(first), QStringLiteral("applications:wildos-taskbar-same-pinned.desktop"));

        const QString second = writeFile(m_desktop.path() + QStringLiteral("/other"),
                                         QStringLiteral("wildos-taskbar-same.desktop"), desktopEntry(QStringLiteral("Second")));
        QVERIFY(!second.isEmpty());
        QCOMPARE(system.taskbarLauncher(second), QStringLiteral("applications:wildos-taskbar-same-pinned-2.desktop"));
    }

    // Pins from before this fix may point at a desktop shortcut that has
    // already been deleted. An app installed under the same file name still
    // takes its place; with no such app the broken pin is dropped.
    void oldDeletedPinRepairsOrDrops()
    {
        System system;
        QVERIFY(!writeFile(m_apps, QStringLiteral("wildos-taskbar-old.desktop"), desktopEntry(QStringLiteral("Old"))).isEmpty());
        const QString missing = m_desktop.path() + QStringLiteral("/wildos-taskbar-old.desktop");
        QCOMPARE(system.taskbarLauncher(desktopUrl(missing)), QStringLiteral("applications:wildos-taskbar-old.desktop"));

        const QString gone = m_desktop.path() + QStringLiteral("/wildos-taskbar-gone.desktop");
        QCOMPARE(system.taskbarLauncher(desktopUrl(gone)), QString());
        QCOMPARE(system.taskbarLauncher(gone), QString());
    }
};

QTEST_GUILESS_MAIN(TaskbarLauncherTest)
#include "taskbarlauncher_test.moc"
