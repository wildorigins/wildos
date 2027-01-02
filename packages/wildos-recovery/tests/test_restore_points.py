"""Tests for the restore-points tool's pure helpers.

    python3 -I packages/wildos-recovery/tests/test_restore_points.py
"""

import importlib.machinery
import importlib.util
import os
import subprocess
import sys
import tempfile
import time
import unittest
from unittest import mock

HERE = os.path.dirname(os.path.abspath(__file__))
loader = importlib.machinery.SourceFileLoader("restore_points", os.path.join(HERE, "..", "files", "restore-points"))
spec = importlib.util.spec_from_loader("restore_points", loader)
rp = importlib.util.module_from_spec(spec)
loader.exec_module(rp)

FSTAB = """# /etc/fstab
UUID=1B34-06F8 /boot/efi vfat defaults,nofail 0 2
UUID=bf51522f-41e7-4724-9119-ce5ddc16442a /boot ext4 defaults,noatime 0 2
/dev/mapper/luks-x / btrfs subvol=/@ 0 0
"""

# What /proc/self/mounts shows while a restore point is being tried:
# grub-live's layer in memory over the read-only /boot partition.
PREVIEW_MOUNTS = """overlay / overlay rw,lowerdir=/run/wildos-snapshot/lower 0 0
/dev/vda2 /boot ext4 ro,noatime 0 0
/dev/vda1 /boot/efi vfat rw 0 0
overlay /boot overlay rw,lowerdir=/boot,upperdir=/run/grub-live/overlay_tmpfs_repo/1/upper 0 0
"""


class Tree:
    def __init__(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.path = self.tmp.name

    def write(self, rel, text):
        full = os.path.join(self.path, rel)
        os.makedirs(os.path.dirname(full), exist_ok=True)
        with open(full, "w") as f:
            f.write(text)
        return full


class PreviewBoot(unittest.TestCase):
    def setUp(self):
        self.top = Tree()
        self.running = Tree()
        self.mounts = self.running.write("mounts", PREVIEW_MOUNTS)

    def test_keeping_a_point_writes_the_boot_partition_not_the_layer(self):
        self.top.write("@/etc/fstab", FSTAB)
        folder, device = rp.preview_boot(self.top.path, self.mounts, self.running.path)
        self.assertIsNone(folder)
        self.assertEqual(device, "/dev/disk/by-uuid/bf51522f-41e7-4724-9119-ce5ddc16442a")

    def test_falls_back_to_the_running_systems_fstab(self):
        self.running.write("etc/fstab", FSTAB)
        folder, device = rp.preview_boot(self.top.path, self.mounts, self.running.path)
        self.assertEqual(device, "/dev/disk/by-uuid/bf51522f-41e7-4724-9119-ce5ddc16442a")

    def test_no_boot_partition_uses_the_systems_own_folder(self):
        self.top.write("@/etc/fstab", "/dev/mapper/luks-x / btrfs subvol=/@ 0 0\n")
        folder, device = rp.preview_boot(self.top.path, self.mounts, self.running.path)
        self.assertIsNone(device)
        self.assertEqual(folder, os.path.join(self.top.path, "@", "boot"))


class Fstab(unittest.TestCase):
    def test_devices(self):
        t = Tree()
        t.write("etc/fstab", FSTAB + "PARTUUID=abc /data ext4 defaults 0 2\nLABEL=x /x ext4 defaults 0 2\n/dev/sdb1 /y ext4 defaults 0 2\n")
        self.assertEqual(rp.fstab_device(t.path, "/boot/efi"), "/dev/disk/by-uuid/1B34-06F8")
        self.assertEqual(rp.fstab_device(t.path, "/data"), "/dev/disk/by-partuuid/abc")
        self.assertEqual(rp.fstab_device(t.path, "/x"), "/dev/disk/by-label/x")
        self.assertEqual(rp.fstab_device(t.path, "/y"), "/dev/sdb1")
        self.assertIsNone(rp.fstab_device(t.path, "/nothing"))
        self.assertTrue(rp.fstab_has(t.path, "/boot"))
        self.assertFalse(rp.fstab_has(t.path, "/home"))

    def test_commented_lines_are_skipped(self):
        t = Tree()
        t.write("etc/fstab", "#UUID=old /boot ext4 defaults 0 2\n")
        self.assertIsNone(rp.fstab_device(t.path, "/boot"))


class Mounts(unittest.TestCase):
    def test_top_mount_wins(self):
        t = Tree()
        path = t.write("mounts", PREVIEW_MOUNTS)
        self.assertEqual(rp.mount_fstype("/boot", path), "overlay")
        self.assertEqual(rp.mount_fstype("/boot/efi", path), "vfat")
        self.assertIsNone(rp.mount_fstype("/home", path))


HOLD = """import fcntl, sys, time
f = open(sys.argv[1], "w")
fcntl.lockf(f, fcntl.LOCK_EX)
print("held", flush=True)
time.sleep(60)
"""


class BesideInstalls(unittest.TestCase):
    def setUp(self):
        self.tree = Tree()
        self.lock = self.tree.write("lock-frontend", "")
        for name, value in (("APT_LOCK", self.lock), ("RUN", os.path.join(self.tree.path, "run"))):
            patcher = mock.patch.object(rp, name, value)
            patcher.start()
            self.addCleanup(patcher.stop)
        os.makedirs(rp.RUN)

    def install(self):
        p = subprocess.Popen([sys.executable, "-c", HOLD, self.lock], stdout=subprocess.PIPE, text=True)
        self.addCleanup(p.stdout.close)
        self.addCleanup(p.wait)
        self.addCleanup(p.kill)
        p.stdout.readline()
        return p

    def test_an_install_is_seen_and_so_is_its_end(self):
        self.assertFalse(rp.apt_busy())
        p = self.install()
        self.assertTrue(rp.apt_busy())
        p.kill()
        p.wait()
        self.assertFalse(rp.apt_busy())

    def test_no_lock_file_is_no_install(self):
        with mock.patch.object(rp, "APT_LOCK", self.lock + "-none"):
            self.assertFalse(rp.apt_busy())

    def test_measuring_stops_for_an_install(self):
        self.install()
        began = time.monotonic()
        with self.assertRaises(rp.AptBusy):
            rp.walk(["sleep", "30"])
        self.assertLess(time.monotonic() - began, 5)

    def test_measuring_gives_its_output(self):
        self.assertEqual(rp.walk(["echo", "12 x"]), "12 x\n")
        with self.assertRaises(subprocess.CalledProcessError):
            rp.walk(["false"])

    def test_waits_starts_over_and_does_what_was_asked_meanwhile(self):
        busy = iter([True, True, False, True, False, False])
        runs = []

        def work(when_due):
            runs.append(when_due)
            if len(runs) == 1:
                raise rp.AptBusy
            if len(runs) == 2:
                open(rp.prune_wanted(), "w").close()

        with mock.patch.object(rp, "apt_busy", lambda: next(busy)), mock.patch.object(rp, "measure_and_prune", work), \
                mock.patch.object(rp.time, "sleep") as slept:
            rp.prune_between_installs(when_due=True)
        self.assertEqual(runs, [True] * 3)
        self.assertEqual(slept.call_count, 3)
        self.assertFalse(os.path.exists(rp.prune_wanted()))

    def test_an_interrupted_measurement_is_not_noted_as_done(self):
        store = mock.Mock(dir=self.tree.path)
        with mock.patch.object(rp, "measure_points", side_effect=rp.AptBusy), mock.patch.object(rp, "forget_walked_files"):
            with self.assertRaises(rp.AptBusy):
                rp.measure(store)
        self.assertFalse(rp.measured_recently(store))
        with mock.patch.object(rp, "measure_points", return_value=5), mock.patch.object(rp, "forget_walked_files"):
            self.assertEqual(rp.measure(store), 5)
        self.assertTrue(rp.measured_recently(store))



class AppList(unittest.TestCase):
    """An account's list of apps is read again only when the folder of app
    entries is newer than it."""

    def setUp(self):
        self.tree = Tree()
        entry = self.tree.write("usr/share/applications/gimp.desktop", "[Desktop Entry]\n")
        self.folder = os.path.dirname(entry)
        self.old = time.time() - 30 * 24 * 3600
        os.utime(self.folder, (self.old, self.old))

    def test_going_back_makes_the_app_list_out_of_date(self):
        before = time.time() - 1
        rp.apps_changed(self.tree.path)
        self.assertGreaterEqual(os.stat(self.folder).st_mtime, before)

    def test_both_kinds_of_disk_do_it(self):
        store = mock.Mock(dir=self.tree.path)
        store.data.return_value = self.tree.path
        with mock.patch.multiple(rp, run=mock.DEFAULT, merge_accounts=mock.DEFAULT, restore_boot=mock.DEFAULT,
                                 system_excludes=mock.Mock(return_value=[])):
            rp.ext4_restore(store, {"id": 1}, self.tree.path, "/boot")
        self.assertGreater(os.stat(self.folder).st_mtime, self.old + 3600)
        with mock.patch.multiple(rp, run=mock.DEFAULT, carry_over=mock.DEFAULT, merge_accounts=mock.DEFAULT,
                                 copy_boot=mock.Mock(side_effect=OSError)), mock.patch.object(rp, "apps_changed") as changed:
            store.point_dir.return_value = os.path.join(self.tree.path, "undo")
            with self.assertRaises(OSError):
                rp.btrfs_go_back(store, {"id": 1}, self.tree.path, "/boot", "/")
        changed.assert_called_once_with(os.path.join(self.tree.path, "@new"))

    def test_a_system_without_the_folder_is_no_problem(self):
        with tempfile.TemporaryDirectory() as empty:
            rp.apps_changed(empty)


if __name__ == "__main__":
    sys.exit(unittest.main())
