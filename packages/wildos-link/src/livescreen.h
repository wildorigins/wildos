#pragma once

#include <QDBusContext>
#include <QDBusUnixFileDescriptor>
#include <QHash>
#include <QObject>
#include <QPointer>
#include <QSet>

class Service;
class Splice;
class TlsSocket;
class QTimer;
struct Packet;

// A linked phone's screen, live. The phone asks its person every time, then
// opens a stream here with the picture. This module passes the bytes to the
// one program that shows it (the phone drawer) and looks at none of them.
//
// Packets (feature "live"):
//   wildos.live.ask    {}       shows the question on the phone
//   wildos.live.stop   {}       takes it back, or ends the showing
//   wildos.live.pair   {on}     the PC waits to be paired over Bluetooth
//                               (control.h), or no longer does
//   wildos.live.state  {state}  from the phone: asking, declined, unanswered,
//                               busy, no-notifications, locked, idle,
//                               stopped, closed or failed
//   wildos.live.stream          the first line of the phone's stream
//
// On the stream the phone sends a 4 byte length, a kind byte and that many
// bytes, big endian: 1 the screen's shape as JSON {width, height, rotation,
// codec}, 2 the codec's setup, 3 a picture. 2 and 3 start with a flag byte
// (1: whole by itself) and a time in microseconds. The PC sends packets, a
// line each: watch {on}, key, active, clip {text}, stop.
//
// D-Bus: org.wildos.Link.Live at /org/wildos/Link/Live
// (data/org.wildos.Link.Live.xml).
class LiveScreen : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Link.Live")

public:
    explicit LiveScreen(Service *service, bool onBus = true);
    ~LiveScreen() override;

public Q_SLOTS:
    void Ask(const QString &id);
    void Stop(const QString &id);
    QDBusUnixFileDescriptor Open(const QString &id);

Q_SIGNALS:
    void StateChanged(const QString &id, const QString &state);

private:
    struct Showing {
        // The program's end, until it takes it.
        int ours = -1;
        QPointer<Splice> splice;
    };

    void incoming(const QString &deviceId, TlsSocket *socket);
    void heard(const QString &type, const QString &deviceId, const QString &body);
    void drop(const QString &deviceId);
    void update();

    Service *m_service;
    // When each phone was asked. Only a phone that was may open a stream.
    QHash<QString, qint64> m_asked;
    QHash<QString, Showing> m_showing;
    // Streams that ended without a reason so far.
    QSet<QString> m_unexplained;
    // Reasons passed on while the stream was still there.
    QSet<QString> m_told;
};
