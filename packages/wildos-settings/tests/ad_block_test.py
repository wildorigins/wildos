"""The ad blocker's policy files, and what turning it off takes away."""

import importlib.machinery
import importlib.util
import json
import os
import sys
import tempfile
import unittest
from unittest import mock

sys.dont_write_bytecode = True
HELPER = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", "settings-ad-block")
loader = importlib.machinery.SourceFileLoader("ad_block", HELPER)
ad = importlib.util.module_from_spec(importlib.util.spec_from_loader("ad_block", loader))
loader.exec_module(ad)


class AdBlock(unittest.TestCase):
    def setUp(self):
        self.dir = tempfile.TemporaryDirectory()
        self.addCleanup(self.dir.cleanup)
        for name in ("FIREFOX", "CHROME"):
            p = mock.patch.object(ad, name, [self.dir.name + path for path in getattr(ad, name)])
            p.start()
            self.addCleanup(p.stop)

    def run_helper(self, action):
        with mock.patch.object(sys, "argv", ["settings-ad-block", action]), mock.patch.object(ad, "tidy_everyone") as tidied, \
                mock.patch.object(sys, "stderr"):
            self.tidied = tidied
            return ad.main()

    def read(self, path):
        with open(path, encoding="utf-8") as f:
            return json.load(f)

    def put(self, path, text):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)

    def test_on_then_off_leaves_nothing(self):
        before = sorted(os.listdir(self.dir.name))
        self.assertEqual(self.run_helper("on"), 0)
        for path in ad.FIREFOX:
            self.assertEqual(self.read(path)["policies"]["ExtensionSettings"][ad.UBLOCK]["installation_mode"], "normal_installed")
        for path in ad.CHROME:
            self.assertIn(ad.LITE, self.read(path)["ExtensionSettings"])
        self.assertEqual(self.run_helper("off"), 0)
        self.tidied.assert_called_once_with()
        left = [f for _, _, files in os.walk(self.dir.name) for f in files]
        self.assertEqual((before, left), ([], []))
        self.assertFalse(os.path.exists(self.dir.name + "/etc/firefox"))

    def test_off_when_it_was_never_on_touches_nobody(self):
        self.run_helper("off")
        self.tidied.assert_not_called()

    def test_another_policy_file_is_kept(self):
        mine = {"policies": {"DisablePocket": True, "ExtensionSettings": {"a@b": {"installation_mode": "blocked"}}}}
        self.put(ad.FIREFOX[0], json.dumps(mine))
        self.run_helper("on")
        self.assertIn(ad.UBLOCK, self.read(ad.FIREFOX[0])["policies"]["ExtensionSettings"])
        self.run_helper("off")
        self.assertEqual(self.read(ad.FIREFOX[0]), mine)

    def test_an_administrators_own_choice_stands(self):
        mine = {"policies": {"ExtensionSettings": {ad.UBLOCK: {"installation_mode": "force_installed", "install_url": "x"}}}}
        self.put(ad.FIREFOX[0], json.dumps(mine))
        self.run_helper("on")
        self.run_helper("off")
        self.assertEqual(self.read(ad.FIREFOX[0]), mine)

    def test_an_unreadable_file_is_left_alone(self):
        for text in ("{ broken", "[]", '{"policies": []}', '{"policies": {"ExtensionSettings": 3}}'):
            self.put(ad.FIREFOX[0], text)
            self.assertEqual(self.run_helper("on"), 1, text)
            with open(ad.FIREFOX[0], encoding="utf-8") as f:
                self.assertEqual(f.read(), text)
            self.assertTrue(os.path.exists(ad.CHROME[0]))

    def test_tidy_takes_only_the_copy_the_policy_brought(self):
        home = self.dir.name + "/home"
        kept = {}
        for name, source in (("ours", "enterprise-policy"), ("own", "amo"), ("none", None)):
            profile = os.path.join(home, ".config/mozilla/firefox", name)
            addon = {"id": ad.UBLOCK, "location": "app-profile", "installTelemetryInfo": source and {"source": source}}
            self.put(os.path.join(profile, "extensions.json"), json.dumps({"addons": [addon]}))
            kept[name] = os.path.join(profile, "extensions", ad.UBLOCK + ".xpi")
            self.put(kept[name], "x")
        self.put(os.path.join(home, ".mozilla/firefox/bad/extensions.json"), "[1]")
        ad.tidy(home)
        self.assertEqual({n: os.path.exists(p) for n, p in kept.items()}, {"ours": False, "own": True, "none": True})


if __name__ == "__main__":
    unittest.main()
