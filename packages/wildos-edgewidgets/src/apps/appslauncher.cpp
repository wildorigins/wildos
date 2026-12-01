#include "appslauncher.h"

#include <QProcess>
#include <QStandardPaths>

AppsLauncher::AppsLauncher(QObject *parent)
    : QObject(parent)
{
}

void AppsLauncher::openApp(const QString &desktopEntry) const
{
    QString entry = desktopEntry;
    if (entry.endsWith(QLatin1String(".desktop"))) {
        entry.chop(8);
    }
    if (entry.isEmpty()) {
        return;
    }
    // kstart brings forward a window the app already has, so a click never
    // starts a second copy of a single-window app.
    QProcess::startDetached(QStringLiteral("kstart"), {QStringLiteral("--application"), entry});
}

void AppsLauncher::openSettings(const QString &page) const
{
    QStringList arguments;
    if (!page.isEmpty()) {
        arguments << QStringLiteral("--page") << page;
    }
    QProcess::startDetached(QStringLiteral("wildos-settings"), arguments);
}

bool AppsLauncher::run(const QString &program, const QStringList &arguments) const
{
    return QProcess::startDetached(program, arguments);
}

bool AppsLauncher::installed(const QString &program) const
{
    return !QStandardPaths::findExecutable(program).isEmpty();
}
