#pragma once

#include <QByteArray>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>

class QSocketNotifier;

// A D-Bus monitor on a session bus connection of its own. Qt's connections
// can't be one: they answer method calls and add match rules by themselves,
// and the bus drops a monitor the moment it sends anything. So this speaks
// just enough of the wire protocol to sign in, say Hello, become a monitor
// and read the headers of what the bus copies to it.
class BusMonitor
{
public:
    struct Message {
        int type = 0;
        QString interface;
        QString member;
        QString sender;
    };

    BusMonitor();
    ~BusMonitor();

    // Blocks until the bus has said yes to BecomeMonitor, as the script's
    // synchronous calls did. On failure, error says why.
    bool start(const QStringList &rules, QString *error);

    std::function<void(const Message &)> onMessage;

private:
    struct Parsed {
        int type = 0;
        quint32 replySerial = 0;
        QString interface, member, sender, errorName;
    };

    bool connectSocket(QString *error);
    bool authenticate(QString *error);
    bool sendAll(const QByteArray &data);
    bool waitForReply(quint32 serial, int timeoutMs, QString *error);
    bool fill(int timeoutMs);
    int takeMessage(Parsed *out);
    void readable();
    void close();

    int m_fd = -1;
    QByteArray m_in;
    std::unique_ptr<QSocketNotifier> m_notifier;
};
