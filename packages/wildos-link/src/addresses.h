#pragma once

#include <QHostAddress>
#include <QObject>
#include <QStringList>

class QJsonArray;
class QTimer;

// The addresses linked devices give each other, so that one that left home
// is still found over the person's own VPN. They are only a hint where to
// dial: whoever answers there still has to hold the pinned identity key.
class Addresses : public QObject
{
    Q_OBJECT

public:
    // The most taken from a device, and sent to one.
    static constexpr int Most = 16;

    // Says when this device's own addresses have changed.
    explicit Addresses(QObject *parent = nullptr);
    ~Addresses() override;

    // Where this device can be reached, best first: its networks, then its
    // VPNs. IPv6 addresses from an internet provider are left out, as the
    // firewall lets nobody in on them.
    static QStringList own();
    // The usable ones of a list a device sent, at most Most.
    static QStringList accepted(const QJsonArray &list);

    // A tunnel, by its kind (WireGuard, tun) or by its usual name.
    static bool isVpn(const QString &name, const QString &sysfs = QStringLiteral("/sys/class/net"));
    // An interface nobody outside this device is on.
    static bool isInside(const QString &name, const QString &sysfs = QStringLiteral("/sys/class/net"));
    // Whether a connection with this local address runs over a VPN.
    static bool overVpn(const QHostAddress &local);
    static bool isOwn(const QHostAddress &local);

Q_SIGNALS:
    void changed();

private:
    void read();

    int m_socket = -1;
    QTimer *m_settle;
};
