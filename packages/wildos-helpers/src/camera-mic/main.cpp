// The camera and microphone lights on the taskbar.
//
// Runs in each person's session (wildos-camera-mic.service) and watches the
// devices themselves, not the permission prompts, so every app is caught,
// sandboxed or not:
//
//   - PipeWire: every capture stream linked to a microphone (an Audio/Source
//     node) or a camera (a V4L2 or libcamera Video/Source node). Flatpak apps,
//     browsers on the portal and anything using PulseAudio or ALSA's default
//     device all come through here. The graph comes from pw-dump --monitor,
//     as it did for the Python version: one small child process speaking
//     JSON is less to carry than libpipewire's registry, proxies and loop,
//     and the objects it reports are exactly what the rules below look at.
//   - The device files: an app that opens /dev/video* or an ALSA capture
//     device (/dev/snd/pcmC*D*c) itself, bypassing PipeWire. inotify says when
//     one is opened or closed, and the open files under /proc say by whom.
//     Only this account's own processes can be seen.
//
// The tray reads $XDG_RUNTIME_DIR/wildos-camera-mic.json, which says for each
// device which apps are using it and since when, whether it is switched off
// for every app, and which app used it last. Each use goes to the journal as
// "USE {json}" when it starts and again when it ends, for Settings > System >
// History (settings-history). Both are written byte for byte as the Python
// version wrote them, which is what pyjson is for.
//
// Switching a device off for every app is camera-mic-block's job (root,
// through pkexec); this only follows the switches it leaves in /etc/wildos.

#include "pyjson.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QProcess>
#include <QRegularExpression>
#include <QSocketNotifier>
#include <QString>
#include <QStringList>
#include <QTimer>

#include <algorithm>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <optional>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include <dirent.h>
#include <fcntl.h>
#include <poll.h>
#include <pwd.h>
#include <signal.h>
#include <sys/inotify.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

using pyjson::Array;
using pyjson::Object;
using pyjson::Value;

namespace {

const char USAGE[] = R"(The camera and microphone lights on the taskbar.

Runs in each person's session (wildos-camera-mic.service) and watches the
devices themselves, not the permission prompts, so every app is caught,
sandboxed or not:

  - PipeWire: every capture stream linked to a microphone (an Audio/Source
    node) or a camera (a V4L2 or libcamera Video/Source node). Flatpak apps,
    browsers on the portal and anything using PulseAudio or ALSA's default
    device all come through here.
  - The device files: an app that opens /dev/video* or an ALSA capture
    device (/dev/snd/pcmC*D*c) itself, bypassing PipeWire. inotify says when
    one is opened or closed, and the open files under /proc say by whom.
    Only this account's own processes can be seen.

The tray reads $XDG_RUNTIME_DIR/wildos-camera-mic.json, which says for each
device which apps are using it and since when, whether it is switched off
for every app, and which app used it last. Each use goes to the journal as
"USE {json}" when it starts and again when it ends, for Settings > System >
History (settings-history).

    camera-mic watch          the service
    camera-mic wait VERSION   prints the state once its version is not
                              VERSION (straight away if it already isn't)
    camera-mic stop KEY       cuts the access of the use with this key

Switching a device off for every app is camera-mic-block's job (root,
through pkexec); this only follows the switches it leaves in /etc/wildos.)";

const std::string FLAGS_DIR = "/etc/wildos";
// Maximum protection (settings-protection) keeps the camera's driver out.
const std::string MAXIMUM_CAMERA = "/etc/modprobe.d/60-wildos-protection-camera.conf";
const QString BLOCK_HELPER = QStringLiteral("/usr/libexec/wildos/camera-mic-block");

// PipeWire's own processes open the devices for the streams counted above;
// they are never the app.
const std::set<std::string> PLUMBING = {"pipewire", "wireplumber", "pipewire-pulse", "pw-dump"};
const char *const DEVICES[] = {"microphone", "camera"};

std::string RUNTIME;
std::string STATE;
std::string MEMORY;

[[noreturn]] void fatal(const std::string &why)
{
    std::fflush(stdout);
    std::fprintf(stderr, "camera-mic: %s\n", why.c_str());
    _exit(1);
}

void say(const std::string &line)
{
    std::fwrite(line.data(), 1, line.size(), stdout);
    std::fputc('\n', stdout);
    // Python's print raises on a closed journal stream and the service
    // restarts; carrying on unheard would lose History entries silently.
    if (std::fflush(stdout) != 0)
        _exit(1);
}

double monotonic()
{
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return double(t.tv_sec) + double(t.tv_nsec) / 1e9;
}

// time.time(), down to how CPython turns nanoseconds into a float, so
// round(now, 3) lands on the same millisecond.
double wallClock()
{
    timespec t;
    clock_gettime(CLOCK_REALTIME, &t);
    const long long ns = (long long)t.tv_sec * 1000000000LL + t.tv_nsec;
    if (ns % 1000000000LL == 0)
        return double(ns / 1000000000LL);
    return double(ns) / 1e9;
}

std::string env(const char *name)
{
    const char *v = std::getenv(name);
    return v ? v : "";
}

std::string pathJoin(const std::string &a, const std::string &b)
{
    if (!b.empty() && b[0] == '/')
        return b;
    if (a.empty() || a.back() == '/')
        return a + b;
    return a + "/" + b;
}

std::string baseName(const std::string &p)
{
    const auto at = p.rfind('/');
    return at == std::string::npos ? p : p.substr(at + 1);
}

std::string dirName(const std::string &p)
{
    const auto at = p.rfind('/');
    if (at == std::string::npos)
        return "";
    std::string head = p.substr(0, at + 1);
    if (head.find_first_not_of('/') != std::string::npos)
        while (!head.empty() && head.back() == '/')
            head.pop_back();
    return head;
}

// os.path.expanduser("~" + rest)
std::string expandHome(const std::string &rest)
{
    std::string home;
    if (const char *h = std::getenv("HOME")) {
        home = h;
    } else if (const passwd *pw = getpwuid(getuid())) {
        home = pw->pw_dir;
    } else {
        return "~" + rest;
    }
    while (!home.empty() && home.back() == '/')
        home.pop_back();
    const std::string out = home + rest;
    return out.empty() ? "/" : out;
}

bool exists(const std::string &p)
{
    struct stat st;
    return ::stat(p.c_str(), &st) == 0;
}

bool isDir(const std::string &p)
{
    struct stat st;
    return ::stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

std::optional<std::string> readLink(const std::string &p)
{
    char buf[4096];
    const ssize_t n = ::readlink(p.c_str(), buf, sizeof buf);
    if (n < 0)
        return std::nullopt;
    return std::string(buf, std::size_t(n));
}

std::vector<std::string> listDir(const std::string &p, bool *ok = nullptr)
{
    std::vector<std::string> out;
    DIR *d = ::opendir(p.c_str());
    if (ok)
        *ok = d != nullptr;
    if (!d)
        return out;
    while (dirent *e = ::readdir(d)) {
        if (std::strcmp(e->d_name, ".") && std::strcmp(e->d_name, ".."))
            out.emplace_back(e->d_name);
    }
    ::closedir(d);
    return out;
}

bool readBytes(const std::string &path, std::string &out, std::size_t limit = std::size_t(-1))
{
    const int fd = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
    if (fd < 0)
        return false;
    out.clear();
    char buf[65536];
    bool ok = true;
    while (out.size() < limit) {
        const ssize_t n = ::read(fd, buf, std::min(sizeof buf, limit - out.size()));
        if (n < 0) {
            if (errno == EINTR)
                continue;
            ok = false;
            break;
        }
        if (n == 0)
            break;
        out.append(buf, std::size_t(n));
    }
    ::close(fd);
    return ok;
}

// open(path, encoding="utf-8", errors="replace").read(limit): undecodable
// bytes become U+FFFD and line endings come out as \n.
QString readText(const std::string &path, int limit = 65536)
{
    std::string bytes;
    if (!readBytes(path, bytes, std::size_t(limit) * 4))
        return QString();
    QString text = QString::fromUtf8(bytes);
    text.replace(QLatin1String("\r\n"), QLatin1String("\n"));
    text.replace(QLatin1Char('\r'), QLatin1Char('\n'));
    return text.left(limit);
}

bool pySpace(QChar c)
{
    return c.isSpace() || (c.unicode() >= 0x1c && c.unicode() <= 0x1f);
}

QString pyStrip(const QString &s)
{
    qsizetype a = 0, b = s.size();
    while (a < b && pySpace(s[a]))
        ++a;
    while (b > a && pySpace(s[b - 1]))
        --b;
    return s.mid(a, b - a);
}

QStringList pySplit(const QString &s)
{
    QStringList out;
    QString word;
    for (QChar c : s) {
        if (pySpace(c)) {
            if (!word.isEmpty())
                out << word;
            word.clear();
        } else {
            word += c;
        }
    }
    if (!word.isEmpty())
        out << word;
    return out;
}

QStringList pySplitLines(const QString &s)
{
    QStringList out;
    QString line;
    for (qsizetype i = 0; i < s.size(); ++i) {
        const char16_t c = s[i].unicode();
        const bool brk = c == '\n' || c == '\r' || c == 0x0b || c == 0x0c || c == 0x1c || c == 0x1d || c == 0x1e
            || c == 0x85 || c == 0x2028 || c == 0x2029;
        if (!brk) {
            line += s[i];
            continue;
        }
        if (c == '\r' && i + 1 < s.size() && s[i + 1] == QLatin1Char('\n'))
            ++i;
        out << line;
        line.clear();
    }
    if (!line.isEmpty())
        out << line;
    return out;
}

std::string comm(std::int64_t pid)
{
    return pyStrip(readText("/proc/" + std::to_string(pid) + "/comm", 64)).toStdString();
}

bool writeJson(const std::string &path, const Value &data)
{
    const std::string dir = dirName(path);
    std::string at;
    for (std::size_t i = 0; i <= dir.size(); ++i) {
        if (i == dir.size() || (dir[i] == '/' && i > 0)) {
            at = dir.substr(0, i);
            if (::mkdir(at.c_str(), 0777) != 0 && errno != EEXIST)
                return false;
        }
    }
    if (!dir.empty() && !isDir(dir))
        return false;
    const std::string tmp = path + "." + std::to_string(::getpid());
    const int fd = ::open(tmp.c_str(), O_WRONLY | O_CREAT | O_TRUNC | O_CLOEXEC, 0666);
    if (fd < 0)
        return false;
    const std::string text = pyjson::dumps(data);
    std::size_t done = 0;
    while (done < text.size()) {
        const ssize_t n = ::write(fd, text.data() + done, text.size() - done);
        if (n < 0) {
            if (errno == EINTR)
                continue;
            ::close(fd);
            return false;
        }
        done += std::size_t(n);
    }
    if (::close(fd) != 0)
        return false;
    return ::rename(tmp.c_str(), path.c_str()) == 0;
}

Object readJson(const std::string &path)
{
    std::string text;
    Value v;
    if (!readBytes(path, text) || !pyjson::loads(text, v) || !v.obj())
        return {};
    return *v.obj();
}

// props.get(key) where it is used as text: "" for anything falsy.
std::string propStr(const Object &props, const std::string &key)
{
    const Value *v = pyjson::get(props, key);
    return v && pyjson::truthy(*v) ? pyjson::str(*v) : std::string();
}

// An app that has exited (or is a zombie) keeps its stream for a moment, but
// its name can no longer be read, so counting it would log a second use
// under a stand-in name just as the real one ends.
bool exited(std::int64_t pid)
{
    std::string stat;
    if (!readBytes("/proc/" + std::to_string(pid) + "/stat", stat, 4096))
        return true;
    const auto close = stat.rfind(')');
    if (close == std::string::npos || close + 2 >= stat.size())
        return true;
    const char state = stat[close + 2];
    return state == 'Z' || state == 'X' || state == 'x';
}

bool mine(std::int64_t pid)
{
    struct stat st;
    return pid > 0 && ::stat(("/proc/" + std::to_string(pid)).c_str(), &st) == 0 && st.st_uid == getuid();
}

// The pid an app gave for itself, on its stream or else its client.
std::int64_t appPid(const Object &stream, const Object &client)
{
    for (const Object *props : {&stream, &client}) {
        const Value *v = pyjson::get(*props, "application.process.id");
        if (v && pyjson::truthy(*v))
            return pyjson::toInt(*v).value_or(0);
    }
    return 0;
}

class Inotify {
public:
    int fd;
    std::unordered_map<int, std::string> paths;

    Inotify()
    {
        fd = inotify_init1(IN_NONBLOCK | IN_CLOEXEC);
        if (fd < 0)
            fatal(std::string("inotify_init1: ") + std::strerror(errno));
    }

    int add(const std::string &path, std::uint32_t mask)
    {
        const int wd = inotify_add_watch(fd, path.c_str(), mask);
        if (wd >= 0)
            paths[wd] = path;
        return wd;
    }

    // [(path, mask)] for what has happened since the last read.
    std::vector<std::pair<std::string, std::uint32_t>> read()
    {
        std::vector<std::pair<std::string, std::uint32_t>> out;
        alignas(inotify_event) char buf[65536];
        while (true) {
            const ssize_t n = ::read(fd, buf, sizeof buf);
            if (n <= 0)
                return out;
            for (ssize_t at = 0; at + ssize_t(sizeof(inotify_event)) <= n;) {
                const auto *e = reinterpret_cast<const inotify_event *>(buf + at);
                at += sizeof(inotify_event) + e->len;
                if (e->mask & IN_IGNORED) {
                    paths.erase(e->wd);
                    continue;
                }
                auto it = paths.find(e->wd);
                out.emplace_back(it == paths.end() ? std::string() : it->second, e->mask);
            }
        }
    }
};

struct App {
    std::string app, icon, id;
};

// Names and icons from the Start menu entries, looked up by desktop id,
// Flatpak id or program.
class Apps {
    struct Entry {
        std::string name, icon, exe;
        bool hidden = false;
    };
    std::map<std::string, Entry> cache;
    double loaded = 0;

    static std::vector<std::string> dirs()
    {
        std::string dataHome = env("XDG_DATA_HOME");
        if (dataHome.empty())
            dataHome = expandHome("/.local/share");
        std::vector<std::string> out = {pathJoin(dataHome, "applications"),
                                        pathJoin(dataHome, "flatpak/exports/share/applications"),
                                        "/var/lib/flatpak/exports/share/applications"};
        std::string dataDirs = env("XDG_DATA_DIRS");
        if (dataDirs.empty())
            dataDirs = "/usr/local/share:/usr/share";
        std::size_t start = 0;
        while (start <= dataDirs.size()) {
            const auto colon = dataDirs.find(':', start);
            const std::string d = dataDirs.substr(start, colon == std::string::npos ? std::string::npos : colon - start);
            if (!d.empty())
                out.push_back(pathJoin(d, "applications"));
            if (colon == std::string::npos)
                break;
            start = colon + 1;
        }
        return out;
    }

    static std::optional<Entry> parse(const std::string &path)
    {
        QString name, icon, exe;
        bool hidden = false;
        QString group;
        for (QString line : pySplitLines(readText(path))) {
            line = pyStrip(line);
            if (line.startsWith(QLatin1Char('['))) {
                group = line;
                continue;
            }
            const auto eq = line.indexOf(QLatin1Char('='));
            if (group != QLatin1String("[Desktop Entry]") || eq < 0)
                continue;
            const QString key = line.left(eq);
            const QString value = line.mid(eq + 1);
            if (key == QLatin1String("Name") && name.isEmpty()) {
                name = value;
            } else if (key == QLatin1String("Icon") && icon.isEmpty()) {
                icon = value;
            } else if (key == QLatin1String("Exec") && exe.isEmpty()) {
                QStringList words;
                for (const QString &w : pySplit(value))
                    if (!w.contains(QLatin1Char('=')) || w.startsWith(QLatin1Char('/')))
                        words << w;
                exe = words.isEmpty() ? QString() : words[0].mid(words[0].lastIndexOf(QLatin1Char('/')) + 1);
            } else if ((key == QLatin1String("NoDisplay") || key == QLatin1String("Hidden"))
                       && value.toLower() == QLatin1String("true")) {
                hidden = true;
            }
        }
        if (name.isEmpty())
            return std::nullopt;
        return Entry{name.toStdString(), icon.toStdString(), exe.toStdString(), hidden};
    }

    void load()
    {
        // Apps come and go; a minute old is fresh enough for a name.
        if (monotonic() - loaded < 60)
            return;
        loaded = monotonic();
        std::map<std::string, Entry> entries;
        const auto all = dirs();
        for (auto d = all.rbegin(); d != all.rend(); ++d) {
            for (const std::string &n : listDir(*d)) {
                if (n.size() >= 8 && n.compare(n.size() - 8, 8, ".desktop") == 0) {
                    if (auto entry = parse(pathJoin(*d, n)))
                        entries[n.substr(0, n.size() - 8)] = *entry;
                }
            }
        }
        cache = std::move(entries);
    }

public:
    std::optional<App> byId(const std::string &desktopId)
    {
        load();
        auto it = cache.find(desktopId);
        if (it == cache.end())
            return std::nullopt;
        return App{it->second.name, it->second.icon.empty() ? desktopId : it->second.icon, desktopId};
    }

    std::optional<App> byProgram(std::initializer_list<std::string> programs)
    {
        load();
        std::set<std::string> wanted;
        for (const auto &p : programs)
            if (!p.empty())
                wanted.insert(p);
        for (const auto &[did, e] : cache)
            if (!e.hidden && wanted.count(e.exe))
                return App{e.name, e.icon.empty() ? did : e.icon, did};
        return std::nullopt;
    }
};

QString unescapeUnit(const QString &name)
{
    static const QRegularExpression escape(QStringLiteral("\\\\x([0-9a-fA-F]{2})"));
    QString out;
    qsizetype at = 0;
    auto it = escape.globalMatch(name);
    while (it.hasNext()) {
        const auto m = it.next();
        out += name.mid(at, m.capturedStart() - at);
        out += QChar(char16_t(m.captured(1).toUInt(nullptr, 16)));
        at = m.capturedEnd();
    }
    out += name.mid(at);
    return out;
}

// (flatpak id, desktop id) from the unit the session started the app in.
std::pair<std::string, std::string> cgroupApp(std::int64_t pid)
{
    static const QRegularExpression flatpak(QStringLiteral("^app-flatpak-(.+)-\\d+\\.scope$"));
    // The lazy prefix's "??" is split so the compiler never sees a trigraph.
    static const QRegularExpression app(
        QStringLiteral("^app-(?:[a-zA-Z0-9]+-)?" "?(.+?)(?:@[^.]*\\.service|-[0-9a-zA-Z]+\\.scope)$"));
    for (const QString &line : pySplitLines(readText("/proc/" + std::to_string(pid) + "/cgroup"))) {
        const QString unit = line.mid(line.lastIndexOf(QLatin1Char('/')) + 1);
        auto m = flatpak.match(unit);
        if (m.hasMatch())
            return {unescapeUnit(m.captured(1)).toStdString(), ""};
        m = app.match(unit);
        if (m.hasMatch())
            return {"", unescapeUnit(m.captured(1)).toStdString()};
    }
    return {"", ""};
}

// {app, icon, id} for a process, by the most trustworthy name known.
App who(std::int64_t pid, Apps &apps, const Object &props = {})
{
    const std::string exe = baseName(readLink("/proc/" + std::to_string(pid) + "/exe").value_or(""));
    const std::string name = comm(pid);
    if (exe == "wildos-rdp" || exe.starts_with("qemu-system"))
        return {"Windows apps", "wildos-windows-app", "windows"};
    auto [flatpak, desktop] = pid > 0 ? cgroupApp(pid) : std::pair<std::string, std::string>();
    const std::string portal = propStr(props, "pipewire.access.portal.app_id");
    if (!portal.empty())
        flatpak = portal;
    if (!flatpak.empty()) {
        if (auto found = apps.byId(flatpak))
            return *found;
        const std::string appName = propStr(props, "application.name");
        return {appName.empty() ? flatpak : appName, flatpak, flatpak};
    }
    if (!desktop.empty()) {
        // Some launchers put their own name first (app-gnome-ID-N.scope).
        const auto dash = desktop.find('-');
        for (const std::string &candidate : {desktop, dash == std::string::npos ? desktop : desktop.substr(dash + 1)}) {
            if (auto found = apps.byId(candidate))
                return *found;
        }
    }
    if (auto found = apps.byProgram({exe, name, propStr(props, "application.process.binary")}))
        return *found;
    std::string label = propStr(props, "application.name");
    if (label.empty())
        label = !name.empty() ? name : !exe.empty() ? exe : "An app";
    return {label, propStr(props, "application.icon-name"), "program:" + (exe.empty() ? label : exe)};
}

// who() for a PulseAudio app whose pid cannot be used, from what its
// proplist says. The binary stands in for the program so the use gets the id
// who() gives the same app with its pid, and one whose process has just
// exited carries on as the same use instead of starting a second.
App named(Apps &apps, const Object &props)
{
    const std::string flatpak = propStr(props, "pipewire.access.portal.app_id");
    if (!flatpak.empty()) {
        if (auto found = apps.byId(flatpak))
            return *found;
        const std::string appName = propStr(props, "application.name");
        return {appName.empty() ? flatpak : appName, flatpak, flatpak};
    }
    if (const std::string id = propStr(props, "application.id"); !id.empty())
        if (auto found = apps.byId(id))
            return *found;
    const std::string exe = baseName(propStr(props, "application.process.binary"));
    if (auto found = apps.byProgram({exe}))
        return *found;
    std::string label = propStr(props, "application.name");
    if (label.empty())
        label = !exe.empty() ? exe : "An app";
    return {label, propStr(props, "application.icon-name"), "program:" + (exe.empty() ? label : exe)};
}

const Object &props(const Value &o)
{
    static const Object none;
    const Value *info = pyjson::get(o, "info");
    if (!info)
        return none;
    const Value *p = pyjson::get(*info, "props");
    return p && p->obj() ? *p->obj() : none;
}

std::string sourceKind(const Object &p)
{
    const Value *media = pyjson::get(p, "media.class");
    const std::string mediaClass = media ? pyjson::str(*media) : "";
    if (mediaClass.starts_with("Audio/Source"))
        return "microphone";
    if (mediaClass == "Video/Source") {
        const Value *api = pyjson::get(p, "device.api");
        const Value *node = pyjson::get(p, "node.name");
        const std::string nodeName = node ? pyjson::str(*node) : "";
        if ((api && (pyjson::equal(*api, "v4l2") || pyjson::equal(*api, "libcamera")))
            || nodeName.starts_with("v4l2_input") || nodeName.starts_with("libcamera_input"))
            return "camera";
    }
    return "";
}

bool nodeMuted(const Value &node)
{
    const Value *info = pyjson::get(node, "info");
    const Value *params = info ? pyjson::get(*info, "params") : nullptr;
    const Value *list = params ? pyjson::get(*params, "Props") : nullptr;
    if (!list || !list->arr())
        return false;
    for (const Value &p : *list->arr()) {
        if (const Value *mute = pyjson::get(p, "mute"))
            return mute->boolean() && *mute->boolean();
    }
    return false;
}

// {path: device} for the cameras and capture devices there are now.
std::map<std::string, std::string> deviceNodes()
{
    static const QRegularExpression video(QStringLiteral("^video\\d+$"));
    static const QRegularExpression pcm(QStringLiteral("^pcmC\\d+D\\d+c$"));
    std::map<std::string, std::string> out;
    for (const std::string &n : listDir("/dev"))
        if (video.match(QString::fromStdString(n)).hasMatch())
            out["/dev/" + n] = "camera";
    for (const std::string &n : listDir("/dev/snd"))
        if (pcm.match(QString::fromStdString(n)).hasMatch())
            out["/dev/snd/" + n] = "microphone";
    return out;
}

// [(pid, paths)] for this account's processes holding a camera or capture
// device open themselves.
std::vector<std::pair<std::int64_t, std::set<std::string>>> rawUsers(const std::map<std::string, std::string> &nodes)
{
    std::vector<std::pair<std::int64_t, std::set<std::string>>> out;
    const uid_t me = getuid();
    for (const std::string &name : listDir("/proc")) {
        if (name.empty() || name.find_first_not_of("0123456789") != std::string::npos)
            continue;
        const std::string dir = "/proc/" + name;
        struct stat st;
        if (::stat(dir.c_str(), &st) != 0 || st.st_uid != me)
            continue;
        bool ok;
        const auto fds = listDir(dir + "/fd", &ok);
        if (!ok)
            continue;
        std::set<std::string> found;
        for (const std::string &fd : fds) {
            auto target = readLink(dir + "/fd/" + fd);
            if (target && nodes.count(*target))
                found.insert(*target);
        }
        const std::int64_t pid = std::stoll(name);
        if (!found.empty() && !PLUMBING.count(comm(pid)))
            out.emplace_back(pid, std::move(found));
    }
    return out;
}

bool uvc(const std::string &path)
{
    auto driver = readLink("/sys/class/video4linux/" + baseName(path) + "/device/driver");
    return driver && baseName(*driver) == "uvcvideo";
}

bool pw(const QStringList &args)
{
    QProcess p;
    p.setInputChannelMode(QProcess::ForwardedInputChannel);
    p.setUnixProcessParameters(QProcess::UnixProcessFlag::ResetSignalHandlers);
    p.start(args[0], args.mid(1));
    if (!p.waitForStarted())
        return false;
    if (!p.waitForFinished(10000)) {
        p.kill();
        p.waitForFinished();
        return false;
    }
    return p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
}

struct Use {
    App app;
    std::string device;
    std::vector<std::int64_t> nodes, pids;
    bool raw = false;
    bool hasPaths = false;
    std::vector<std::string> paths;
    double since = 0, seen = 0;
    std::string key;

    // A stream PipeWire carries can be ended. A device an app holds open
    // itself can only be taken away by unplugging it in software, which the
    // kernel allows for USB cameras (uvcvideo); for a capture device ALSA
    // gives no way to take back an open one short of closing the app.
    bool stoppable() const
    {
        if (raw)
            return device == "camera" && std::all_of(paths.begin(), paths.end(), uvc);
        return !nodes.empty();
    }

    Value full() const
    {
        Array n(nodes.begin(), nodes.end());
        Array p(pids.begin(), pids.end());
        Object o{{"app", app.app}, {"icon", app.icon}, {"id", app.id}, {"device", device}, {"nodes", n},
                 {"pids", p}, {"raw", raw}, {"since", since}, {"seen", seen}, {"key", key}};
        if (hasPaths)
            o["paths"] = Array(paths.begin(), paths.end());
        return o;
    }
};

int signalPipe[2] = {-1, -1};

void onSignal(int)
{
    const char c = 1;
    [[maybe_unused]] auto n = ::write(signalPipe[1], &c, 1);
}

class Watcher : public QObject {
    Apps apps;
    Inotify notify;
    std::map<std::string, std::string> nodes;
    std::vector<std::pair<std::int64_t, std::set<std::string>>> raw;
    std::vector<Use> active;
    Object last;
    std::int64_t version;
    // When a device file was last opened or closed, so the open files are
    // read once the burst has settled.
    double dirtyAt;
    double procAt = 0;
    double memoryAt = 0;
    // Microphones muted here while switched off, by node name (ids change
    // when PipeWire restarts), so switching back on unmutes only those,
    // even after this service restarts.
    std::set<std::string> muted;
    std::map<std::string, double> muteAt;
    std::set<std::string> savedMuted;
    // Streams already told to go: id -> when, so a stream PipeWire has yet
    // to report gone is not destroyed again on every change.
    std::map<std::int64_t, double> destroyed;
    bool blockedMic = false, blockedCamera = false, maximum = false;

    // The PipeWire objects pw-dump reports, kept up to date from its
    // monitor output, in the order they first appeared, which decides the
    // order uses are listed in.
    QProcess *proc = nullptr;
    std::string buffer;
    std::string pending;
    double restartAt = 0;
    std::unordered_map<std::int64_t, std::pair<std::uint64_t, Value>> objects;
    std::map<std::uint64_t, std::int64_t> order;
    std::uint64_t serial = 0;

    // Commands the service starts and does not wait for: (process, when).
    std::vector<std::pair<QProcess *, double>> running;

    QSocketNotifier *notifier = nullptr;
    QSocketNotifier *signalNotifier = nullptr;
    QTimer timer;

public:
    Watcher()
    {
        const Object memory = readJson(MEMORY);
        if (const Value *l = pyjson::get(memory, "last"); l && l->obj())
            last = *l->obj();
        version = std::int64_t(wallClock() * 1000);
        dirtyAt = monotonic();
        if (const Value *m = pyjson::get(memory, "muted"); m && m->arr())
            for (const Value &name : *m->arr())
                if (name.str())
                    muted.insert(*name.str());
        savedMuted = muted;
        // A use left open by a session that ended without saying so ends
        // when it was last seen.
        if (const Value *open = pyjson::get(memory, "open"); open && open->obj()) {
            for (const auto &[_, use] : *open->obj()) {
                const Value *key = pyjson::get(use, "key");
                if (!use.obj() || !key || !pyjson::truthy(*key))
                    continue;
                const Value *seen = pyjson::get(use, "seen");
                const Value *since = pyjson::get(use, "since");
                historyOf(*use.obj(), seen && pyjson::truthy(*seen) ? *seen : since ? *since : Value());
            }
        }
    }

    void run()
    {
        if (::pipe2(signalPipe, O_CLOEXEC | O_NONBLOCK) != 0)
            fatal("pipe2");
        struct sigaction sa = {};
        sa.sa_handler = onSignal;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;
        sigaction(SIGTERM, &sa, nullptr);
        sigaction(SIGINT, &sa, nullptr);
        signalNotifier = new QSocketNotifier(signalPipe[0], QSocketNotifier::Read, this);
        connect(signalNotifier, &QSocketNotifier::activated, this, [this] { stop(); });

        notify.add("/dev", IN_CREATE | IN_DELETE);
        notify.add("/dev/snd", IN_CREATE | IN_DELETE);
        watchFlags();
        watchDevices();
        startGraph();
        blockedState();
        update();

        notifier = new QSocketNotifier(notify.fd, QSocketNotifier::Read, this);
        connect(notifier, &QSocketNotifier::activated, this, [this] { step(true, false); });
        timer.setSingleShot(true);
        connect(&timer, &QTimer::timeout, this, [this] { step(false, false); });
        arm();
    }

private:
    void arm()
    {
        double wait = dirtyAt ? 0.3 : 30;
        // With pw-dump gone nothing else may wake the loop, so it wakes for
        // the restart itself rather than at the next half minute.
        if (!proc)
            wait = std::min(wait, std::max(0.0, restartAt - monotonic()));
        timer.start(int(std::ceil(wait * 1000)));
    }

    // One pass of what was the Python version's select loop: woken by the
    // device files, by pw-dump, or by the timeout.
    void step(bool notifyReady, bool graphReady, bool graphEnded = false)
    {
        const bool ready = notifyReady || graphReady;
        bool changed = false;
        if (notifyReady) {
            for (const auto &[path, mask] : notify.read()) {
                if (path == FLAGS_DIR || path == "/etc" || path == "/etc/modprobe.d") {
                    watchFlags();
                    changed = true;
                    continue;
                }
                if (path == "/dev" || path == "/dev/snd")
                    watchDevices();
                if (!dirtyAt)
                    dirtyAt = monotonic();
            }
        }
        if (proc && graphReady) {
            feed(graphEnded);
            changed = true;
        }
        if (!proc && monotonic() >= restartAt)
            startGraph();
        // The open files are read a moment after a device is opened or
        // closed (a burst of them is one read, but a steady stream of them
        // never puts it off for more than a second), and every half minute
        // in case an event was missed.
        const bool quiet = !ready || monotonic() - dirtyAt > 1;
        if ((dirtyAt && quiet) || monotonic() - procAt > 30) {
            raw = rawUsers(nodes);
            procAt = monotonic();
            dirtyAt = 0;
            changed = true;
        }
        if (changed)
            update();
        arm();
    }

    void watchDevices()
    {
        auto current = deviceNodes();
        for (const auto &[path, _] : current)
            if (!nodes.count(path))
                notify.add(path, IN_OPEN | IN_CLOSE_WRITE | IN_CLOSE_NOWRITE);
        nodes = std::move(current);
    }

    void watchFlags()
    {
        if (isDir(FLAGS_DIR))
            notify.add(FLAGS_DIR, IN_CREATE | IN_DELETE | IN_MOVED_TO | IN_MOVED_FROM);
        else
            notify.add("/etc", IN_CREATE | IN_MOVED_TO);
        notify.add("/etc/modprobe.d", IN_CREATE | IN_DELETE | IN_MOVED_TO | IN_MOVED_FROM);
    }

    void blockedState()
    {
        blockedMic = exists(FLAGS_DIR + "/microphone-off");
        blockedCamera = exists(FLAGS_DIR + "/camera-off");
        maximum = exists(MAXIMUM_CAMERA);
    }

    bool blocked(const std::string &device) const { return device == "camera" ? blockedCamera : blockedMic; }

    void startGraph()
    {
        objects.clear();
        order.clear();
        buffer.clear();
        pending.clear();
        proc = new QProcess(this);
        proc->setStandardInputFile(QProcess::nullDevice());
        proc->setStandardErrorFile(QProcess::nullDevice());
        proc->setUnixProcessParameters(QProcess::UnixProcessFlag::ResetSignalHandlers);
        QProcess *p = proc;
        connect(p, &QProcess::readyReadStandardOutput, this, [this, p] {
            if (p == proc)
                step(false, true);
        });
        connect(p, &QProcess::finished, this, [this, p] {
            if (p == proc)
                step(false, true, true);
        });
        proc->start(QStringLiteral("pw-dump"), {QStringLiteral("--monitor"), QStringLiteral("--no-colors")});
        if (!proc->waitForStarted()) {
            proc->disconnect(this);
            proc->deleteLater();
            proc = nullptr;
            restartAt = monotonic() + 10;
        }
    }

    // Takes in what pw-dump wrote; with ended, it has gone.
    void feed(bool ended)
    {
        pending += proc->readAllStandardOutput().toStdString();
        // A character cut in two by the pipe waits for its other half.
        std::size_t keep = 0;
        for (std::size_t back = 1; back <= 3 && back <= pending.size(); ++back) {
            const auto b = static_cast<unsigned char>(pending[pending.size() - back]);
            if ((b & 0xc0) == 0x80)
                continue;
            const std::size_t len = b >= 0xf0 ? 4 : b >= 0xe0 ? 3 : b >= 0xc0 ? 2 : 1;
            if (len > back)
                keep = back;
            break;
        }
        if (ended)
            keep = 0;
        if (pending.size() > keep) {
            buffer += QString::fromUtf8(pending.data(), qsizetype(pending.size() - keep)).toStdString();
            pending.erase(0, pending.size() - keep);
        }
        parseBuffer();
        if (ended) {
            proc->disconnect(this);
            proc->deleteLater();
            proc = nullptr;
            objects.clear();
            order.clear();
            // PipeWire restarting takes pw-dump with it.
            restartAt = monotonic() + 2;
        }
    }

    void parseBuffer()
    {
        while (true) {
            std::size_t at = 0;
            while (at < buffer.size()
                   && (buffer[at] == ' ' || (buffer[at] >= '\t' && buffer[at] <= '\r')
                       || (buffer[at] >= 0x1c && buffer[at] <= 0x1f)))
                ++at;
            if (at == buffer.size()) {
                buffer.clear();
                return;
            }
            Value batch;
            std::size_t end = 0;
            if (!pyjson::rawDecode(std::string_view(buffer).substr(at), batch, end)) {
                buffer.erase(0, at);
                return;
            }
            buffer.erase(0, at + end);
            const Array *list = batch.arr();
            if (!list)
                continue;
            for (const Value &o : *list) {
                const Value *idValue = pyjson::get(o, "id");
                if (!o.obj() || !idValue)
                    continue;
                const auto id = pyjson::intKey(*idValue);
                if (!id)
                    continue;
                const Value *info = pyjson::get(o, "info");
                if (!info || info->isNull()) {
                    auto it = objects.find(*id);
                    if (it != objects.end()) {
                        order.erase(it->second.first);
                        objects.erase(it);
                    }
                    continue;
                }
                auto it = objects.find(*id);
                if (it == objects.end()) {
                    const std::uint64_t seq = serial++;
                    order[seq] = *id;
                    objects.emplace(*id, std::make_pair(seq, trim(*o.obj())));
                } else {
                    it->second.second = trim(*o.obj());
                }
            }
        }
    }

    // Only what the rules read is kept; the rest of a node's description
    // (formats, ports, every parameter) is most of pw-dump's output.
    static Value trim(const Object &o)
    {
        Object out;
        if (const Value *type = pyjson::get(o, "type"))
            out["type"] = *type;
        Object info;
        if (const Value *full = pyjson::get(o, "info"); full && full->obj()) {
            for (const char *key : {"props", "state", "output-node-id", "input-node-id"})
                if (const Value *v = pyjson::get(*full, key))
                    info[key] = *v;
            if (const Value *params = pyjson::get(*full, "params"); params && params->obj())
                if (const Value *p = pyjson::get(*params, "Props"))
                    info["params"] = Object{{"Props", *p}};
        }
        out["info"] = std::move(info);
        return out;
    }

    std::vector<std::pair<std::int64_t, const Value *>> ofType(const std::string &kind) const
    {
        std::vector<std::pair<std::int64_t, const Value *>> out;
        const std::string type = "PipeWire:Interface:" + kind;
        for (const auto &[_, id] : order) {
            const Value &o = objects.at(id).second;
            const Value *t = pyjson::get(o, "type");
            if (t && t->str() && *t->str() == type)
                out.emplace_back(id, &o);
        }
        return out;
    }

    struct PwUse {
        std::string device;
        std::int64_t stream;
        const Object *streamProps;
        const Object *client;
        // pw-dump can report a stream and its link before the client that
        // made it, and a native stream carries no pid of its own.
        bool clientPending;
    };

    // Every app stream reading a microphone or camera now, or with
    // running=false, linked to one whether or not it is reading yet.
    std::vector<PwUse> uses(bool runningOnly) const
    {
        static const Object none;
        std::unordered_map<std::int64_t, const Value *> nodeById;
        for (const auto &[id, n] : ofType("Node"))
            nodeById[id] = n;
        std::unordered_map<std::int64_t, const Object *> clients;
        for (const auto &[id, c] : ofType("Client"))
            clients[id] = &props(*c);
        auto lookup = [&nodeById](const Value *key) -> std::pair<std::int64_t, const Value *> {
            const auto id = key ? pyjson::intKey(*key) : std::nullopt;
            if (!id)
                return {0, nullptr};
            auto it = nodeById.find(*id);
            return it == nodeById.end() ? std::make_pair(std::int64_t(0), (const Value *)nullptr)
                                        : std::make_pair(*id, it->second);
        };
        std::vector<PwUse> out;
        std::set<std::pair<std::string, std::int64_t>> seen;
        for (const auto &[_, link] : ofType("Link")) {
            const Value *info = pyjson::get(*link, "info");
            static const Value empty = Object();
            const Value &i = info ? *info : empty;
            const auto [sourceId, source] = lookup(pyjson::get(i, "output-node-id"));
            const auto [streamId, stream] = lookup(pyjson::get(i, "input-node-id"));
            const Value *linkState = pyjson::get(i, "state");
            if (!source || !stream || (linkState && pyjson::equal(*linkState, "error")))
                continue;
            const std::string device = sourceKind(props(*source));
            const Object &sp = props(*stream);
            const Value *media = pyjson::get(sp, "media.class");
            if (device.empty() || !(media ? pyjson::str(*media) : "").starts_with("Stream/Input/"))
                continue;
            if (const Value *monitor = pyjson::get(sp, "stream.monitor");
                monitor && (pyjson::equal(*monitor, true) || pyjson::equal(*monitor, "true")))
                continue;
            if (runningOnly) {
                const Value *si = pyjson::get(*stream, "info");
                const Value *state = si ? pyjson::get(*si, "state") : nullptr;
                if (!state || !pyjson::equal(*state, "running"))
                    continue;
            }
            const Object *client = &none;
            bool pending = false;
            if (const Value *cid = pyjson::get(sp, "client.id")) {
                if (const auto k = pyjson::intKey(*cid)) {
                    auto it = clients.find(*k);
                    if (it != clients.end())
                        client = it->second;
                    else
                        pending = true;
                }
            }
            if (!seen.insert({device, streamId}).second)
                continue;
            out.push_back({device, streamId, &sp, client, pending});
        }
        return out;
    }

    std::vector<std::pair<std::int64_t, const Value *>> sources(const std::string &device) const
    {
        std::vector<std::pair<std::int64_t, const Value *>> out;
        for (const auto &n : ofType("Node"))
            if (sourceKind(props(*n.second)) == device)
                out.push_back(n);
        return out;
    }

    static std::string nodeName(std::int64_t id, const Value &node)
    {
        const Value *name = pyjson::get(props(node), "node.name");
        return name ? pyjson::str(*name) : std::to_string(id);
    }

    // Starts a PipeWire command without waiting for it, so a slow answer
    // never holds up the light. Finished ones are reaped, and one still
    // going after ten seconds is stopped.
    void spawn(const QStringList &args)
    {
        const double now = monotonic();
        for (auto it = running.begin(); it != running.end();) {
            if (it->first->state() == QProcess::NotRunning) {
                delete it->first;
                it = running.erase(it);
                continue;
            }
            if (now - it->second > 10)
                it->first->kill();
            ++it;
        }
        auto *p = new QProcess(this);
        p->setStandardInputFile(QProcess::nullDevice());
        p->setStandardOutputFile(QProcess::nullDevice());
        p->setStandardErrorFile(QProcess::nullDevice());
        p->setUnixProcessParameters(QProcess::UnixProcessFlag::ResetSignalHandlers);
        p->start(args[0], args.mid(1));
        running.emplace_back(p, now);
    }

    // While a device is off for every app, no stream gets to read it, and
    // microphones stay muted, so even PipeWire's open device is silent
    // until it lets go of it.
    void enforce()
    {
        const double now = monotonic();
        for (auto it = destroyed.begin(); it != destroyed.end();)
            it = now - it->second < 5 ? std::next(it) : destroyed.erase(it);
        for (const PwUse &u : uses(false)) {
            if ((blocked(u.device) || (u.device == "camera" && maximum)) && !destroyed.count(u.stream)) {
                destroyed[u.stream] = now;
                spawn({QStringLiteral("pw-cli"), QStringLiteral("destroy"), QString::number(u.stream)});
            }
        }
        if (blockedMic) {
            // Muted again if anything unmutes it while it is off.
            for (const auto &[id, node] : sources("microphone")) {
                const std::string name = nodeName(id, *node);
                auto at = muteAt.find(name);
                if (!nodeMuted(*node) && now - (at == muteAt.end() ? -60.0 : at->second) > 30) {
                    muteAt[name] = now;
                    muted.insert(name);
                    spawn({QStringLiteral("wpctl"), QStringLiteral("set-mute"), QString::number(id), QStringLiteral("1")});
                }
            }
        } else if (!muted.empty() && !objects.empty()) {
            for (const auto &[id, node] : sources("microphone"))
                if (muted.count(nodeName(id, *node)))
                    spawn({QStringLiteral("wpctl"), QStringLiteral("set-mute"), QString::number(id), QStringLiteral("0")});
            muted.clear();
        }
    }

    void update()
    {
        blockedState();
        enforce();
        const double now = wallClock();
        std::vector<Use> found;
        auto slot = [&found](const std::string &device, const App &app) -> Use & {
            for (Use &u : found)
                if (u.device == device && u.app.id == app.id)
                    return u;
            Use u;
            u.app = app;
            u.device = device;
            found.push_back(std::move(u));
            return found.back();
        };
        for (const PwUse &u : uses(true)) {
            // Counted once its client arrives, a moment later, so it is not
            // first logged under a stand-in name and then again correctly.
            if (blocked(u.device) || u.clientPending)
                continue;
            const Object &sp = *u.streamProps;
            const Value *pidValue = pyjson::get(*u.client, "pipewire.sec.pid");
            if (!pidValue || !pyjson::truthy(*pidValue))
                pidValue = pyjson::get(sp, "application.process.id");
            std::int64_t pid = pidValue && pyjson::truthy(*pidValue) ? pyjson::toInt(*pidValue).value_or(0) : 0;
            bool nameOnly = false;
            if (pid && PLUMBING.count(comm(pid))) {
                // PipeWire's own streams (a filter between a microphone and
                // an app, a loopback) are not an app; the app on the far side
                // is counted. They carry no client.api.
                if (propStr(sp, "client.api") != "pipewire-pulse" && propStr(*u.client, "client.api") != "pipewire-pulse")
                    continue;
                // Every PulseAudio app (Firefox, Chrome, Zoom, Discord) talks
                // to PipeWire through pipewire-pulse, so the connection's pid
                // is pipewire-pulse's. The app's own pid is in the stream's
                // properties, copied from its PulseAudio proplist.
                pid = appPid(sp, *u.client);
                // The proplist is the app's own word: one giving no pid, or
                // PipeWire's, is still reading the microphone, so it is
                // named by what it calls itself rather than left unlit. A
                // Flatpak app gives its pid inside the sandbox, which here is
                // some other account's process, usually a kernel thread.
                if (!pid || PLUMBING.count(comm(pid)) || !mine(pid)) {
                    pid = 0;
                    nameOnly = true;
                }
            }
            if (pid > 0 && exited(pid))
                continue;
            Object merged = *u.client;
            for (const auto &[k, v] : sp)
                if (k.starts_with("application.") || k.starts_with("pipewire.access"))
                    merged[k] = v;
            Use &use = slot(u.device, nameOnly ? named(apps, merged) : who(pid, apps, merged));
            use.nodes.push_back(u.stream);
            if (pid)
                use.pids.push_back(pid);
        }
        for (const auto &[pid, paths] : raw) {
            const App app = who(pid, apps);
            for (const std::string &path : paths) {
                auto device = nodes.find(path);
                if (device == nodes.end())
                    continue;
                Use &use = slot(device->second, app);
                use.raw = true;
                use.hasPaths = true;
                use.paths.push_back(path);
                if (std::find(use.pids.begin(), use.pids.end(), pid) == use.pids.end())
                    use.pids.push_back(pid);
            }
        }
        std::vector<Use> next;
        for (Use &use : found) {
            const Use *old = nullptr;
            for (const Use &a : active)
                if (a.device == use.device && a.app.id == use.app.id)
                    old = &a;
            use.since = old ? old->since : pyjson::round3(now);
            if (old) {
                use.key = old->key;
            } else {
                const std::string text = use.device + "|" + use.app.id + "|" + pyjson::floatRepr(use.since);
                use.key = QCryptographicHash::hash(QByteArray::fromStdString(text), QCryptographicHash::Sha1)
                              .toHex()
                              .left(16)
                              .toStdString();
            }
            use.seen = pyjson::round3(now);
            next.push_back(use);
            if (!old)
                history(use, std::nullopt);
        }
        for (const Use &use : active) {
            const bool still = std::any_of(next.begin(), next.end(), [&use](const Use &n) { return n.key == use.key; });
            if (!still) {
                history(use, now);
                last[use.device] = Object{{"app", use.app.app}, {"t", pyjson::round3(now)}};
            }
        }
        active = std::move(next);
        publish();
    }

    void history(const Use &use, std::optional<double> end)
    {
        Object record{{"device", use.device}, {"app", use.app.app}, {"id", use.app.id}, {"start", use.since},
                      {"key", use.key}, {"how", use.raw && use.nodes.empty() ? "device" : "pipewire"}};
        if (end)
            record["end"] = pyjson::round3(*end);
        say("USE " + pyjson::dumps(record));
    }

    // The same record for a use read back from the memory file, whatever
    // its values turned out to be.
    void historyOf(const Object &use, const Value &end)
    {
        Object record;
        using Field = std::pair<const char *, const char *>;
        for (const auto &[field, from] : {Field{"device", "device"}, Field{"app", "app"}, Field{"id", "id"},
                                          Field{"start", "since"}, Field{"key", "key"}}) {
            const Value *v = pyjson::get(use, from);
            if (!v)
                fatal(std::string("memory: open use without ") + from);
            record[field] = *v;
        }
        const Value *rawValue = pyjson::get(use, "raw");
        const Value *nodesValue = pyjson::get(use, "nodes");
        const bool device = rawValue && pyjson::truthy(*rawValue) && !(nodesValue && pyjson::truthy(*nodesValue));
        record["how"] = device ? "device" : "pipewire";
        if (auto d = end.real())
            record["end"] = pyjson::round3(*d);
        else if (auto i = end.integer())
            record["end"] = *i;
        else if (auto b = end.boolean())
            record["end"] = std::int64_t(*b);
        else
            fatal("memory: open use without a time");
        say("USE " + pyjson::dumps(record));
    }

    void publish()
    {
        Object devices;
        for (const char *d : DEVICES) {
            std::vector<const Use *> list;
            for (const Use &u : active)
                if (u.device == d)
                    list.push_back(&u);
            std::stable_sort(list.begin(), list.end(), [](const Use *a, const Use *b) { return a->since < b->since; });
            Array uses;
            for (const Use *u : list)
                uses.push_back(Object{{"key", u->key}, {"app", u->app.app}, {"icon", u->app.icon}, {"since", u->since},
                                      {"device", d}, {"stoppable", u->stoppable()},
                                      {"nodes", Array(u->nodes.begin(), u->nodes.end())}, {"raw", u->raw}});
            const bool camera = std::strcmp(d, "camera") == 0;
            const Value *lastUse = pyjson::get(last, d);
            devices[d] = Object{{"uses", std::move(uses)}, {"blocked", blocked(d) || (camera && maximum)},
                                {"maximum", camera && maximum}, {"last", lastUse ? *lastUse : Value()}};
        }
        Object state{{"devices", std::move(devices)}};
        Object previous = readJson(STATE);
        previous.erase("version");
        const bool changed = !pyjson::equal(Value(previous), Value(state));
        if (changed) {
            ++version;
            state["version"] = version;
            if (!writeJson(STATE, state))
                fatal("cannot write " + STATE);
        }
        if (changed || (!active.empty() && monotonic() - memoryAt > 60) || muted != savedMuted) {
            savedMuted = muted;
            memoryAt = monotonic();
            if (!writeJson(MEMORY, memoryFile()))
                fatal("cannot write " + MEMORY);
        }
    }

    Value memoryFile() const
    {
        Object open;
        for (const Use &u : active)
            open[u.key] = u.full();
        return Object{{"last", last}, {"open", std::move(open)}, {"muted", Array(muted.begin(), muted.end())}};
    }

    [[noreturn]] void stop()
    {
        const double now = wallClock();
        for (const Use &use : active) {
            history(use, now);
            last[use.device] = Object{{"app", use.app.app}, {"t", pyjson::round3(now)}};
        }
        active.clear();
        if (writeJson(MEMORY, memoryFile()))
            ::unlink(STATE.c_str());
        if (proc)
            proc->terminate();
        std::fflush(stdout);
        // Not exit(): QProcess's destructors would kill and wait for the
        // commands still running, which the Python version left to finish.
        _exit(0);
    }
};

int wait(const std::string &version)
{
    Inotify notify;
    notify.add(RUNTIME, IN_MOVED_TO | IN_CREATE | IN_DELETE);
    const double deadline = monotonic() + 600;
    while (true) {
        const Object state = readJson(STATE);
        const Value *v = pyjson::get(state, "version");
        const std::string current = v ? pyjson::str(*v) : "";
        if (current != version || monotonic() > deadline) {
            say(pyjson::dumps(state));
            return 0;
        }
        pollfd p{notify.fd, POLLIN, 0};
        const double timeout = std::max(1.0, deadline - monotonic());
        ::poll(&p, 1, int(std::ceil(timeout * 1000)));
        notify.read();
    }
}

int stop(const std::string &key)
{
    const Object state = readJson(STATE);
    const Value *devices = pyjson::get(state, "devices");
    std::optional<Object> use;
    if (devices) {
        // Where Python would raise, the answer is the same exit code 1.
        if (!devices->obj())
            return 1;
        for (const auto &[_, d] : *devices->obj()) {
            if (!d.obj())
                return 1;
            const Value *uses = pyjson::get(d, "uses");
            if (!uses)
                continue;
            if (!uses->arr()) {
                if (pyjson::truthy(*uses))
                    return 1;
                continue;
            }
            for (const Value &u : *uses->arr()) {
                if (!u.obj())
                    return 1;
                const Value *k = pyjson::get(u, "key");
                if (k && pyjson::equal(*k, Value(key)))
                    use = *u.obj();
            }
        }
    }
    if (!use)
        return 1;
    bool ok = true;
    const Value *nodeList = pyjson::get(*use, "nodes");
    if (nodeList && pyjson::truthy(*nodeList)) {
        if (!nodeList->arr())
            return 1;
        for (const Value &node : *nodeList->arr()) {
            const auto id = pyjson::toInt(node);
            if (!id)
                return 1;
            ok = pw({QStringLiteral("pw-cli"), QStringLiteral("destroy"), QString::number(*id)}) && ok;
        }
    }
    const Value *rawValue = pyjson::get(*use, "raw");
    const Value *device = pyjson::get(*use, "device");
    if (rawValue && pyjson::truthy(*rawValue) && device && pyjson::equal(*device, "camera"))
        ok = pw({QStringLiteral("pkexec"), BLOCK_HELPER, QStringLiteral("release"), QStringLiteral("camera")}) && ok;
    return ok ? 0 : 1;
}

// re.match(r"^[0-9a-f]{16}$", key), whose $ also takes a final newline.
bool keyShaped(const std::string &key)
{
    std::string_view k = key;
    if (k.size() == 17 && k.back() == '\n')
        k.remove_suffix(1);
    return k.size() == 16 && k.find_first_not_of("0123456789abcdef") == std::string_view::npos;
}

} // namespace

int main(int argc, char **argv)
{
    // As in Python: a closed pipe is an error to handle, not a death.
    ::signal(SIGPIPE, SIG_IGN);

    RUNTIME = env("XDG_RUNTIME_DIR");
    if (RUNTIME.empty())
        RUNTIME = "/tmp";
    STATE = pathJoin(RUNTIME, "wildos-camera-mic.json");
    std::string stateHome = env("XDG_STATE_HOME");
    if (stateHome.empty())
        stateHome = expandHome("/.local/state");
    MEMORY = pathJoin(pathJoin(stateHome, "wildos"), "camera-mic.json");

    const std::string what = argc > 1 ? argv[1] : "";
    if (what == "watch") {
        QCoreApplication app(argc, argv);
        Watcher watcher;
        watcher.run();
        return app.exec();
    }
    if (what == "wait" && argc == 3)
        return wait(argv[2]);
    if (what == "stop" && argc == 3 && keyShaped(argv[2])) {
        QCoreApplication app(argc, argv);
        return stop(argv[2]);
    }
    std::fprintf(stderr, "%s\n", USAGE);
    return 2;
}
