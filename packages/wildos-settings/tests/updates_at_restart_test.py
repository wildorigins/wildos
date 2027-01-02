#!/usr/bin/env python3
"""data/updates-at-restart: what it keeps, and when it leaves the install for
another time. Needs no root and installs nothing.

Run it with python3."""
import importlib.machinery
import importlib.util
import json
import os
import tempfile
import unittest
from unittest import mock

SCRIPT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'data', 'updates-at-restart')
loader = importlib.machinery.SourceFileLoader('updates_at_restart', SCRIPT)
spec = importlib.util.spec_from_loader('updates_at_restart', loader)
uar = importlib.util.module_from_spec(spec)
with mock.patch('sys.dont_write_bytecode', True):
    loader.exec_module(uar)


class Kept(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.dir = folder.name
        for name in ('RECORD', 'STORE', 'PREPARED', 'LIVE', 'REBOOT_REQUIRED', 'LAST_INSTALL', 'LOG', 'SKIP', 'HOLD_BACK'):
            self.patch(name, os.path.join(self.dir, name))
        self.patch('battery_low', lambda: False)
        self.patch('going_down', lambda: True)
        self.patch('installed', lambda: {'demo': '1'})
        self.apt = []
        self.code = 0
        self.plan = 'Inst demo [1] (2 Wild OS)\n'
        self.patch('apt_get', self.run_apt)
        patcher = mock.patch.object(uar.subprocess, 'run', self.run_command)
        patcher.start()
        self.addCleanup(patcher.stop)
        real = open
        patcher = mock.patch('builtins.open', lambda p, *a, **k: real(os.path.join(self.dir, 'flag') if str(p).startswith('/run/') else p, *a, **k))
        patcher.start()
        self.addCleanup(patcher.stop)

    def patch(self, name, value):
        patcher = mock.patch.object(uar, name, value)
        patcher.start()
        self.addCleanup(patcher.stop)

    def run_command(self, command, **_):
        if command[:2] == ['dpkg', '--compare-versions']:
            return mock.Mock(returncode=0 if command[2] > command[4] else 1)
        return mock.Mock(returncode=0, stdout='')

    def run_apt(self, *arguments, **_):
        self.apt.append(arguments)
        return mock.Mock(returncode=0 if '-s' in arguments else self.code, stdout=self.plan, stderr='')

    def keep(self, **more):
        os.makedirs(uar.STORE, exist_ok=True)
        open(os.path.join(uar.STORE, 'demo_2_all.deb'), 'w').close()
        uar.write_record({'asked': ['demo'], 'files': ['demo_2_all.deb'], 'packages': {'demo': '2'}, 'remove': [], 'time': 1000, 'tries': 0, **more})

    def installs(self):
        return [a for a in self.apt if '-s' not in a]

    def test_installs_as_the_pc_goes_down(self):
        self.keep()
        self.assertEqual(uar.install(), 0)
        self.assertEqual(len(self.installs()), 1)
        self.assertFalse(os.path.exists(uar.RECORD))

    def test_never_while_it_runs(self):
        self.keep()
        self.patch('going_down', lambda: False)
        uar.install()
        self.assertEqual(self.apt, [])
        self.assertTrue(os.path.exists(uar.RECORD))

    def test_a_low_battery_waits(self):
        self.keep()
        self.patch('battery_low', lambda: True)
        uar.install()
        self.assertEqual(self.apt, [])
        self.assertEqual(json.load(open(uar.RECORD))['tries'], 0)

    def test_left_out_of_one_restart(self):
        self.keep()
        uar.skip()
        uar.unskip()
        uar.install()
        self.assertEqual(self.apt, [])
        self.assertEqual(json.load(open(uar.RECORD))['tries'], 0)
        os.utime(uar.SKIP, (1, 1))
        uar.install()
        self.assertEqual(len(self.installs()), 1)

    def test_update_and_restart_after_all(self):
        self.keep()
        uar.skip()
        self.patch('going_down', lambda: False)
        uar.unskip()
        self.patch('going_down', lambda: True)
        uar.install()
        self.assertEqual(len(self.installs()), 1)

    def test_nothing_else_is_removed(self):
        self.keep()
        self.plan += 'Remv firefox [1]\n'
        self.assertEqual(uar.install(), 1)
        self.assertEqual(self.installs(), [])
        self.keep(remove=['firefox'])
        self.assertEqual(uar.install(), 0)

    def test_overtaken(self):
        self.keep()
        self.patch('installed', lambda: {'demo': '3'})
        uar.install()
        self.assertEqual(self.apt, [])
        self.assertFalse(os.path.exists(uar.RECORD))

    def test_going_back_to_a_restore_point_drops_it(self):
        self.keep()
        record = json.load(open(uar.RECORD))
        # The kept files are not part of a restore point, the record is.
        os.rename(os.path.join(uar.STORE, record['files'][0]), os.path.join(self.dir, 'gone'))
        uar.waiting()
        self.assertFalse(os.path.exists(uar.RECORD))
        self.assertFalse(os.path.exists(uar.REBOOT_REQUIRED))
        self.assertFalse(os.path.exists(uar.LIVE))

    def test_gone_back_from_and_held(self):
        self.keep()
        open(uar.HOLD_BACK, 'w').close()
        os.utime(uar.HOLD_BACK, (1, 1))
        self.assertTrue(uar.still_wanted(json.load(open(uar.RECORD))))
        os.utime(uar.HOLD_BACK)
        uar.install()
        self.assertFalse(os.path.exists(uar.RECORD))

    def test_two_failures_go_back_to_installing_live(self):
        self.keep()
        self.code = 100
        uar.install()
        self.assertTrue(os.path.exists(uar.RECORD))
        self.assertFalse(os.path.exists(uar.LIVE))
        uar.install()
        self.assertFalse(os.path.exists(uar.RECORD))
        self.assertEqual(uar.split(['kwin-wayland', 'a']), {'live': ['kwin-wayland', 'a'], 'later': []})

    def test_a_new_app_that_replaces_a_part(self):
        self.plan = 'Inst libqt6new6 (6.12 Wild OS)\nInst wildos-files [1] (2 Wild OS)\nInst camera (1 Wild OS)\n'
        self.assertEqual(uar.replaces('camera'), 1)
        self.plan += 'Inst libqt6core6t64 [6.8.2] (6.12.1 Wild OS)\n'
        self.assertEqual(uar.replaces('camera'), 0)

    def test_packagekits_list(self):
        for text in ('[update]\nprepared_ids=libqt6core6t64;6.12;amd64;wildos,wildos-ui;1;all;wildos\n',
                     'libqt6core6t64;6.12;amd64;wildos\nwildos-ui;1;all;wildos\n'):
            with open(uar.PREPARED, 'w', encoding='utf-8') as f:
                f.write(text)
            self.assertEqual(uar.prepared(), ['libqt6core6t64:amd64', 'wildos-ui'])

    def test_packagekit_clears_its_list_first(self):
        with open(uar.PREPARED, 'w', encoding='utf-8') as f:
            f.write('demo;2;all;wildos\n')

        def keep(names):
            os.remove(uar.PREPARED)
            return 0
        self.patch('record_names', keep)
        self.assertEqual(uar.record(), 0)
        self.assertEqual(uar.record(), 1)


if __name__ == '__main__':
    unittest.main()
