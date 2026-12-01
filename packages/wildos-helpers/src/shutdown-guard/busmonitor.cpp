#include "busmonitor.h"

#include <QElapsedTimer>
#include <QSocketNotifier>
#include <QTimer>

#include <cerrno>
#include <cstddef>
#include <cstring>

#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

namespace {

// The bus refuses anything bigger than this, so a larger length can only
// mean the stream has gone wrong.
constexpr quint32 MaxMessage = 128 * 1024 * 1024;

enum : char { MethodCall = 1, MethodReturn = 2, Error = 3 };

class Writer
{
public:
    QByteArray data;

    void align(int n)
    {
        while (data.size() % n)
            data.append('\0');
    }
    void byte(char c) { data.append(c); }
    void u32(quint32 v)
    {
        align(4);
        data.append(reinterpret_cast<const char *>(&v), 4);
    }
    void string(const QByteArray &s)
    {
        u32(quint32(s.size()));
        data.append(s);
        data.append('\0');
    }
    void signature(const QByteArray &s)
    {
        byte(char(s.size()));
        data.append(s);
        data.append('\0');
    }
};

class Reader
{
public:
    Reader(const QByteArray &d, bool little) : data(d), little(little) {}

    bool ok() const { return good; }
    int pos = 0;

    void align(int n)
    {
        pos = (pos + n - 1) / n * n;
        if (pos > data.size())
            good = false;
    }
    quint8 byte()
    {
        if (pos + 1 > data.size()) {
            good = false;
            return 0;
        }
        return quint8(data[pos++]);
    }
    quint32 u32()
    {
        align(4);
        if (!good || pos + 4 > data.size()) {
            good = false;
            return 0;
        }
        const auto *p = reinterpret_cast<const uchar *>(data.constData() + pos);
        pos += 4;
        return little ? quint32(p[0]) | quint32(p[1]) << 8 | quint32(p[2]) << 16 | quint32(p[3]) << 24
                      : quint32(p[3]) | quint32(p[2]) << 8 | quint32(p[1]) << 16 | quint32(p[0]) << 24;
    }
    QByteArray bytes(quint32 n)
    {
        if (!good || n > quint32(data.size() - pos) || quint32(data.size() - pos) - n < 1) {
            good = false;
            return {};
        }
        QByteArray s = data.mid(pos, n);
        pos += int(n) + 1;
        return s;
    }
    QByteArray string() { return bytes(u32()); }
    QByteArray signature() { return bytes(byte()); }

private:
    const QByteArray &data;
    bool little;
    bool good = true;
};

QByteArray methodCall(quint32 serial, const QByteArray &destination, const QByteArray &path,
                      const QByteArray &interface, const QByteArray &member, const QByteArray &signature,
                      const QByteArray &body)
{
    Writer h;
    h.byte('l');
    h.byte(MethodCall);
    h.byte(0);
    h.byte(1);
    h.u32(quint32(body.size()));
    h.u32(serial);
    h.u32(0);
    const int lengthAt = h.data.size() - 4;
    h.align(8);
    const int start = h.data.size();
    auto field = [&h](char code, const char *type, const QByteArray &value) {
        h.align(8);
        h.byte(code);
        h.signature(type);
        if (type[0] == 'g')
            h.signature(value);
        else
            h.string(value);
    };
    field(1, "o", path);
    field(6, "s", destination);
    field(2, "s", interface);
    field(3, "s", member);
    if (!signature.isEmpty())
        field(8, "g", signature);
    const quint32 length = quint32(h.data.size() - start);
    std::memcpy(h.data.data() + lengthAt, &length, 4);
    h.align(8);
    return h.data + body;
}

QByteArray unescapeAddressValue(const QByteArray &v)
{
    QByteArray out;
    for (int i = 0; i < v.size(); ++i) {
        if (v[i] == '%' && i + 2 < v.size()) {
            bool ok = false;
            const int c = v.mid(i + 1, 2).toInt(&ok, 16);
            if (ok) {
                out.append(char(c));
                i += 2;
                continue;
            }
        }
        out.append(v[i]);
    }
    return out;
}

} // namespace

BusMonitor::BusMonitor() = default;

BusMonitor::~BusMonitor()
{
    close();
}

bool BusMonitor::connectSocket(QString *error)
{
    QByteArray address = qgetenv("DBUS_SESSION_BUS_ADDRESS");
    if (address.isEmpty()) {
        // What GLib falls back to when the variable is missing.
        const QByteArray runtime = qgetenv("XDG_RUNTIME_DIR");
        if (!runtime.isEmpty())
            address = "unix:path=" + runtime + "/bus";
    }
    if (address.isEmpty()) {
        *error = QStringLiteral("Cannot autolaunch D-Bus without X11 $DISPLAY");
        return false;
    }
    QString last = QStringLiteral("Unknown or unsupported transport");
    for (const QByteArray &entry : address.split(';')) {
        const int colon = entry.indexOf(':');
        if (colon < 0 || entry.left(colon) != "unix")
            continue;
        QByteArray path;
        bool abstract = false;
        for (const QByteArray &pair : entry.mid(colon + 1).split(',')) {
            const int eq = pair.indexOf('=');
            if (eq < 0)
                continue;
            const QByteArray key = pair.left(eq);
            if (key == "path" || key == "abstract") {
                path = unescapeAddressValue(pair.mid(eq + 1));
                abstract = key == "abstract";
            }
        }
        sockaddr_un sa {};
        if (path.isEmpty() || size_t(path.size()) + 1 > sizeof(sa.sun_path))
            continue;
        sa.sun_family = AF_UNIX;
        socklen_t len;
        if (abstract) {
            std::memcpy(sa.sun_path + 1, path.constData(), size_t(path.size()));
            len = socklen_t(offsetof(sockaddr_un, sun_path) + 1 + size_t(path.size()));
        } else {
            std::memcpy(sa.sun_path, path.constData(), size_t(path.size()));
            len = socklen_t(sizeof(sa));
        }
        const int fd = ::socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
        if (fd < 0) {
            last = QString::fromLocal8Bit(std::strerror(errno));
            continue;
        }
        if (::connect(fd, reinterpret_cast<sockaddr *>(&sa), len) == 0) {
            ::fcntl(fd, F_SETFL, ::fcntl(fd, F_GETFL) | O_NONBLOCK);
            m_fd = fd;
            return true;
        }
        last = QStringLiteral("Could not connect: ") + QString::fromLocal8Bit(std::strerror(errno));
        ::close(fd);
    }
    *error = last;
    return false;
}

bool BusMonitor::sendAll(const QByteArray &data)
{
    qsizetype done = 0;
    while (done < data.size()) {
        const ssize_t n = ::send(m_fd, data.constData() + done, size_t(data.size() - done), MSG_NOSIGNAL);
        if (n > 0) {
            done += n;
        } else if (n < 0 && (errno == EAGAIN || errno == EINTR)) {
            pollfd p {m_fd, POLLOUT, 0};
            ::poll(&p, 1, 1000);
        } else {
            return false;
        }
    }
    return true;
}

bool BusMonitor::fill(int timeoutMs)
{
    pollfd p {m_fd, POLLIN, 0};
    int r;
    do
        r = ::poll(&p, 1, timeoutMs);
    while (r < 0 && errno == EINTR);
    if (r <= 0)
        return false;
    char buf[65536];
    const ssize_t n = ::recv(m_fd, buf, sizeof(buf), 0);
    if (n <= 0)
        return n < 0 && (errno == EAGAIN || errno == EINTR);
    m_in.append(buf, n);
    return true;
}

bool BusMonitor::authenticate(QString *error)
{
    QByteArray uid = QByteArray::number(::getuid()).toHex();
    if (!sendAll(QByteArray(1, '\0') + "AUTH EXTERNAL " + uid + "\r\n")) {
        *error = QStringLiteral("Could not send the authentication");
        return false;
    }
    QElapsedTimer clock;
    clock.start();
    while (!m_in.contains("\r\n")) {
        const int left = 25000 - int(clock.elapsed());
        if (left <= 0 || !fill(left)) {
            *error = QStringLiteral("Timeout was reached");
            return false;
        }
    }
    const int end = m_in.indexOf("\r\n");
    const QByteArray line = m_in.left(end);
    m_in.remove(0, end + 2);
    if (!line.startsWith("OK ")) {
        *error = QStringLiteral("Exhausted all available authentication mechanisms (tried: EXTERNAL)");
        return false;
    }
    return sendAll("BEGIN\r\n");
}

int BusMonitor::takeMessage(Parsed *out)
{
    if (m_in.size() < 16)
        return 0;
    const char order = m_in[0];
    if (order != 'l' && order != 'B')
        return -1;
    Reader fixed(m_in, order == 'l');
    fixed.pos = 4;
    const quint32 bodyLength = fixed.u32();
    fixed.pos = 12;
    const quint32 fieldsLength = fixed.u32();
    if (bodyLength > MaxMessage || fieldsLength > MaxMessage)
        return -1;
    const quint64 headerEnd = (16 + quint64(fieldsLength) + 7) / 8 * 8;
    const quint64 total = headerEnd + bodyLength;
    if (total > MaxMessage)
        return -1;
    if (quint64(m_in.size()) < total)
        return 0;

    const QByteArray message = m_in.left(qsizetype(total));
    m_in.remove(0, qsizetype(total));
    *out = Parsed {};
    out->type = quint8(message[1]);
    Reader r(message, order == 'l');
    r.pos = 16;
    const int fieldsEnd = 16 + int(fieldsLength);
    while (r.ok() && r.pos < fieldsEnd) {
        r.align(8);
        if (r.pos >= fieldsEnd)
            break;
        const quint8 code = r.byte();
        const QByteArray type = r.signature();
        if (!r.ok())
            return -1;
        QByteArray value;
        if (type == "s" || type == "o")
            value = r.string();
        else if (type == "g")
            value = r.signature();
        else if (type == "u") {
            const quint32 v = r.u32();
            if (code == 5)
                out->replySerial = v;
            continue;
        } else
            break;
        const QString text = QString::fromUtf8(value);
        switch (code) {
        case 2: out->interface = text; break;
        case 3: out->member = text; break;
        case 4: out->errorName = text; break;
        case 7: out->sender = text; break;
        default: break;
        }
    }
    return r.ok() ? 1 : -1;
}

bool BusMonitor::waitForReply(quint32 serial, int timeoutMs, QString *error)
{
    QElapsedTimer clock;
    clock.start();
    for (;;) {
        Parsed m;
        const int got = takeMessage(&m);
        if (got < 0) {
            *error = QStringLiteral("The connection is closed");
            return false;
        }
        if (got > 0) {
            if ((m.type == MethodReturn || m.type == Error) && m.replySerial == serial) {
                if (m.type == Error)
                    *error = QStringLiteral("GDBus.Error:") + m.errorName;
                return m.type == MethodReturn;
            }
            continue;
        }
        const int left = timeoutMs - int(clock.elapsed());
        if (left <= 0) {
            *error = QStringLiteral("Timeout was reached");
            return false;
        }
        if (!fill(left) && clock.elapsed() < timeoutMs) {
            *error = QStringLiteral("The connection is closed");
            return false;
        }
    }
}

bool BusMonitor::start(const QStringList &rules, QString *error)
{
    if (!connectSocket(error) || !authenticate(error)) {
        close();
        return false;
    }
    if (!sendAll(methodCall(1, "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus", "Hello", {}, {}))
        || !waitForReply(1, 25000, error)) {
        close();
        return false;
    }
    Writer body;
    body.u32(0);
    const int lengthAt = body.data.size() - 4;
    for (const QString &rule : rules)
        body.string(rule.toUtf8());
    const quint32 length = quint32(body.data.size() - lengthAt - 4);
    std::memcpy(body.data.data() + lengthAt, &length, 4);
    body.u32(0);
    if (!sendAll(methodCall(2, "org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus.Monitoring",
                            "BecomeMonitor", "asu", body.data))
        || !waitForReply(2, 3000, error)) {
        close();
        return false;
    }
    m_notifier = std::make_unique<QSocketNotifier>(m_fd, QSocketNotifier::Read);
    QObject::connect(m_notifier.get(), &QSocketNotifier::activated, [this] { readable(); });
    // Whatever came in behind the reply is handled once the loop runs.
    if (!m_in.isEmpty())
        QTimer::singleShot(0, m_notifier.get(), [this] { readable(); });
    return true;
}

void BusMonitor::readable()
{
    bool closed = false;
    for (;;) {
        char buf[65536];
        const ssize_t n = ::recv(m_fd, buf, sizeof(buf), 0);
        if (n > 0) {
            m_in.append(buf, n);
            continue;
        }
        if (n == 0 || (errno != EAGAIN && errno != EINTR))
            closed = true;
        if (n < 0 && errno == EINTR)
            continue;
        break;
    }
    for (;;) {
        Parsed m;
        const int got = takeMessage(&m);
        if (got < 0) {
            closed = true;
            break;
        }
        if (got == 0)
            break;
        if (onMessage)
            onMessage(Message {m.type, m.interface, m.member, m.sender});
        if (m_fd < 0)
            return;
    }
    // Like a GDBus connection that isn't the shared one: once the bus goes
    // away it just stops, nothing else happens.
    if (closed)
        close();
}

void BusMonitor::close()
{
    m_notifier.reset();
    if (m_fd >= 0) {
        ::close(m_fd);
        m_fd = -1;
    }
}
