#!/usr/bin/python3
"""See texts-pcs.sh. "keep b" runs the second PC's programs and starts its
daemon again whenever it is ended; without it this is the test itself, which
also runs the first PC's."""
import json
import os
import subprocess
import sys
import time

from gi.repository import Gio, GLib

B = "/b"
HOME = "/tmp/texts"
SHARED = "/run/test"
me = sys.argv[2] if sys.argv[1:2] == ["keep"] else "a"
os.makedirs(HOME + "/Downloads", exist_ok=True)
os.makedirs(HOME + "/run", mode=0o700, exist_ok=True)
os.environ.update(HOME=HOME, XDG_RUNTIME_DIR=HOME + "/run", FAKES_LOG="%s/fakes-%s.log" % (SHARED, me), LC_ALL="C.UTF-8",
                  DBUS_SESSION_BUS_ADDRESS="unix:path=%s/%s" % (SHARED, me))
open("%s/fakes-%s.log" % (SHARED, me), "w").close()
subprocess.Popen(["/usr/bin/python3", "/t/fakes.py"], stderr=subprocess.DEVNULL)
time.sleep(1)


def daemon():
    return subprocess.Popen([B + "/wildos-link", "--type", "desktop"], stdout=open("%s/link-%s.log" % (SHARED, me), "a"), stderr=subprocess.STDOUT)


if sys.argv[1:2] == ["keep"]:
    while True:
        while os.path.exists(SHARED + "/away"):
            time.sleep(0.1)
        running = daemon()
        while running.poll() is None:
            if os.path.exists(SHARED + "/away"):
                running.terminate()
            if os.path.exists(SHARED + "/list"):
                os.rename(SHARED + "/list", SHARED + "/listing")
                raw = b"".join(open(os.path.join(d, n), "rb").read() for d, _, names in os.walk(HOME + "/.local/share/wildos-link/messages") for n in names)
                names = [n for _, _, names in os.walk(HOME + "/.local/share/wildos-link/messages") for n in names]
                with open(SHARED + "/listed.new", "w") as f:
                    json.dump({"names": names, "bare": [w for w in ("Dinner", "7700900123", "482913", "See you") if w.encode() in raw]}, f)
                os.rename(SHARED + "/listed.new", SHARED + "/listed")
            time.sleep(0.1)

PICTURE = b"\xff\xd8\xff" + bytes(range(256)) * 700
os.makedirs(HOME + "/phone-files", exist_ok=True)
with open(HOME + "/phone-files/part-9.jpg", "wb") as f:
    f.write(PICTURE)
with open(SHARED + "/pic.png", "wb") as f:
    f.write(PICTURE[::-1])
MAYA = {"address": "+447700900123", "name": "Maya"}
BANK = {"address": "MyBank", "name": ""}
with open(HOME + "/texts.json", "w") as f:
    json.dump({
        "folder": HOME + "/phone-files",
        "contacts": [{"name": "Maya Rossi", "numbers": ["07700 900123"]}, {"name": "Tom", "numbers": ["07700 900555"]}],
        "conversations": [
            {"thread": 1, "people": [MAYA], "messages": [{"id": 1000 + i, "body": "old message %d" % i, "ago": 200000 - i * 60, "type": 1 + i % 2} for i in range(130)] + [
                {"id": 9, "body": "", "ago": 7200, "attachments": [
                    {"part_id": 9, "mime_type": "image/jpeg", "encoded_thumbnail": "AAAA", "unique_identifier": "part-9.jpg"}]},
                {"id": 10, "body": "Dinner at eight?", "ago": 3600, "read": 0}]},
            {"thread": 2, "people": [BANK], "messages": [{"id": 20, "body": "Your code is 482913", "ago": 90000, "read": 1}]},
        ]}, f)

failed = []


def check(ok, what):
    print(("ok   " if ok else "FAIL ") + what, flush=True)
    if not ok:
        failed.append(what)


def until(what, seconds=10):
    end = time.time() + seconds
    while True:
        got = what()
        if got or time.time() > end:
            return got
        time.sleep(0.1)


class Pc:
    def __init__(self, name):
        self.name = name
        flags = Gio.DBusConnectionFlags.AUTHENTICATION_CLIENT | Gio.DBusConnectionFlags.MESSAGE_BUS_CONNECTION
        self.bus = Gio.DBusConnection.new_for_address_sync("unix:path=%s/%s" % (SHARED, name), flags, None, None)

    def ask(self, name, path, iface, method, sig=None, *args):
        r = self.bus.call_sync(name, path, iface, method, GLib.Variant(sig, args) if sig else None, None, 0, 20000)
        return r.unpack()[0] if r.n_children() else None

    def link(self, method, sig=None, *args):
        return self.ask("org.wildos.Link", "/org/wildos/Link", "org.wildos.Link", method, sig, *args)

    def texts(self, method, sig=None, *args):
        got = self.ask("org.wildos.Link", "/org/wildos/Link/Messages", "org.wildos.Link.Messages", method, sig, *args)
        return json.loads(got) if isinstance(got, str) and got[:1] in "[{" else got

    def up(self):
        return self.ask("org.freedesktop.DBus", "/", "org.freedesktop.DBus", "NameHasOwner", "(s)", "org.wildos.Link")

    def id(self):
        return self.ask("org.wildos.Link", "/org/wildos/Link", "org.freedesktop.DBus.Properties", "Get", "(ss)", "org.wildos.Link", "DeviceId")

    def log(self, key):
        with open("%s/fakes-%s.log" % (SHARED, self.name)) as f:
            return [e for e in map(json.loads, f) if key in e]

    def named(self, name):
        return next((c for c in self.texts("Conversations") if c["name"] == name), {})

    def thread(self, conversation, count=50):
        return self.texts("Thread", "(sxi)", conversation, 0, count)["messages"]

    def state(self, conversation, message):
        return next((m["state"] for m in self.thread(conversation) if m["id"] == message), None)


def peer(*args):
    return subprocess.Popen([B + "/wildos-link-peer", "--dir", HOME + "/phone", "--texts", HOME + "/texts.json", *args],
                            stdout=open(HOME + "/phone.log", "a"), stderr=subprocess.STDOUT)


def phone_here():
    with open(HOME + "/idle", "w") as f:
        f.write("wait 9999\n")
    return peer("run", HOME + "/idle")


def said():
    with open(HOME + "/phone.log") as f:
        return f.read()


daemon()
a, b = Pc("a"), Pc("b")
until(lambda: a.up() and b.up())
A, BB = a.id(), b.id()

# The phone with pc-a, over the cable's way in, then the PCs with each other.
codes = {"a": [], "b": []}
for pc in (a, b):
    pc.bus.signal_subscribe(None, "org.wildos.Link", "PairingCode", None, None, 0, lambda *s, pc=pc: codes[pc.name].append(s[5].unpack()[0]))


def pump(what, seconds=12):
    end = time.time() + seconds
    while not what() and time.time() < end:
        while GLib.MainContext.default().iteration(False):
            pass
        time.sleep(0.02)
    return what()


a.link("Pair", "(s)", "usb")
pairing = peer("pair", "127.0.0.1")
pump(lambda: codes["a"])
a.link("ConfirmPairing", "(sb)", codes["a"][-1], True)
pairing.wait(10)
DEV = until(lambda: a.texts("Phones"))[0]["id"]
codes["a"].clear()
a.link("Pair", "(s)", "network")
b.link("Pair", "(s)", "network")
until(lambda: any(n["id"] == BB and n["pairing"] for n in a.link("Nearby")))
a.link("PairWith", "(s)", BB)
pump(lambda: codes["a"] and codes["b"])
a.link("ConfirmPairing", "(sb)", codes["a"][-1], True)
b.link("ConfirmPairing", "(sb)", codes["b"][-1], True)
check(until(lambda: [c["connected"] for c in a.texts("Computers")] == [True] and [c["connected"] for c in b.texts("Computers")] == [True]), "the PCs are linked")

print("-- switched off, as it starts")
phone = phone_here()
check(until(lambda: len(a.texts("Conversations")) == 2), "the phone's texts are on the PC it is linked to")
time.sleep(1.5)
check(b.texts("Phones") == [] and b.texts("Conversations") == [] and "Dinner" not in open(SHARED + "/fakes-b.log").read(), "and nowhere else")
b.texts("ShareWith", "(sb)", A, True)
time.sleep(1.5)
check(b.texts("Phones") == [] and b.texts("Conversations") == [], "the other PC cannot switch it on for itself")
b.texts("ShareWith", "(sb)", A, False)

print("-- switched on")
a.texts("ShareWith", "(sb)", BB, True)
check(until(lambda: [p["through"] for p in b.texts("Phones")] == ["pc-a"] and b.texts("Phones")[0]["on"]), "the phone is on the other PC, by way of the first")
check(b.texts("Computers")[0]["offers"] and not b.texts("Computers")[0]["shared"], "which says where it comes from")
check(until(lambda: {c["name"] for c in b.texts("Conversations")} == {"Maya Rossi", "MyBank"}), "with its conversations, by the names in its contacts")
maya = a.named("Maya Rossi")["id"]
check(b.named("Maya Rossi")["id"] == maya and b.named("Maya Rossi")["unread"] == 1, "unread there as here")
check(until(lambda: len(b.thread(maya)) == 50), "and its messages")
oldest = b.thread(maya)[0]["time"]
b.texts("Thread", "(sxi)", maya, oldest, 100)
check(until(lambda: len(b.texts("Thread", "(sxi)", maya, oldest, 200)["messages"]) == 82), "older ones come when asked for")
check(not b.log("title") and not a.log("title"), "nothing old pops up")
picture = [m for m in b.thread(maya) if m["parts"]][0]
check(bytes(b.texts("Attachment", "(sss)", maya, picture["id"], picture["parts"][0]["id"])) == PICTURE, "a picture comes whole")

print("-- written on the other PC")
sent = b.texts("Send", "(ssas)", maya, "Yes! See you there", [])
check(until(lambda: b.state(maya, sent) == "sent"), "a message goes out by the phone")
check(said().count('"messageBody":"Yes! See you there"') == 1, "once")
check(until(lambda: a.state(maya, sent) == "sent"), "and is in the first PC's copy")
check([m["text"] for m in a.thread(maya)].count("Yes! See you there") == 1 and [m["text"] for m in b.thread(maya)].count("Yes! See you there") == 1, "no double on either")
shot = b.texts("Send", "(ssas)", maya, "Look", [SHARED + "/pic.png"])
check(until(lambda: b.state(maya, shot) == "sent") and "payload %d bytes" % len(PICTURE) in said(), "a picture goes with its bytes")
part = [m for m in a.thread(maya) if m["id"] == shot][0]["parts"][0]["id"]
check(bytes(a.texts("Attachment", "(sss)", maya, shot, part)) == PICTURE[::-1], "and can be seen on the first PC")
unlucky = b.texts("StartConversation", "(sss)", DEV, "07700 900013", "")
bad = b.texts("Send", "(ssas)", unlucky, "Hello?", [])
check(until(lambda: b.state(unlucky, bad) == "failed"), "one that did not go says so")
time.sleep(0.5)
check([n for n in b.log("title") if "not sent" in n["title"]] and not a.log("title"), "where it was written, and only there")

print("-- written on the first PC")
mine = a.texts("Send", "(ssas)", maya, "From the first", [SHARED + "/pic.png"])
check(until(lambda: b.state(maya, mine) == "sent"), "it is on the other one too")
part = [m for m in b.thread(maya) if m["id"] == mine][0]["parts"][0]["id"]
check(bytes(b.texts("Attachment", "(sss)", maya, mine, part)) == PICTURE[::-1], "with its picture")

print("-- read, pinned and muted")
check(until(lambda: a.named("Maya Rossi")["unread"] == 0), "read on the other PC is read on the first")
a.texts("SetPinned", "(sb)", maya, True)
check(until(lambda: b.named("Maya Rossi")["pinned"]), "pinned here is pinned there")
b.texts("SetMuted", "(sb)", maya, True)
check(until(lambda: a.named("Maya Rossi")["muted"]), "muted there is muted here")
b.texts("SetMuted", "(sb)", maya, False)
until(lambda: not a.named("Maya Rossi")["muted"])
kept = 0
for turn in range(40):
    here, there = (a, b) if turn % 2 else (b, a)
    on = turn % 4 < 2
    here.texts("SetPinned", "(sb)", maya, on)
    kept += bool(until(lambda: there.named("Maya Rossi")["pinned"] == on, 2))
check(kept == 40, "every one of a quick row of changes (%d of 40)" % kept)
a.texts("MarkRead", "(sb)", maya, False)
check(until(lambda: b.named("Maya Rossi")["unread"] == 1), "marked as unread too")
a.texts("MarkRead", "(sb)", maya, True)
check(until(lambda: b.named("Maya Rossi")["unread"] == 0), "and read again")

print("-- a new one")
phone.kill()
phone.wait()
check(until(lambda: not b.texts("Phones")[0]["on"]), "a phone that goes is gone on both")


def script(body, person, **extra):
    with open(HOME + "/script", "w") as f:
        f.write("wait 1\nsend kdeconnect.sms.messages %s\nwait 4\nquit\n" % json.dumps({"messages": [
            {"body": body, "date": int(time.time() * 1000), "type": 1, "read": False, "addresses": [person], **extra}]}))
    return peer("run", HOME + "/script")


p = script("Are you up?", MAYA)
popped = until(lambda: [n for n in b.log("title") if n["body"] == "Are you up?"])
check(popped and popped[0]["title"] == "Maya Rossi" and until(lambda: [n for n in a.log("title") if n["body"] == "Are you up?"]), "pops up on both")
b.texts("MarkRead", "(sb)", maya, True)
check(until(lambda: [n["id"] for n in a.log("title") if n["body"] == "Are you up?"][0] in [c["closed"] for c in a.log("closed")]), "reading it on one takes it off the other")
p.wait()
p = script("Your code is 771204", BANK, sensitive=True)
code = until(lambda: [n for n in b.log("title") if n["title"] == "MyBank"])
check(code and "771204" not in json.dumps(code) and "copy" in code[0]["actions"], "a sign-in code stays hidden there too, with Copy code")
p.wait()

print("-- the first PC away")
open(SHARED + "/list", "w").close()
listed = json.load(open(until(lambda: os.path.exists(SHARED + "/listed") and SHARED + "/listed")))
check(len(listed["names"]) >= 4 and listed["bare"] == [], "nothing on the other PC's disk can be read")
late = b.texts("Send", "(ssas)", maya, "Waiting for the phone", [])
check(b.state(maya, late) == "waiting", "a message waits for the phone")
open(SHARED + "/away", "w").close()
until(lambda: not b.up())
a.texts("SetPinned", "(sb)", maya, False)
os.rename(SHARED + "/away", SHARED + "/back")
until(b.up)
check(b.state(maya, late) == "waiting" and len(b.texts("Conversations")) == 3, "all of it is still there after a restart")
check(until(lambda: not b.named("Maya Rossi")["pinned"], 40), "what changed meanwhile catches up")
phone = phone_here()
check(until(lambda: b.state(maya, late) == "sent", 40) and until(lambda: a.state(maya, late) == "sent"), "the phone comes back and the message goes")
check(said().count('"messageBody":"Waiting for the phone"') == 1, "once")

print("-- switched off again")
a.texts("ShareWith", "(sb)", BB, False)
check(until(lambda: b.texts("Phones") == [] and b.texts("Conversations") == []), "its texts go from the other PC")
time.sleep(1)
os.rename(SHARED + "/listed", SHARED + "/listed.old")
open(SHARED + "/list", "w").close()
listed = json.load(open(until(lambda: os.path.exists(SHARED + "/listed") and SHARED + "/listed")))
check(listed["names"] == [], "and from its disk (%s)" % listed["names"])
check(len(a.texts("Conversations")) == 3, "and stay on the first")
a.texts("ShareWith", "(sb)", BB, True)
check(until(lambda: len(b.texts("Conversations")) >= 2), "on once more brings them back")
a.link("Unpair", "(s)", DEV)
check(until(lambda: b.texts("Phones") == [] and b.texts("Conversations") == []), "unlinking the phone takes them from both")

print("%d failed" % len(failed))
phone.kill()
sys.exit(bool(failed))
