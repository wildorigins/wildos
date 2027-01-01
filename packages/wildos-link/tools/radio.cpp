// wildos-link-radio HCI: what a phone needs of this PC's Bluetooth while its
// screen is used from here, and that only root may set. It runs for as long
// as its standard input is open and puts everything back after that.
//
//  - An advert that says "LE only". BlueZ does not let a program say so, and a
//    phone that knows the PC as a classic device too looks for the
//    touchscreen there, where it is not.
//  - A short connection interval, for a touch to arrive in 15 ms and not 50,
//    and frequent adverts, for the phone to come back within seconds.
//  - "pair on" and "pair off" on standard input: while on, Secure Simple
//    Pairing for classic Bluetooth is off. Pairing over LE stays as secure
//    (Secure Connections, both showing the same code), but makes no classic
//    key beside its own. With one the phone drops LE for classic.

#include <QByteArray>
#include <QHash>

#include <cerrno>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <poll.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

namespace
{
constexpr int ProtoHci = 1;
constexpr quint16 DeviceNone = 0xffff;
constexpr quint16 ChannelControl = 3;
constexpr int PairSeconds = 150;

enum : quint16 {
    ReadInfo = 0x0004,
    SetSsp = 0x000b,
    ReadAdvertising = 0x003d,
    AddAdvertising = 0x003e,
    RemoveAdvertising = 0x003f,
    ReadConfig = 0x004b,
    SetConfig = 0x004c,
};
enum : quint16 { AdvertMin = 0x0009, AdvertMax = 0x000a, IntervalMin = 0x0017, IntervalMax = 0x0018 };
constexpr quint32 SspSetting = 1u << 6;

struct Address {
    sa_family_t family;
    unsigned short device;
    unsigned short channel;
};

int control = -1;
quint16 adapter = 0;
// BlueZ hands out its own from 1 up, so this takes the last the adapter has.
quint8 instance = 1;

QByteArray le16(quint16 value)
{
    return QByteArray(1, char(value & 0xff)) + char(value >> 8);
}

quint16 from16(const QByteArray &data, int at)
{
    return quint16(quint8(data[at]) | quint8(data[at + 1]) << 8);
}

// False when refused; the answer's own data goes to out.
bool ask(quint16 command, const QByteArray &body, QByteArray *out = nullptr)
{
    const QByteArray packet = le16(command) + le16(adapter) + le16(quint16(body.size())) + body;
    if (::write(control, packet.constData(), size_t(packet.size())) != packet.size()) {
        return false;
    }
    for (;;) {
        pollfd wait{control, POLLIN, 0};
        if (::poll(&wait, 1, 3000) <= 0) {
            return false;
        }
        QByteArray event(4096, '\0');
        const ssize_t size = ::read(control, event.data(), size_t(event.size()));
        if (size < 9) {
            continue;
        }
        event.truncate(size);
        const quint16 kind = from16(event, 0);
        // Command complete or command status, for this command.
        if ((kind != 1 && kind != 2) || from16(event, 2) != adapter || from16(event, 6) != command) {
            continue;
        }
        if (kind == 1 && out) {
            *out = event.mid(9);
        }
        return event[8] == 0;
    }
}

QHash<quint16, QByteArray> config()
{
    QByteArray all;
    QHash<quint16, QByteArray> values;
    if (!ask(ReadConfig, {}, &all)) {
        return values;
    }
    for (int at = 0; at + 3 <= all.size();) {
        const int length = quint8(all[at + 2]);
        values.insert(from16(all, at), all.mid(at + 3, length));
        at += 3 + length;
    }
    return values;
}

void set(quint16 type, const QByteArray &value)
{
    if (!value.isEmpty()) {
        ask(SetConfig, le16(type) + char(value.size()) + value);
    }
}

QByteArray field(quint8 type, const QByteArray &value)
{
    return QByteArray(1, char(value.size() + 1)) + char(type) + value;
}

bool advertise(QByteArray name)
{
    // General discoverable, and no classic Bluetooth here.
    const QByteArray data = field(0x01, QByteArray(1, 0x06)) + field(0x19, le16(0x03c1)) + field(0x03, le16(0x1812));
    const bool whole = name.size() <= 29;
    if (!whole) {
        name.truncate(29);
        // Not in the middle of a letter.
        while (!name.isEmpty() && (quint8(name.back()) & 0xc0) == 0x80) {
            name.chop(1);
        }
        if (!name.isEmpty() && quint8(name.back()) >= 0xc0) {
            name.chop(1);
        }
    }
    const QByteArray answer = field(whole ? 0x09 : 0x08, name);
    const QByteArray connectable("\x01\0\0\0", 4);
    return ask(AddAdvertising,
               QByteArray(1, char(instance)) + connectable + le16(0) + le16(0) + char(data.size()) + char(answer.size()) + data + answer);
}
}

int main(int argc, char **argv)
{
    char *end = nullptr;
    const long index = argc == 3 ? std::strtol(argv[1], &end, 10) : -1;
    if (index < 0 || index > 255 || *end != '\0') {
        std::fputs("usage: wildos-link-radio ADAPTER NAME\n", stderr);
        return 2;
    }
    adapter = quint16(index);
    // Ending any other way than by the closed input must still undo it all.
    for (const int sig : {SIGINT, SIGTERM, SIGHUP, SIGPIPE}) {
        std::signal(sig, SIG_IGN);
    }
    control = ::socket(AF_BLUETOOTH, SOCK_RAW | SOCK_CLOEXEC, ProtoHci);
    const Address address{AF_BLUETOOTH, DeviceNone, ChannelControl};
    if (control < 0 || ::bind(control, reinterpret_cast<const sockaddr *>(&address), sizeof(address)) != 0) {
        std::perror("wildos-link-radio");
        return 1;
    }

    QByteArray features;
    // supported flags 4, longest advert 1, longest answer 1, instances 1
    if (ask(ReadAdvertising, {}, &features) && features.size() > 6 && features[6] != 0) {
        instance = quint8(features[6]);
    }
    const QHash<quint16, QByteArray> before = config();
    set(AdvertMin, le16(0x00a0));
    set(AdvertMax, le16(0x00a0));
    set(IntervalMin, le16(6));
    set(IntervalMax, le16(12));
    ask(RemoveAdvertising, QByteArray(1, char(instance)));
    const bool up = advertise(QByteArray(argv[2]));
    std::puts(up ? "ready" : "no advert");
    std::fflush(stdout);

    bool pairing = false;
    std::time_t until = 0;
    const auto pair = [&](bool on) {
        if (on == pairing) {
            return;
        }
        if (on) {
            QByteArray info;
            // address 6, version 1, manufacturer 2, supported 4, current 4
            if (!ask(ReadInfo, {}, &info) || info.size() < 17) {
                return;
            }
            const quint32 now = quint32(from16(info, 13)) | quint32(from16(info, 15)) << 16;
            if (!(now & SspSetting) || !ask(SetSsp, QByteArray(1, '\0'))) {
                return;
            }
            until = std::time(nullptr) + PairSeconds;
        } else {
            ask(SetSsp, QByteArray(1, '\1'));
        }
        pairing = on;
    };

    std::string line;
    while (up) {
        pollfd wait{STDIN_FILENO, POLLIN, 0};
        const int got = ::poll(&wait, 1, pairing ? 1000 : -1);
        if (got < 0 && errno != EINTR) {
            break;
        }
        if (pairing && std::time(nullptr) > until) {
            pair(false);
        }
        if (got <= 0) {
            continue;
        }
        char data[64];
        const ssize_t size = ::read(STDIN_FILENO, data, sizeof(data));
        if (size <= 0) {
            break;
        }
        line.append(data, size_t(size));
        for (size_t at; (at = line.find('\n')) != std::string::npos; line.erase(0, at + 1)) {
            const std::string said = line.substr(0, at);
            if (said == "pair on" || said == "pair off") {
                pair(said == "pair on");
                std::puts(pairing ? "pairing" : "not pairing");
                std::fflush(stdout);
            }
        }
        if (line.size() > 256) {
            break;
        }
    }

    pair(false);
    ask(RemoveAdvertising, QByteArray(1, char(instance)));
    for (const quint16 type : {AdvertMin, AdvertMax, IntervalMin, IntervalMax}) {
        set(type, before.value(type));
    }
    return up ? 0 : 1;
}
