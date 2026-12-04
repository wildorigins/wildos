#pragma once

#include <QDBusContext>
#include <QObject>
#include <QVariantMap>

class AptWatch;
class Service;

// org.wildos.Installs1.Relay on /org/wildos/Installs/Relay: a terminal an
// installer opened (x-terminal-emulator -e ...) reports the run it shows.
// Any account may attach; each terminal may only touch the job it made.
// Answers and raise requests go back to that terminal alone, as signals
// addressed to it.
class Relay : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Installs1.Relay")

public:
    Relay(Service *service, AptWatch *apt, QObject *parent = nullptr);

public Q_SLOTS:
    // props: command (as), pid (u, the command's process, a child of the
    // caller), app and icon when the terminal knows better.
    Q_SCRIPTABLE QString Attach(const QVariantMap &props);
    // state (installing, waiting-input, waiting-password) and note.
    Q_SCRIPTABLE void Report(const QString &id, const QVariantMap &props);
    Q_SCRIPTABLE void Output(const QString &id, const QString &text);
    Q_SCRIPTABLE void Detach(const QString &id, bool ok, const QString &message);

Q_SIGNALS:
    Q_SCRIPTABLE void Input(const QString &id, const QString &text);
    Q_SCRIPTABLE void Raise(const QString &id, const QString &token);

private:
    struct Job *own(const QString &id);

    Service *m_service;
    AptWatch *m_apt;
};
