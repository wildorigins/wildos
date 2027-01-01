"""wildos-protectd: the one program that changes how this PC is protected.

Settings and the Protect this PC window never run privileged commands
themselves; they ask this service over the system bus. Reading the PC's
state is open to anyone signed in at the screen. Every change needs the
admin prompt (polkit, org.wildos.protect.manage), which is kept for a few
minutes so the guided set-up asks once at its start, not at every step.

PINs, passwords and recovery keys arrive as call arguments, are handed to
cryptsetup on a pipe and are never written to disk or logged.
"""

from __future__ import annotations

import json
import logging
import subprocess
import sys

import dbus
import dbus.mainloop.glib
import dbus.service
from gi.repository import GLib

from . import check, encrypt, steps, strength

log = logging.getLogger("wildos-protect")

BUS_NAME = "org.wildos.Protect"
PATH = "/org/wildos/Protect"
IFACE = "org.wildos.Protect1"
ACTION = "org.wildos.protect.manage"
LOCKDOWN_ACTION = "org.wildos.protect.lockdown"
# Started by the bus, it leaves once nobody has asked anything for this long.
LEAVE_IDLE_AFTER = 300


class NotAllowed(dbus.DBusException):
    _dbus_error_name = "org.wildos.Protect.NotAllowed"


class Failed(dbus.DBusException):
    _dbus_error_name = "org.wildos.Protect.Failed"


class Service(dbus.service.Object):
    def __init__(self, bus, loop):
        super().__init__(bus, PATH)
        self._bus = bus
        self._loop = loop
        self._idle = None
        self._touch()

    def _touch(self):
        if self._idle:
            GLib.source_remove(self._idle)
        self._idle = GLib.timeout_add_seconds(LEAVE_IDLE_AFTER, self._leave)

    def _leave(self):
        if steps.busy():
            return True
        self._loop.quit()
        return False

    def _allow(self, sender, action=ACTION):
        authority = dbus.Interface(
            self._bus.get_object("org.freedesktop.PolicyKit1", "/org/freedesktop/PolicyKit1/Authority"),
            "org.freedesktop.PolicyKit1.Authority")
        subject = ("system-bus-name", {"name": dbus.String(sender, variant_level=1)})
        # Flag 1 lets polkit show the admin prompt for this call.
        allowed, _challenge, _details = authority.CheckAuthorization(subject, action, {}, dbus.UInt32(1), "")
        if not allowed:
            raise NotAllowed("Not allowed")

    @dbus.service.method(IFACE, sender_keyword="sender")
    def Lockdown(self, sender=None):
        """The lockdown gesture: called by the panic key after it has locked
        the screen, cleared the clipboard and cut the network."""
        self._touch()
        self._allow(sender, LOCKDOWN_ACTION)
        conf = strength.settings()
        if conf.get("lockdown") != "on":
            return
        steps.forget_fingerprint_unlocks()
        if conf.get("lockdown_password") == "on":
            steps.lockdown_engage()
        cold = conf.get("lockdown_cold", "keep-apps")
        if cold == "hibernate" and encrypt.state():
            cold = "keep-apps"
        if cold == "hibernate" and check.power()["hibernate"]:
            subprocess.Popen(["systemctl", "hibernate"])
        elif cold != "none":
            subprocess.Popen(["systemctl", "start", "--no-block", "wildos-cold@lockdown.service"])

    @dbus.service.method(IFACE, out_signature="s")
    def Check(self):
        self._touch()
        return json.dumps(check.check() | {"sign_in": steps.sign_in()})

    @dbus.service.method(IFACE, out_signature="s")
    def Strength(self):
        self._touch()
        return json.dumps(strength.score(check.check(), strength.settings()))

    @dbus.service.method(IFACE, in_signature="s", out_signature="s")
    def Plan(self, choice):
        """The ordered steps for a choice on P01 (home, everyday, move, peak)."""
        self._touch()
        return json.dumps(steps.plan(choice, check.check()))

    @dbus.service.method(IFACE, sender_keyword="sender")
    def Authorise(self, sender=None):
        """Asks for the admin prompt once, at the start of the guided set-up."""
        self._touch()
        self._allow(sender)

    @dbus.service.method(IFACE, in_signature="sa{ss}", out_signature="s", sender_keyword="sender")
    def Apply(self, step, args, sender=None):
        """Runs one step: check, apply, verify. Returns its result as JSON."""
        self._touch()
        self._allow(sender)
        try:
            result = steps.apply(step, dict(args), self.Progress)
        except steps.StepError as e:
            raise Failed(str(e)) from None
        finally:
            self._touch()
        return json.dumps(result)

    @dbus.service.signal(IFACE, signature="sds")
    def Progress(self, step, fraction, message):
        pass


def main():
    logging.basicConfig(level=logging.INFO, format="%(message)s")
    # Run by wildos-protect-relock.service when Secure Boot's databases
    # change, not over the bus.
    # Run by wildos-protect-release.service at start-up: past the unlock,
    # a lockdown has been ended with its password or the recovery key.
    if "--release-lockdown" in sys.argv:
        steps.lockdown_release()
        sys.exit(0)
    # A TPM key that needs nothing typed, kept in step with the start-up files.
    if "--reseal" in sys.argv:
        sys.exit(0 if steps.reseal(started="--started" in sys.argv) else 1)
    # The rest of a disk whose encryption was turned on after installing.
    if "--encrypt" in sys.argv:
        sys.exit(steps.encrypt_work())
    if "--relock" in sys.argv:
        sys.exit(0 if steps.relock(keep_previous=True) else 1)
    dbus.mainloop.glib.DBusGMainLoop(set_as_default=True)
    bus = dbus.SystemBus()
    loop = GLib.MainLoop()
    name = dbus.service.BusName(BUS_NAME, bus)  # noqa: F841, keeps the name
    Service(bus, loop)
    steps.resume_journal()
    loop.run()
