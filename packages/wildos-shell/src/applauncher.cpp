#include "applauncher.h"

#include <KWaylandExtras>
#include <KWindowSystem>

#include <QProcess>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTimer>

#include <memory>

namespace
{
void run(const QStringList &command, const QString &token)
{
    if (command.isEmpty()) {
        return;
    }
    QProcess process;
    process.setProgram(command.first());
    process.setArguments(command.mid(1));
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.remove(QStringLiteral("XDG_ACTIVATION_TOKEN"));
    if (!token.isEmpty()) {
        env.insert(QStringLiteral("XDG_ACTIVATION_TOKEN"), token);
    }
    process.setProcessEnvironment(env);
    process.startDetached();
}
}

AppLauncher::AppLauncher(QObject *parent)
    : QObject(parent)
{
}

void AppLauncher::start(QQuickItem *from, const QString &appId, const QStringList &command)
{
    QWindow *window = from ? from->window() : nullptr;
    if (!window || !KWindowSystem::isPlatformWayland()) {
        run(command, QString());
        return;
    }
    const quint32 serial = KWaylandExtras::lastInputSerial(window);
    auto done = std::make_shared<bool>(false);
    auto connection = std::make_shared<QMetaObject::Connection>();
    *connection = connect(KWaylandExtras::self(), &KWaylandExtras::xdgActivationTokenArrived, this,
                          [done, connection, serial, command](int arrived, const QString &token) {
                              if (*done || quint32(arrived) != serial) {
                                  return;
                              }
                              *done = true;
                              QObject::disconnect(*connection);
                              run(command, token);
                          });
    QTimer::singleShot(1000, this, [done, connection, command] {
        if (*done) {
            return;
        }
        *done = true;
        QObject::disconnect(*connection);
        run(command, QString());
    });
    KWaylandExtras::requestXdgActivationToken(window, serial, appId);
}
