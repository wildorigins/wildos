#pragma once

#include <QByteArray>
#include <QObject>

class QSocketNotifier;
class QTimer;
class TlsSocket;

// Joins a stream from a linked device with a local socket and passes the
// bytes on both ways as they are. Either side ending one direction ends
// that direction on the other, and a side that is gone takes the other with
// it once what it sent has been delivered. A reader that is slow makes the
// other end wait: about half a megabyte each way is all that is ever held.
class Splice : public QObject
{
    Q_OBJECT

public:
    // Takes the socket and the descriptor of a connected local socket.
    // first goes to the local side ahead of what the device sends.
    Splice(TlsSocket *device, int local, const QByteArray &first, QObject *parent = nullptr);
    ~Splice() override;

    void start();
    // Drops both sides at once.
    void stop();

Q_SIGNALS:
    void finished();

private:
    void toLocal();
    void fromLocal();
    void localGone();
    void closeLocal();
    void closeDevice();
    bool localHungUp() const;

    TlsSocket *m_device;
    int m_local;
    QByteArray m_held;
    QSocketNotifier *m_readable;
    QSocketNotifier *m_writable;
    // Only after the local side has ended its direction: whether it has
    // gone altogether since.
    QTimer *m_look;
    QTimer *m_last;
    bool m_localEnded = false;
    bool m_deviceEnded = false;
    bool m_deviceGone = false;
    bool m_closing = false;
    bool m_done = false;
};
