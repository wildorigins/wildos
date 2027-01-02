#!/usr/bin/env python3
"""wildos-usb-lock against a pretend logind and usbguard.

  dbus-run-session -- python3 usb_lock_test.py PATH/TO/wildos-usb-lock
"""
import os
import subprocess
import sys
import tempfile
import time

import dbus
import dbus.mainloop.glib
import dbus.service
from gi.repository import GLib

SEAT, SESSION = '/org/freedesktop/login1/seat/seat0', '/org/freedesktop/login1/session/_32'
GREETER = '/org/freedesktop/login1/session/c1'
PROPERTIES = 'org.freedesktop.DBus.Properties'
NONE = ('', '/')

dbus.mainloop.glib.DBusGMainLoop(set_as_default=True)
bus = dbus.SessionBus()
name = dbus.service.BusName('org.freedesktop.login1', bus)


class Thing(dbus.service.Object):
    def __init__(self, path, **values):
        super().__init__(bus, path)
        self.values = values

    @dbus.service.method(PROPERTIES, in_signature='ss', out_signature='v')
    def Get(self, _interface, key):
        return self.values[key]

    @dbus.service.signal(PROPERTIES, signature='sa{sv}as')
    def PropertiesChanged(self, interface, changed, invalidated):
        pass

    def set(self, key, value):
        self.values[key] = value
        self.PropertiesChanged('org.freedesktop.login1', {key: value}, [])


def session(which):
    return dbus.Struct((dbus.String(which[0]), dbus.ObjectPath(which[1])))


seat = Thing(SEAT, ActiveSession=session(('2', SESSION)))
person = Thing(SESSION, Class='user', LockedHint=False)
greeter = Thing(GREETER, Class='greeter', LockedHint=False)

folder = tempfile.mkdtemp()
policy = os.path.join(folder, 'policy')
open(policy, 'w').write('apply-policy')
fake = os.path.join(folder, 'usbguard')
open(fake, 'w').write(f'''#!/bin/sh
case $1 in
    get-parameter) cat {policy} ;;
    set-parameter) printf %s "$3" > {policy} ;;
esac
''')
os.chmod(fake, 0o755)
loop = GLib.MainLoop()
program = subprocess.Popen([sys.argv[1]], env={**os.environ, 'PATH': folder + ':' + os.environ['PATH'],
                                              'DBUS_SYSTEM_BUS_ADDRESS': os.environ['DBUS_SESSION_BUS_ADDRESS']})


def settle(seconds=0.8):
    GLib.timeout_add(int(seconds * 1000), loop.quit)
    loop.run()


failed = 0


def expect(what, held):
    global failed
    settle()
    now = open(policy).read() == 'block'
    print('ok  ' if now == held else 'FAIL', what, '(held back)' if now else '(usual policy)')
    failed += now != held


expect('signed in', False)
person.set('LockedHint', True)
expect('locked', True)
seat.set('ActiveSession', session(NONE))
expect('the driver takes the screen away as the PC sleeps', True)
settle(2.5)
expect('a while later', True)
seat.set('ActiveSession', session(('2', SESSION)))
expect('awake, still locked', True)
person.set('LockedHint', False)
expect('unlocked', False)

person.set('LockedHint', True)
expect('locked again', True)
seat.set('ActiveSession', session(NONE))
person.set('LockedHint', False)
expect('unlocked before the seat has it back', False)

seat.set('ActiveSession', session(('2', SESSION)))
person.set('LockedHint', True)
expect('locked a third time', True)
seat.set('ActiveSession', session(('c1', GREETER)))
expect('the sign-in screen', False)

seat.set('ActiveSession', session(('2', SESSION)))
expect('back to the locked session', True)
seat.set('ActiveSession', session(NONE))
person.remove_from_connection()
settle(2.5)
expect('the session ended', False)

program.terminate()
program.wait(5)
sys.exit(1 if failed else 0)
