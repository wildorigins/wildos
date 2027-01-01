#!/usr/bin/env python3
# One Steam game's settings, as Games changes them: only that game's lines in
# Steam's own files, and only while Steam is closed.
import importlib.machinery
import importlib.util
import json
import os
import sys
import tempfile
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
TOOL = os.path.join(HERE, "..", "data", "wildos-proton")

CONFIG = '''"InstallConfigStore"
{
\t"Software"
\t{
\t\t"Valve"
\t\t{
\t\t\t"Steam"
\t\t\t{
\t\t\t\t"ConnectCache"
\t\t\t\t{
\t\t\t\t\t"abc"\t\t"secret"
\t\t\t\t}
\t\t\t\t"Site"\t\t"https://example.com/a//b"
\t\t\t}
\t\t}
\t}
}
'''
LOCAL = '''"UserLocalConfigStore"
{
\t"friends"
\t{
\t\t"PersonaName"\t\t"A \\\\\\"name\\\\\\" \\xe9"
\t}
\t"software"
\t{
\t\t"valve"
\t\t{
\t\t\t"Steam"
\t\t\t{
\t\t\t\t"Apps"
\t\t\t\t{
\t\t\t\t\t"620"
\t\t\t\t\t{
\t\t\t\t\t\t"LastPlayed"\t\t"1700000000"
\t\t\t\t\t\t"LaunchOptions"\t\t"gamemoderun %command% -novid"
\t\t\t\t\t}
\t\t\t\t\t"70"
\t\t\t\t\t{
\t\t\t\t\t\t"LastPlayed"\t\t"1"
\t\t\t\t\t}
\t\t\t\t}
\t\t\t}
\t\t}
\t}
\t"url"\t\t"https://store.example.com/?a={b}"
}
'''
CARDS = [{"id": "0000:00:02.0", "name": "Intel", "driver": "i915", "ids": "8086:46a6",
          "env": ["DRI_PRIME=pci-0000_00_02_0", "MESA_VK_DEVICE_SELECT=8086:46a6"]},
         {"id": "0000:01:00.0", "name": "NVIDIA", "driver": "nvidia", "ids": "10de:28a0",
          "env": ["__NV_PRIME_RENDER_OFFLOAD=1", "__GLX_VENDOR_LIBRARY_NAME=nvidia"]}]


class SteamGameSettings(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory()
        self.addCleanup(self.folder.cleanup)
        home = self.folder.name
        for name in ("XDG_CONFIG_HOME", "XDG_STATE_HOME", "XDG_CACHE_HOME"):
            os.environ.pop(name, None)
        os.environ["HOME"] = home
        loader = importlib.machinery.SourceFileLoader("wildos_proton", TOOL)
        sys.dont_write_bytecode = True
        self.tool = importlib.util.module_from_spec(importlib.util.spec_from_loader("wildos_proton", loader))
        loader.exec_module(self.tool)
        self.running = False
        self.tool.steam_running = lambda: self.running
        self.tool.graphics_cards = lambda: CARDS
        self.later = []
        self.tool.subprocess.run = lambda *a, **k: self.later.append(a)
        root = os.path.join(home, ".local/share/Steam")
        self.config = os.path.join(root, "config/config.vdf")
        self.local = os.path.join(root, "userdata/12345/config/localconfig.vdf")
        self.write(os.path.join(root, "steamapps/appmanifest_620.acf"), '"AppState"\n{\n}\n')
        self.write(os.path.join(root, "steamapps/appmanifest_70.acf"), '"AppState"\n{\n}\n')
        self.write(self.config, CONFIG)
        self.write(self.local, LOCAL)
        self.write(os.path.join(root, "userdata/999/config/localconfig.vdf"), LOCAL)
        self.write(os.path.join(root, "config/loginusers.vdf"),
                   '"users"\n{\n\t"76561197960266727"\n\t{\n\t\t"Timestamp"\t\t"5"\n\t}\n'
                   '\t"76561197960278073"\n\t{\n\t\t"Timestamp"\t\t"9"\n\t}\n}\n')
        os.chmod(self.config, 0o600)
        self.tool.set_pref("default", False)

    def write(self, path, text):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "w", encoding="latin-1", newline="") as f:
            f.write(text)

    def read(self, path):
        with open(path, encoding="latin-1", newline="") as f:
            return f.read()

    def test_reads_what_steam_has(self):
        now = self.tool.game_settings("620")
        self.assertTrue(now["supported"])
        self.assertEqual((now["tool"], now["options"], now["card"]), ("", "gamemoderun %command% -novid", ""))

    def test_changes_only_the_lines_of_the_game(self):
        self.assertEqual(self.tool.set_game("620", {"tool": "", "options": '-w "a b"', "card": ""}), 0)
        self.assertEqual(self.read(self.local), LOCAL.replace("gamemoderun %command% -novid", '-w \\"a b\\"'))
        self.assertEqual(self.read(self.config), CONFIG)
        self.assertEqual(self.tool.game_settings("620")["options"], '-w "a b"')

    def test_taking_it_all_back_leaves_the_files_as_they_were(self):
        self.tool.set_game("70", {"tool": "proton_9", "options": "-x", "card": "0000:01:00.0"})
        self.assertIn('"70"\n\t\t\t\t\t{\n\t\t\t\t\t\t"name"\t\t"proton_9"', self.read(self.config))
        self.assertEqual(self.tool.game_settings("70")["tool"], "proton_9")
        self.tool.set_game("70", {"tool": "", "options": "", "card": ""})
        self.assertEqual(self.read(self.local), LOCAL)
        self.assertEqual(self.tool.vdf_load(self.read(self.config))["InstallConfigStore"]["Software"]["Valve"]["Steam"]
                         ["CompatToolMapping"], {})

    def test_card_goes_in_front_and_comes_back_apart(self):
        for options in ("", "-novid", "gamemoderun %command% -novid", "A=b  %command%"):
            for card in CARDS:
                self.tool.set_game("620", {"tool": "", "options": options, "card": card["id"]})
                line = self.tool.vdf_get(self.read(self.local), self.tool.LOCAL + ["620", "LaunchOptions"])
                self.assertTrue(line.startswith(" ".join(card["env"]) + " "))
                self.assertEqual(line.count("%command%"), 1)
                now = self.tool.game_settings("620")
                self.assertEqual((now["options"], now["card"]), (options, card["id"]))

    def test_a_card_set_by_hand_is_left_to_be_seen(self):
        line = "DRI_PRIME=1 %command%"
        self.write(self.local, LOCAL.replace("gamemoderun %command% -novid", line))
        now = self.tool.game_settings("620")
        self.assertEqual((now["options"], now["card"]), (line, ""))

    def test_waits_for_steam_to_close(self):
        self.running = True
        self.tool.set_game("620", {"tool": "proton_9", "options": "-later", "card": ""})
        self.assertEqual((self.read(self.local), self.read(self.config)), (LOCAL, CONFIG))
        self.assertEqual(len(self.later), 1)
        now = self.tool.game_settings("620")
        self.assertEqual((now["waiting"], now["tool"], now["options"]), (True, "proton_9", "-later"))
        self.running = False
        self.tool.apply(True)
        now = self.tool.game_settings("620")
        self.assertEqual((now["waiting"], now["tool"], now["options"]), (False, "proton_9", "-later"))

    def test_own_choice_of_wild_os_proton_is_kept(self):
        self.tool.set_game("620", {"tool": "wildos-proton", "options": "", "card": ""})
        self.tool.apply(False)
        self.assertEqual(self.tool.game_settings("620")["tool"], "wildos-proton")

    def test_addresses_survive_a_rewrite(self):
        whole = self.tool.vdf_load(self.tool.vdf_dump(self.tool.vdf_load(LOCAL)))
        self.assertEqual(whole, self.tool.vdf_load(LOCAL))
        self.assertEqual(whole["UserLocalConfigStore"]["url"], "https://store.example.com/?a={b}")

    def test_a_broken_file_is_left_alone(self):
        broken = LOCAL[:-20]
        self.write(self.local, broken)
        self.assertFalse(self.tool.game_settings("620")["supported"])
        self.assertEqual(self.tool.set_game("620", {"options": "-x"}), 3)
        self.assertEqual(self.read(self.local), broken)

    def test_steam_from_flathub(self):
        home = self.folder.name
        flatpak = os.path.join(home, ".var/app/com.valvesoftware.Steam/.local/share")
        os.makedirs(flatpak)
        os.rename(os.path.join(home, ".local/share/Steam"), os.path.join(flatpak, "Steam"))
        self.assertEqual(self.tool.set_game("620", {"tool": "proton_9", "options": "-x", "card": ""}), 0)
        now = self.tool.game_settings("620")
        self.assertEqual((now["waiting"], now["tool"], now["options"]), (False, "proton_9", "-x"))

    def test_the_file_stays_private(self):
        self.tool.set_game("620", {"tool": "proton_9", "options": "", "card": ""})
        self.assertEqual(os.stat(self.config).st_mode & 0o777, 0o600)


if __name__ == "__main__":
    unittest.main()
