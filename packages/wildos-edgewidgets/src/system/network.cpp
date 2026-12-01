#include "network.h"

#include <QFile>
#include <QFileInfo>

#include <algorithm>

Network *Network::instance()
{
    static Network *self = new Network;
    return self;
}

Network *Network::create(QQmlEngine *, QJSEngine *engine)
{
    Network *self = instance();
    engine->setObjectOwnership(self, QJSEngine::CppOwnership);
    return self;
}

Network::Network(QObject *parent)
    : SystemReading(parent)
{
    m_firstReadAfter = 300;
    m_downHistory.fill(0, historyLength);
    m_upHistory.fill(0, historyLength);
}

// A real connection has a device behind it in sysfs (a Wi-Fi card, an
// Ethernet port, a phone sharing its connection over USB); virtual ones do
// not.
bool Network::sample(quint64 &received, quint64 &sent) const
{
    QFile dev(QStringLiteral("/proc/net/dev"));
    if (!dev.open(QIODevice::ReadOnly)) {
        return false;
    }
    received = 0;
    sent = 0;
    // Two lines of headings first.
    dev.readLine();
    dev.readLine();
    while (true) {
        const QByteArray line = dev.readLine(512);
        if (line.isEmpty()) {
            break;
        }
        const int colon = line.indexOf(':');
        if (colon < 0) {
            continue;
        }
        const QString name = QString::fromLatin1(line.left(colon).trimmed());
        if (!QFileInfo::exists(QStringLiteral("/sys/class/net/%1/device").arg(name))) {
            continue;
        }
        // Received: bytes packets errs drop fifo frame compressed multicast;
        // then sent, starting with bytes.
        const QList<QByteArray> fields = line.mid(colon + 1).simplified().split(' ');
        if (fields.size() < 9) {
            continue;
        }
        received += fields.at(0).toULongLong();
        sent += fields.at(8).toULongLong();
    }
    return true;
}

void Network::start()
{
    sample(m_received, m_sent);
    m_clock.start();
    m_downHistory.fill(0, historyLength);
    m_upHistory.fill(0, historyLength);
}

void Network::read()
{
    quint64 received = 0;
    quint64 sent = 0;
    if (!sample(received, sent)) {
        return;
    }
    const double seconds = std::max<qint64>(1, m_clock.restart()) / 1000.0;
    // A connection that went away takes its counts with it; that second
    // reads as nothing rather than a huge negative.
    m_down = received >= m_received ? double(received - m_received) / seconds : 0;
    m_up = sent >= m_sent ? double(sent - m_sent) / seconds : 0;
    m_received = received;
    m_sent = sent;
    m_downHistory.removeFirst();
    m_downHistory << m_down;
    m_upHistory.removeFirst();
    m_upHistory << m_up;
    Q_EMIT changed();
}
