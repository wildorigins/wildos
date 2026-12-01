#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QQuickItem>
#include <QStringList>

// Starts an app from the shell so it opens in front. On Wayland KWin only
// raises a new window that brings an activation token from where the click
// happened; without one it keeps the window behind and only marks its
// taskbar button. This asks KWin for a token for the clicked window and
// hands it to the app (XDG_ACTIVATION_TOKEN). If none comes within a second
// the app starts anyway, as it did before.
class AppLauncher : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit AppLauncher(QObject *parent = nullptr);

    // from: any item in the window that was clicked. appId: the app's
    // desktop file name without .desktop. command: program and arguments.
    Q_INVOKABLE void start(QQuickItem *from, const QString &appId, const QStringList &command);
};
