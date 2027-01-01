#!/usr/bin/env python3
"""The desktop's notifications and clipboard panel, for the code part.

Writes each notification's buttons and words to /tmp/notes, presses Copy code
when there is one, and writes what then reaches the clipboard to /tmp/copied.
"""
import gi
from gi.repository import Gio, GLib

bus = Gio.bus_get_sync(Gio.BusType.SESSION)
count = 0
node = Gio.DBusNodeInfo.new_for_xml('''<node>
<interface name="org.freedesktop.Notifications">
 <method name="Notify"><arg type="s" direction="in"/><arg type="u" direction="in"/><arg type="s" direction="in"/><arg type="s" direction="in"/><arg type="s" direction="in"/><arg type="as" direction="in"/><arg type="a{sv}" direction="in"/><arg type="i" direction="in"/><arg type="u" direction="out"/></method>
 <signal name="ActionInvoked"><arg type="u"/><arg type="s"/></signal>
</interface>
<interface name="org.wildos.LinkedClipboard">
 <method name="Set"><arg type="ay" direction="in"/><arg type="b" direction="in"/><arg type="b" direction="out"/></method>
</interface></node>''')


def press(number):
    bus.emit_signal(None, '/org/freedesktop/Notifications', 'org.freedesktop.Notifications', 'ActionInvoked', GLib.Variant('(us)', (number, 'copy')))


def call(_bus, _sender, _path, _interface, method, args, invocation):
    global count
    values = args.unpack()
    if method == 'Notify':
        count += 1
        with open('/tmp/notes', 'a') as f:
            f.write(f"{values[4].splitlines()[0]}: {' '.join(values[5][::2])}\n")
        invocation.return_value(GLib.Variant('(u)', (count,)))
        if 'copy' in values[5]:
            GLib.timeout_add(500, press, count)
    else:
        with open('/tmp/copied', 'a') as f:
            f.write(f'{bytes(values[0]).decode()} {values[1]}\n')
        invocation.return_value(GLib.Variant('(b)', (True,)))


bus.register_object('/org/freedesktop/Notifications', node.interfaces[0], call)
bus.register_object('/org/wildos/clipboard/Linked', node.interfaces[1], call)
Gio.bus_own_name_on_connection(bus, 'org.freedesktop.Notifications', 0)
Gio.bus_own_name_on_connection(bus, 'org.wildos.clipboard', 0)
GLib.MainLoop().run()
