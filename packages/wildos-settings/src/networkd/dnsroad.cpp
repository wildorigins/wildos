#include "dnsroad.h"
#include "netshared.h"

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusObjectPath>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusReply>
#include <QDBusVariant>
#include <QFile>
#include <QProcess>
#include <QSslSocket>

#include <array>

namespace
{
const QString managerPath = QStringLiteral("/org/freedesktop/NetworkManager");
const QString managerInterface = QStringLiteral("org.freedesktop.NetworkManager");
// Where wildos-dns listens (wildos-dns@.service).
const QString here = QStringLiteral("127.0.0.55");
constexpr int directTimeout = 4000;
// A network can take a moment to start passing anything on, and the
// internet can be away for hours.
constexpr std::array retries{2000, 4000, 8000, 15000, 30000};
constexpr int later = 60000;
// How often a network on the web's port gets another go at the real one.
constexpr int backAfter = 10 * 60 * 1000;
// How often the usual road is looked at while it is open, as a provider can
// go away in the middle of the day.
constexpr int lookAfter = 60 * 1000;
// Lookups that hang say so sooner. Asking systemd-resolved how many are
// under way costs nothing on the network, and a healthy one is over in far
// less than the time between two looks. Lookups that are refused are over at
// once instead, and leave nothing in its cache.
constexpr int listenEvery = 3000;
constexpr int hangingFor = 2;
// A slow line has lookups under way all the time and nothing wrong with it.
constexpr int lookAtMost = 15 * 1000;

QVariant nmValue(const QString &path, const QString &interface, const QString &name)
{
    QDBusMessage call = QDBusMessage::createMethodCall(NetShared::nmService, path, QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("Get"));
    call << interface << name;
    const QDBusReply<QVariant> reply = QDBusConnection::systemBus().call(call, QDBus::Block, 3000);
    return reply.isValid() ? reply.value() : QVariant();
}

QString run(const QString &program, const QStringList &args)
{
    QProcess process;
    process.start(program, args);
    if (!process.waitForFinished(10000)) {
        process.kill();
        process.waitForFinished(1000);
        return {};
    }
    return process.exitCode() == 0 ? QString::fromUtf8(process.readAllStandardOutput()) : QString();
}

NetShared::Profile networkProfile(const QString &active)
{
    return NetShared::profile(nmValue(active, managerInterface + QStringLiteral(".Connection.Active"), QStringLiteral("Connection")).value<QDBusObjectPath>().path());
}

QString choice(const NetShared::Profile &p)
{
    return NetShared::dnsChoice(NetShared::profileDnsAddresses(p), p.value(QStringLiteral("ipv4")).value(QStringLiteral("ignore-auto-dns")).toBool());
}

QString unit(const QString &provider)
{
    return QStringLiteral("wildos-dns@%1.service").arg(provider);
}

bool running(const QString &provider)
{
    return run(QStringLiteral("systemctl"), {QStringLiteral("is-active"), unit(provider)}).trimmed() == QLatin1String("active");
}

// What systemd-resolved really asks on this device. What was asked of it
// earlier proves nothing: this service may have started again since.
bool asksHere(const QString &device)
{
    return run(QStringLiteral("resolvectl"), {QStringLiteral("dns"), device}).contains(here);
}
}

DnsRoad::DnsRoad(QObject *parent)
    : QObject(parent)
{
    m_soon.setSingleShot(true);
    m_soon.setInterval(500);
    connect(&m_soon, &QTimer::timeout, this, &DnsRoad::look);
    m_again.setSingleShot(true);
    connect(&m_again, &QTimer::timeout, this, &DnsRoad::tryDirect);
    m_listen.setInterval(listenEvery);
    connect(&m_listen, &QTimer::timeout, this, &DnsRoad::listen);
    QDBusConnection::systemBus().connect(NetShared::nmService, managerPath, QStringLiteral("org.freedesktop.DBus.Properties"),
                                         QStringLiteral("PropertiesChanged"), this, SLOT(managerChanged(QString, QVariantMap, QStringList)));
    // A network given other servers while it is up. They are passed on a
    // moment after the profile changes.
    m_changed.setSingleShot(true);
    m_changed.setInterval(2000);
    connect(&m_changed, &QTimer::timeout, this, [this] {
        if (m_provider.isEmpty() || choice(networkProfile(m_network)) != m_provider) {
            look();
        }
    });
    QDBusConnection::systemBus().connect(NetShared::nmService, QString(), QStringLiteral("org.freedesktop.NetworkManager.Settings.Connection"),
                                         QStringLiteral("Updated"), &m_changed, SLOT(start()));
    m_soon.start();
}

void DnsRoad::managerChanged(const QString &interface, const QVariantMap &changed, const QStringList &)
{
    if (interface == managerInterface && changed.contains(QStringLiteral("PrimaryConnection"))) {
        m_soon.start();
    }
}

void DnsRoad::look()
{
    ++m_round;
    m_again.stop();
    m_listen.stop();
    giveBack();
    m_tries = 0;
    m_provider.clear();
    const QString active = nmValue(managerPath, managerInterface, QStringLiteral("PrimaryConnection")).value<QDBusObjectPath>().path();
    if (active.size() < 2) {
        return;
    }
    const QString activeInterface = managerInterface + QStringLiteral(".Connection.Active");
    const auto devices = NetShared::unpack<QList<QDBusObjectPath>>(nmValue(active, activeInterface, QStringLiteral("Devices")));
    const NetShared::Profile p = networkProfile(active);
    m_uuid = p.value(QStringLiteral("connection")).value(QStringLiteral("uuid")).toString();
    if (devices.isEmpty() || p.isEmpty()) {
        return;
    }
    // Only for a provider's servers. Those somebody typed in are asked the
    // way they were typed in.
    const QString chosen = choice(p);
    const NetShared::DnsProvider *provider = NetShared::provider(chosen);
    if (!provider) {
        return;
    }
    m_network = active;
    m_device = nmValue(devices.constFirst().path(), managerInterface + QStringLiteral(".Device"), QStringLiteral("Interface")).toString();
    m_provider = chosen;
    const QString first = QString::fromLatin1(provider->ipv4).section(QLatin1Char(','), 0, 0);
    m_server = NetShared::serverAddress(first);
    m_serverName = first.section(QLatin1Char('#'), 1);
    // With their names, which their certificates are checked against.
    m_servers.clear();
    const QStringList addresses = NetShared::profileDnsAddresses(p);
    for (const char *family : {provider->ipv4, provider->ipv6}) {
        for (const QString &server : QString::fromLatin1(family).split(QLatin1Char(','))) {
            if (addresses.contains(NetShared::serverAddress(server))) {
                m_servers.append(server);
            }
        }
    }
    // Left behind by this service before it was started again.
    if (asksHere(m_device)) {
        for (const auto &known : NetShared::dnsProviders) {
            if (const QString one = QString::fromLatin1(known.id); running(one)) {
                m_web = one;
            }
        }
        if (m_web.isEmpty()) {
            putBack();
        }
    }
    tryDirect();
}

void DnsRoad::listen()
{
    QDBusMessage call = QDBusMessage::createMethodCall(QStringLiteral("org.freedesktop.resolve1"), QStringLiteral("/org/freedesktop/resolve1"),
                                                       QStringLiteral("org.freedesktop.DBus.Properties"), QStringLiteral("GetAll"));
    call << QStringLiteral("org.freedesktop.resolve1.Manager");
    auto watcher = new QDBusPendingCallWatcher(QDBusConnection::systemBus().asyncCall(call, listenEvery), this);
    connect(watcher, &QDBusPendingCallWatcher::finished, this, [this, watcher] {
        watcher->deleteLater();
        const QDBusPendingReply<QVariantMap> reply = *watcher;
        if (!m_listen.isActive() || reply.isError()) {
            return;
        }
        quint64 now = 0;
        quint64 ever = 0;
        const QDBusArgument counts = reply.value().value(QStringLiteral("TransactionStatistics")).value<QDBusArgument>();
        counts.beginStructure();
        counts >> now >> ever;
        counts.endStructure();
        quint64 cached = 0;
        const QDBusArgument cache = reply.value().value(QStringLiteral("CacheStatistics")).value<QDBusArgument>();
        cache.beginStructure();
        cache >> cached;
        cache.endStructure();
        m_hanging = now > 0 ? m_hanging + 1 : 0;
        // Some answers aren't kept either, which costs one look too many.
        m_refused = m_refused || (m_asked > 0 && ever > m_asked && now == 0 && cached <= m_cached);
        m_asked = ever;
        m_cached = cached;
        if ((m_hanging >= hangingFor || m_refused) && m_looked.elapsed() >= lookAtMost) {
            m_again.stop();
            tryDirect();
        }
    });
}

void DnsRoad::tryDirect()
{
    m_listen.stop();
    m_hanging = 0;
    m_refused = false;
    m_asked = 0;
    m_looked.start();
    if (m_provider.isEmpty() || m_device.isEmpty()) {
        return;
    }
    // Other servers may have been picked for this network since.
    if (choice(networkProfile(m_network)) != m_provider) {
        look();
        return;
    }
    const int round = m_round;
    // As far as a checked certificate: some networks pick up on this port and
    // then break the encryption, and nothing would ever be looked up.
    auto socket = new QSslSocket(this);
    auto done = [this, socket, round](bool ok) {
        socket->disconnect(this);
        socket->abort();
        socket->deleteLater();
        if (round != m_round) {
            return;
        }
        if (ok) {
            giveBack();
            m_tries = 0;
            m_again.start(lookAfter);
            m_listen.start();
        } else {
            tryWeb(m_provider);
        }
    };
    // And as far as an answer: Quad9 opens the connection in places where it
    // then refuses every lookup (#983). The question is for the root servers'
    // names, with its length in front as RFC 7858 wants it.
    connect(socket, &QSslSocket::encrypted, this, [socket] {
        socket->write(QByteArray::fromHex("0011000001000001000000000000" "0000020001"));
    });
    connect(socket, &QSslSocket::readyRead, this, [socket, done] {
        // Two bytes of length, two of the question's number, then the flags,
        // whose last four bits are 0 when the lookup worked.
        const QByteArray said = socket->peek(6);
        if (said.size() == 6) {
            done((uchar(said[4]) & 0x80) && (uchar(said[5]) & 0x0f) == 0);
        }
    });
    connect(socket, &QSslSocket::errorOccurred, this, [done] { done(false); });
    QTimer::singleShot(directTimeout, socket, [done] { done(false); });
    socket->connectToHostEncrypted(m_server, 853, m_serverName);
}

// Asks for a name every resolver knows, over HTTPS with the certificate
// checked, so a sign-in page or a filter in between doesn't count.
void DnsRoad::tryWeb(const QString &provider)
{
    const NetShared::DnsProvider *asked = NetShared::provider(provider);
    if (!asked) {
        failed();
        return;
    }
    const int round = m_round;
    auto process = new QProcess(this);
    process->setStandardErrorFile(QProcess::nullDevice());
    connect(process, &QProcess::finished, this, [this, process, round, provider](int code) {
        process->deleteLater();
        if (round != m_round) {
            return;
        }
        if (code == 0) {
            if (takeWeb(provider)) {
                m_again.start(backAfter);
                m_listen.start();
            } else {
                failed();
            }
        } else if (provider == m_provider && !backup().isEmpty()) {
            tryWeb(backup());
        } else {
            failed();
        }
    });
    // The root servers' names, as RFC 8484 writes a question in an address.
    process->start(QStringLiteral("curl"),
                   {QStringLiteral("-q"), QStringLiteral("--silent"), QStringLiteral("--fail"), QStringLiteral("--noproxy"), QStringLiteral("*"),
                    QStringLiteral("--max-time"), QStringLiteral("8"), QStringLiteral("--output"), QStringLiteral("/dev/null"), QStringLiteral("--header"),
                    QStringLiteral("Accept: application/dns-message"),
                    QStringLiteral("https://%1/dns-query?dns=AAABAAABAAAAAAAAAAACAAE").arg(NetShared::serverAddress(QString::fromLatin1(asked->ipv4).section(QLatin1Char(','), 0, 0)))});
}

// Nobody answers, so the internet itself is away or a sign-in page is in
// front of it.
void DnsRoad::failed()
{
    m_again.start(m_tries < int(retries.size()) ? retries[m_tries] : later);
    ++m_tries;
}

QString DnsRoad::backup() const
{
    if (m_provider != QLatin1String("quad9") || m_uuid.isEmpty()) {
        return {};
    }
    // What wildos-network notes about each network (NetShared::DnsPlan): only
    // "default" is a provider nobody picked.
    QFile file(QStringLiteral("/var/lib/wildos/network-dns-held"));
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }
    const QStringList lines = QString::fromUtf8(file.readAll()).split(QLatin1Char('\n'));
    for (const QString &line : lines) {
        if (line.section(QLatin1Char(' '), 0, 0) == m_uuid) {
            return line.section(QLatin1Char(' '), 1).startsWith(QLatin1String("default")) ? QStringLiteral("cloudflare") : QString();
        }
    }
    return {};
}

bool DnsRoad::takeWeb(const QString &provider)
{
    if (m_web == provider && running(provider) && asksHere(m_device)) {
        return true;
    }
    // Both would listen in the same place.
    if (!m_web.isEmpty() && m_web != provider) {
        run(QStringLiteral("systemctl"), {QStringLiteral("stop"), unit(m_web)});
    }
    run(QStringLiteral("systemctl"), {QStringLiteral("start"), unit(provider)});
    const bool changed = m_web != provider;
    m_web = provider;
    if (!running(provider)) {
        qWarning("wildos-dns did not start");
        // Nothing listens there, so nothing may ask there.
        if (asksHere(m_device)) {
            putBack();
        }
        m_web.clear();
        return false;
    }
    run(QStringLiteral("resolvectl"), {QStringLiteral("dns"), m_device, here});
    run(QStringLiteral("resolvectl"), {QStringLiteral("dnsovertls"), m_device, QStringLiteral("no")});
    if (!changed) {
        qInfo("Encrypted DNS over HTTPS had stopped, so it was started again");
    } else if (provider == m_provider) {
        qInfo("This network blocks encrypted DNS on its own port, so it goes over HTTPS");
    } else {
        qInfo("%s does not answer, so %s does, encrypted, until it is back", qPrintable(m_provider), qPrintable(provider));
    }
    return true;
}

// The network's own servers again. NetworkManager's reapply says it worked
// but passes nothing on when its own settings haven't changed, and they
// haven't, so systemd-resolved is told directly.
void DnsRoad::putBack()
{
    run(QStringLiteral("resolvectl"), QStringList{QStringLiteral("dnsovertls"), m_device, QStringLiteral("yes")});
    run(QStringLiteral("resolvectl"), QStringList{QStringLiteral("dns"), m_device} + m_servers);
}

void DnsRoad::giveBack()
{
    if (m_web.isEmpty()) {
        return;
    }
    // On another network by now, NetworkManager has given it servers already.
    if (asksHere(m_device)) {
        putBack();
        if (asksHere(m_device)) {
            qWarning("Could not put encrypted DNS back on its own port yet");
            return;
        }
    }
    run(QStringLiteral("systemctl"), {QStringLiteral("stop"), unit(m_web)});
    m_web.clear();
    qInfo("Encrypted DNS is back on its own port");
}
