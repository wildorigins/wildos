// Checks the protocol pieces a working pairing alone does not prove.
#include "../src/addresses.h"
#include "../src/crypto.h"
#include "../src/dialler.h"
#include "../src/discovery.h"
#include "../src/onetimecode.h"
#include "../src/packet.h"
#include "../src/pairing.h"
#include "../src/service.h"
#include "../src/store.h"
#include "../src/texts.h"
#include "../src/tlssocket.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QJsonArray>
#include <QJsonObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>

#include <functional>

#include <cstdio>
#include <unistd.h>

static int failures = 0;

static void check(bool ok, const char *what)
{
    std::printf("%s %s\n", ok ? "ok  " : "FAIL", what);
    failures += ok ? 0 : 1;
}

static bool waitFor(const std::function<bool()> &condition, int ms)
{
    QElapsedTimer timer;
    timer.start();
    while (!condition() && timer.elapsed() < ms) {
        QEventLoop loop;
        QTimer::singleShot(10, &loop, &QEventLoop::quit);
        loop.exec();
    }
    return condition();
}

// Everything on this PC's network interfaces, faked.
static void checkAddresses()
{
    QJsonArray sent{QStringLiteral("127.0.0.1"), QStringLiteral("::1"), QStringLiteral("169.254.7.7"), QStringLiteral("fe80::1"), QStringLiteral("0.0.0.0"),
                    QStringLiteral("224.0.0.1"), QStringLiteral("pc.example"), 7, QStringLiteral("192.168.1.5"), QStringLiteral("192.168.1.5")};
    check(Addresses::accepted(sent) == QStringList{QStringLiteral("192.168.1.5")}, "of a device's addresses only ones it can be dialled at count, once");
    for (int i = 1; i < 60; ++i) {
        sent.append(QStringLiteral("100.64.0.%1").arg(i));
    }
    const QStringList taken = Addresses::accepted(sent);
    check(taken.size() == 16 && taken.first() == QLatin1String("192.168.1.5") && taken.last() == QLatin1String("100.64.0.15"),
          "and no more than the first 16");

    QTemporaryDir sysfs;
    const QDir net(sysfs.path());
    const auto make = [&](const QString &name, const QString &file, const QByteArray &text) {
        net.mkpath(name);
        QFile out(net.filePath(name + QLatin1Char('/') + file));
        out.open(QIODevice::WriteOnly);
        out.write(text);
    };
    make(QStringLiteral("work"), QStringLiteral("uevent"), "DEVTYPE=wireguard\nINTERFACE=work\n");
    make(QStringLiteral("corp"), QStringLiteral("tun_flags"), "0x1001\n");
    make(QStringLiteral("vm7"), QStringLiteral("tun_flags"), "0x1002\n");
    make(QStringLiteral("enp5s0"), QStringLiteral("uevent"), "INTERFACE=enp5s0\n");
    const auto vpn = [&](const char *name) {
        return Addresses::isVpn(QString::fromLatin1(name), sysfs.path());
    };
    check(vpn("tailscale0") && vpn("wg0") && vpn("tun0") && vpn("work") && vpn("corp"), "a tunnel is known by its name or its kind");
    check(!vpn("enp5s0") && !vpn("vm7") && !vpn("wlan0"), "a network card is no tunnel, nor a virtual machine's");
    bool inside = true;
    for (const char *name : {"docker0", "br-0123", "veth1", "virbr0", "vnet3", "podman1", "lxcbr0", "waydroid0"}) {
        inside = inside && Addresses::isInside(QString::fromLatin1(name), sysfs.path());
    }
    check(inside && !Addresses::isInside(QStringLiteral("enp5s0"), sysfs.path()), "containers and virtual machines are left out");
    bool usable = Addresses::own().size() <= 16;
    for (const QString &address : Addresses::own()) {
        usable = usable && !QHostAddress(address).isLoopback() && !QHostAddress(address).isLinkLocal();
    }
    check(usable, "nor are loopback and link-local in this PC's own list");
}

static DeviceRecord recordOf(const Store &store, const QString &type)
{
    DeviceRecord record;
    record.id = store.deviceId();
    record.name = record.id.left(6);
    record.type = type;
    record.identityKey = store.identityPublic();
    record.pairSecret = QByteArray(32, 's');
    return record;
}

static void checkStore()
{
    QTemporaryDir folder;
    QTemporaryDir otherFolder;
    Store other(otherFolder.path(), false);
    other.load();
    {
        Store store(folder.path(), false);
        store.load();
        store.add(recordOf(other, QStringLiteral("desktop")));
        store.setAddresses(other.deviceId(), {QStringLiteral("192.168.1.5"), QStringLiteral("100.64.0.9")});
        store.setGanger(other.deviceId(), true);
    }
    Store again(folder.path(), false);
    again.load();
    const DeviceRecord *record = again.device(other.deviceId());
    check(record && record->addresses.size() == 2 && record->ganger, "a device's addresses and Ganger are kept between runs");
    check(record && record->enabled.value(QStringLiteral("ganger")) && Store::defaultEnabled(QStringLiteral("ganger"), QStringLiteral("phone")),
          "Ganger starts on, on a PC, for a PC and for a phone");
    QTemporaryDir phoneFolder;
    Store phone(phoneFolder.path(), false);
    phone.setPhone(true);
    phone.load();
    phone.add(recordOf(other, QStringLiteral("desktop")));
    check(!phone.device(other.deviceId())->enabled.value(QStringLiteral("ganger")), "and off on a phone, until it is switched on there");
}

// One port on several loopback addresses stands in for one PC's several
// addresses.
static void checkDialling()
{
    QTemporaryDir folders[3];
    Store a(folders[0].path(), false);
    Store b(folders[1].path(), false);
    Store stranger(folders[2].path(), false);
    a.load();
    b.load();
    stranger.load();
    b.add(recordOf(a, QStringLiteral("desktop")));

    // Takes the call and never says a word, as slow as an address gets.
    QTcpServer dead;
    dead.listen(QHostAddress(QStringLiteral("127.0.0.2")), 0);
    const quint16 port = dead.serverPort();
    Service there(&b, QStringLiteral("desktop"), port);
    there.setListenAddress(QHostAddress(QStringLiteral("127.0.0.3")));
    there.start(false);

    QTcpServer imposter;
    imposter.listen(QHostAddress(QStringLiteral("127.0.0.4")), port);
    int called = 0;
    int learned = 0;
    QObject::connect(&imposter, &QTcpServer::newConnection, &imposter, [&] {
        QTcpSocket *raw = imposter.nextPendingConnection();
        auto *socket = new TlsSocket(&stranger, QStringLiteral("stranger"), &imposter);
        const int fd = ::dup(int(raw->socketDescriptor()));
        raw->deleteLater();
        socket->setSocketDescriptor(fd);
        ++called;
        QObject::connect(socket, &TlsSocket::encrypted, &imposter, [&] {
            ++learned;
        });
        socket->startServer();
    });

    a.add(recordOf(b, QStringLiteral("desktop")));
    a.setAddress(b.deviceId(), QStringLiteral("127.0.0.2"));
    a.setAddresses(b.deviceId(), {QStringLiteral("127.0.0.4"), QStringLiteral("127.0.0.3")});
    QElapsedTimer timer;
    timer.start();
    Service here(&a, QStringLiteral("desktop"), 0);
    here.setPeerPort(port);
    here.setListenAddress(QHostAddress(QStringLiteral("127.0.0.5")));
    here.start(false);
    const bool met = waitFor([&] {
        return !here.via(b.deviceId()).isEmpty() && !there.via(a.deviceId()).isEmpty();
    }, 5000);
    check(met && a.device(b.deviceId())->address == QLatin1String("127.0.0.3"), "past a dead address and somebody else's, the right one is found");
    std::printf("     in %lld ms\n", timer.elapsed());
    check(met && here.via(b.deviceId()) == QLatin1String("network") && !here.Device(b.deviceId()).value(QStringLiteral("address")).toString().isEmpty(),
          "and is not taken for a VPN");
    check(called == 1 && learned == 0, "whoever has the other address is hung up on before this PC shows its key");

    bool reached = false;
    bool failed = false;
    Dialler only(&a, QStringLiteral("a"), b.identityPublic());
    QObject::connect(&only, &Dialler::reached, &only, [&](TlsSocket *) {
        reached = true;
    });
    QObject::connect(&only, &Dialler::failed, &only, [&] {
        failed = true;
    });
    only.start({QStringLiteral("127.0.0.4")}, port);
    waitFor([&] {
        return failed || reached;
    }, 5000);
    check(failed && !reached && called == 2 && learned == 0, "the wrong key alone is refused");
}

static void checkHalfClose()
{
    QTemporaryDir folders[2];
    Store a(folders[0].path(), false);
    Store b(folders[1].path(), false);
    a.load();
    b.load();
    QTcpServer server;
    server.listen(QHostAddress::LocalHost, 0);
    TlsSocket near(&a, QStringLiteral("a"));
    TlsSocket far(&b, QStringLiteral("b"));
    QByteArray asked;
    const QByteArray answer = Crypto::randomBytes(5 * 1024 * 1024);
    QByteArray got;
    bool gone = false;
    QObject::connect(&server, &QTcpServer::newConnection, &server, [&] {
        QTcpSocket *raw = server.nextPendingConnection();
        far.setSocketDescriptor(::dup(int(raw->socketDescriptor())));
        raw->deleteLater();
        far.startServer();
    });
    QObject::connect(&far, &TlsSocket::readyRead, &far, [&] {
        asked += far.readAll();
    });
    QObject::connect(&far, &TlsSocket::readChannelFinished, &far, [&] {
        far.write(answer);
        far.disconnectFromHost();
    });
    QObject::connect(&near, &TlsSocket::encrypted, &near, [&] {
        near.write("question");
        near.finishWriting();
    });
    QObject::connect(&near, &TlsSocket::readyRead, &near, [&] {
        got += near.readAll();
    });
    QObject::connect(&near, &TlsSocket::disconnected, &near, [&] {
        gone = true;
    });
    near.connectToPeer(QStringLiteral("127.0.0.1"), server.serverPort(), b.identityPublic());
    waitFor([&] {
        return gone;
    }, 10000);
    check(asked == "question" && gone && got == answer, "one side can end its half and still be sent 5 MB");
}

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    Crypto::Key a = Crypto::generateX25519();
    Crypto::Key b = Crypto::generateX25519();
    const QByteArray transcript = Crypto::canonicalJson(QJsonArray{QJsonObject{{QStringLiteral("z"), 1}, {QStringLiteral("a"), 2}}});
    check(transcript == "[{\"a\":2,\"z\":1}]", "canonical JSON sorts keys and drops spaces");

    const QByteArray ab = Pairing::pairSecretFor(Crypto::agree(a.get(), Crypto::publicRaw(b.get())), transcript);
    const QByteArray ba = Pairing::pairSecretFor(Crypto::agree(b.get(), Crypto::publicRaw(a.get())), transcript);
    check(ab.size() == 32 && ab == ba, "both sides derive the same 32-byte pair secret");
    check(Pairing::pairSecretFor(Crypto::agree(a.get(), Crypto::publicRaw(b.get())), transcript + "x") != ab,
          "a different transcript gives a different secret");
    check(Crypto::agree(a.get(), QByteArray(32, '\0')).isEmpty(), "a low-order X25519 point is refused");

    const QString code = Pairing::codeFor(transcript);
    check(code.size() == 7 && code.at(3) == QLatin1Char(' ') && code == Pairing::codeFor(transcript), "the code is stable and shaped 123 456");
    // Worked value for the phone side to match against.
    std::printf("     code for [{\"a\":2,\"z\":1}] is %s\n", qPrintable(code));

    Crypto::Key phone = Crypto::generateEd25519();
    Crypto::Key other = Crypto::generateEd25519();
    const QByteArray request = Crypto::canonicalJson(QJsonObject{{QStringLiteral("reqId"), QStringLiteral("r1")}, {QStringLiteral("nonce"), QStringLiteral("n")}});
    const QByteArray sig = Crypto::sign(phone.get(), request + "approve");
    check(Crypto::verify(Crypto::publicRaw(phone.get()), request + "approve", sig), "a phone's approval verifies");
    check(!Crypto::verify(Crypto::publicRaw(phone.get()), request + "deny", sig), "the signature does not carry over to another decision");
    check(!Crypto::verify(Crypto::publicRaw(other.get()), request + "approve", sig), "another key's signature is refused");
    QByteArray bent = sig;
    bent[5] = char(bent[5] ^ 1);
    check(!Crypto::verify(Crypto::publicRaw(phone.get()), request + "approve", bent), "a tampered signature is refused");

    const QByteArray pem = Crypto::privatePem(phone.get());
    Crypto::Key again = Crypto::fromPrivatePem(pem);
    check(again && Crypto::publicRaw(again.get()) == Crypto::publicRaw(phone.get()), "the identity key survives being saved");
    const QSslCertificate cert = Crypto::certificate(phone.get(), QStringLiteral("Priya's phone"));
    check(Crypto::certificatePublicRaw(cert) == Crypto::publicRaw(phone.get()), "the TLS certificate carries the identity key");
    check(Crypto::deviceId(Crypto::publicRaw(phone.get())).size() == 32, "device ids are 32 hex characters");

    check(!Packet::parse("{\"type\":\"x\"}").valid(), "a packet without a body is refused");
    check(!Packet::parse("not json").valid(), "a line that is not JSON is refused");
    const Packet round = Packet::parse(Packet::make(QStringLiteral("kdeconnect.ping"), {{QStringLiteral("a"), 1}}).serialise());
    check(round.type == QLatin1String("kdeconnect.ping") && round.body.value(QStringLiteral("a")).toInt() == 1, "packets survive a round trip");

    // Which networks nearby queries go to, against a made-up /sys/class/net.
    QTemporaryDir sysfs;
    const QDir net(sysfs.path());
    for (const char *path : {"enp5s0/device", "wlan0/device", "br-0123456789ab/brif/tap9", "tap9", "br-empty/brif", "br0/brif/enp5s0", "br1/brif/bond0",
                             "bond0/lower_enp5s0"}) {
        net.mkpath(QString::fromLatin1(path));
    }
    const auto inside = [&](const char *name) {
        return Discovery::staysInside(QString::fromLatin1(name), sysfs.path());
    };
    check(!inside("enp5s0") && !inside("wlan0"), "network cards are asked");
    check(inside("docker0") && inside("virbr0") && inside("wildos-win0") && inside("br-0123456789ab") && inside("br-empty"),
          "bridges to containers and virtual machines are not");
    check(!inside("br0") && !inside("br1"), "a bridge with a network card or a bond in it is asked");

    const auto codeIn = [](const char *text) {
        return OneTimeCode::find(QString::fromUtf8(text));
    };
    check(codeIn("Your login code is 482913") == QLatin1String("482913"), "the code is found in a text");
    check(codeIn("G-123456 is your Google verification code.") == QLatin1String("123456"), "with a letter in front");
    check(codeIn("Use 123 456 to sign in") == QLatin1String("123456"), "written in two halves, without the gap");
    check(codeIn("482913 is your code for the 2026 sale. Call 08001234567") == QLatin1String("482913"), "not a year or a phone number");
    check(codeIn("Your payment of £1250.00 needs code 7731. Expires 10:45") == QLatin1String("7731"), "not a price");
    check(codeIn("Your one-time code is on its way").isEmpty(), "and nothing when there is no number");

    check(codeIn("Ihr Bestätigungscode lautet 482913") == QLatin1String("482913"), "a code in German");
    check(codeIn("Votre code de vérification : 482913") == QLatin1String("482913"), "in French");
    check(codeIn("Tu código es 4829") == QLatin1String("4829"), "in Spanish");
    check(codeIn("Twój kod to 482913") == QLatin1String("482913"), "in Polish");
    check(codeIn("Ваш код подтверждения: 482913") == QLatin1String("482913"), "in Russian");
    check(codeIn("Ο κωδικός σας είναι 482913") == QLatin1String("482913"), "in Greek");
    check(codeIn("您的验证码是482913，5分钟内有效") == QLatin1String("482913"), "in Chinese, with no spaces");
    check(codeIn("認証コード：482913") == QLatin1String("482913"), "in Japanese");
    check(codeIn("인증번호 [482913]") == QLatin1String("482913"), "in Korean");
    check(codeIn("رمز التحقق الخاص بك هو 482913") == QLatin1String("482913"), "in Arabic");
    check(codeIn("Meet at the pub, table 4829").isEmpty(), "a number in a chat is no code");
    check(codeIn("Kodak moment, 4829 photos").isEmpty(), "nor one next to a word that only starts like one");

    const QByteArray key = Crypto::randomBytes(32);
    const QByteArray sealed = Crypto::seal(key, "a text");
    check(Crypto::unseal(key, sealed) == "a text" && !sealed.contains("a text"), "a sealed text opens with its key");
    check(Crypto::unseal(Crypto::randomBytes(32), sealed).isNull(), "and not with another");
    QByteArray changed = sealed;
    changed[14] = char(changed[14] ^ 1);
    check(Crypto::unseal(key, changed).isNull(), "nor when it was changed");

    const auto talk = [](const QStringList &who) {
        return Texts::conversationId(QStringLiteral("phone"), who);
    };
    check(talk({QStringLiteral("+44 7700 900123")}) == talk({QStringLiteral("07700900123")}), "one number written two ways is one conversation");
    check(talk({QStringLiteral("MyBank")}) == talk({QStringLiteral("mybank")}) && talk({QStringLiteral("MyBank")}) != talk({QStringLiteral("60123")}),
          "a sender with a name has its own");
    check(talk({QStringLiteral("1"), QStringLiteral("2")}) == talk({QStringLiteral("2"), QStringLiteral("1")}), "a group is the same in any order");

    checkAddresses();
    checkStore();
    checkDialling();
    checkHalfClose();

    return failures == 0 ? 0 : 1;
}
