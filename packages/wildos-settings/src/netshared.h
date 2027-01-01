#pragma once

// Shared by Settings (network.cpp) and the root service (networkd/main.cpp),
// so both agree on what each DNS choice means and read NetworkManager's
// connection profiles the same way.

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QHostAddress>
#include <QMap>
#include <QMetaType>
#include <QStringList>
#include <QVariantMap>
#include <QtEndian>

#include <algorithm>

namespace NetShared
{

using Profile = QMap<QString, QVariantMap>;

inline const QString nmService = QStringLiteral("org.freedesktop.NetworkManager");

// There while Broadcom's own Wi-Fi driver (broadcom-sta-dkms) is loaded.
// Some of the chips it drives refuse any address but their own.
inline const QString fixedAddressModule = QStringLiteral("/sys/module/wl");

// Asked once each time a network is joined, to see whether a sign-in
// page answers in its place (networkd/signinpage.h), and what the browser
// opens to get to that page. Plain HTTP, because only that can be answered
// by somebody else. The server has to send people on to HTTPS under the same
// name, or answer 204, or with the header "X-NetworkManager-Status: online".
// It must never send an HSTS header: browsers would then skip plain HTTP.
inline const QString signInAddress = QStringLiteral("http://wildos.io/");
// Asked only when something else answered there: it answering is
// proof of the internet. Updates come from it anyway.
inline const QStringList signInConfirm{QStringLiteral("https://deb.wildos.io/")};
// Where both are asked for: an address of the network in front of them, so
// the check looks no name up. Until the person has signed in, encrypted
// lookups don't get out, and none goes out in plain text.
inline const QString signInServer = QStringLiteral("104.16.0.1");
// There when Settings > Advanced network settings > "Notice sign-in pages"
// is off.
inline const QString signInOffFile = QStringLiteral("/etc/wildos/no-sign-in-check");

// The mobile hotspot's connection (networkd/hotspot.cpp), and the second
// interface a card gets for it to stay on its own network meanwhile.
// 90-wildos-network.conf names both.
inline const QString hotspotUuid = QStringLiteral("b1f3c0de-5a4e-4b8b-9d63-6f2a7c0e4d11");
inline const QString hotspotInterface = QStringLiteral("wildos-ap");

// Every DNS service is reached over TLS, so the server name travels with
// each address in NetworkManager's "address#name" form.
struct DnsProvider {
    const char *id;
    const char *ipv4;
    const char *ipv6;
};

inline constexpr DnsProvider dnsProviders[] = {
    {"quad9", "9.9.9.9#dns.quad9.net,149.112.112.112#dns.quad9.net", "2620:fe::fe#dns.quad9.net,2620:fe::9#dns.quad9.net"},
    {"cloudflare", "1.1.1.1#cloudflare-dns.com,1.0.0.1#cloudflare-dns.com",
     "2606:4700:4700::1111#cloudflare-dns.com,2606:4700:4700::1001#cloudflare-dns.com"},
    // Answers for ad and tracker addresses with nowhere, so they never load.
    {"adguard", "94.140.14.14#dns.adguard-dns.com,94.140.15.15#dns.adguard-dns.com",
     "2a10:50c0::ad1:ff#dns.adguard-dns.com,2a10:50c0::ad2:ff#dns.adguard-dns.com"},
};

inline const DnsProvider *provider(const QString &id)
{
    for (const auto &p : dnsProviders) {
        if (id == QLatin1String(p.id)) {
            return &p;
        }
    }
    return nullptr;
}

inline QString serverAddress(const QString &entry)
{
    QString address = entry.section(QLatin1Char('#'), 0, 0).trimmed();
    if (address.startsWith(QLatin1Char('['))) {
        address = address.mid(1).section(QLatin1Char(']'), 0, 0);
    }
    return address;
}

// The choice a profile's DNS servers amount to. A profile with no servers
// of its own that still takes the network's is "automatic".
inline QString dnsChoice(const QStringList &servers, bool ignoreAuto)
{
    if (servers.isEmpty()) {
        return ignoreAuto ? QStringLiteral("custom") : QStringLiteral("automatic");
    }
    for (const auto &p : dnsProviders) {
        const QStringList known = (QString::fromLatin1(p.ipv4) + QLatin1Char(',') + QString::fromLatin1(p.ipv6)).split(QLatin1Char(','));
        for (const QString &k : known) {
            if (servers.contains(serverAddress(k))) {
                return QString::fromLatin1(p.id);
            }
        }
    }
    return QStringLiteral("custom");
}

// Whether an OpenVPN file holds its private key without a password on it.
// A locked key says ENCRYPTED, in its first line or, in the older format,
// the one after.
inline bool openKey(const QString &ovpn)
{
    const qsizetype start = ovpn.indexOf(QLatin1String("<key>"));
    const qsizetype end = ovpn.indexOf(QLatin1String("</key>"), start);
    if (start < 0 || end < 0) {
        return false;
    }
    const QString key = ovpn.mid(start, end - start);
    return key.contains(QLatin1String("PRIVATE KEY-----")) && !key.contains(QLatin1String("ENCRYPTED"));
}

// Mullvad switched its public DNS servers off on 2 November 2026 and sent
// people to Quad9 (#538). True for a network that uses nothing else, which
// can't look up any name.
inline bool onlyMullvadDns(const QStringList &servers)
{
    return !servers.isEmpty() && std::all_of(servers.cbegin(), servers.cend(), [](const QString &s) {
        const QString address = serverAddress(s);
        return address.startsWith(QLatin1String("194.242.2.")) || address.startsWith(QLatin1String("2a07:e340::"));
    });
}

// The "nmcli connection modify" arguments for a choice. A family whose
// method takes no DNS servers (disabled, link-local, ignore, shared) is left
// alone, since NetworkManager refuses the profile otherwise. Custom servers
// are encrypted only when every one of them names its TLS server.
//
// A provider is encrypted or nothing, whether Wild OS chose it or a person
// did: with the network's own servers behind it, systemd-resolved goes to
// them in plain text as soon as the encrypted ones miss a beat, and says
// nothing about it.
inline QStringList dnsModifyArgs(const QString &choice, const QStringList &custom, bool ipv4, bool ipv6)
{
    QStringList v4;
    QStringList v6;
    QString tls = QStringLiteral("yes");
    bool ignoreAuto = true;
    if (const DnsProvider *p = provider(choice)) {
        v4 = QString::fromLatin1(p->ipv4).split(QLatin1Char(','));
        v6 = QString::fromLatin1(p->ipv6).split(QLatin1Char(','));
    } else if (choice == QLatin1String("custom")) {
        for (const QString &entry : custom) {
            const QHostAddress address(serverAddress(entry));
            if (address.protocol() == QAbstractSocket::IPv6Protocol) {
                v6.append(entry);
            } else {
                v4.append(entry);
            }
            if (!entry.contains(QLatin1Char('#'))) {
                tls = QStringLiteral("no");
            }
        }
    } else {
        tls = QStringLiteral("default");
        ignoreAuto = false;
    }
    QStringList args;
    if (ipv4) {
        args << QStringLiteral("ipv4.dns") << v4.join(QLatin1Char(','))
             << QStringLiteral("ipv4.ignore-auto-dns") << (ignoreAuto ? QStringLiteral("yes") : QStringLiteral("no"));
    }
    if (ipv6) {
        args << QStringLiteral("ipv6.dns") << v6.join(QLatin1Char(','))
             << QStringLiteral("ipv6.ignore-auto-dns") << (ignoreAuto ? QStringLiteral("yes") : QStringLiteral("no"));
    }
    args << QStringLiteral("connection.dns-over-tls") << tls;
    return args;
}

// What Encrypted DNS does with one network. The note is what wildos-network
// remembers about it: "default:<provider>" is one it looks after, "off:" one
// it put back on the network's own servers while Encrypted DNS is off, and
// "automatic:" one left on those by the person that Maximum protection took
// over. "default" and "automatic" alone are from before December 2026. A
// network without a note is the person's own.
struct DnsPlan {
    // Empty when the network stays as it is.
    QString target;
    QString note;
};

inline DnsPlan dnsPlan(const QString &mode, const QString &wanted, const QString &note, const QString &now, int tls, bool ignoreAuto)
{
    const bool automatic = now == QLatin1String("automatic");
    const bool only = provider(now) && tls == 2 && ignoreAuto;
    // The default until December 2026, which went to the network's own
    // servers in plain text when the provider didn't answer.
    const bool easyGoing = provider(now) && tls == 1 && !ignoreAuto;
    const QString kind = note.section(QLatin1Char(':'), 0, 0);
    const QString given = note.section(QLatin1Char(':'), 1);
    const bool off = mode == QLatin1String("off");
    const bool strict = mode == QLatin1String("strict");
    const QString dflt = QStringLiteral("default:") + wanted;

    bool held = !note.isEmpty();
    // Changed by the person since, in Advanced network settings.
    if (held && !easyGoing && !automatic && !(only && (given.isEmpty() || given == now))) {
        return {};
    }
    // So was one looked after that is on the network's own servers now.
    if (kind == QLatin1String("default") && !given.isEmpty() && automatic) {
        held = false;
    }
    const bool theirs = kind == QLatin1String("automatic") || (automatic && !held);
    if (theirs) {
        if (strict) {
            return {only && now == wanted ? QString() : wanted, QStringLiteral("automatic:") + wanted};
        }
        return {automatic ? QString() : QStringLiteral("automatic"), {}};
    }
    if (!held && !easyGoing) {
        return {};
    }
    if (off) {
        return {automatic ? QString() : QStringLiteral("automatic"), QStringLiteral("off:") + wanted};
    }
    return {only && now == wanted ? QString() : wanted, dflt};
}

// Until January 2027 the notes of every network were lost whenever
// wildos-network started before NetworkManager, and the Encrypted DNS switch
// and its provider then did nothing. A network still on exactly what Wild OS
// gives gets its note back. With Encrypted DNS off nothing is taken over:
// that would send its lookups unencrypted.
inline QString lostNote(const QString &mode, const QString &wanted, const QString &now, int tls, bool ignoreAuto)
{
    const bool given = tls == 2 && ignoreAuto && (now == QLatin1String("quad9") || now == wanted);
    return given && provider(now) && mode != QLatin1String("off") ? QStringLiteral("default:") + now : QString();
}

inline bool ipv4TakesDns(const QString &method)
{
    return method.isEmpty() || method == QLatin1String("auto") || method == QLatin1String("manual");
}

inline bool ipv6TakesDns(const QString &method)
{
    return method.isEmpty() || method == QLatin1String("auto") || method == QLatin1String("dhcp") || method == QLatin1String("manual");
}

// D-Bus hands nested values over as QDBusArgument unless something has
// registered the type, so both shapes are read.
template<typename T>
T unpack(const QVariant &value)
{
    if (value.metaType() == QMetaType::fromType<QDBusArgument>()) {
        T result;
        value.value<QDBusArgument>() >> result;
        return result;
    }
    return qvariant_cast<T>(value);
}

// The profile without its secrets, which is all either side needs.
inline Profile profile(const QString &path)
{
    QDBusMessage call = QDBusMessage::createMethodCall(nmService, path, QStringLiteral("org.freedesktop.NetworkManager.Settings.Connection"),
                                                       QStringLiteral("GetSettings"));
    const QDBusMessage reply = QDBusConnection::systemBus().call(call, QDBus::Block, 5000);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return {};
    }
    return unpack<Profile>(reply.arguments().constFirst());
}

// A hotspot, or a cable to another computer, that this one passes its own
// internet on to.
inline bool sharesInternet(const Profile &p)
{
    return p.value(QStringLiteral("ipv4")).value(QStringLiteral("method")).toString() == QLatin1String("shared");
}

// DNS servers as written in the profile: the text form (with server names)
// where NetworkManager offers it, else the plain address lists.
inline QStringList profileDns(const Profile &p, const QString &family)
{
    const QVariantMap ip = p.value(family);
    const QStringList data = unpack<QStringList>(ip.value(QStringLiteral("dns-data")));
    if (!data.isEmpty()) {
        return data;
    }
    QStringList servers;
    if (family == QLatin1String("ipv4")) {
        for (const uint raw : unpack<QList<uint>>(ip.value(QStringLiteral("dns")))) {
            // Network byte order, as it sits in the message.
            servers.append(QHostAddress(qFromBigEndian<quint32>(raw)).toString());
        }
    } else {
        for (const QByteArray &raw : unpack<QList<QByteArray>>(ip.value(QStringLiteral("dns")))) {
            if (raw.size() == 16) {
                servers.append(QHostAddress(reinterpret_cast<const quint8 *>(raw.constData())).toString());
            }
        }
    }
    return servers;
}

inline QStringList profileDnsAddresses(const Profile &p)
{
    QStringList addresses;
    for (const QString &family : {QStringLiteral("ipv4"), QStringLiteral("ipv6")}) {
        for (const QString &entry : profileDns(p, family)) {
            addresses.append(serverAddress(entry));
        }
    }
    return addresses;
}

// The hosts a VPN connects to: WireGuard's peer endpoints, OpenVPN's
// remotes ("host[:port[:proto]]" or "host port", comma separated).
inline QStringList vpnServers(const Profile &p)
{
    QStringList hosts;
    const auto addHost = [&hosts](QString text) {
        text = text.trimmed();
        if (text.isEmpty()) {
            return;
        }
        QString host;
        if (text.startsWith(QLatin1Char('['))) {
            host = text.mid(1).section(QLatin1Char(']'), 0, 0);
        } else if (text.count(QLatin1Char(':')) > 2) {
            host = text.section(QLatin1Char(' '), 0, 0);
        } else {
            host = text.section(QLatin1Char(' '), 0, 0).section(QLatin1Char(':'), 0, 0);
        }
        if (!host.isEmpty() && !hosts.contains(host)) {
            hosts.append(host);
        }
    };
    const QVariantMap wireguard = p.value(QStringLiteral("wireguard"));
    for (const QVariantMap &peer : unpack<QList<QVariantMap>>(wireguard.value(QStringLiteral("peers")))) {
        addHost(peer.value(QStringLiteral("endpoint")).toString());
    }
    const QVariantMap vpn = p.value(QStringLiteral("vpn"));
    const auto data = unpack<QMap<QString, QString>>(vpn.value(QStringLiteral("data")));
    for (const QString &remote : data.value(QStringLiteral("remote")).split(QLatin1Char(','))) {
        addHost(remote);
    }
    return hosts;
}

// "Connect automatically". NetworkManager leaves the key out when it is yes.
inline bool startsItself(const Profile &p)
{
    return p.value(QStringLiteral("connection")).value(QStringLiteral("autoconnect"), true).toBool();
}

// The passwords of an OpenVPN connection left to the desktop's password
// store (flag 1), which never saves them, so they are asked for every time.
// One marked "always ask" (2) is somebody's choice.
inline QStringList forgottenPasswords(const Profile &p)
{
    const QVariantMap vpn = p.value(QStringLiteral("vpn"));
    QStringList keys;
    if (vpn.value(QStringLiteral("service-type")).toString() == QLatin1String("org.freedesktop.NetworkManager.openvpn")) {
        const auto data = unpack<QMap<QString, QString>>(vpn.value(QStringLiteral("data")));
        for (const QString &key : {QStringLiteral("password-flags"), QStringLiteral("cert-pass-flags")}) {
            if (data.value(key) == QLatin1String("1")) {
                keys.append(key);
            }
        }
    }
    return keys;
}

// A Wi-Fi network joined with a password of its own (WPA or WPA3 Personal,
// WEP): a home, an office, a friend's flat. Its router lends addresses by
// hardware address, and a new random one on every connect, wake from sleep
// and restart fills its list until it has nothing left for this computer:
// Wi-Fi stays connected but nothing loads (#386). These keep one private
// address each, as Windows, Android and iPhones do. Open networks and
// company or campus logins (eduroam is the same name on every campus) keep
// a new address every time.
inline bool keepsOneAddress(const Profile &p)
{
    const QString mode = p.value(QStringLiteral("802-11-wireless")).value(QStringLiteral("mode")).toString();
    if (!mode.isEmpty() && mode != QLatin1String("infrastructure")) {
        return false;
    }
    const QString keys = p.value(QStringLiteral("802-11-wireless-security")).value(QStringLiteral("key-mgmt")).toString();
    return keys == QLatin1String("wpa-psk") || keys == QLatin1String("sae") || keys == QLatin1String("none");
}

// Splits one line of "nmcli -t" output, where a literal colon or backslash
// inside a field is escaped with a backslash.
inline QStringList terseFields(const QString &line)
{
    QStringList fields;
    QString field;
    for (int i = 0; i < line.size(); ++i) {
        const QChar c = line.at(i);
        if (c == QLatin1Char('\\') && i + 1 < line.size()) {
            field.append(line.at(++i));
        } else if (c == QLatin1Char(':')) {
            fields.append(field);
            field.clear();
        } else {
            field.append(c);
        }
    }
    fields.append(field);
    return fields;
}

}
