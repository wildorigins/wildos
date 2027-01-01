#!/usr/bin/python3
"""before-leaving against a stand-in Ganger on a bus of its own: only a yes in
time may hold back a shutdown, and nothing may start Ganger or wait long.

    python3 tests/before-leaving-test.py [path to before-leaving]

Needs dbus-daemon, busctl and python3-gi.
"""
import os
import signal
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
HELPER = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "files", "libexec", "before-leaving")
NAME = "io.wildos.Ganger"

STAND_IN = r'''
import sys
from gi.repository import Gio, GLib
mode, log = sys.argv[1:]
XML = """<node><interface name="io.wildos.Ganger1"><method name="BeforeLeaving">
<arg type="s" direction="in"/><arg type="b" direction="out"/></method></interface></node>"""

def called(bus, sender, path, interface, method, args, call):
    with open(log, "a") as f:
        f.write(args[0] + "\n")
    if mode == "error":
        call.return_dbus_error("io.wildos.Ganger1.Broken", "broken")
    elif mode == "late":
        GLib.timeout_add(700, lambda: call.return_value(GLib.Variant("(b)", (True,))))
    elif mode != "hung":
        call.return_value(GLib.Variant("(b)", (mode == "yes",)))

bus = Gio.bus_get_sync(Gio.BusType.SESSION)
bus.register_object("/io/wildos/Ganger", Gio.DBusNodeInfo.new_for_xml(XML).interfaces[0], called)
Gio.bus_own_name_on_connection(bus, "io.wildos.Ganger", 0, lambda *a: print("ready", flush=True), None)
GLib.MainLoop().run()
'''

failures = 0


def check(ok, what):
    global failures
    print("%s %s" % ("ok  " if ok else "FAIL", what), flush=True)
    failures += not ok


def ask(env, action="shutdown"):
    """Whether Ganger is asking, and how long that took to find out."""
    started = time.monotonic()
    asking = subprocess.run([HELPER, action], env=env).returncode == 0
    return asking, time.monotonic() - started


with tempfile.TemporaryDirectory() as folder:
    os.makedirs(folder + "/services")
    with open("%s/services/%s.service" % (folder, NAME), "w") as f:
        f.write("[D-BUS Service]\nName=%s\nExec=/usr/bin/touch %s/started\n" % (NAME, folder))
    with open(folder + "/bus.conf", "w") as f:
        f.write('<busconfig><type>session</type><listen>unix:path=%s/bus</listen><servicedir>%s/services</servicedir>'
                '<policy context="default"><allow send_destination="*" eavesdrop="true"/><allow eavesdrop="true"/><allow own="*"/></policy></busconfig>' % (folder, folder))
    env = {"PATH": "/usr/bin:/bin", "DBUS_SESSION_BUS_ADDRESS": "unix:path=%s/bus" % folder}

    asking, took = ask(env)
    check(not asking and took < 0.4, "with no bus it goes on at once (%.2f s)" % took)
    bus = subprocess.Popen(["dbus-daemon", "--config-file=%s/bus.conf" % folder, "--nofork"])
    while not os.path.exists(folder + "/bus"):
        time.sleep(0.02)
    asking, took = ask(env)
    check(not asking and took < 0.4, "with no Ganger it goes on at once (%.2f s)" % took)
    check(not os.path.exists(folder + "/started"), "and doesn't start it")

    for mode, expected, least, most in (("no", False, 0, 0.4), ("yes", True, 0, 0.4), ("hung", False, 0.4, 0.9),
                                        ("error", False, 0, 0.4), ("late", False, 0.4, 0.9)):
        log = "%s/%s" % (folder, mode)
        ganger = subprocess.Popen([sys.executable, "-c", STAND_IN, mode, log], env=env, stdout=subprocess.PIPE, text=True)
        ganger.stdout.readline()
        for action in ("shutdown", "restart", "sleep"):
            asking, took = ask(env, action)
            check(asking == expected and least <= took < most, "%s, Ganger answers %s: %s (%.2f s)"
                  % (action, mode, "it asks" if asking else "it goes on", took))
        with open(log) as f:
            check(f.read().split() == ["shutdown", "restart", "sleep"], "and it was told which each time")
        if mode == "yes":
            ganger.send_signal(signal.SIGSTOP)
            asking, took = ask(env)
            check(not asking and took < 0.9, "a frozen Ganger holds nothing up (%.2f s)" % took)
            ganger.send_signal(signal.SIGCONT)
        ganger.kill()
        ganger.wait()

    bus.send_signal(signal.SIGSTOP)
    asking, took = ask(env)
    check(not asking and took < 1, "nor does a frozen message bus (%.2f s)" % took)
    bus.kill()
    bus.wait()

print("%d failed" % failures)
sys.exit(1 if failures else 0)
