#!/usr/bin/python3
"""What a device on this PC's mobile hotspot can reach, tried with real
packets.

Makes a PC, a phone on its hotspot, a router with the internet behind it, a
container and a VPN out of network namespaces, with the rules
NetworkManager loads for a shared connection and its dnsmasq, then the ones
settings-firewall builds with everything switched on for Home. Nothing
touches this computer's own network, and no root is needed.

    unshare -Urnm python3 firewall_hotspot_test.py [settings-firewall] [KILLSWITCH.nft]

KILLSWITCH.nft is a kill switch ruleset wildos-network made for a hotspot
on wlan0 and a VPN on wg0, if there is one to try.
"""

import importlib.machinery
import importlib.util
import json
import os
import shutil
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
NET = {"uuid": "b1f3c0de-5a4e-4b8b-9d63-6f2a7c0e4d11", "name": "Mobile hotspot", "type": "802-11-wireless", "device": "wlan0", "shared": True,
       "v4": ["10.42.0.0/24"], "v6": [], "gateways": []}
HOME = {"uuid": "11111111-2222-3333-4444-555555555555", "name": "Home", "type": "802-3-ethernet", "device": "lan", "shared": False,
        "v4": ["192.168.77.0/24"], "v6": [], "gateways": ["192.168.77.1"]}
# As NetworkManager 1.52 writes it (nm-firewall-utils.c).
NM_SHARED = """table ip nm-shared-wlan0 {
    chain nat_postrouting { type nat hook postrouting priority 100; policy accept;
        ip saddr 10.42.0.0/24 ip daddr != 10.42.0.0/24 masquerade
    }
    chain filter_forward { type filter hook forward priority 0; policy accept;
        ip daddr 10.42.0.0/24 oifname "wlan0" ct state { established, related } accept
        ip saddr 10.42.0.0/24 iifname "wlan0" accept
        iifname "wlan0" oifname "wlan0" accept
        iifname "wlan0" reject
        oifname "wlan0" reject
    }
}"""
SERVER = ("import socket,sys\n"
          "s=socket.create_server(('',int(sys.argv[1])))\n"
          "while True:\n c,a=s.accept(); c.sendall(a[0].encode()); c.close()\n")
UDP_SERVER = ("import socket,sys\n"
              "s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM); s.setsockopt(1,2,1); s.bind(('',int(sys.argv[1])))\n"
              "while True:\n d,a=s.recvfrom(99); s.sendto(b'x',a)\n")
CONNECT = "import socket,sys\ns=socket.create_connection((sys.argv[1],int(sys.argv[2])),0.7); s.settimeout(0.7); print(s.recv(99).decode())"
ASK = ("import socket,sys\ns=socket.socket(socket.AF_INET,socket.SOCK_DGRAM); s.settimeout(0.7)\n"
       "s.sendto(b'q',(sys.argv[1],int(sys.argv[2]))); s.recv(99)")
QUERY = ("import socket,sys\ns=socket.socket(socket.AF_INET,socket.SOCK_DGRAM); s.settimeout(1.5)\n"
         "s.sendto(bytes.fromhex('123401000001000000000000')+b'\\x04test\\x07example\\x00\\x00\\x01\\x00\\x01',(sys.argv[1],53)); "
         "sys.exit(0 if bytes([203,0,113,9]) in s.recv(600) else 1)")

children = []
failures = 0


def sh(line, check=True):
    p = subprocess.run(line, shell=True, capture_output=True, text=True)
    if check and p.returncode:
        sys.exit("%s\n%s" % (line, p.stderr))
    return p


def inside(ns, *args):
    return ["nsenter", "--net=/run/netns/" + ns] + list(args) if ns else list(args)


def start(ns, *args):
    children.append(subprocess.Popen(inside(ns, *map(str, args)), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL))


def python(ns, code, *args):
    return subprocess.run(inside(ns, sys.executable, "-c", code, *map(str, args)), capture_output=True, text=True)


def tcp(ns, address, port):
    """The address the server saw, or empty."""
    p = python(ns, CONNECT, address, port)
    return p.stdout.strip() if p.returncode == 0 else ""


def expect(what, got, wanted):
    global failures
    good = got == wanted if not callable(wanted) else wanted(got)
    failures += not good
    print("%-4s %s%s" % ("ok" if good else "FAIL", what, "" if good else "  (%r)" % (got,)))


def load(path):
    loader = importlib.machinery.SourceFileLoader("settings_firewall", path)
    module = importlib.util.module_from_spec(importlib.util.spec_from_loader("settings_firewall", loader))
    sys.dont_write_bytecode = True
    loader.exec_module(module)
    return module


def rules(fw, nets):
    cfg = json.loads(json.dumps(fw.DEFAULT))
    cfg["services"] = dict.fromkeys(fw.SERVICES, True)
    # Even a hotspot somebody managed to call Home gets nothing more.
    cfg["networks"] = {NET["uuid"]: "home", HOME["uuid"]: "home"}
    cfg["rules"] = [{"id": "00000001", "name": "Web", "port": 8080, "proto": "tcp", "scope": "anyone", "on": True}]
    present = os.path.exists
    fw.os.path.exists = lambda p: True if str(p).startswith(("/usr/sbin/", "/usr/bin/", "/usr/libexec/")) else present(p)
    try:
        ok, err = fw.nft_load(fw.ruleset(cfg, "standard", nets, [], ["tcp dport 2222 accept"]))
    finally:
        fw.os.path.exists = present
    if not ok:
        sys.exit(err)


def link(ns, here, there, mine, theirs):
    sh("ip netns add %s" % ns, check=False)
    sh("ip link add %s type veth peer name %s netns %s" % (here, there, ns))
    sh("ip addr add %s dev %s; ip link set %s up" % (mine, here, here))
    sh("ip -n %s addr add %s dev %s; ip -n %s link set %s up; ip -n %s link set lo up" % (ns, theirs, there, ns, there, ns))


def main():
    args = sys.argv[1:]
    fw = load(args[0] if args else os.path.join(HERE, "../data/settings-firewall"))
    kill_switch = args[1] if len(args) > 1 else ""
    sh("mount -t tmpfs none /run; mkdir -p /run/netns; ip link set lo up")
    link("phone", "wlan0", "wlan0", "10.42.0.1/24", "10.42.0.77/24")
    link("router", "lan", "lan", "192.168.77.20/24", "192.168.77.1/24")
    link("vpn", "wg0", "wg0", "10.99.0.2/24", "10.99.0.1/24")
    link("box", "docker0", "eth0", "172.17.0.1/16", "172.17.0.2/16")
    link("android", "waydroid0", "eth0", "192.168.240.1/24", "192.168.240.112/24")
    # Only the hotspot's own route back to it, as on a router that has
    # never heard of it.
    for ns in ("router", "vpn"):
        sh("ip -n %s addr add 203.0.113.9/32 dev lo" % ns)
    sh("ip -n phone route add default via 10.42.0.1; ip -n box route add default via 172.17.0.1; ip route add default via 192.168.77.1")
    sh("sysctl -qw net.ipv4.ip_forward=1")
    for port in (22, 445, 1716, 2222, 3389, 5353, 8080):
        start("", sys.executable, "-c", SERVER, port)
    for port in (3702, 5353):
        start("", sys.executable, "-c", UDP_SERVER, port)
    for ns in ("router", "vpn", "box", "phone"):
        start(ns, sys.executable, "-c", SERVER, 443)
    # The internet's name server, which only the PC asks.
    start("router", "dnsmasq", "--user=root", "--group=", "-k", "-C", "/dev/null", "--pid-file=", "-R", "-h", "-a", "192.168.77.1", "-A", "/test.example/203.0.113.9")
    with tempfile.NamedTemporaryFile("w", suffix=".conf") as resolv:
        resolv.write("nameserver 192.168.77.1\n")
        resolv.flush()
        # NetworkManager's command line for a shared connection, but for the
        # user, as there is only one here.
        start("", "dnsmasq", "--user=root", "--group=", "--conf-file=/dev/null", "--no-hosts", "--keep-in-foreground", "--bind-interfaces", "--except-interface=lo",
              "--clear-on-reload", "--strict-order", "--listen-address=10.42.0.1", "--dhcp-range=10.42.0.10,10.42.0.254,60m",
              "--dhcp-lease-max=50", "--pid-file=", "--resolv-file=" + resolv.name, "--dhcp-leasefile=/run/leases")
        sh("nft -f - <<'E'\n%s\nE" % NM_SHARED)
        # Waydroid's own, on its bridge.
        start("", "dnsmasq", "--user=root", "--group=", "--conf-file=/dev/null", "--no-hosts", "--keep-in-foreground", "--bind-interfaces", "--except-interface=lo",
              "--listen-address=192.168.240.1", "--pid-file=", "--resolv-file=" + resolv.name)
        rules(fw, [HOME, NET])
        time.sleep(1)
        tries(fw, kill_switch)


def tries(fw, kill_switch):
    print("On the hotspot")
    if shutil.which("busybox"):
        # dnsmasq takes three seconds to see that an address is free.
        script = "/run/lease.sh"
        with open(script, "w", encoding="utf-8") as f:
            f.write("#!/bin/sh\necho $1 $ip $router $dns\n")
        os.chmod(script, 0o755)
        p = subprocess.run(inside("phone", "busybox", "udhcpc", "-i", "wlan0", "-n", "-q", "-t", "5", "-T", "3", "-s", script), capture_output=True, text=True)
        bound = [line for line in p.stdout.splitlines() if line.startswith("bound")]
        expect("gets an address, a router and a name server (DHCP)", bound, lambda b: b and b[0].endswith("10.42.0.1 10.42.0.1"))
    expect("looks up a name through the PC", python("phone", QUERY, "10.42.0.1").returncode, 0)
    expect("reaches the internet as the PC", tcp("phone", "203.0.113.9", 443), "192.168.77.20")
    for port, what in ((22, "SSH"), (445, "shared files"), (3389, "Remote Desktop"), (1716, "Linked devices"),
                       (8080, "an app allowed for anyone"), (2222, "a rule in firewall.d")):
        expect("does not reach %s on the PC" % what, tcp("phone", "10.42.0.1", port), "")
        expect("nor by the PC's other address", tcp("phone", "192.168.77.20", port), "")
        expect("while a device at home does", tcp("router", "192.168.77.20", port), "192.168.77.1")
    for port in (3702, 5353):
        expect("does not reach UDP %d on the PC" % port, python("phone", ASK, "10.42.0.1", port).returncode, lambda c: c != 0)
    expect("does not reach a container", tcp("phone", "172.17.0.2", 443), "")
    sh("nft -f - <<'E'\ntable ip dn { chain p { type nat hook prerouting priority -100; tcp dport 9000 dnat to 172.17.0.2:443; }; }\nE")
    expect("nor one through a port it publishes", tcp("phone", "10.42.0.1", 9000), "")
    expect("while a device at home does", tcp("router", "192.168.77.20", 9000), "192.168.77.1")
    sh("ip -n router route add 10.42.0.0/24 via 192.168.77.20")
    expect("is not reached from the home network", tcp("router", "10.42.0.77", 443), "")

    print("In Waydroid")
    expect("looks up a name through the PC", python("android", QUERY, "192.168.240.1").returncode, 0)
    for port, what in ((22, "SSH"), (445, "shared files"), (3389, "Remote Desktop")):
        expect("does not reach %s on the PC" % what, tcp("android", "192.168.240.1", port), "")

    if shutil.which("iptables"):
        print("With Docker, which refuses to pass anything on")
        sh("iptables -N DOCKER-USER; iptables -A FORWARD -j DOCKER-USER; iptables -A DOCKER-USER -j RETURN; iptables -P FORWARD DROP")
        before = sh("iptables -S DOCKER-USER").stdout
        expect("no internet without the exception", tcp("phone", "203.0.113.9", 443), "")
        fw.docker_lets_through([HOME, NET])
        fw.docker_lets_through([HOME, NET])
        expect("one exception each way, however often it is loaded", sh("iptables -S DOCKER-USER").stdout.count(fw.DOCKER_MARK), 2)
        expect("internet with it", tcp("phone", "203.0.113.9", 443), "192.168.77.20")
        expect("still no container", tcp("phone", "172.17.0.2", 443), "")
        fw.docker_lets_through([HOME])
        expect("nothing left once the hotspot is off", sh("iptables -S DOCKER-USER").stdout, before)
        sh("iptables -P FORWARD ACCEPT")

    print("With a VPN on")
    sh("ip route replace default via 10.99.0.1")
    expect("goes out through the VPN", tcp("phone", "203.0.113.9", 443), "10.99.0.2")
    if kill_switch:
        sh("nft -f " + kill_switch)
        expect("and with its kill switch", tcp("phone", "203.0.113.9", 443), "10.99.0.2")
        sh("ip route replace default via 192.168.77.1")
        expect("nothing leaves when the VPN drops", tcp("phone", "203.0.113.9", 443), "")
        expect("nor from the PC itself", tcp("", "203.0.113.9", 443), "")
        sh("nft delete table inet wildos_kill_switch")
    else:
        sh("ip route replace default via 192.168.77.1")

    print("With the hotspot off")
    rules(fw, [HOME])
    out = sh("nft list table inet wildos_protection").stdout
    expect("nothing about it is left in the firewall", "wlan0" in out or "chain forward" in out, False)
    print("%d failed" % failures)


if __name__ == "__main__":
    try:
        main()
    finally:
        for child in children:
            child.kill()
    sys.exit(1 if failures else 0)
