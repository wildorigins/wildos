// wildos-network: the part of Advanced network settings that runs as root.
//
// Encrypted DNS by default. NetworkManager has no setting for a default DNS
// server, and systemd-resolved's global servers would be asked alongside a
// network's own rather than ahead of them. So each Wi-Fi and Ethernet
// profile is given Quad9 over TLS the first time this service sees it, and
// nothing behind it: a lookup goes out encrypted or not at all. A profile
// that already names its own DNS servers is left as it is, and so is
// anything the person changes afterwards: each profile is only ever
// defaulted once.
//
// Wi-Fi networks with a password of their own are given one private
// hardware address each in the same way, once (stampAddresses), in place of
// a new one on every connect that their router runs out of addresses for.
// With /etc/wildos/wifi-new-address (Advanced network settings' "Use a new
// private address every time I connect") they go back to a new one every
// time, and switching it off gives them one each again. With Broadcom's own
// Wi-Fi driver, which can refuse to change its address, they get neither.
//
// Settings > Privacy and security > Advanced protection's Encrypted DNS
// (dns, dns_strict and dns_provider in /etc/wildos/advanced-protection).
// On is the default above, with the chosen provider in Quad9's place.
// Strict (Maximum protection) also takes over the networks somebody left on
// their own servers. Off, the person's choice, puts the profiles on Wild
// OS's default on the network's own servers, unencrypted, and new profiles
// stay there.
// Servers someone typed in, or a provider picked for one network in
// Advanced network settings, stay as they are. Each profile changed is
// noted with what it had, so coming back to on puts that back.
//
// The VPN kill switch, when /etc/wildos/vpn-kill-switch exists. From the
// moment a VPN is connected, nothing leaves this computer except through a
// VPN, to the VPN's own servers (so it can reconnect), on the local network
// (printers, screens) or to keep the network itself up (DHCP, IPv6
// neighbour discovery). If the VPN drops, that stays so until it connects
// again or is switched off: NetworkManager says when someone turned it off
// (reason "user-disconnected"), and Settings says so too (Release). A
// WireGuard tunnel has no connection to lose, so it only ever goes down
// because it was turned off. Lookups leave through systemd-resolved only
// when encrypted (DNS over TLS); plain DNS outside the tunnel is refused.
// While the Mullvad app's own tunnel is up, its kill switch is in charge
// and this one stands aside rather than fight it.
//
// VPNs that connect on their own. NetworkManager only does that for
// WireGuard, and ignores "autoconnect" on a VPN that comes from a plugin,
// such as OpenVPN. So autoconnect there is Settings' "Connect
// automatically", acted on here each time this computer joins a network,
// and again a few times when the server drops it. Profiles say yes to it
// unless told otherwise, so each is set to no the first time it is seen.
// Its password is kept with the profile, readable only by root, as Wi-Fi's
// are: an imported file leaves it to the desktop's password store, which
// never saves what is typed when an OpenVPN connection asks, so it was
// asked for on every connect.
//
// The firewall (settings-firewall) lets in what Settings allows from the
// networks this computer is on, so its rules are loaded again whenever a
// network comes or goes, an address changes or an allowed time runs out.
// What it turns away is collected by BlockedLog, and Settings asks here
// which programs wait for connections (only root can name them all). The
// question a new network brings up answers here for Public (KeepPublic).
//
// Wi-Fi that wants the person to sign in on a page first is noticed by
// SignInPage (signinpage.h). Opening that page (OpenSignIn) is the one time
// lookups go to the network's own servers in plain text. Where a network
// lets encrypted lookups out on the web's port only, DnsRoad (dnsroad.h)
// takes them that way.
//
// Settings > System > History: as the lid closes, settings-history notes
// what decides whether anything happens next (KDE's lid setting, other
// screens, apps holding inhibitor locks), which the journal never says,
// so History can explain a lid that was closed while the PC stayed on. It
// notes the lid opening too: UPower reads the switch itself, and logind
// says nothing about it on some laptops while KDE holds the lid.

#include "blocked.h"
#include "hotspot.h"
#include "netshared.h"
#include "noaddress.h"
#include "dnsroad.h"
#include "signinpage.h"

#include <QCoreApplication>
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusContext>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusServiceWatcher>
#include <QDBusVariant>
#include <QDateTime>
#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileSystemWatcher>
#include <QHash>
#include <QHostAddress>
#include <QHostInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkInterface>
#include <QRegularExpression>
#include <QProcess>
#include <QSaveFile>
#include <QSet>
#include <QTimer>
#include <QVariantMap>

#include <algorithm>
#include <iterator>
#include <utility>

#include <pwd.h>

namespace
{
const QString configDir = QStringLiteral("/etc/wildos");
const QString killSwitchFile = QStringLiteral("/etc/wildos/vpn-kill-switch");
const QString runDir = QStringLiteral("/run/wildos");
const QString stateFile = QStringLiteral("/run/wildos/kill-switch");
const QString armedFile = QStringLiteral("/run/wildos/kill-switch.armed");
const QString defaultedFile = QStringLiteral("/var/lib/wildos/network-dns-defaulted");
const QString addressedFile = QStringLiteral("/var/lib/wildos/network-address-defaulted");
// Which way addressedFile's profiles were left: "new" when wifiNewFile
// existed, "fixed" when the Wi-Fi can't change its address, else (or
// missing, as before the switch) "one" address each.
const QString addressModeFile = QStringLiteral("/var/lib/wildos/network-address-mode");
const QString wifiNewFile = QStringLiteral("/etc/wildos/wifi-new-address");
const QString heldFile = QStringLiteral("/var/lib/wildos/network-dns-held");
// Lost notes are looked for once (NetShared::lostNote).
const QString mendedFile = QStringLiteral("/var/lib/wildos/network-dns-mended");
const QString vpnSeenFile = QStringLiteral("/var/lib/wildos/network-vpn-defaulted");
const QString joinedFile = QStringLiteral("/run/wildos/vpn-joined");
const QString advancedFile = QStringLiteral("/etc/wildos/advanced-protection");
const QString table = QStringLiteral("wildos_kill_switch");
const QString firewallHelper = QStringLiteral("/usr/libexec/wildos/settings-firewall");
const QString firewallState = QStringLiteral("/run/wildos/firewall-state.json");

const QString wifiType = QStringLiteral("802-11-wireless");
const QString wiredType = QStringLiteral("802-3-ethernet");

// NMActiveConnectionState and NMActiveConnectionStateReason
constexpr uint activating = 1;
constexpr uint activated = 2;
constexpr uint deactivated = 4;
constexpr uint userDisconnected = 2;
constexpr uint connectionRemoved = 11;
// The VPN's own doing: its program stopped, or the server did not answer.
constexpr uint serviceStopped = 4;
constexpr uint connectTimeout = 6;
constexpr uint startTimeout = 7;

// NMVpnPluginFailure
constexpr uint loginFailed = 0;
constexpr qint64 sameFailureMs = 3000;

// How long after a VPN is added it gets its defaults: by then whatever
// added it has finished with it.
constexpr qint64 settleMs = 3000;
constexpr int retryMs = 15000;
constexpr int maxRetries = 3;

// NM_SETTINGS_CONNECTION_FLAG_EXTERNAL: a profile NetworkManager made up for
// an interface something else runs.
constexpr uint externalFlag = 0x8;

const QStringList localV4{QStringLiteral("10.0.0.0/8"), QStringLiteral("172.16.0.0/12"), QStringLiteral("192.168.0.0/16"),
                         QStringLiteral("169.254.0.0/16"), QStringLiteral("224.0.0.0/4"), QStringLiteral("255.255.255.255")};
const QStringList localV6{QStringLiteral("fe80::/10"), QStringLiteral("fc00::/7"), QStringLiteral("ff00::/8")};

struct Active {
    QString uuid;
    QString type;
    QString device;
    QString state;
    QString path;
    bool saved = false;
    // This computer passes its own internet on through it.
    bool shared = false;
};

struct Armed {
    QString type;
    QStringList addresses;
};

QString run(const QString &program, const QStringList &args, bool *ok = nullptr, const QByteArray &input = QByteArray())
{
    QProcess process;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("LC_ALL"), QStringLiteral("C"));
    process.setProcessEnvironment(env);
    process.start(program, args);
    if (!input.isEmpty()) {
        process.write(input);
    }
    process.closeWriteChannel();
    const bool finished = process.waitForFinished(30000);
    const bool success = finished && process.exitStatus() == QProcess::NormalExit && process.exitCode() == 0;
    if (!success) {
        qWarning().noquote() << program << args.join(QLatin1Char(' ')) << QString::fromUtf8(process.readAllStandardError()).trimmed();
    }
    if (ok) {
        *ok = success;
    }
    return QString::fromUtf8(process.readAllStandardOutput());
}

QString nmcli(const QStringList &args, bool *ok = nullptr)
{
    return run(QStringLiteral("nmcli"), args, ok);
}

QVariant nmProperty(const QString &path, const QString &interface, const QString &name)
{
    QDBusMessage call = QDBusMessage::createMethodCall(NetShared::nmService, path, QStringLiteral("org.freedesktop.DBus.Properties"),
                                                       QStringLiteral("Get"));
    call << interface << name;
    const QDBusMessage reply = QDBusConnection::systemBus().call(call, QDBus::Block, 3000);
    if (reply.type() != QDBusMessage::ReplyMessage || reply.arguments().isEmpty()) {
        return {};
    }
    return reply.arguments().constFirst().value<QDBusVariant>().variant();
}

uint connectionFlags(const QString &path)
{
    return nmProperty(path, QStringLiteral("org.freedesktop.NetworkManager.Settings.Connection"), QStringLiteral("Flags")).toUInt();
}

QString activeUuid(const QString &path)
{
    return nmProperty(path, QStringLiteral("org.freedesktop.NetworkManager.Connection.Active"), QStringLiteral("Uuid")).toString();
}

QStringList readLines(const QString &path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    return QString::fromUtf8(file.readAll()).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
}

void writeFile(const QString &path, const QString &text)
{
    QDir().mkpath(path.section(QLatin1Char('/'), 0, -2));
    QSaveFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(text.toUtf8());
        file.commit();
    }
}

// One key of Advanced protection's store, or its default when missing.
QString advanced(const QString &key, const QString &fallback)
{
    QString value = fallback;
    for (const QString &line : readLines(advancedFile)) {
        if (line.startsWith(key + QLatin1Char('='))) {
            value = line.mid(key.size() + 1).trimmed();
        }
    }
    return value;
}

bool isVpn(const QString &type)
{
    return type == QLatin1String("vpn") || type == QLatin1String("wireguard");
}

// What a VPN runs over. Bridges and the like are this computer's own.
bool joinsNetwork(const QString &type)
{
    static const QStringList types{wifiType, wiredType, QStringLiteral("gsm"), QStringLiteral("cdma"), QStringLiteral("bluetooth"),
                                   QStringLiteral("pppoe"), QStringLiteral("bond"), QStringLiteral("team"), QStringLiteral("vlan")};
    return types.contains(type);
}
}

const QString historyTool = QStringLiteral("/usr/libexec/wildos/settings-history");

class NetworkService : public QObject, protected QDBusContext
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.wildos.Network")

public:
    NetworkService()
    {
        m_timer.setSingleShot(true);
        m_timer.setInterval(300);
        connect(&m_timer, &QTimer::timeout, this, &NetworkService::reconcile);
        m_expiry.setSingleShot(true);
        connect(&m_expiry, &QTimer::timeout, this, &NetworkService::schedule);

        for (const QString &uuid : readLines(defaultedFile)) {
            m_defaulted.insert(uuid.trimmed());
        }
        for (const QString &uuid : readLines(addressedFile)) {
            m_addressed.insert(uuid.trimmed());
        }
        for (const QString &uuid : readLines(vpnSeenFile)) {
            m_vpnSeen.insert(uuid.trimmed());
        }
        const QStringList joined = readLines(joinedFile);
        m_joined = QSet<QString>(joined.cbegin(), joined.cend());
        m_addressMode = readLines(addressModeFile).value(0, m_addressMode).trimmed();
        for (const QString &line : readLines(heldFile)) {
            const QStringList parts = line.split(QLatin1Char(' '), Qt::SkipEmptyParts);
            if (parts.size() == 2) {
                m_held.insert(parts.at(0), parts.at(1));
            }
        }
        for (const QString &line : readLines(armedFile)) {
            const QStringList parts = line.split(QLatin1Char(' '));
            if (parts.size() >= 2) {
                m_armed.insert(parts.at(0), Armed{parts.at(1), parts.value(2).split(QLatin1Char(','), Qt::SkipEmptyParts)});
            }
        }

        QDBusConnection bus = QDBusConnection::systemBus();
        bus.connect(NetShared::nmService, QString(), QStringLiteral("org.freedesktop.NetworkManager.Connection.Active"), QStringLiteral("StateChanged"),
                    this, SLOT(activeStateChanged(uint, uint, QDBusMessage)));
        bus.connect(QString(), QStringLiteral("/org/freedesktop/NetworkManager/VPN/Plugin"), QStringLiteral("org.freedesktop.NetworkManager.VPN.Plugin"),
                    QStringLiteral("Failure"), this, SLOT(vpnFailed(uint)));
        bus.connect(NetShared::nmService, QStringLiteral("/org/freedesktop/NetworkManager/Settings"), QStringLiteral("org.freedesktop.NetworkManager.Settings"),
                    QStringLiteral("NewConnection"), this, SLOT(schedule()));
        bus.connect(NetShared::nmService, QStringLiteral("/org/freedesktop/NetworkManager/Settings"), QStringLiteral("org.freedesktop.NetworkManager.Settings"),
                    QStringLiteral("ConnectionRemoved"), this, SLOT(schedule()));
        bus.connect(QStringLiteral("org.freedesktop.UPower"), QStringLiteral("/org/freedesktop/UPower"), QStringLiteral("org.freedesktop.DBus.Properties"),
                    QStringLiteral("PropertiesChanged"), this, SLOT(upowerChanged(QString, QVariantMap, QStringList)));
        auto watcher = new QDBusServiceWatcher(NetShared::nmService, bus, QDBusServiceWatcher::WatchForRegistration, this);
        connect(watcher, &QDBusServiceWatcher::serviceRegistered, this, &NetworkService::schedule);

        QDir().mkpath(configDir);
        m_files.addPath(configDir);
        connect(&m_files, &QFileSystemWatcher::directoryChanged, this, &NetworkService::schedule);
        // Mullvad's tunnel comes and goes without NetworkManager saying so.
        m_poll.setInterval(10000);
        connect(&m_poll, &QTimer::timeout, this, &NetworkService::schedule);
        m_poll.start();

        bus.registerObject(QStringLiteral("/org/wildos/Network"), this, QDBusConnection::ExportScriptableSlots);
        bus.registerService(QStringLiteral("org.wildos.Network"));

        reconcile();
    }

    void signIn(SignInPage *page)
    {
        m_signIn = page;
    }

    // The hotspot is about to come up on this interface, or has gone. The
    // kill switch covers it before anyone can join.
    void sharing(const QString &interface)
    {
        m_sharing = interface;
        reconcile();
    }

public Q_SLOTS:
    // The person switched this VPN off in Settings: if it is already down,
    // stop holding the internet back for it; if it is still up, its
    // disconnect is a deliberate one.
    Q_SCRIPTABLE void Release(const QString &uuid)
    {
        bool up = false;
        for (const Active &a : m_active) {
            up = up || (a.uuid == uuid && a.state == QLatin1String("activated"));
        }
        if (up) {
            m_userOff.insert(uuid);
        } else {
            m_armed.remove(uuid);
        }
        schedule();
    }

    // "Open sign-in page": the address for the browser. It puts this network
    // on its own servers for the time it takes, which only happens while a
    // sign-in page is in the way.
    Q_SCRIPTABLE QString OpenSignIn()
    {
        return m_signIn ? m_signIn->open() : QString();
    }

    // "What the firewall blocked" > Clear the list. It only empties a list
    // kept on this computer, so it asks for no password.
    Q_SCRIPTABLE void ClearBlocked()
    {
        m_blocked.clear();
        // Cleared means cleared: History's copies go too.
        QProcess::startDetached(historyTool, {QStringLiteral("forget"), QStringLiteral("firewall")});
    }

    // "Is this your home, work or a public network?", answered Public, or
    // closed without an answer, which counts as public until someone
    // chooses. Home and Work let things in and go through the password in
    // Settings' own helper; this only shuts them out, and only on a network
    // this computer is on that nobody has chosen for (the helper checks),
    // so it asks for none.
    Q_SCRIPTABLE void KeepPublic(const QString &uuid, bool chosen)
    {
        const bool here = std::any_of(m_active.cbegin(), m_active.cend(), [&](const Active &a) { return a.uuid == uuid; });
        if (!here) {
            sendErrorReply(QDBusError::InvalidArgs, QStringLiteral("not a network this computer is on"));
            return;
        }
        // For Settings > System > History, which names who chose.
        const uint uid = calledFromDBus() ? connection().interface()->serviceUid(message().service()).value() : 0;
        bool ok = false;
        run(QStringLiteral("/usr/bin/env"), {QStringLiteral("PKEXEC_UID=%1").arg(uid), firewallHelper, QStringLiteral("keep-public"), uuid,
                                             chosen ? QStringLiteral("chosen") : QStringLiteral("closed")}, &ok);
        if (!ok) {
            sendErrorReply(QDBusError::Failed, QStringLiteral("nothing was changed"));
        }
    }

    // Programs waiting for connections from other computers, as JSON:
    // [{proto, port, process, app}], app being a Flatpak or desktop id
    // where the program's cgroup names one. Loopback-only sockets, and the
    // ones a DHCP client, name lookups or network discovery hold, are left
    // out, as security-status leaves them out.
    Q_SCRIPTABLE QString Listening()
    {
        static const QSet<QString> system{QStringLiteral("avahi-daemon"), QStringLiteral("systemd-resolve"), QStringLiteral("NetworkManager"),
                                          QStringLiteral("dhclient"),     QStringLiteral("dnsmasq"),         QStringLiteral("chronyd"),
                                          QStringLiteral("cupsd"),        QStringLiteral("systemd-network"), QStringLiteral("sdwdate")};
        static const QRegularExpression proc(QStringLiteral("\\(\\(\"([^\"]+)\",pid=(\\d+)"));
        bool ok = false;
        const QString out = run(QStringLiteral("ss"), {QStringLiteral("-Hltunp")}, &ok);
        QJsonArray list;
        QSet<QString> seen;
        for (const QString &line : out.split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const QStringList f = line.simplified().split(QLatin1Char(' '));
            if (f.size() < 5) {
                continue;
            }
            const QString local = f.at(4);
            const int colon = local.lastIndexOf(QLatin1Char(':'));
            const int port = local.mid(colon + 1).toInt();
            QString address = local.left(colon).remove(QLatin1Char('[')).remove(QLatin1Char(']')).section(QLatin1Char('%'), 0, 0);
            if (address.startsWith(QLatin1String("::ffff:"))) {
                address = address.mid(7);
            }
            const QHostAddress host(address);
            if (port <= 0 || (!host.isNull() && host.isLoopback()) || local.contains(QLatin1String("%lo:"))) {
                continue;
            }
            const QString proto = f.at(0);
            if (proto == QLatin1String("udp") && (port == 68 || port == 546 || port == 5353 || port >= 32768)) {
                continue;
            }
            const QRegularExpressionMatch m = proc.match(line);
            const QString process = m.hasMatch() ? m.captured(1) : QString();
            const QString key = proto + QString::number(port);
            if (system.contains(process) || seen.contains(key)) {
                continue;
            }
            seen.insert(key);
            list.append(QJsonObject{{QStringLiteral("proto"), proto},
                                    {QStringLiteral("port"), port},
                                    {QStringLiteral("process"), process},
                                    {QStringLiteral("app"), m.hasMatch() ? appId(m.captured(2)) : QString()}});
        }
        return QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact));
    }

private Q_SLOTS:
    void schedule()
    {
        m_timer.start();
    }

    void upowerChanged(const QString &interface, const QVariantMap &changed, const QStringList &)
    {
        // Both ways: while KDE holds the lid, logind may not log it at all.
        if (interface == QLatin1String("org.freedesktop.UPower") && changed.contains(QStringLiteral("LidIsClosed"))) {
            const bool closed = changed.value(QStringLiteral("LidIsClosed")).toBool();
            QProcess::startDetached(historyTool, {closed ? QStringLiteral("lid-closed") : QStringLiteral("lid-opened")});
        }
    }

    void vpnFailed(uint reason)
    {
        if (reason == loginFailed) {
            m_turnedAway = QDateTime::currentMSecsSinceEpoch();
        }
    }

    void activeStateChanged(uint state, uint reason, const QDBusMessage &message)
    {
        if (state == deactivated && (reason == userDisconnected || reason == connectionRemoved)) {
            const QString uuid = m_pathToUuid.value(message.path());
            if (!uuid.isEmpty()) {
                m_userOff.insert(uuid);
            }
        }
        // A VPN can be turned away before reconcile has seen it.
        if (state == activating && !m_pathToUuid.contains(message.path())) {
            const QString uuid = activeUuid(message.path());
            if (!uuid.isEmpty()) {
                m_pathToUuid.insert(message.path(), uuid);
            }
        }
        if (state == activated) {
            m_retries.remove(m_pathToUuid.value(message.path()));
        } else if (state == deactivated && (reason == serviceStopped || reason == connectTimeout || reason == startTimeout)) {
            const QString uuid = m_pathToUuid.value(message.path());
            if (m_vpnSeen.contains(uuid) && m_retries.value(uuid) < maxRetries) {
                ++m_retries[uuid];
                QTimer::singleShot(retryMs, this, [this, uuid] {
                    readActive();
                    if (!m_joined.isEmpty()) {
                        startVpn(uuid, readAll().value(uuid));
                    }
                });
            }
        } else if (state == deactivated && reason != userDisconnected && QDateTime::currentMSecsSinceEpoch() - m_turnedAway < sameFailureMs) {
            // A password the server turned away, mistyped or since changed.
            // NetworkManager would go on using it, so it is dropped and the
            // next connect asks. Only the plugin says that this was why:
            // NetworkManager calls the reason unknown.
            m_turnedAway = 0;
            const QString uuid = m_pathToUuid.value(message.path());
            const QString path = m_vpnSeen.contains(uuid) ? readAll().value(uuid).second : QString();
            if (!path.isEmpty()) {
                // Not nmcli, which leaves the copy NetworkManager holds in
                // memory.
                QDBusConnection::systemBus().asyncCall(QDBusMessage::createMethodCall(NetShared::nmService, path,
                    QStringLiteral("org.freedesktop.NetworkManager.Settings.Connection"), QStringLiteral("ClearSecrets")));
            }
        }
        schedule();
    }

    void reconcile()
    {
        readActive();
        const auto all = readAll();
        stampAddresses(all);
        retireMullvad(all);
        stampDefaults(all);
        advancedDns(all);
        killSwitch(all);
        stampVpns(all);
        startVpns(all);
        firewall();
    }

private:
    void readActive()
    {
        m_active.clear();
        bool ok = false;
        const QString out = nmcli({QStringLiteral("-t"), QStringLiteral("-f"), QStringLiteral("UUID,TYPE,DEVICE,STATE,ACTIVE-PATH,FILENAME"),
                                   QStringLiteral("connection"), QStringLiteral("show"), QStringLiteral("--active")},
                                  &ok);
        if (!ok) {
            return;
        }
        for (const QString &line : out.split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const QStringList f = NetShared::terseFields(line);
            if (f.size() < 6) {
                continue;
            }
            m_active.append(Active{f.at(0), f.at(1), f.at(2), f.at(3), f.at(4), !f.at(5).isEmpty(), shared(f.at(4), f.at(1))});
            m_pathToUuid.insert(f.at(4), f.at(0));
        }
        for (auto it = m_shared.begin(); it != m_shared.end();) {
            const bool here = std::any_of(m_active.cbegin(), m_active.cend(), [&](const Active &a) { return a.path == it.key(); });
            it = here ? std::next(it) : m_shared.erase(it);
        }
    }

    // Asked once for each connect: it can't change while it is up.
    bool shared(const QString &path, const QString &type)
    {
        if (type != wifiType && type != wiredType) {
            return false;
        }
        if (!m_shared.contains(path)) {
            const QString profile = nmProperty(path, QStringLiteral("org.freedesktop.NetworkManager.Connection.Active"), QStringLiteral("Connection"))
                                        .value<QDBusObjectPath>().path();
            m_shared.insert(path, !profile.isEmpty() && NetShared::sharesInternet(NetShared::profile(profile)));
        }
        return m_shared.value(path);
    }

    // uuid to {type, D-Bus path}
    QHash<QString, QPair<QString, QString>> readAll()
    {
        QHash<QString, QPair<QString, QString>> all;
        bool ok = false;
        const QString out = nmcli({QStringLiteral("-t"), QStringLiteral("-f"), QStringLiteral("UUID,TYPE,DBUS-PATH"), QStringLiteral("connection"),
                                   QStringLiteral("show")},
                                  &ok);
        if (!ok) {
            return all;
        }
        for (const QString &line : out.split(QLatin1Char('\n'), Qt::SkipEmptyParts)) {
            const QStringList f = NetShared::terseFields(line);
            if (f.size() >= 3) {
                all.insert(f.at(0), qMakePair(f.at(1), f.at(2)));
            }
        }
        return all;
    }

    // Wi-Fi networks with a password of their own get one private address
    // each (NetShared::keepsOneAddress), or with wifiNewFile a new one every
    // time. Each profile is looked at once per choice, so a choice made for
    // one network in Settings afterwards stays; flipping the switch looks at
    // them all again. Only profiles still on what Wild OS gives (nothing set,
    // or stable-ssid) are changed: one switched off, or set to anything
    // else by hand, is left alone. Only while the
    // network is not in use: NetworkManager cannot change the address of a
    // connection that is up, and the reapply that brings in new DNS servers
    // would fail on it. The address is used from the next time it joins.
    //
    // While Broadcom's wl driver is loaded every profile goes back to the
    // default, which for that driver is the chip's own address
    // (connection-wildos-broadcom-wl in 90-wildos-network.conf). A private
    // one written into the profile wins over that default, and a network
    // that had worked could then never be joined again (D415).
    void stampAddresses(const QHash<QString, QPair<QString, QString>> &all)
    {
        const bool fixed = QFile::exists(NetShared::fixedAddressModule);
        const QString mode = fixed ? QStringLiteral("fixed") : QFile::exists(wifiNewFile) ? QStringLiteral("new") : QStringLiteral("one");
        bool dirty = false;
        if (mode != m_addressMode) {
            m_addressMode = mode;
            m_addressed.clear();
            writeFile(addressModeFile, mode + QLatin1Char('\n'));
            dirty = true;
        }
        const QString want = mode == QLatin1String("one") ? QStringLiteral("stable-ssid") : QString();
        for (auto it = all.cbegin(); it != all.cend(); ++it) {
            const QString &uuid = it.key();
            if (it.value().first != wifiType || m_addressed.contains(uuid)) {
                continue;
            }
            bool inUse = false;
            for (const Active &a : std::as_const(m_active)) {
                inUse = inUse || a.uuid == uuid;
            }
            if (inUse || (connectionFlags(it.value().second) & externalFlag)) {
                continue;
            }
            const NetShared::Profile p = NetShared::profile(it.value().second);
            if (p.isEmpty()) {
                continue;
            }
            m_addressed.insert(uuid);
            dirty = true;
            const QString assigned = p.value(wifiType).value(QStringLiteral("assigned-mac-address")).toString();
            const bool ours = assigned.isEmpty() || assigned == QLatin1String("stable-ssid");
            const bool refused = fixed && (assigned == QLatin1String("random") || assigned == QLatin1String("stable"));
            if (assigned == want || !(ours || refused) || !(fixed || NetShared::keepsOneAddress(p))) {
                continue;
            }
            // An empty value is the default: a new address every time, or
            // the chip's own with Broadcom's driver.
            nmcli({QStringLiteral("connection"), QStringLiteral("modify"), uuid, QStringLiteral("802-11-wireless.cloned-mac-address"), want});
        }
        if (dirty) {
            QStringList lines(m_addressed.cbegin(), m_addressed.cend());
            lines.sort();
            writeFile(addressedFile, lines.join(QLatin1Char('\n')) + QLatin1Char('\n'));
        }
    }

    // Networks still on Mullvad's closed DNS servers move to Quad9. Each is
    // looked at once per run.
    void retireMullvad(const QHash<QString, QPair<QString, QString>> &all)
    {
        for (auto it = all.cbegin(); it != all.cend(); ++it) {
            const QString &uuid = it.key();
            const QString &type = it.value().first;
            if ((type != wifiType && type != wiredType) || m_mullvadChecked.contains(uuid) || (connectionFlags(it.value().second) & externalFlag)) {
                continue;
            }
            const NetShared::Profile p = NetShared::profile(it.value().second);
            if (p.isEmpty()) {
                continue;
            }
            m_mullvadChecked.insert(uuid);
            if (!NetShared::onlyMullvadDns(NetShared::profileDnsAddresses(p))) {
                continue;
            }
            const QVariantMap ipv4 = p.value(QStringLiteral("ipv4"));
            bool ok = false;
            nmcli(QStringList{QStringLiteral("connection"), QStringLiteral("modify"), uuid}
                      + NetShared::dnsModifyArgs(QStringLiteral("quad9"), {}, NetShared::ipv4TakesDns(ipv4.value(QStringLiteral("method")).toString()),
                                                 NetShared::ipv6TakesDns(p.value(QStringLiteral("ipv6")).value(QStringLiteral("method")).toString())),
                  &ok);
            if (ok) {
                m_reapply.insert(uuid);
            }
        }
        reapplyJoined();
    }

    void stampDefaults(const QHash<QString, QPair<QString, QString>> &all)
    {
        const int before = m_defaulted.size();
        bool heldChanged = false;
        for (auto it = all.cbegin(); it != all.cend(); ++it) {
            const QString &uuid = it.key();
            const QString &type = it.value().first;
            if ((type != wifiType && type != wiredType) || m_defaulted.contains(uuid)) {
                continue;
            }
            if (connectionFlags(it.value().second) & externalFlag) {
                continue;
            }
            const NetShared::Profile p = NetShared::profile(it.value().second);
            if (p.isEmpty()) {
                continue;
            }
            m_defaulted.insert(uuid);
            const QString method4 = p.value(QStringLiteral("ipv4")).value(QStringLiteral("method")).toString();
            const QString method6 = p.value(QStringLiteral("ipv6")).value(QStringLiteral("method")).toString();
            const bool hotspot = p.value(wifiType).value(QStringLiteral("mode")).toString() == QLatin1String("ap") || method4 == QLatin1String("shared");
            const bool ownServers = !NetShared::profileDnsAddresses(p).isEmpty()
                || p.value(QStringLiteral("ipv4")).value(QStringLiteral("ignore-auto-dns")).toBool();
            if (hotspot || ownServers) {
                continue;
            }
            // With Encrypted DNS off the profile keeps the network's own
            // servers, noted as owed the default when it is switched on.
            if (dnsMode() == QLatin1String("off")) {
                keepNote(uuid, QStringLiteral("off:") + dnsProvider());
                heldChanged = true;
                continue;
            }
            bool ok = false;
            nmcli(QStringList{QStringLiteral("connection"), QStringLiteral("modify"), uuid}
                      + NetShared::dnsModifyArgs(dnsProvider(), {}, NetShared::ipv4TakesDns(method4), NetShared::ipv6TakesDns(method6)),
                  &ok);
            if (ok) {
                keepNote(uuid, QStringLiteral("default:") + dnsProvider());
                heldChanged = true;
                m_reapply.insert(uuid);
            }
        }
        if (m_defaulted.size() != before) {
            QStringList lines(m_defaulted.cbegin(), m_defaulted.cend());
            lines.sort();
            writeFile(defaultedFile, lines.join(QLatin1Char('\n')) + QLatin1Char('\n'));
        }
        if (heldChanged) {
            writeHeld();
        }

        reapplyJoined();
    }

    // "on", "strict" or "off". Off is the person's own choice, so it wins
    // over strictness a protection level asked for.
    static QString dnsMode()
    {
        if (advanced(QStringLiteral("dns"), QStringLiteral("on")) == QLatin1String("off")) {
            return QStringLiteral("off");
        }
        return advanced(QStringLiteral("dns_strict"), QStringLiteral("off")) == QLatin1String("on") ? QStringLiteral("strict") : QStringLiteral("on");
    }

    void writeHeld()
    {
        QString text;
        for (auto it = m_held.cbegin(); it != m_held.cend(); ++it) {
            text += it.key() + QLatin1Char(' ') + it.value() + QLatin1Char('\n');
        }
        writeFile(heldFile, text);
    }

    void keepNote(const QString &uuid, const QString &note)
    {
        if (note.isEmpty()) {
            m_held.remove(uuid);
        } else {
            m_held.insert(uuid, note);
        }
    }

    static QString dnsProvider()
    {
        const QString id = advanced(QStringLiteral("dns_provider"), QStringLiteral("quad9"));
        return NetShared::provider(id) ? id : QStringLiteral("quad9");
    }

    // Goes through every profile only when the choice changed or a profile
    // came along that it has not seen, so a change the person makes to one
    // network afterwards is left alone, as with the default.
    void advancedDns(const QHash<QString, QPair<QString, QString>> &all)
    {
        // NetworkManager is not up. Taken for having no networks, this
        // threw every note away.
        if (all.isEmpty()) {
            return;
        }
        const bool mend = !QFile::exists(mendedFile);
        const QString mode = dnsMode();
        const QString provider = dnsProvider();
        const QString choice = mode + QLatin1Char(' ') + provider;
        QSet<QString> uuids;
        for (auto it = all.cbegin(); it != all.cend(); ++it) {
            if (it.value().first == wifiType || it.value().first == wiredType) {
                uuids.insert(it.key());
            }
        }
        if (choice == m_dnsChoice && uuids == m_dnsSeen) {
            return;
        }
        const bool everything = choice != m_dnsChoice;
        bool heldChanged = false;
        for (const QString &uuid : std::as_const(uuids)) {
            if (!everything && m_dnsSeen.contains(uuid)) {
                continue;
            }
            const QString path = all.value(uuid).second;
            if (connectionFlags(path) & externalFlag) {
                continue;
            }
            const NetShared::Profile p = NetShared::profile(path);
            if (p.isEmpty()) {
                continue;
            }
            const QVariantMap ipv4 = p.value(QStringLiteral("ipv4"));
            const QString method4 = ipv4.value(QStringLiteral("method")).toString();
            const QString method6 = p.value(QStringLiteral("ipv6")).value(QStringLiteral("method")).toString();
            if (p.value(wifiType).value(QStringLiteral("mode")).toString() == QLatin1String("ap") || method4 == QLatin1String("shared")) {
                continue;
            }
            const bool ignoreAuto = ipv4.value(QStringLiteral("ignore-auto-dns")).toBool();
            const QString now = NetShared::dnsChoice(NetShared::profileDnsAddresses(p), ignoreAuto);
            const int tls = p.value(QStringLiteral("connection")).value(QStringLiteral("dns-over-tls"), -1).toInt();
            if (mend && !m_held.contains(uuid) && m_defaulted.contains(uuid)) {
                if (const QString lost = NetShared::lostNote(mode, provider, now, tls, ignoreAuto); !lost.isEmpty()) {
                    keepNote(uuid, lost);
                    heldChanged = true;
                }
            }
            const QString note = m_held.value(uuid);
            const NetShared::DnsPlan plan = NetShared::dnsPlan(mode, provider, note, now, tls, ignoreAuto);
            if (plan.target.isEmpty()) {
                if (plan.note != note) {
                    keepNote(uuid, plan.note);
                    heldChanged = true;
                }
                continue;
            }
            bool ok = false;
            nmcli(QStringList{QStringLiteral("connection"), QStringLiteral("modify"), uuid}
                      + NetShared::dnsModifyArgs(plan.target, {}, NetShared::ipv4TakesDns(method4), NetShared::ipv6TakesDns(method6)),
                  &ok);
            if (ok) {
                keepNote(uuid, plan.note);
                heldChanged = true;
                m_reapply.insert(uuid);
            }
        }
        for (auto it = m_held.begin(); it != m_held.end();) {
            if (all.contains(it.key())) {
                ++it;
            } else {
                it = m_held.erase(it);
                heldChanged = true;
            }
        }
        if (heldChanged) {
            writeHeld();
        }
        if (mend) {
            writeFile(mendedFile, QString());
        }
        m_dnsChoice = choice;
        m_dnsSeen = uuids;
        reapplyJoined();
    }

    // A connection being joined right now started with the network's
    // servers, or the ones it had; once it is up it takes the new ones in
    // place.
    void reapplyJoined()
    {
        for (const Active &a : std::as_const(m_active)) {
            if (m_reapply.contains(a.uuid) && a.state == QLatin1String("activated") && !a.device.isEmpty()) {
                m_reapply.remove(a.uuid);
                nmcli({QStringLiteral("device"), QStringLiteral("reapply"), a.device});
            }
        }
        for (auto it = m_reapply.begin(); it != m_reapply.end();) {
            bool joining = false;
            for (const Active &a : std::as_const(m_active)) {
                joining = joining || a.uuid == *it;
            }
            it = joining ? std::next(it) : m_reapply.erase(it);
        }
    }

    void stampVpns(const QHash<QString, QPair<QString, QString>> &all)
    {
        bool dirty = false;
        for (auto it = all.cbegin(); it != all.cend(); ++it) {
            const QString &uuid = it.key();
            if (it.value().first != QLatin1String("vpn") || m_vpnSeen.contains(uuid)) {
                continue;
            }
            const qint64 now = QDateTime::currentMSecsSinceEpoch();
            if (!m_vpnFound.contains(uuid)) {
                m_vpnFound.insert(uuid, now);
                QTimer::singleShot(settleMs + 200, this, &NetworkService::schedule);
            }
            // Not a VPN app's own, which it makes up as it connects.
            if (now - m_vpnFound.value(uuid) < settleMs || connectionFlags(it.value().second) != 0) {
                continue;
            }
            const NetShared::Profile p = NetShared::profile(it.value().second);
            if (p.isEmpty()) {
                continue;
            }
            m_vpnSeen.insert(uuid);
            dirty = true;
            QStringList change;
            if (NetShared::startsItself(p)) {
                change << QStringLiteral("connection.autoconnect") << QStringLiteral("no");
            }
            const QStringList keep = NetShared::forgottenPasswords(p);
            if (!keep.isEmpty()) {
                change << QStringLiteral("+vpn.data") << keep.join(QLatin1String("=0,")) + QLatin1String("=0");
            }
            if (!change.isEmpty()) {
                nmcli(QStringList{QStringLiteral("connection"), QStringLiteral("modify"), uuid} + change);
            }
        }
        if (dirty) {
            QStringList lines(m_vpnSeen.cbegin(), m_vpnSeen.cend());
            lines.sort();
            writeFile(vpnSeenFile, lines.join(QLatin1Char('\n')) + QLatin1Char('\n'));
        }
    }

    // Once for every network joined, so a VPN someone switches off stays
    // off until this computer goes online again.
    void startVpns(const QHash<QString, QPair<QString, QString>> &all)
    {
        QSet<QString> joined;
        for (const Active &a : std::as_const(m_active)) {
            if (a.saved && !a.shared && joinsNetwork(a.type) && a.state == QLatin1String("activated")) {
                joined.insert(a.uuid + QLatin1Char(' ') + a.path);
            }
        }
        if (joined == m_joined) {
            return;
        }
        const bool more = !(joined - m_joined).isEmpty();
        m_joined = joined;
        writeFile(joinedFile, QStringList(joined.cbegin(), joined.cend()).join(QLatin1Char('\n')));
        if (!more) {
            return;
        }
        m_retries.clear();
        for (auto it = all.cbegin(); it != all.cend(); ++it) {
            startVpn(it.key(), it.value());
        }
    }

    void startVpn(const QString &uuid, const QPair<QString, QString> &profile)
    {
        const bool up = std::any_of(m_active.cbegin(), m_active.cend(), [&](const Active &a) { return a.uuid == uuid; });
        if (up || profile.first != QLatin1String("vpn") || !m_vpnSeen.contains(uuid)
            || !NetShared::startsItself(NetShared::profile(profile.second))) {
            return;
        }
        nmcli({QStringLiteral("--wait"), QStringLiteral("0"), QStringLiteral("connection"), QStringLiteral("up"), QStringLiteral("uuid"), uuid});
    }

    void killSwitch(const QHash<QString, QPair<QString, QString>> &all)
    {
        const bool enabled = QFile::exists(killSwitchFile);
        const bool mullvad = QFile::exists(QStringLiteral("/sys/class/net/wg0-mullvad")) || QFile::exists(QStringLiteral("/sys/class/net/wg-mullvad"));

        QHash<QString, Active> up;
        for (const Active &a : std::as_const(m_active)) {
            if (isVpn(a.type) && a.saved && a.state == QLatin1String("activated")) {
                up.insert(a.uuid, a);
            }
        }
        QSet<QString> present;
        for (const Active &a : std::as_const(m_active)) {
            present.insert(a.uuid);
        }

        if (!enabled) {
            m_armed.clear();
            m_userOff.clear();
        } else {
            for (const Active &a : std::as_const(up)) {
                // Its servers are looked up while it is connected, through
                // it, and kept for reconnecting after a drop.
                if (!m_armed.contains(a.uuid) || !m_wasUp.contains(a.uuid)) {
                    m_armed.insert(a.uuid, Armed{a.type, resolveServers(all.value(a.uuid).second)});
                }
            }
            for (auto it = m_armed.begin(); it != m_armed.end();) {
                const QString uuid = it.key();
                const bool keep = up.contains(uuid)
                    || (all.contains(uuid) && it->type != QLatin1String("wireguard") && !m_userOff.contains(uuid));
                if (!keep) {
                    m_userOff.remove(uuid);
                }
                it = keep ? std::next(it) : m_armed.erase(it);
            }
        }
        for (auto it = m_userOff.begin(); it != m_userOff.end();) {
            it = present.contains(*it) || m_armed.contains(*it) ? std::next(it) : m_userOff.erase(it);
        }
        m_wasUp = QSet<QString>(up.keyBegin(), up.keyEnd());

        QStringList blocked;
        for (auto it = m_armed.cbegin(); it != m_armed.cend(); ++it) {
            if (!up.contains(it.key())) {
                blocked.append(it.key());
            }
        }

        QString state = QStringLiteral("off");
        if (enabled) {
            state = mullvad ? QStringLiteral("mullvad") : m_armed.isEmpty() ? QStringLiteral("ready") : blocked.isEmpty() ? QStringLiteral("protecting") : QStringLiteral("blocking");
        }
        applyRules(enabled && !mullvad && !m_armed.isEmpty() ? ruleset(up) : QString());

        QString armed;
        for (auto it = m_armed.cbegin(); it != m_armed.cend(); ++it) {
            armed += it.key() + QLatin1Char(' ') + it->type + QLatin1Char(' ') + it->addresses.join(QLatin1Char(',')) + QLatin1Char('\n');
        }
        const QString report = QStringLiteral("state=%1\nblocked=%2\n").arg(state, blocked.join(QLatin1Char(',')));
        if (armed != m_armedText || report != m_report) {
            writeFile(armedFile, armed);
            writeFile(stateFile, report);
            m_armedText = armed;
            m_report = report;
        }
    }

    static QString appId(const QString &pid)
    {
        // Flatpak runs each app in app-flatpak-<id>-<n>.scope, and the
        // desktop starts others in app-<desktop id>-<random>.scope or
        // app-<desktop id>@<instance>.service.
        static const QRegularExpression flatpak(QStringLiteral("app-flatpak-([A-Za-z0-9._-]+?)-[0-9]+\\.scope"));
        static const QRegularExpression desktop(QStringLiteral("/app-([A-Za-z0-9._-]+?)(?:@[^/]*)?(?:-[0-9a-f]{6,})?\\.(?:scope|service)$"));
        QFile file(QStringLiteral("/proc/%1/cgroup").arg(pid));
        if (!file.open(QIODevice::ReadOnly)) {
            return {};
        }
        const QString cgroup = QString::fromUtf8(file.readAll()).trimmed();
        QRegularExpressionMatch m = flatpak.match(cgroup);
        if (m.hasMatch()) {
            return m.captured(1);
        }
        m = desktop.match(cgroup);
        return m.hasMatch() ? m.captured(1) : QString();
    }

    // Loads the firewall again when the networks it allows things from have
    // changed, or a rule's time is up.
    void firewall()
    {
        if (!QFile::exists(firewallHelper)) {
            return;
        }
        QStringList parts;
        for (const Active &a : std::as_const(m_active)) {
            if (a.state != QLatin1String("activated") || a.device.isEmpty() || isVpn(a.type)) {
                continue;
            }
            QString part = a.uuid + QLatin1Char('@') + a.device;
            for (const QNetworkAddressEntry &e : QNetworkInterface::interfaceFromName(a.device).addressEntries()) {
                part += QLatin1Char(' ') + e.ip().toString() + QLatin1Char('/') + QString::number(e.prefixLength());
            }
            parts.append(part);
        }
        // Linked devices come in over the person's own VPN, and whether a
        // tunnel is one shows in where it leads (settings-firewall).
        for (const QNetworkInterface &tunnel : QNetworkInterface::allInterfaces()) {
            const QString name = tunnel.name();
            if (!(tunnel.flags() & QNetworkInterface::IsUp)
                || (!name.startsWith(QLatin1String("tailscale"))
                    && !readLines(QStringLiteral("/sys/class/net/%1/uevent").arg(name)).contains(QLatin1String("DEVTYPE=wireguard")))) {
                continue;
            }
            QString part = name;
            for (const QString &family : {QStringLiteral("-4"), QStringLiteral("-6")}) {
                part += QLatin1Char(' ') + run(QStringLiteral("/usr/sbin/ip"), {family, QStringLiteral("route"), QStringLiteral("show"), QStringLiteral("table"), QStringLiteral("all"), QStringLiteral("dev"), name});
            }
            parts.append(part.simplified());
        }
        parts.sort();
        const QString signature = parts.join(QLatin1Char('\n'));

        const qint64 now = QDateTime::currentSecsSinceEpoch();
        qint64 expiry = nextExpiry();
        if (signature != m_firewallSignature || (expiry > 0 && expiry <= now)) {
            bool ok = false;
            run(firewallHelper, {QStringLiteral("apply")}, &ok);
            if (ok) {
                m_firewallSignature = signature;
            }
            expiry = nextExpiry();
        }
        if (expiry > now) {
            m_expiry.start(int(qMin<qint64>(expiry - now, 3600)) * 1000 + 500);
        } else {
            m_expiry.stop();
        }
    }

    static qint64 nextExpiry()
    {
        QFile state(firewallState);
        if (!state.open(QIODevice::ReadOnly)) {
            return 0;
        }
        return QJsonDocument::fromJson(state.readAll()).object().value(QStringLiteral("next_expiry")).toInteger();
    }

    QStringList resolveServers(const QString &path)
    {
        QStringList addresses;
        for (const QString &host : NetShared::vpnServers(NetShared::profile(path))) {
            const QHostAddress literal(host);
            if (!literal.isNull()) {
                addresses.append(literal.toString());
                continue;
            }
            for (const QHostAddress &address : QHostInfo::fromName(host).addresses()) {
                addresses.append(address.toString());
            }
        }
        addresses.removeDuplicates();
        return addresses;
    }

    QString ruleset(const QHash<QString, Active> &up) const
    {
        QStringList interfaces{QStringLiteral("wildos-win*")};
        QStringList v4;
        QStringList v6;
        for (auto it = m_armed.cbegin(); it != m_armed.cend(); ++it) {
            if (it->type == QLatin1String("wireguard")) {
                if (up.contains(it.key()) && !up.value(it.key()).device.isEmpty()) {
                    interfaces.append(up.value(it.key()).device);
                }
            } else {
                // NetworkManager's VPN plugins bring up tun or tap devices.
                interfaces << QStringLiteral("tun*") << QStringLiteral("tap*");
            }
            for (const QString &address : it->addresses) {
                (QHostAddress(address).protocol() == QAbstractSocket::IPv6Protocol ? v6 : v4).append(address);
            }
        }
        interfaces.removeDuplicates();

        QString out = QStringLiteral("        oifname \"lo\" accept\n");
        for (const QString &name : std::as_const(interfaces)) {
            out += QStringLiteral("        oifname \"%1\" accept\n").arg(name);
        }
        if (!v4.isEmpty()) {
            out += QStringLiteral("        ip daddr { %1 } accept\n").arg(v4.join(QStringLiteral(", ")));
        }
        if (!v6.isEmpty()) {
            out += QStringLiteral("        ip6 daddr { %1 } accept\n").arg(v6.join(QStringLiteral(", ")));
        }
        out += QStringLiteral("        udp dport 53 reject\n        tcp dport 53 reject\n");
        if (const passwd *resolved = getpwnam("systemd-resolve")) {
            out += QStringLiteral("        meta skuid %1 tcp dport 853 accept\n").arg(resolved->pw_uid);
        }
        out += QStringLiteral(
                   "        udp sport 68 udp dport 67 accept\n"
                   "        udp sport 546 udp dport 547 accept\n"
                   "        icmpv6 type { nd-router-solicit, nd-neighbor-solicit, nd-neighbor-advert, mld2-listener-report } accept\n"
                   "        ip daddr { %1 } accept\n"
                   "        ip6 daddr { %2 } accept\n"
                   "        reject\n")
                   .arg(localV4.join(QStringLiteral(", ")), localV6.join(QStringLiteral(", ")));

        // Windows mode's virtual PC and the devices on this computer's
        // hotspot reach the internet through this one, so they are held to
        // the same rule.
        QStringList guests{QStringLiteral("wildos-win*")};
        if (!m_sharing.isEmpty()) {
            guests.append(m_sharing);
        }
        for (const Active &a : m_active) {
            if (a.shared && !a.device.isEmpty()) {
                guests.append(a.device);
            }
        }
        guests.removeDuplicates();
        QString forward;
        for (const QString &guest : std::as_const(guests)) {
            forward += QStringLiteral("        iifname \"%1\" oifname \"%1\" accept\n").arg(guest);
            for (const QString &name : std::as_const(interfaces)) {
                if (!name.startsWith(QLatin1String("wildos-win"))) {
                    forward += QStringLiteral("        iifname \"%1\" oifname \"%2\" accept\n").arg(guest, name);
                }
            }
            forward += QStringLiteral("        iifname \"%1\" ip daddr { %2 } accept\n        iifname \"%1\" reject\n")
                           .arg(guest, localV4.join(QStringLiteral(", ")));
        }

        return QStringLiteral(
                   "table inet %1\n"
                   "delete table inet %1\n"
                   "table inet %1 {\n"
                   "    chain output {\n"
                   "        type filter hook output priority filter; policy accept;\n"
                   "%2"
                   "    }\n"
                   "    chain forward {\n"
                   "        type filter hook forward priority filter; policy accept;\n"
                   "%3"
                   "    }\n"
                   "}\n")
            .arg(table, out, forward);
    }

    void applyRules(const QString &rules)
    {
        if (rules == m_rules && m_rulesKnown) {
            return;
        }
        bool ok = false;
        if (rules.isEmpty()) {
            // Nothing to remove is fine; the table may never have existed.
            QProcess::execute(QStringLiteral("nft"), {QStringLiteral("delete"), QStringLiteral("table"), QStringLiteral("inet"), table});
            ok = true;
        } else {
            run(QStringLiteral("nft"), {QStringLiteral("-f"), QStringLiteral("-")}, &ok, rules.toUtf8());
        }
        m_rulesKnown = ok;
        m_rules = rules;
    }

    QTimer m_timer;
    QTimer m_poll;
    QTimer m_expiry;
    BlockedLog m_blocked;
    QString m_firewallSignature;
    QFileSystemWatcher m_files;
    QList<Active> m_active;
    QHash<QString, QString> m_pathToUuid;
    // By D-Bus path, for the connections that are up.
    QHash<QString, bool> m_shared;
    QString m_sharing;
    QSet<QString> m_mullvadChecked;
    QSet<QString> m_defaulted;
    QSet<QString> m_addressed;
    QString m_addressMode = QStringLiteral("one");
    QSet<QString> m_reapply;
    // Profiles Encrypted DNS's strict or off choice changed: uuid to what
    // they had, "default" or "automatic".
    QHash<QString, QString> m_held;
    QString m_dnsChoice;
    SignInPage *m_signIn = nullptr;
    QSet<QString> m_dnsSeen;
    QHash<QString, Armed> m_armed;
    QSet<QString> m_userOff;
    QSet<QString> m_wasUp;
    QSet<QString> m_vpnSeen;
    QHash<QString, qint64> m_vpnFound;
    // The networks this computer is on, "uuid path" for each connect.
    QSet<QString> m_joined;
    QHash<QString, int> m_retries;
    // When a VPN server last refused a password.
    qint64 m_turnedAway = 0;
    QString m_rules;
    QString m_armedText;
    QString m_report;
    bool m_rulesKnown = false;
};

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("wildos-network"));
    NetworkService service;
    NoAddress noAddress;
    SignInPage signInPage;
    service.signIn(&signInPage);
    DnsRoad dnsRoad;
    QObject::connect(&signInPage, &SignInPage::dnsChanged, &dnsRoad, &DnsRoad::look);
    Hotspot hotspot;
    QObject::connect(&hotspot, &Hotspot::aboutToShare, &service, &NetworkService::sharing);
    return app.exec();
}

#include "main.moc"
