#!/usr/bin/python3
"""Two linked PCs carrying Ganger, at home and over a VPN, with the real
daemon on each.

Each PC is a network namespace with a session bus, data folder and stand-in
Ganger of its own. They start on one home network. Then one of them moves to
a network where nothing gets through but its WireGuard tunnel home. Both have
the firewall rules settings-firewall makes for where they are. No root is
needed, and nothing touches this PC's own network, bus or linked devices.

    python3 -I tests/ganger.py <build dir> [--old DIR]

--old names a folder with an earlier wildos-link in it, to check that one
still links and works as before.
"""

import base64
import hashlib
import importlib.machinery
import importlib.util
import json
import os
import queue
import select
import shutil
import signal
import socket
import ssl
import struct
import subprocess
import sys
import tempfile
import threading
import time

HERE = os.path.dirname(os.path.abspath(__file__))
FIREWALL = os.path.join(HERE, "..", "..", "wildos-settings", "data", "settings-firewall")
MB = 1024 * 1024
failures = 0


def check(ok, what):
    global failures
    print("%s %s" % ("ok  " if ok else "FAIL", what), flush=True)
    failures += 0 if ok else 1


def wait(condition, seconds=10):
    end = time.time() + seconds
    while time.time() < end:
        value = condition()
        if value:
            return value
        time.sleep(0.05)
    return condition()


def sh(*args, **options):
    return subprocess.run(args, check=True, capture_output=True, text=True, **options).stdout


# WireGuard, set up over netlink: its own tool may not be installed.

def attribute(kind, data):
    return struct.pack("HH", 4 + len(data), kind) + data + b"\0" * (-len(data) % 4)


def genl(sock, family, command, version, attributes):
    body = struct.pack("BBH", command, version, 0) + attributes
    sock.send(struct.pack("IHHII", 16 + len(body), family, 5, 1, 0) + body)
    reply = sock.recv(65536)
    kind = struct.unpack_from("H", reply, 4)[0]
    if kind == 2 and struct.unpack_from("i", reply, 16)[0]:
        raise OSError(-struct.unpack_from("i", reply, 16)[0], "netlink")
    if kind != 2:
        sock.recv(65536)
    return reply


def wireguard(settings):
    sock = socket.socket(socket.AF_NETLINK, socket.SOCK_RAW, 16)
    reply = genl(sock, 16, 3, 1, attribute(2, b"wireguard\0"))
    at, family = 20, None
    while at < len(reply):
        size, kind = struct.unpack_from("HH", reply, at)
        if kind == 1:
            family = struct.unpack_from("H", reply, at + 4)[0]
        at += (size + 3) & ~3
    peer = attribute(1, base64.b64decode(settings["peer"]))
    if settings.get("endpoint"):
        host, port = settings["endpoint"]
        peer += attribute(4, struct.pack("=H", socket.AF_INET) + struct.pack("!H", port) + socket.inet_aton(host) + b"\0" * 8)
        peer += attribute(5, struct.pack("H", 1))
    allowed = attribute(1, struct.pack("H", socket.AF_INET)) + attribute(2, socket.inet_aton(settings["allowed"])) + attribute(3, b"\x20")
    peer += attribute(9 | 0x8000, attribute(0x8000, allowed))
    genl(sock, family, 1, 1, attribute(2, b"wg0\0") + attribute(3, base64.b64decode(settings["key"])) + attribute(6, struct.pack("H", 51820))
         + attribute(8 | 0x8000, attribute(0x8000, peer)))


def x25519():
    private = subprocess.run(["openssl", "genpkey", "-algorithm", "X25519", "-outform", "DER"], check=True, capture_output=True).stdout
    public = subprocess.run(["openssl", "pkey", "-inform", "DER", "-pubout", "-outform", "DER"], input=private, check=True, capture_output=True).stdout
    return base64.b64encode(private[-32:]).decode(), base64.b64encode(public[-32:]).decode()


class Stream:
    """One connection to the stand-in Ganger, after its first line."""

    def __init__(self, sock, first, rest):
        self.sock, self.first, self.rest = sock, first, rest

    def read(self, size=-1, seconds=30):
        """size bytes, or all there is until the end."""
        out, self.rest = bytearray(self.rest), b""
        self.sock.settimeout(seconds)
        while size < 0 or len(out) < size:
            data = self.sock.recv(MB if size < 0 else min(MB, size - len(out)))
            if not data:
                break
            out += data
        return bytes(out)

    def ended(self, seconds=5):
        self.sock.settimeout(seconds)
        try:
            while self.sock.recv(MB):
                pass
            return True
        except ConnectionError:
            return True
        except TimeoutError:
            return False


class Ganger:
    """Listens on link.sock as Ganger does."""

    def __init__(self, folder):
        self.folder = folder
        os.makedirs(folder, 0o700)
        self.server = None
        self.start()

    def start(self):
        with open(self.folder + "/server-id", "w", encoding="utf-8") as f:
            f.write("test")
        self.control, self.said, self.numbers = None, [], 0
        self.incoming, self.opened, self.sockets = queue.Queue(), {}, []
        path = self.folder + "/link.sock"
        self.server = socket.socket(socket.AF_UNIX)
        self.server.bind(path)
        os.chmod(path, 0o600)
        self.server.listen(256)
        threading.Thread(target=self.accept, args=(self.server,), daemon=True).start()

    def stop(self, uninstall=False):
        self.server.shutdown(socket.SHUT_RDWR)
        self.server.close()
        os.unlink(self.folder + "/link.sock")
        for sock in self.sockets:
            try:
                sock.shutdown(socket.SHUT_RDWR)
            except OSError:
                pass
            sock.close()
        if uninstall:
            os.unlink(self.folder + "/server-id")

    def accept(self, server):
        while True:
            try:
                sock, _ = server.accept()
            except OSError:
                return
            self.sockets.append(sock)
            threading.Thread(target=self.serve, args=(sock,), daemon=True).start()

    def serve(self, sock):
        text = b""
        while b"\n" not in text:
            data = sock.recv(65536)
            if not data:
                return
            text += data
        line, rest = text.split(b"\n", 1)
        first = json.loads(line)
        if first["type"] == "control":
            self.control = sock
            self.hello = first
            while True:
                while b"\n" in rest:
                    line, rest = rest.split(b"\n", 1)
                    self.said.append(json.loads(line))
                try:
                    data = sock.recv(65536)
                except OSError:
                    return
                if not data:
                    return
                rest += data
        elif first["type"] == "stream":
            self.opened[first["stream"]] = Stream(sock, first, rest)
        else:
            self.incoming.put(Stream(sock, first, rest))

    def say(self, message):
        self.control.sendall(json.dumps(message).encode() + b"\n")

    def device(self):
        """The other PC, as last told."""
        for message in reversed(self.said):
            if message["type"] == "devices":
                return next((d for d in message["devices"] if d["type"] != "phone"), None)
        return None

    def open(self, device, kind="host", seconds=10):
        """A stream there, or the error."""
        self.numbers += 1
        number = self.numbers
        self.say({"type": "open", "stream": number, "device": device, "first": {"kind": kind}})

        def answer():
            if number in self.opened:
                return self.opened.pop(number)
            for message in self.said:
                if message["type"] == "failed" and message["stream"] == number:
                    return message["error"]
            return None
        return wait(answer, seconds)

    def packets(self, kind):
        return [m["packet"]["body"] for m in list(self.said) if m["type"] == "packet" and m["packet"]["type"] == kind]


class Pc:
    def __init__(self, name, root, build):
        self.name, self.dir, self.build = name, os.path.join(root, name), build
        os.makedirs(self.dir + "/home/.local/share")
        os.chmod(self.dir, 0o700)
        os.makedirs(self.dir + "/home/Downloads")
        self.data = self.dir + "/home/.local/share/wildos-link"
        self.ganger = Ganger(self.dir + "/ganger")
        # /sys shows the interfaces of whoever mounted it, and the daemon
        # looks there.
        self.space = subprocess.Popen(["unshare", "-n", "-m", "sh", "-c", 'mount -t sysfs sysfs /sys && : > "$1"; exec sleep infinity', "sh", self.dir + "/up"])
        if not wait(lambda: os.path.exists(self.dir + "/up")):
            sys.exit("no network of its own for " + name)
        # Made up here and with no programs to start, so nothing of this
        # PC's own desktop is ever called on.
        with open(self.dir + "/bus.conf", "w", encoding="utf-8") as f:
            f.write('<busconfig><type>session</type><listen>unix:path=%s/bus</listen><policy context="default"><allow send_destination="*" eavesdrop="true"/>'
                    '<allow eavesdrop="true"/><allow own="*"/></policy></busconfig>' % self.dir)
        self.env = {"PATH": "/usr/sbin:/usr/bin:/sbin:/bin", "LANG": "C.UTF-8", "HOME": self.dir + "/home", "WILDOS_GANGER_HOME": self.ganger.folder,
                    "DBUS_SESSION_BUS_ADDRESS": "unix:path=%s/bus" % self.dir, "DBUS_SYSTEM_BUS_ADDRESS": "unix:path=/nowhere",
                    "XDG_RUNTIME_DIR": self.dir}
        self.bus = self.spawn("dbus-daemon", "--config-file=%s/bus.conf" % self.dir, "--nofork")
        wait(lambda: os.path.exists(self.dir + "/bus"))
        self.daemon = None

    def spawn(self, *args, out=subprocess.DEVNULL):
        return subprocess.Popen(["nsenter", "-t", str(self.space.pid), "-n", "-m"] + list(args), env=self.env, stdout=out, stderr=out)

    def run(self, *args, **options):
        return subprocess.run(["nsenter", "-t", str(self.space.pid), "-n", "-m"] + list(args), env=self.env, capture_output=True, text=True, **options)

    def ip(self, *args):
        p = self.run("ip", *args)
        if p.returncode:
            sys.exit("%s: ip %s: %s" % (self.name, " ".join(args), p.stderr))

    def start(self, build=None):
        log = open(self.dir + "/link.log", "a", encoding="utf-8")
        self.daemon = self.spawn((build or self.build) + "/wildos-link", "--type", "desktop", out=log)
        wait(lambda: self.call("org.freedesktop.DBus.Properties.Get", "org.wildos.Link", "DeviceName").returncode == 0)

    def stop(self, how=signal.SIGTERM):
        self.daemon.send_signal(how)
        self.daemon.wait()

    def call(self, method, *args):
        return self.run("gdbus", "call", "--session", "--dest", "org.wildos.Link", "--object-path", "/org/wildos/Link", "--method",
                        method if "." in method else "org.wildos.Link." + method, *args)

    def memory(self):
        with open("/proc/%d/status" % self.daemon.pid, encoding="utf-8") as f:
            return int(next(line for line in f if line.startswith("VmRSS")).split()[1]) * 1024

    def firewall(self, fw, trust, dev, network):
        """What settings-firewall would load here."""
        cfg = json.loads(json.dumps(fw.DEFAULT))
        cfg["networks"]["u"] = trust
        # As anybody opens it whose WireGuard is called from outside.
        cfg["rules"].append({"id": "1", "name": "WireGuard", "port": 51820, "proto": "udp", "scope": "anyone"})
        net = {"uuid": "u", "name": "Net", "type": "802-3-ethernet", "device": dev, "shared": False, "v4": [network], "v6": [], "gateways": []}
        fw.PHONE_LINK = self.build + "/wildos-link"
        fw.run = lambda args, **_: self.run(*args)
        rules = fw.ruleset(cfg, "standard", [net], [], [], fw.own_vpns())
        p = self.run("nft", "-f", "-", input=rules)
        if p.returncode:
            sys.exit("the firewall did not load: " + p.stderr)
        return rules


def reads_all(stream, expected, results):
    data = stream.read(expected)
    results.append(hashlib.sha256(data).hexdigest())


def both_ways(one, other, size):
    """size random bytes each way at once. Whether they arrived whole."""
    there, back, results, sums = os.urandom(size), os.urandom(size), [], []
    threads = [threading.Thread(target=reads_all, args=(other, size, results)), threading.Thread(target=reads_all, args=(one, size, sums)),
               threading.Thread(target=one.sock.sendall, args=(there,)), threading.Thread(target=other.sock.sendall, args=(back,))]
    for stream in (one, other):
        stream.sock.settimeout(120)
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    return results == [hashlib.sha256(there).hexdigest()] and sums == [hashlib.sha256(back).hexdigest()]


def stuff(stream, most):
    """Writes until nothing more is taken for two seconds."""
    data, sent = os.urandom(MB), 0
    digest = hashlib.sha256()
    stream.sock.setblocking(False)
    while sent < most and select.select([], [stream.sock], [], 2)[1]:
        try:
            n = stream.sock.send(data)
        except BlockingIOError:
            continue
        digest.update(data[:n])
        sent += n
    return sent, digest.hexdigest()


class Raw:
    """A device by hand, with OpenSSL as Python has it, so it can do what
    the daemon would not."""

    def __init__(self, pc, folder, host, port=1716):
        cert = pc.dir + "/raw.pem"
        subprocess.run(["openssl", "req", "-x509", "-new", "-key", folder + "/secret-identity", "-subj", "/CN=raw", "-days", "30", "-out", cert],
                       check=True, capture_output=True)
        context = ssl.SSLContext(ssl.PROTOCOL_TLS_CLIENT)
        context.check_hostname, context.verify_mode = False, ssl.CERT_NONE
        context.load_cert_chain(cert, folder + "/secret-identity")
        self.sock = context.wrap_socket(dial(pc, host, port))
        self.sock.settimeout(5)

    def say(self, kind, body):
        self.sock.sendall(json.dumps({"id": 1, "type": kind, "body": body}).encode() + b"\n")

    def rest(self):
        """Everything until the other side closes, or None if it does not."""
        out = b""
        try:
            while data := self.sock.recv(65536):
                out += data
        except TimeoutError:
            return None
        except (ssl.SSLError, ConnectionError):
            pass
        return out


def dial(pc, host, port, seconds=2):
    """A connection made in that PC's namespace."""
    here, there = socket.socketpair(socket.AF_UNIX, socket.SOCK_STREAM)
    code = ("import socket,sys\nt=socket.socket(fileno=int(sys.argv[1]))\ntry:\n s=socket.create_connection((sys.argv[2],int(sys.argv[3])),float(sys.argv[4]))\n"
            " s.setblocking(True)\n socket.send_fds(t,[b'k'],[s.fileno()])\nexcept OSError:\n t.send(b'n')\n")
    subprocess.run(["nsenter", "-t", str(pc.space.pid), "-n", "-m", sys.executable, "-I", "-c", code, str(there.fileno()), host, str(port), str(seconds)],
                   pass_fds=[there.fileno()], check=True)
    answer, fds, _, _ = socket.recv_fds(here, 1, 1)
    if answer != b"k":
        raise ConnectionError("%s:%s cannot be reached" % (host, port))
    return socket.socket(fileno=fds[0])


def reachable(pc, host, port):
    try:
        dial(pc, host, port).close()
        return True
    except ConnectionError:
        return False


def listen(pc, port):
    """Something else that PC runs, for the firewall to keep in."""
    server = pc.spawn(sys.executable, "-I", "-c", "import socket,time\ns=socket.create_server(('',%d))\ntime.sleep(600)" % port)
    wait(lambda: reachable(pc, "127.0.0.1", port))
    return server


def networks(a, b):
    sh("ip", "link", "set", "lo", "up")
    sh("ip", "link", "add", "home0", "type", "bridge")
    sh("ip", "addr", "add", "192.168.50.1/24", "brd", "+", "dev", "home0")
    sh("ip", "link", "set", "home0", "up")
    for pc, address in ((a, "192.168.50.10"), (b, "192.168.50.11")):
        sh("ip", "link", "add", pc.name, "type", "veth", "peer", "name", "lan0", "netns", str(pc.space.pid))
        sh("ip", "link", "set", pc.name, "master", "home0", "up")
        pc.ip("link", "set", "lo", "up")
        pc.ip("addr", "add", address + "/24", "brd", "+", "dev", "lan0")
        pc.ip("link", "set", "lan0", "up")
        pc.ip("route", "add", "default", "via", "192.168.50.1")
    with open("/proc/sys/net/ipv4/ip_forward", "w", encoding="utf-8") as f:
        f.write("1")
    # The internet between a cafe and home: only WireGuard's port at home is
    # passed on, as on a router.
    sh("nft", "-f", "-", input="table inet between { chain forward { type filter hook forward priority 0; policy drop;\n"
       "meta l4proto udp th dport 51820 accept\nmeta l4proto udp th sport 51820 accept\niifname \"home0\" oifname \"home0\" accept\n}\n}\n")
    keys = {pc.name: x25519() for pc in (a, b)}
    for pc, other, address, peer in ((a, b, "10.88.0.1", "10.88.0.2"), (b, a, "10.88.0.2", "10.88.0.1")):
        pc.ip("link", "add", "wg0", "type", "wireguard")
        settings = {"key": keys[pc.name][0], "peer": keys[other.name][1], "allowed": peer, "endpoint": ("192.168.50.10", 51820) if pc is b else None}
        p = pc.run(sys.executable, "-I", os.path.abspath(__file__), "--wireguard", json.dumps(settings))
        if p.returncode:
            sys.exit("no WireGuard: " + p.stderr)
        pc.ip("addr", "add", address + "/24", "dev", "wg0")
        pc.ip("link", "set", "wg0", "up")


def tunnel_bytes(pc):
    return int(pc.run("cat", "/proc/net/dev").stdout.split("wg0:")[1].split()[8])


def main():
    build = os.path.abspath(sys.argv[1])
    old = os.path.abspath(sys.argv[sys.argv.index("--old") + 1]) if "--old" in sys.argv else None
    root = tempfile.mkdtemp(prefix="wl-", dir=os.environ.get("WILDOS_LINK_SCRATCH"))
    loader = importlib.machinery.SourceFileLoader("settings_firewall", FIREWALL)
    fw = importlib.util.module_from_spec(importlib.util.spec_from_loader("settings_firewall", loader))
    sys.dont_write_bytecode = True
    loader.exec_module(fw)

    a, b = Pc("pc-a", root, build), Pc("pc-b", root, build)
    sh(build + "/wildos-link-peer", "--type", "desktop", "--dir", a.data, "link", b.data)
    networks(a, b)
    for pc in (a, b):
        pc.firewall(fw, "home", "lan0", "192.168.50.0/24")
    # What the network itself hears.
    ear = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    ear.setsockopt(socket.SOL_SOCKET, socket.SO_BROADCAST, 1)
    ear.bind(("", 1718))
    ear.settimeout(0.2)
    for pc in (a, b):
        pc.start()

    print("At home")
    ga, gb = a.ganger, b.ganger
    ok = wait(lambda: (ga.device() or {}).get("usable") and (gb.device() or {}).get("usable") and ga.device()["ganger"] and gb.device()["ganger"], 40)
    check(ok, "two linked PCs find each other and each tells its Ganger so")
    if not ok:
        return
    A, B = gb.device()["id"], ga.device()["id"]
    check(ga.hello == {"type": "control", "version": 1} and ga.device()["via"] == "network" and ga.device()["connected"]
          and set(ga.said[0]["self"]) == {"id", "name", "type"} and ga.said[0]["self"]["id"] == A, "with who it is and that this is the home network")
    heard = b""
    try:
        while True:
            heard += ear.recv(2048)
    except TimeoutError:
        pass
    check(b"wildos.discover.query" in heard and b"addresses" not in heard and b"192.168" not in heard and b"10.88" not in heard,
          "no address is ever in a broadcast")
    with open(b.data + "/devices.json", encoding="utf-8") as f:
        kept = json.load(f)[0]
    check(kept["addresses"] == ["192.168.50.10", "10.88.0.1"], "pc-b keeps where pc-a can be reached, its network first and then its VPN")
    device = a.call("Device", B).stdout
    check("'via': <'network'>" in device and "'ganger'" in device.split("'features'")[1].split("]")[0], "org.wildos.Link says the same")
    # Only one of them was called, and that one must not write it as IPv6.
    check("'address': <'192.168.50.11'>" in device and "'address': <'192.168.50.10'>" in b.call("Device", A).stdout,
          "each knows the other by its plain address, whoever called")

    for kind in ("host", "share"):
        one = ga.open(B, kind)
        other = gb.incoming.get(timeout=5)
        check(other.first == {"type": "incoming", "device": A, "name": other.first["name"], "deviceType": other.first["deviceType"], "first": {"kind": kind}}
              and other.first["deviceType"] in ("laptop", "desktop"), "%s: a stream pc-a's Ganger opens reaches pc-b's, with who it is from" % kind)
        started = time.time()
        check(both_ways(one, other, 64 * MB), "%s: 64 MB each way at once arrives whole (%.1f s)" % (kind, time.time() - started))

        one.sock.sendall(b"question")
        one.sock.shutdown(socket.SHUT_WR)
        asked = other.read()
        answer = os.urandom(3 * MB)
        threading.Thread(target=lambda: (other.sock.sendall(answer), other.sock.close())).start()
        check(asked == b"question" and one.read() == answer, "%s: one half can end and the other go on" % kind)

    for writer, reader, kind in ((ga, gb, "host"), (gb, ga, "share")):
        near = writer.open(B if writer is ga else A, kind)
        far = reader.incoming.get(timeout=5)
        before = [pc.memory() for pc in (a, b)]
        sent, digest = stuff(near, 400 * MB)
        grown = [pc.memory() - m for pc, m in zip((a, b), before)]
        check(sent < 100 * MB and max(grown) < 4 * MB, "a reader that stops makes the writer wait: %.1f MB on the way, the daemons grew %.1f and %.1f MB"
              % (sent / MB, grown[0] / MB, grown[1] / MB))
        near.sock.shutdown(socket.SHUT_WR)
        check(hashlib.sha256(far.read()).hexdigest() == digest, "and it all arrives once it reads again")
        far.sock.close()

    streams = [(ga.open(B, ("host", "share")[i % 2]), gb.incoming.get(timeout=5)) for i in range(50)]
    results = []
    threads = [threading.Thread(target=lambda p=pair: results.append(both_ways(p[0], p[1], MB))) for pair in streams]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    check(results == [True] * 50, "50 streams at once, 1 MB each way in each")
    ga.say({"type": "packet", "device": B, "packet": {"type": "wildos.ganger.alert", "body": {"id": "7"}}})
    gb.say({"type": "packet", "device": A, "packet": {"type": "wildos.ganger.alert.clear", "body": {"id": "7"}}})
    check(wait(lambda: gb.packets("wildos.ganger.alert") == [{"id": "7"}] and ga.packets("wildos.ganger.alert.clear") == [{"id": "7"}]),
          "packets go both ways")
    ga.say({"type": "packet", "device": B, "packet": {"type": "kdeconnect.clipboard", "body": {"content": "x"}}})
    p = a.call("Send", B, "wildos.ganger.alert", "{}")
    check("InvalidArgument" in p.stderr, "another program cannot send them over D-Bus")

    print("Switched off")
    a.call("SetFeature", B, "ganger", "false")
    check(all(s.ended() for s in streams[0]) and all(s.ended() for s in streams[-1]), "switching it off on pc-a ends what is open, on both")
    check(all(ga.open(B, kind) == "off" and gb.open(A, kind) == "off" for kind in ("host", "share")), "and nothing opens from either side")
    a.call("SetFeature", B, "ganger", "true")
    check(isinstance(wait(lambda: ga.device()["usable"] and ga.open(B)), Stream) and gb.incoming.get(timeout=5), "on again, it does")

    # pc-a by hand, with its key, to say what the daemon never would.
    a.stop()
    wait(lambda: not gb.device()["connected"])
    check(gb.open(A) == "offline", "with pc-a's link gone, pc-b's Ganger hears offline")
    raw = Raw(a, a.data, "192.168.50.11")
    many = ["10.1.0.%d" % i for i in range(1, 100)]
    raw.say("wildos.identity", {"deviceName": "a", "deviceType": "desktop", "protocolVersion": 1, "features": ["share"], "port": 1716, "addresses": many})
    wait(lambda: gb.device()["connected"])
    with open(b.data + "/devices.json", encoding="utf-8") as f:
        check(json.load(f)[0]["addresses"] == many[:16], "of 99 addresses 16 are kept")
    gb.said = gb.said[-1:]
    raw.say("wildos.ganger.alert", {"id": "sneaked"})
    stream = Raw(a, a.data, "192.168.50.11")
    stream.say("wildos.ganger.stream", {"kind": "phone"})
    got = stream.rest()
    check(got == b"" and gb.incoming.empty() and not gb.packets("wildos.ganger.alert"),
          "a device with its own switch off gets nothing through, whatever it sends")
    raw.say("wildos.identity", {"deviceName": "a", "deviceType": "desktop", "protocolVersion": 1, "features": ["ganger"], "port": 1716})
    wait(lambda: gb.device()["usable"])
    check(gb.device()["usable"] and not gb.device()["ganger"], "a PC without Ganger is told apart from one with it")
    stream = Raw(a, a.data, "192.168.50.11")
    stream.say("wildos.ganger.stream", {"kind": "phone"})
    inside = gb.incoming.get(timeout=5)
    inside.sock.sendall(b"hello\n")
    inside.sock.close()
    check(stream.rest() == b"hello\n", "another TLS program can open one while the switch is on")
    raw.sock.close()
    sh(build + "/wildos-link-peer", "--type", "desktop", "--dir", root + "/stranger", "link", root + "/nobody")
    got = Raw(a, root + "/stranger", "192.168.50.11")
    got.say("wildos.ganger.stream", {"kind": "phone"})
    got.rest()
    check(gb.incoming.empty(), "a stranger's key opens nothing")
    a.start()
    check(wait(lambda: ga.device() and ga.device()["usable"] and gb.device()["usable"], 40), "pc-a is back")

    print("A phone")
    phone = root + "/phone"
    sh(build + "/wildos-link-peer", "--type", "phone", "--dir", phone, "link", a.data)
    a.stop()
    a.start()
    wait(lambda: ga.device() and gb.device()["usable"], 40)

    def as_phone(script):
        with open(root + "/script", "w", encoding="utf-8") as f:
            f.write(script)
        with open(phone + "/devices.json", encoding="utf-8") as f:
            devices = json.load(f)
        devices[0]["address"] = "127.0.0.1"
        with open(phone + "/devices.json", "w", encoding="utf-8") as f:
            json.dump(devices, f)
        return a.run(build + "/wildos-link-peer", "--dir", phone, "run", root + "/script", timeout=30).stdout
    said = as_phone('open {"kind":"phone"}\nsend wildos.ganger.test {}\nwait 1\nquit\n')
    check("did not open" in said and "not sent" in said and ga.incoming.empty() and not ga.packets("wildos.ganger.test"),
          "its switch starts off, and nothing passes")
    # Left on from here, as the peer keeps it.
    said = as_phone('feature ganger on\nwait 1\nopen {"kind":"host"}\nwait 1\nopen {"kind":"share"}\nwait 1\nquit\n')
    check(said.count("stream open") == 2 and said.count("stream closed") == 2 and "<- stream:" not in said and ga.incoming.empty(),
          "host and share are refused from it, without a byte")
    said = as_phone('open {"kind":"phone"}\nwait 1\nopen {"kind":"preview","job":"j","port":5173}\nwait 1\nquit\n')
    kinds = [ga.incoming.get(timeout=5).first for _ in range(2)]
    check([k["first"]["kind"] for k in kinds] == ["phone", "preview"] and kinds[0]["deviceType"] == "phone", "phone and preview reach Ganger")
    P = kinds[0]["device"]
    a.call("Unpair", P)
    check(wait(lambda: len(ga.said[-1].get("devices", [])) == 1), "unpaired, it is gone from the list")

    print("Ganger comes and goes")
    one, other = ga.open(B), gb.incoming.get(timeout=5)
    gb.stop()
    check(one.ended(), "pc-b's Ganger stopping ends the stream on pc-a")
    empty = [ga.open(B, kind) for kind in ("host", "share")]
    check(all(isinstance(s, Stream) and s.read(seconds=5) == b"" for s in empty), "with no Ganger there a stream closes without a byte")
    gb.start()
    started = time.time()
    check(wait(lambda: (gb.device() or {}).get("usable"), 35), "the control connection comes back when it does (%.1f s)" % (time.time() - started))
    one, other = ga.open(B), gb.incoming.get(timeout=5)
    check(both_ways(one, other, MB), "and streams work again")
    gb.stop(uninstall=True)
    check(wait(lambda: not ga.device()["ganger"], 35), "a PC that no longer has Ganger says so")
    gb.start()
    check(wait(lambda: ga.device()["ganger"] and gb.device()), "and again when it does")
    one, other = ga.open(B), gb.incoming.get(timeout=5)
    b.stop(signal.SIGKILL)
    check(one.ended() and other.ended(), "the link going away halfway ends both sides")
    b.start()
    check(wait(lambda: gb.device() and gb.device()["usable"] and ga.device()["usable"], 40), "and they link again")

    if old:
        print("With an older version on pc-b")
        b.stop()
        b.start(old)
        check(wait(lambda: ga.device()["connected"], 40) and not ga.device()["usable"], "it links, and Ganger is not offered")
        check(ga.open(B) == "off", "nor tried")
        with open(a.dir + "/file.bin", "wb") as f:
            f.write(os.urandom(5 * MB))
        p = a.run("python3", os.path.join(HERE, "linkctl.py"), "send", B, a.dir + "/file.bin")
        there = b.dir + "/home/Downloads/file.bin"
        same = wait(lambda: os.path.exists(there) and os.path.getsize(there) == 5 * MB and open(there, "rb").read() == open(a.dir + "/file.bin", "rb").read())
        check(same, "a file still arrives" + ("" if same else ": " + p.stderr))
        b.stop()
        b.start()
        check(wait(lambda: gb.device() and gb.device()["usable"], 40), "updated, they link as new ones do")

    print("Away from home")
    one, other = ga.open(B), gb.incoming.get(timeout=5)
    web = listen(a, 8000)
    b.ip("addr", "flush", "dev", "lan0")
    sh("ip", "link", "set", "pc-b", "nomaster")
    sh("ip", "addr", "add", "203.0.113.1/24", "dev", "pc-b")
    b.ip("addr", "add", "203.0.113.11/24", "brd", "+", "dev", "lan0")
    b.ip("route", "add", "default", "via", "203.0.113.1")
    b.firewall(fw, "public", "lan0", "203.0.113.0/24")
    started = time.time()
    check(wait(lambda: gb.device()["via"] == "vpn" and ga.device()["via"] == "vpn", 60), "pc-b finds pc-a over WireGuard (%.1f s), and both know it is a VPN"
          % (time.time() - started))
    check(one.ended() and other.ended(), "the stream from before ended on both")
    check(not reachable(b, "192.168.50.10", 1716) and reachable(b, "10.88.0.1", 1716), "there is no other way there")
    check("'via': <'vpn'>" in b.call("Device", A).stdout and "'address': <'10.88.0.1'>" in b.call("Device", A).stdout, "org.wildos.Link says vpn too")
    before = tunnel_bytes(a)
    for opener, taker, device, kind in ((ga, gb, B, "host"), (gb, ga, A, "share")):
        one = opener.open(device, kind)
        ok = isinstance(one, Stream) and both_ways(one, taker.incoming.get(timeout=5), 24 * MB)
        check(ok, "%s: 24 MB each way through a stream %s opened" % (kind, "pc-a" if opener is ga else "pc-b"))
    check(tunnel_bytes(a) - before > 48 * MB, "all of it through the tunnel (%d MB sent by pc-a)" % ((tunnel_bytes(a) - before) // MB))
    check(not reachable(b, "10.88.0.1", 8000) and not reachable(b, "10.88.0.1", 1717), "nothing else on pc-a opens to the VPN")
    try:
        socket.create_connection(("203.0.113.11", 1716), 2)
        check(False, "the public network pc-b is on cannot reach its link")
    except OSError:
        check(True, "the public network pc-b is on cannot reach its link")
    got = Raw(b, root + "/stranger", "10.88.0.1")
    got.say("wildos.offer", {"deviceName": "x", "filename": "x", "size": 1})
    check(got.rest() == b"", "nobody unlinked can offer a file over the VPN")
    b.stop()
    a.stop()
    a.start()
    b.start()
    check(wait(lambda: gb.device() and gb.device()["via"] == "vpn" and ga.device()["via"] == "vpn", 60), "after both restart they find each other over it again")
    web.kill()
    for pc in (a, b):
        pc.stop()
        pc.bus.kill()
        pc.space.kill()


if __name__ == "__main__":
    if sys.argv[1:2] == ["--wireguard"]:
        wireguard(json.loads(sys.argv[2]))
        sys.exit()
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    if os.environ.get("GANGER_TEST_INSIDE") != "1":
        if not all(shutil.which(p) for p in ("unshare", "nsenter", "openssl", "gdbus", "dbus-daemon")):
            sys.exit("unshare, nsenter, openssl, gdbus and dbus-daemon are needed")
        # The pid namespace takes every process with it at the end.
        os.environ["GANGER_TEST_INSIDE"] = "1"
        os.execvp("unshare", ["unshare", "-Urn", "--pid", "--fork", "--kill-child", "--mount-proc", sys.executable, "-I", os.path.abspath(__file__)] + sys.argv[1:])
    main()
    print("%d failed" % failures)
    sys.exit(1 if failures else 0)
