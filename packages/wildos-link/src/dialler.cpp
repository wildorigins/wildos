#include "dialler.h"

#include "tlssocket.h"

#include <QTimer>

namespace
{
constexpr int GapMs = 300;
// For one address, from the first packet to a checked key.
constexpr int AddressMs = 8 * 1000;
}

Dialler::Dialler(Store *store, const QString &deviceName, const QByteArray &identityKey, QObject *parent)
    : QObject(parent)
    , m_store(store)
    , m_deviceName(deviceName)
    , m_key(identityKey)
    , m_gap(new QTimer(this))
{
    m_gap->setSingleShot(true);
    m_gap->setInterval(GapMs);
    connect(m_gap, &QTimer::timeout, this, &Dialler::next);
}

Dialler::~Dialler()
{
    for (TlsSocket *socket : std::as_const(m_open)) {
        socket->abort();
    }
}

void Dialler::start(const QStringList &addresses, quint16 port)
{
    QStringList seen;
    for (const QString &address : addresses) {
        if (!address.isEmpty() && !seen.contains(address)) {
            seen.append(address);
            m_waiting.append({address, port});
        }
    }
    // Not from in here: whoever listens may not have connected yet.
    QMetaObject::invokeMethod(this, &Dialler::next, Qt::QueuedConnection);
}

void Dialler::add(const QString &address, quint16 port)
{
    if (!m_done) {
        dial({address, port});
    }
}

void Dialler::next()
{
    if (m_done) {
        return;
    }
    if (m_waiting.isEmpty()) {
        if (m_open.isEmpty()) {
            m_done = true;
            Q_EMIT failed();
        }
        return;
    }
    dial(m_waiting.takeFirst());
    if (!m_waiting.isEmpty()) {
        m_gap->start();
    }
}

void Dialler::dial(const Address &address)
{
    auto *socket = new TlsSocket(m_store, m_deviceName, this);
    m_open.append(socket);
    connect(socket, &TlsSocket::encrypted, this, [this, socket] {
        m_done = true;
        m_gap->stop();
        m_open.removeOne(socket);
        for (TlsSocket *other : std::as_const(m_open)) {
            other->abort();
            other->deleteLater();
        }
        m_open.clear();
        socket->disconnect(this);
        socket->setParent(nullptr);
        Q_EMIT reached(socket);
    });
    connect(socket, &TlsSocket::disconnected, this, [this, socket] {
        drop(socket);
    });
    auto *limit = new QTimer(socket);
    limit->setSingleShot(true);
    connect(limit, &QTimer::timeout, this, [this, socket] {
        if (m_open.contains(socket)) {
            socket->abort();
            drop(socket);
        }
    });
    limit->start(AddressMs);
    socket->connectToPeer(address.host, address.port, m_key);
}

void Dialler::drop(TlsSocket *socket)
{
    m_open.removeOne(socket);
    socket->deleteLater();
    if (m_done) {
        return;
    }
    // This one is out, so the next need not wait its turn.
    if (!m_waiting.isEmpty()) {
        m_gap->stop();
    }
    next();
}
