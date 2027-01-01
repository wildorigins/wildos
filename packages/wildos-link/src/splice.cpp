#include "splice.h"

#include "tlssocket.h"

#include <QSocketNotifier>
#include <QTimer>

#include <cerrno>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
constexpr qint64 Most = 256 * 1024;
constexpr qint64 Chunk = 64 * 1024;
constexpr int LookMs = 5 * 1000;
// How long a device may take over the last of a stream that is closed.
constexpr int LastMs = 60 * 1000;
}

Splice::Splice(TlsSocket *device, int local, const QByteArray &first, QObject *parent)
    : QObject(parent)
    , m_device(device)
    , m_local(local)
    , m_held(first)
    , m_readable(new QSocketNotifier(local, QSocketNotifier::Read, this))
    , m_writable(new QSocketNotifier(local, QSocketNotifier::Write, this))
    , m_look(new QTimer(this))
    , m_last(new QTimer(this))
{
    m_readable->setEnabled(false);
    m_writable->setEnabled(false);
    device->setParent(this);
    device->setReadLimit(Most);
    device->setWatched();
    connect(m_readable, &QSocketNotifier::activated, this, &Splice::fromLocal);
    connect(m_writable, &QSocketNotifier::activated, this, &Splice::toLocal);
    connect(device, &TlsSocket::readyRead, this, &Splice::toLocal);
    connect(device, &TlsSocket::readChannelFinished, this, &Splice::toLocal);
    connect(device, &TlsSocket::bytesWritten, this, &Splice::fromLocal);
    connect(device, &TlsSocket::disconnected, this, [this] {
        m_deviceGone = true;
        m_readable->setEnabled(false);
        if (m_closing) {
            stop();
            return;
        }
        toLocal();
    });
    m_look->setInterval(LookMs);
    connect(m_look, &QTimer::timeout, this, [this] {
        if (localHungUp()) {
            localGone();
        }
    });
    m_last->setSingleShot(true);
    m_last->setInterval(LastMs);
    connect(m_last, &QTimer::timeout, this, &Splice::stop);
}

Splice::~Splice()
{
    closeLocal();
}

void Splice::start()
{
    toLocal();
    fromLocal();
}

void Splice::toLocal()
{
    while (m_local >= 0) {
        if (m_held.isEmpty()) {
            m_held = m_device->read(Chunk);
            if (m_held.isEmpty()) {
                break;
            }
        }
        const ssize_t sent = ::send(m_local, m_held.constData(), size_t(m_held.size()), MSG_NOSIGNAL | MSG_DONTWAIT);
        if (sent < 0) {
            if (errno == EINTR) {
                continue;
            }
            if (errno == EAGAIN || errno == EWOULDBLOCK) {
                m_writable->setEnabled(true);
            } else {
                localGone();
            }
            return;
        }
        m_held.remove(0, sent);
    }
    m_writable->setEnabled(false);
    if (m_local < 0) {
        // Nobody is left to read it, but the device's close has to be seen.
        m_device->readAll();
        return;
    }
    if (m_deviceGone) {
        stop();
        return;
    }
    if (m_device->peerFinished() && !m_deviceEnded) {
        m_deviceEnded = true;
        ::shutdown(m_local, SHUT_WR);
        if (m_localEnded) {
            closeDevice();
        }
    }
}

void Splice::fromLocal()
{
    if (m_local < 0 || m_localEnded || m_deviceGone) {
        return;
    }
    while (m_device->bytesToWrite() < Most) {
        QByteArray chunk(Chunk, Qt::Uninitialized);
        const ssize_t size = ::recv(m_local, chunk.data(), size_t(chunk.size()), MSG_DONTWAIT);
        if (size > 0) {
            chunk.truncate(size);
            m_device->write(chunk);
            continue;
        }
        if (size < 0 && errno == EINTR) {
            continue;
        }
        if (size < 0 && (errno == EAGAIN || errno == EWOULDBLOCK)) {
            break;
        }
        m_localEnded = true;
        m_readable->setEnabled(false);
        if (size < 0 || localHungUp()) {
            localGone();
            return;
        }
        m_device->finishWriting();
        if (m_deviceEnded) {
            closeDevice();
        } else {
            m_look->start();
        }
        return;
    }
    // With enough queued for the device, bytesWritten asks again.
    m_readable->setEnabled(m_device->bytesToWrite() < Most);
}

bool Splice::localHungUp() const
{
    pollfd look{m_local, 0, 0};
    return m_local < 0 || (::poll(&look, 1, 0) > 0 && (look.revents & (POLLHUP | POLLERR)));
}

void Splice::localGone()
{
    // What it wrote before it went still counts.
    while (!m_localEnded && !m_deviceGone) {
        char data[16 * 1024];
        const ssize_t size = ::recv(m_local, data, sizeof(data), MSG_DONTWAIT);
        if (size <= 0) {
            break;
        }
        m_device->write(data, size);
    }
    closeLocal();
    closeDevice();
}

void Splice::closeLocal()
{
    if (m_local < 0) {
        return;
    }
    m_look->stop();
    // Off before the descriptor can be used again.
    m_readable->setEnabled(false);
    m_writable->setEnabled(false);
    ::close(m_local);
    m_local = -1;
}

void Splice::closeDevice()
{
    if (m_deviceGone) {
        stop();
        return;
    }
    m_closing = true;
    m_last->start();
    m_device->disconnectFromHost();
}

void Splice::stop()
{
    if (m_done) {
        return;
    }
    m_done = true;
    m_device->disconnect(this);
    m_device->abort();
    m_last->stop();
    m_look->stop();
    closeLocal();
    Q_EMIT finished();
}
