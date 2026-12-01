#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QStringList>

// Starting the apps the app widgets lead to. The widgets run in their own
// process, outside plasmashell, so they cannot use Plasma's executable
// engine the taskbar's widgets use.
class AppsLauncher : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit AppsLauncher(QObject *parent = nullptr);

    // An app by its desktop entry ("org.wildos.mail" or "org.wildos.mail.desktop"),
    // as the clock flyout opens a notification's app.
    Q_INVOKABLE void openApp(const QString &desktopEntry) const;
    // A Settings page by its id ("privacy", "update", "windowsmode").
    Q_INVOKABLE void openSettings(const QString &page) const;
    Q_INVOKABLE bool run(const QString &program, const QStringList &arguments = {}) const;
    Q_INVOKABLE bool installed(const QString &program) const;
};
