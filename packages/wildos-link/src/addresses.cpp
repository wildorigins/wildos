#include "addresses.h"

#include "discovery.h"

#include <QFile>
#include <QJsonArray>
#include <QNetworkInterface>
#include <QSocketNotifier>
#include <QTimer>

#include <linux/if_tun.h>
#include <linux/netlink.h>
#include <linux/rtnetlink.h>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
// An address that moves between two networks goes and comes in a few steps.
constexpr int SettleMs = 1000;

bool startsWithAny(const QString &name, const QStringList &prefixes)
{
    for (const QString &prefix : prefixes) {
        if (name.startsWith(prefix)) {
            return true;
        }
    }
    return false;
}

QByteArray contents(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll().trimmed() : QByteArray();
}

bool dialable(const QHostAddress &address)
{
    return !address.isNull() && !address.isLoopback() && !address.isLinkLocal() && !address.isMulticast() && !address.isBroadcast()
        && address != QHostAddress(QHostAddress::AnyIPv4) && address != QHostAddress(QHostAddress::AnyIPv6);
}
}

Addresses::Addresses(QObject *parent)
    : QObject(parent)
    , m_settle(new QTimer(this))
{
    m_settle->setSingleShot(true);
    m_settle->setInterval(SettleMs);
    connect(m_settle, &QTimer::timeout, this, &Addresses::changed);

    m_socket = ::socket(AF_NETLINK, SOCK_RAW | SOCK_CLOEXEC | SOCK_NONBLOCK, NETLINK_ROUTE);
    sockaddr_nl local{};
    local.nl_family = AF_NETLINK;
    local.nl_groups = RTMGRP_IPV4_IFADDR | RTMGRP_IPV6_IFADDR;
    if (m_socket < 0 || ::bind(m_socket, reinterpret_cast<sockaddr *>(&local), sizeof(local)) != 0) {
        qWarning("wildos-link: cannot follow this device's addresses");
        return;
    }
    connect(new QSocketNotifier(m_socket, QSocketNotifier::Read, this), &QSocketNotifier::activated, this, &Addresses::read);
}

Addresses::~Addresses()
{
    if (m_socket >= 0) {
        ::close(m_socket);
    }
}

void Addresses::read()
{
    // What changed does not matter, only that something did.
    char buffer[8192];
    while (::recv(m_socket, buffer, sizeof(buffer), 0) > 0) {
    }
    m_settle->start();
}

bool Addresses::isVpn(const QString &name, const QString &sysfs)
{
    if (startsWithAny(name, {QStringLiteral("tailscale"), QStringLiteral("wg"), QStringLiteral("tun")})) {
        return true;
    }
    const QString folder = sysfs + QLatin1Char('/') + name;
    if (contents(folder + QStringLiteral("/uevent")).split('\n').contains("DEVTYPE=wireguard")) {
        return true;
    }
    // A virtual machine's network card is a tap, made by the same driver.
    bool ok = false;
    const int flags = contents(folder + QStringLiteral("/tun_flags")).toInt(&ok, 0);
    return ok && (flags & IFF_TUN);
}

bool Addresses::isInside(const QString &name, const QString &sysfs)
{
    return startsWithAny(name, {QStringLiteral("br-"), QStringLiteral("vnet"), QStringLiteral("podman"), QStringLiteral("lxc"), QStringLiteral("waydroid")})
        || Discovery::staysInside(name, sysfs);
}

QStringList Addresses::own()
{
    QStringList networks;
    QStringList vpns;
    const auto interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface &interface : interfaces) {
        const auto flags = interface.flags();
        if (!(flags & QNetworkInterface::IsUp) || (flags & QNetworkInterface::IsLoopBack) || isInside(interface.name())) {
            continue;
        }
        QStringList &list = isVpn(interface.name()) ? vpns : networks;
        QStringList six;
        for (const QNetworkAddressEntry &entry : interface.addressEntries()) {
            const QHostAddress ip = entry.ip();
            if (!dialable(ip)) {
                continue;
            }
            if (ip.protocol() == QAbstractSocket::IPv4Protocol) {
                list.append(ip.toString());
            } else if (ip.isUniqueLocalUnicast()) {
                six.append(ip.toString());
            }
        }
        list += six;
    }
    return (networks + vpns).mid(0, Most);
}

QStringList Addresses::accepted(const QJsonArray &list)
{
    QStringList out;
    for (const QJsonValue &value : list) {
        const QHostAddress address(value.toString());
        // Written the one way Qt writes it, so the same one counts once.
        const QString text = address.toString();
        if (dialable(address) && address.scopeId().isEmpty() && !out.contains(text)) {
            out.append(text);
        }
        if (out.size() == Most) {
            break;
        }
    }
    return out;
}

bool Addresses::overVpn(const QHostAddress &local)
{
    const auto interfaces = QNetworkInterface::allInterfaces();
    for (const QNetworkInterface &interface : interfaces) {
        for (const QNetworkAddressEntry &entry : interface.addressEntries()) {
            if (entry.ip().isEqual(local, QHostAddress::TolerantConversion)) {
                return isVpn(interface.name());
            }
        }
    }
    return false;
}

bool Addresses::isOwn(const QHostAddress &local)
{
    const auto all = QNetworkInterface::allAddresses();
    for (const QHostAddress &address : all) {
        if (address.isEqual(local, QHostAddress::TolerantConversion)) {
            return true;
        }
    }
    return false;
}
