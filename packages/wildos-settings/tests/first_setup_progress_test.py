#!/usr/bin/python3
"""The card after installing shows how far the browser has got."""
import importlib.machinery
import importlib.util
import os
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
loader = importlib.machinery.SourceFileLoader("first_setup", os.path.join(HERE, "..", "data", "first-setup"))
spec = importlib.util.spec_from_loader("first_setup", loader)
setup = importlib.util.module_from_spec(spec)
loader.exec_module(setup)


class Progress(unittest.TestCase):
    def test_reads_what_flatpak_writes(self):
        self.assertEqual(setup.install_percent("Installing 1/4… ████ 50%  1.2 MB/s  00:10"), 12)
        self.assertEqual(setup.install_percent("Installing 1/4 90%\rInstalling 3/4 ██ 20%"), 55)
        self.assertEqual(setup.install_percent("Installing 4/4 100%"), 99)

    def test_nothing_to_read(self):
        self.assertIsNone(setup.install_percent("Looking for matches…"))
        self.assertIsNone(setup.install_percent(""))

    def test_a_command_is_heard_and_its_code_kept(self):
        with tempfile.TemporaryDirectory() as d:
            fake = os.path.join(d, "fake")
            with open(fake, "w", encoding="utf-8") as f:
                f.write('#!/bin/sh\n[ -t 1 ] || exit 9\nprintf "Installing 1/2 40%%\\r"\nsleep 0.2\n'
                        'printf "Installing 2/2 50%%\\r"\nexit ${1:-0}\n')
            os.chmod(fake, 0o755)
            heard = []
            self.assertEqual(setup.run_heard([fake], heard.append, 20), 0)
            self.assertEqual(heard[-1], 75)
            self.assertEqual(setup.run_heard([fake, "3"], heard.append, 20), 3)

    def test_one_that_never_ends_is_stopped(self):
        self.assertNotEqual(setup.run_heard(["sleep", "60"], lambda p: None, 1), 0)

    def test_one_that_is_not_there(self):
        self.assertNotEqual(setup.run_heard(["/nonexistent/flatpak"], lambda p: None, 5), 0)


class Steam(unittest.TestCase):
    def test_debians_steam_counts(self):
        was = setup.installed, setup.apt, setup.run
        self.addCleanup(lambda: [setattr(setup, n, f) for n, f in zip(("installed", "apt", "run"), was)])
        setup.installed = lambda package: package in ("steam-installer", "steam-libs-i386:i386")
        setup.apt = setup.run = lambda *a, **k: self.fail("nothing is left to install")
        self.assertEqual(setup.system_steam(), {"state": "done"})


if __name__ == "__main__":
    unittest.main()
