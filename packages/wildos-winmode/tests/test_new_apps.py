"""Apps reach Start however they were installed: Windows says its Start menu
changed, and the agent reads it again."""

import unittest
from unittest import mock

from winmode import agent, system


class Agent(unittest.TestCase):
    def setUp(self):
        a = self.agent = agent.Agent.__new__(agent.Agent)
        a.apps_seen, a.apps_reading, a.removing = None, False, False
        a.reads = []
        a.m_refresh = lambda sender, defer=None: a.reads.append(defer)
        a.refresh_host = mock.Mock()
        later = mock.patch.object(agent.GLib, "idle_add", lambda f: f())
        later.start()
        self.addCleanup(later.stop)

    def status(self, mark, connected=True, **more):
        return dict({"apps_mark": mark, "guest": {"connected": connected}}, **more)

    def test_a_change_is_read_once(self):
        a = self.agent
        a.follow_apps(self.status("w-1"))
        a.follow_apps(self.status("w-1"))
        self.assertEqual(len(a.reads), 1)
        a.reads[0].done("")
        a.follow_apps(self.status("w-1"))
        self.assertEqual(len(a.reads), 1)
        a.follow_apps(self.status("w-2"))
        self.assertEqual(len(a.reads), 2)

    def test_a_change_during_a_read_is_read_after_it(self):
        a = self.agent
        a.follow_apps(self.status("w-1"))
        a.follow_apps(self.status("w-2"))
        self.assertEqual(len(a.reads), 1)
        a.reads[0].done("")
        a.refresh_host.assert_called_once_with()
        a.follow_apps(self.status("w-2"))
        self.assertEqual(len(a.reads), 2)

    def test_a_failed_read_is_tried_again(self):
        a = self.agent
        a.follow_apps(self.status("w-1"))
        with mock.patch.object(agent.GLib, "timeout_add_seconds") as wait:
            a.reads[0].done("couldn't")
        wait.assert_called_once_with(agent.APPS_AGAIN_S, mock.ANY)
        a.follow_apps(self.status("w-1"))
        self.assertEqual(len(a.reads), 2)

    def test_nothing_is_read_without_windows(self):
        a = self.agent
        for st in ({}, self.status(None), self.status("w-1", connected=False), self.status("w-1", setup={"running": True})):
            a.follow_apps(st)
        self.assertEqual(a.reads, [])


class Service(unittest.TestCase):
    def test_the_mark_is_kept_and_told_once(self):
        s = system.Service.__new__(system.Service)
        s.apps_mark, s.changed = None, mock.Mock()
        for msg in ({"apps": "w-1"}, {"apps": "w-1"}, {"apps": None}, {"apps": 7}, {}):
            s.guest_event(dict(msg, type="apps-changed"))
        self.assertEqual(s.apps_mark, "w-1")
        s.changed.assert_called_once_with()
        s.guest_event({"type": "apps-changed", "apps": "x" * 5000})
        self.assertEqual(len(s.apps_mark), 60)


if __name__ == "__main__":
    unittest.main()
