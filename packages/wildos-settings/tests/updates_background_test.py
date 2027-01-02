#!/usr/bin/env python3
"""data/updates-background: when the screen is locked, a check is made only
when one is allowed and due, and installs only what "Install updates
automatically" installs; how an install went is written down. Everything it would run is written down instead.

Run it with python3."""
import importlib.machinery
import importlib.util
import itertools
import os
import re
import tempfile
import time
import unittest
from unittest import mock

SCRIPT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'data', 'updates-background')
loader = importlib.machinery.SourceFileLoader('updates_background', SCRIPT)
loader.path = SCRIPT
spec = importlib.util.spec_from_loader('updates_background', loader)
ub = importlib.util.module_from_spec(spec)
with mock.patch('sys.dont_write_bytecode', True):
    loader.exec_module(ub)

INSTALL = ['systemctl', 'start', '--no-block', 'wildos-auto-update.service']


class Base(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.dir = folder.name
        self.auto = os.path.join(self.dir, 'auto')
        self.schedule = os.path.join(self.dir, 'schedule')
        self.stamp = os.path.join(self.dir, 'run', 'stamp')
        self.checked = os.path.join(self.dir, 'periodic', 'checked')
        self.apt = (0, '')
        self.last = 0
        real = os.stat
        self.answers = {'enabled': 0, 'ac': 0, 'Metered': 4, 'State': 70}
        for name, value in (('AUTO_INSTALL', self.auto), ('SCHEDULE', self.schedule), ('AWAY_STAMP', self.stamp),
                            ('CHECKED_STAMP', self.checked)):
            self.patch(ub, name, value)
        # The PC running the test has checks of its own.
        self.patch(ub.os, 'stat', lambda p, *a, **k: real(p, *a, **k) if not str(p).startswith('/var/lib/apt')
                   else mock.Mock(st_mtime=self.last))
        self.patch(ub.subprocess, 'run', self.run_command)
        self.ran = []

    def patch(self, where, name, value):
        patcher = mock.patch.object(where, name, value)
        patcher.start()
        self.addCleanup(patcher.stop)

    def run_command(self, command, **_):
        if command[:2] == ['systemctl', 'is-enabled']:
            return mock.Mock(returncode=self.answers['enabled'])
        if command[-1] == 'OnBattery':
            return mock.Mock(returncode=0, stdout='b %s\n' % ('true' if self.answers['ac'] else 'false'))
        if command[0] == 'busctl':
            return mock.Mock(returncode=0, stdout='u %d\n' % self.answers[command[-1]])
        self.ran.append(command)
        return mock.Mock(returncode=self.apt[0], stderr=self.apt[1])

    def write(self, path, text=''):
        with open(path, 'w', encoding='utf-8') as f:
            f.write(text)


class Away(Base):
    def test_every_combination(self):
        for auto, paused, enabled, battery, metered, state, recent in itertools.product(
                (True, False), (True, False), (True, False), (True, False), (0, 1, 2, 3, 4), (20, 70), (True, False)):
            with self.subTest(auto=auto, paused=paused, enabled=enabled, battery=battery, metered=metered, state=state, recent=recent):
                self.ran = []
                for path in (self.auto, self.stamp, self.checked):
                    if os.path.exists(path):
                        os.remove(path)
                if auto:
                    self.write(self.auto)
                self.write(self.schedule, '[Updates]\nPausedUntil=%d\n' % (time.time() + (900 if paused else -900)))
                self.answers = {'enabled': 0 if enabled else 1, 'ac': 1 if battery else 0, 'Metered': metered, 'State': state}
                self.last = time.time() - (600 if recent else 7200)
                self.assertEqual(ub.away(), 0)
                due = not paused and enabled and not battery and metered not in (1, 3) and state == 70
                if due and auto:
                    # Fresh lists say nothing about updates still waiting.
                    self.assertEqual(self.ran, [INSTALL])
                elif not due or recent:
                    self.assertEqual(self.ran, [])
                else:
                    self.assertEqual([c[:2] for c in self.ran], [['apt-get', 'update']])

    def test_locking_again_and_again_checks_once(self):
        for _ in range(5):
            ub.away()
        self.assertEqual(len(self.ran), 1)

    def test_locking_after_an_install_waits_an_hour(self):
        self.write(self.auto)
        ub.write_file(self.stamp, '')
        ub.away()
        self.assertEqual(self.ran, [])
        os.utime(self.stamp, (time.time() - 3700,) * 2)
        ub.away()
        self.assertEqual(self.ran, [INSTALL])

    def test_a_time_to_come_does_not_stop_checks(self):
        self.last = time.time() + 90000
        ub.away()
        self.assertEqual(len(self.ran), 1)


class LastCheck(Base):
    """The time the taskbar and Settings show as the last check."""

    def test_noted_even_when_nothing_was_new(self):
        ub.refresh()
        os.utime(self.checked, (1000, 1000))
        ub.refresh()
        self.assertLess(abs(time.time() - os.path.getmtime(self.checked)), 60)

    def test_not_noted_when_it_failed(self):
        for apt in ((100, 'E: Could not get lock'), (0, 'W: Failed to fetch http://nowhere.invalid/ x')):
            with self.subTest(apt):
                self.apt = apt
                self.assertEqual(ub.refresh(), apt[0])
                self.assertFalse(os.path.exists(self.checked))


class Install(Base):
    """What install leaves for Settings > Updates to show."""

    def setUp(self):
        super().setUp()
        self.last_install = os.path.join(self.dir, 'last')
        self.log = os.path.join(self.dir, 'log')
        self.write(self.auto)
        self.write(self.log, 'old line\n')
        self.runs = []
        self.waits = []
        self.repairs = 0
        self.repair_code = 0
        self.blockers = '[]\n'
        self.packages = ['a 1\n', 'a 1\n']
        for name, value in (('LAST_INSTALL', self.last_install), ('UPGRADE_LOG', self.log), ('RUN_DIR', os.path.join(self.dir, 'run')),
                            ('REBOOT_REQUIRED', os.path.join(self.dir, 'reboot'))):
            self.patch(ub, name, value)
        self.patch(ub.time, 'sleep', self.waits.append)

    def run_command(self, command, **_):
        if command[0] == 'unattended-upgrade':
            said, code = self.runs.pop(0)
            with open(self.log, 'a', encoding='utf-8') as f:
                f.write(said)
            return mock.Mock(returncode=code)
        if command == [ub.HISTORY, 'collect']:
            self.recorded = not os.path.exists(ub.REBOOT_REQUIRED)
            return mock.Mock(returncode=0)
        if command == [ub.REPAIR]:
            self.repairs += 1
            return mock.Mock(returncode=self.repair_code)
        if command == [ub.BLOCKERS]:
            return mock.Mock(returncode=0, stdout=self.blockers)
        if command[0] == 'dpkg-query':
            return mock.Mock(returncode=0, stdout=self.packages.pop(0))
        if command[0] == 'apt-config':
            return mock.Mock(returncode=0, stdout='APT::Periodic::Unattended-Upgrade "1";\n')
        return super().run_command(command)

    def result(self):
        return dict(ub.read_ini(self.last_install)['Install'])

    def test_installed(self):
        self.packages = ['wildos-shell 1\n', 'wildos-shell 2\n']
        self.runs = [('', 0)]
        self.assertEqual(ub.install(), 0)
        self.assertEqual((self.result()['Result'], self.result()['Changed']), ('installed', '1'))
        self.assertTrue(os.path.exists(ub.REBOOT_REQUIRED))
        # Settings can say what the restart is for as soon as it is asked for.
        self.assertTrue(self.recorded)
        self.assertTrue(os.path.exists(self.stamp))

    def test_nothing(self):
        self.runs = [('', 0)]
        ub.install()
        self.assertEqual(self.result()['Result'], 'nothing')

    def test_waits_for_apt(self):
        busy = ('2026-12-24 09:00:00,000 ERROR Lock could not be acquired (another package manager running?)\n', 1)
        self.runs = [busy, busy, ('', 0)]
        self.assertEqual(ub.install(), 0)
        self.assertEqual(self.waits, [ub.LOCK_WAIT] * 2)
        self.assertEqual(self.result()['Result'], 'nothing')

    def test_failure_says_why_and_is_tried_again(self):
        self.repair_code = 1
        self.runs = [('2026-12-24 09:00:00,000 ERROR Cache has broken packages, exiting\n', 1)]
        self.assertEqual(ub.install(), 1)
        self.assertEqual((self.result()['Result'], self.result()['Detail']), ('failed', 'Cache has broken packages, exiting'))
        self.assertFalse(os.path.exists(self.stamp))

    def test_an_app_with_a_part_missing_is_put_right_first(self):
        broken = '2026-12-29 07:16:55,032 ERROR Cache has broken packages, exiting\n'
        self.packages = ['wildos-demo 1\n', 'wildos-demo 2\n']
        self.runs = [(broken, 1), ('', 0)]
        self.assertEqual(ub.install(), 0)
        self.assertEqual(self.repairs, 1)
        self.assertEqual(self.result()['Result'], 'installed')

    def test_an_app_that_has_to_go_waits_for_the_person(self):
        self.blockers = '[{"package": "newerapp"}]\n'
        self.runs = [('2026-12-29 07:16:55,032 ERROR Cache has broken packages, exiting\n', 1)]
        self.assertEqual(ub.install(), 1)
        self.assertEqual(self.repairs, 0)

    def test_held(self):
        for answers, result in (({'State': 20}, 'offline'), ({'ac': 1}, 'battery'), ({'Metered': 3}, 'metered')):
            with self.subTest(result):
                self.answers = {'enabled': 0, 'ac': 0, 'Metered': 4, 'State': 70, **answers}
                ub.install()
                self.assertEqual(self.result()['Result'], result)


class Finish(Base):
    """An install cut off half way is finished after the next start-up."""

    def setUp(self):
        super().setUp()
        self.journal = os.path.join(self.dir, 'updates')
        os.mkdir(self.journal)
        self.states = 'installed ok wildos-demo\n'
        self.code = 0
        for name, value in (('DPKG_JOURNAL', self.journal), ('FINISH_TRIES', os.path.join(self.dir, 'tries')),
                            ('REBOOT_REQUIRED', os.path.join(self.dir, 'reboot')), ('installing', lambda: False)):
            self.patch(ub, name, value)

    def run_command(self, command, **kwargs):
        if command[0] == 'dpkg-query':
            return mock.Mock(returncode=0, stdout=self.states)
        if command == [ub.REPAIR]:
            self.ran.append(command)
            return mock.Mock(returncode=self.code)
        return super().run_command(command, **kwargs)

    def test_nothing_to_do(self):
        self.assertEqual(ub.finish(), 0)
        self.assertEqual(self.ran, [])

    def test_every_state_left_behind(self):
        for state in ('half-installed', 'unpacked', 'half-configured', 'triggers-awaited', 'triggers-pending'):
            with self.subTest(state):
                self.ran = []
                self.states = 'installed ok a\n%s ok demo\n' % state
                self.assertEqual(ub.finish(), 0)
                self.assertEqual(self.ran, [[ub.REPAIR]])
                self.assertFalse(os.path.exists(ub.FINISH_TRIES))
        self.assertFalse(os.path.exists(ub.REBOOT_REQUIRED))

    def test_only_the_journal(self):
        self.write(os.path.join(self.journal, 'tmp.i'))
        ub.finish()
        self.assertEqual(self.ran, [])
        self.write(os.path.join(self.journal, '0003'))
        ub.finish()
        self.assertEqual(self.ran, [[ub.REPAIR]])

    def test_the_desktop_asks_for_a_restart(self):
        self.states = 'unpacked ok libqt6core6t64:amd64\n'
        ub.finish()
        self.assertTrue(os.path.exists(ub.REBOOT_REQUIRED))

    def test_gives_up_until_something_changes(self):
        self.code = 1
        self.states = 'half-configured ok demo\n'
        for _ in range(5):
            ub.finish()
        self.assertEqual(len(self.ran), ub.MOST_TRIES)
        self.states += 'unpacked ok other\n'
        ub.finish()
        self.assertEqual(len(self.ran), ub.MOST_TRIES + 1)

    def test_a_fresh_copy_waits_for_the_internet(self):
        self.states = 'half-installed reinstreq demo\n'
        self.answers['State'] = 20
        ub.finish()
        self.assertEqual(self.ran, [])
        self.answers['State'] = 70
        ub.finish()
        self.assertEqual(self.ran, [[ub.REPAIR]])

    def test_an_install_still_going_is_left_alone(self):
        self.states = 'unpacked ok demo\n'
        self.patch(ub, 'installing', lambda: True)
        self.patch(ub, 'TURN_WAIT', 0)
        ub.finish()
        self.assertEqual(self.ran, [])


class SignedIn(unittest.TestCase):
    def ask(self, *sessions):
        def run(command, **_):
            if command[1] == 'list-sessions':
                return mock.Mock(returncode=0, stdout=''.join('%d 1000 x\n' % i for i in range(len(sessions))))
            return mock.Mock(returncode=0, stdout=sessions[int(command[2])])
        with mock.patch.object(ub.subprocess, 'run', run):
            return ub.signed_in()

    def test_who_counts(self):
        self.assertFalse(self.ask('Class=greeter\nState=active\n', 'Class=manager\nState=active\n'))
        self.assertFalse(self.ask('Class=user\nState=closing\n'))
        self.assertTrue(self.ask('Class=user\nState=closing\n', 'Class=user\nState=online\n'))
        self.assertTrue(self.ask(''))



class ActiveHours(Base):
    def chosen(self, value):
        with open(self.schedule, 'w', encoding='utf-8') as f:
            f.write('[Updates]\nActiveHours=%s\n' % value)
        return [hour for hour in range(24) if ub.inside(hour, ub.active_hours())]

    def test_never_keeps_no_hour_free_of_restarts(self):
        self.assertEqual(self.chosen('never'), [])

    def test_the_others_still_do(self):
        self.assertEqual(self.chosen('8-17'), list(range(8, 17)))
        self.assertEqual(self.chosen('22-6'), [0, 1, 2, 3, 4, 5, 22, 23])
        self.assertEqual(self.chosen('nonsense'), list(range(8, 17)))


class Turn(unittest.TestCase):
    def test_waits_for_an_install_and_never_for_good(self):
        answers = iter([True, True, False])
        with mock.patch.object(ub, 'installing', lambda: next(answers)), mock.patch.object(ub.time, 'sleep') as slept:
            self.assertEqual(ub.turn(), 0)
        self.assertEqual(slept.call_count, 2)
        clock = itertools.count(0, 600)
        with mock.patch.object(ub, 'installing', lambda: True), mock.patch.object(ub.time, 'sleep'), \
                mock.patch.object(ub.time, 'monotonic', lambda: next(clock)):
            self.assertEqual(ub.turn(), 0)

    def test_what_counts_as_installing(self):
        with tempfile.NamedTemporaryFile() as lock, mock.patch.object(ub, 'APT_LOCK', lock.name):
            for state, expected in (('activating', True), ('active', True), ('inactive', False), ('failed', False)):
                with mock.patch.object(ub.subprocess, 'run', return_value=mock.Mock(stdout=state + '\n')):
                    self.assertEqual(ub.installing(), expected, state)



class HeldBack(unittest.TestCase):
    def test_one_entry_that_names_each_exactly(self):
        names = ['libstdc++6', 'python3.13', 'kwin-wayland', 'libgbm1:i386']
        entry, = ub.held_back(names)
        pattern = re.fullmatch(r'Unattended-Upgrade::Package-Blacklist:: "(.*)";', entry).group(1)
        for name in names:
            self.assertTrue(re.match(pattern, name), name)
        for name in ('libstdc++6-dev', 'python3x13', 'kwin-wayland-data', 'x-kwin-wayland', 'libgbm1'):
            self.assertFalse(re.match(pattern, name), name)

    def test_nothing_held_back(self):
        # An entry with no names would match, and so hold back, nothing or all.
        self.assertEqual(ub.held_back([]), [])

if __name__ == '__main__':
    unittest.main()
