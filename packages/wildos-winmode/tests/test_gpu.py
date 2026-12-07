import os
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

from winmode import gpu

GB = 1024 ** 3


def card(address, ident, driver="i915", boot=False, screens=False, group=None, slices=0):
    return {"address": address, "id": ident, "driver": driver, "boot": boot, "screens": screens,
            "group": group if group is not None else [address], "slices": slices}


XPS = [card("0000:00:02.0", "8086:9a49", driver="xe", boot=True, screens=True, slices=7)]
TOWER = [
    card("0000:00:02.0", "8086:4680"),
    card("0000:01:00.0", "10de:2204", driver="nvidia", boot=True, screens=True, group=["0000:01:00.0", "0000:01:00.1"]),
]
LUNAR = [card("0000:00:02.0", "8086:64a0", driver="xe", boot=True, screens=True, slices=2)]


class Choose(unittest.TestCase):
    def test_tiger_lake_never_slices(self):
        r = gpu.choose(XPS, {"mode": "auto"}, 16 * GB)
        self.assertEqual(r["route"], "none")
        self.assertIn("Intel graphics", r["why"])

    def test_newer_intel_slices_automatically(self):
        r = gpu.choose(LUNAR, {"mode": "auto"}, 16 * GB)
        self.assertEqual((r["route"], r["device"], r["restart"]), ("slice", "0000:00:02.0", False))

    def test_slice_needs_the_built_in_graphics_translated(self):
        self.assertTrue(gpu.choose(LUNAR, None, 16 * GB, igfx=False)["restart"])

    def test_a_device_that_faulted_is_left_alone(self):
        self.assertEqual(gpu.choose(LUNAR, None, 16 * GB, blocked={"8086:64a0"})["route"], "none")

    def test_slice_only_where_xe_already_runs(self):
        alder = [card("0000:00:02.0", "8086:4680", driver="i915", boot=True, screens=True, slices=7)]
        self.assertEqual(gpu.choose(alder, None, 32 * GB)["route"], "none")

    def test_spare_is_offered_never_taken(self):
        r = gpu.choose(TOWER, {"mode": "auto"}, 62 * GB)
        self.assertEqual(r["route"], "none")
        self.assertEqual(r["spare"], ["0000:00:02.0"])

    def test_spare_when_chosen(self):
        r = gpu.choose(TOWER, {"mode": "spare", "device": "0000:00:02.0"}, 62 * GB, igfx=False)
        self.assertEqual((r["route"], r["restart"]), ("spare", True))
        r = gpu.choose(TOWER, {"mode": "spare", "device": "0000:00:02.0"}, 62 * GB, igfx=True)
        self.assertEqual((r["route"], r["restart"]), ("spare", False))

    def test_the_card_with_the_screens_is_not_spare(self):
        r = gpu.choose(TOWER, {"mode": "spare", "device": "0000:01:00.0"}, 62 * GB)
        self.assertEqual(r["route"], "none")

    def test_shared_group_is_not_spare(self):
        shared = [TOWER[1], card("0000:00:02.0", "8086:4680", group=["0000:00:02.0", "0000:00:14.0"])]
        self.assertEqual(gpu.spare_candidates(shared, 62 * GB), [])

    def test_little_memory_has_no_spare(self):
        self.assertEqual(gpu.spare_candidates(TOWER, 8 * GB), [])

    def test_off_and_no_iommu(self):
        self.assertEqual(gpu.choose(LUNAR, {"mode": "off"}, 16 * GB)["route"], "none")
        self.assertEqual(gpu.choose(LUNAR, None, 16 * GB, iommu=False)["route"], "none")


class Names(unittest.TestCase):
    """What Settings and setup call each device instead of its address."""

    def setUp(self):
        gpu._names.clear()

    def lspci(self, out):
        from unittest import mock
        return mock.patch.object(gpu.subprocess, "run", lambda *a, **k: mock.Mock(stdout=out))

    def test_built_in_intel(self):
        self.assertEqual(gpu.name(TOWER[0]), "Intel built-in graphics")

    def test_card_by_its_model(self):
        out = "\n".join(["Slot:\t01:00.0", "Vendor:\tNVIDIA Corporation", "Device:\tGA102 [GeForce RTX 3090]", ""])
        with self.lspci(out):
            self.assertEqual(gpu.name(TOWER[1]), "NVIDIA GeForce RTX 3090")

    def test_maker_when_lspci_is_missing(self):
        from unittest import mock
        def missing(*a, **k):
            raise FileNotFoundError("lspci")
        with mock.patch.object(gpu.subprocess, "run", missing):
            self.assertEqual(gpu.name(card("0000:03:00.0", "1002:73bf")), "AMD graphics card")


class Sysfs(unittest.TestCase):
    def test_reads_adapters(self):
        with tempfile.TemporaryDirectory() as d:
            pci = os.path.join(d, "bus", "pci", "devices")
            groups = os.path.join(d, "kernel", "iommu_groups", "3", "devices")
            dev = os.path.join(pci, "0000:00:02.0")
            os.makedirs(os.path.join(dev, "drm", "card0", "card0-eDP-1"))
            os.makedirs(groups)
            open(os.path.join(groups, "0000:00:02.0"), "w").close()
            for name, value in (("class", "0x030000"), ("vendor", "0x8086"), ("device", "0x9a49"), ("boot_vga", "1"),
                                ("sriov_totalvfs", "7")):
                with open(os.path.join(dev, name), "w") as f:
                    f.write(value + "\n")
            with open(os.path.join(dev, "drm", "card0", "card0-eDP-1", "status"), "w") as f:
                f.write("connected\n")
            os.symlink(os.path.join(d, "kernel", "iommu_groups", "3"), os.path.join(dev, "iommu_group"))
            found = gpu.adapters(pci)
        self.assertEqual(found, [{"address": "0000:00:02.0", "id": "8086:9a49", "driver": "", "boot": True,
                                  "screens": True, "group": ["0000:00:02.0"], "slices": 7}])


class Definition(unittest.TestCase):
    def test_devices_in_and_out(self):
        xml = "<domain><devices>\n    <disk/>\n  </devices></domain>"
        with_one = gpu.with_devices(xml, ["0000:00:02.1"])
        self.assertEqual(gpu.held_devices(with_one), ["0000:00:02.1"])
        self.assertEqual(gpu.with_devices(with_one, ["0000:00:02.1"]), with_one)
        self.assertEqual(gpu.held_devices(gpu.with_devices(with_one, [])), [])

    def test_libvirt_form_is_read(self):
        xml = ("<hostdev mode='subsystem' type='pci' managed='no'>\n  <driver name='vfio'/>\n  <source>\n"
               "    <address domain='0x0000' bus='0x00' slot='0x02' function='0x1'/>\n  </source>\n  "
               "<alias name='hostdev0'/>\n</hostdev>")
        self.assertEqual(gpu.held_devices(xml), ["0000:00:02.1"])


class Faults(unittest.TestCase):
    LOG = """\
kernel: DMAR: [DMA Write NO_PASID] Request device [0000:00:02.0] fault addr 0xf2992000 [fault reason 0x07] Next page table ptr is invalid
kernel: xe 0000:00:02.0: [drm] Tile0: GT0: Engine memory CAT error: class=rcs, logical_mask: 0x1, guc_id=44
kernel: DMAR: [DMA Read NO_PASID] Request device [0000:3a:00.0] fault addr 0x1000 [fault reason 0x06]
kernel: xe 0000:00:02.0: [drm] Tile0: GT0: Timedout job: seqno=1 in plasmashell
"""

    def test_counts_the_devices_involved_and_driver_faults(self):
        hits = gpu.faults(self.LOG, ["0000:00:02.0", "0000:00:02.1"])
        self.assertEqual(len(hits), 2)

    def test_other_devices_dont_count(self):
        self.assertEqual(len(gpu.faults(self.LOG.splitlines()[2], ["0000:00:02.0"])), 0)


class Service(unittest.TestCase):
    def svc(self, state=None):
        from types import SimpleNamespace
        logs = []
        return SimpleNamespace(state=state or {}, domain="w", save_state=lambda: None, changed=lambda: logs.append("changed"),
                               boot_line_for=lambda route: logs.append(("boot", route["route"]))), logs

    def test_slice_prepared_and_defined(self):
        from unittest import mock
        from winmode import system
        s, logs = self.svc()
        defined = []
        patches = [
            mock.patch.object(system.gpu, "adapters", lambda: LUNAR),
            mock.patch.object(system.gpu, "iommu_on", lambda: True),
            mock.patch.object(system.gpu, "igfx_translated", lambda: True),
            mock.patch.object(system.gpu, "make_slice", lambda parent: "0000:00:02.1"),
            mock.patch.object(system.gpu, "slice_address", lambda parent, root=None: "0000:00:02.1"),
            mock.patch.object(system.gpu, "bind_vfio", lambda dev: None),
            mock.patch.object(system.hostinfo, "meminfo", lambda: (8 * GB, 16 * GB)),
            mock.patch.object(system.virsh, "dumpxml", lambda d, inactive=False: "<domain><devices>\n  </devices></domain>"),
            mock.patch.object(system.virsh, "run", lambda *a, **k: defined.append(a)),
            mock.patch.object(system.config, "STATE_DIR", tempfile.mkdtemp()),
        ]
        for p in patches:
            p.start()
        try:
            system.Service.prepare_graphics(s)
        finally:
            for p in patches:
                p.stop()
        self.assertEqual(s.state["gpu"]["route"], "slice")
        self.assertEqual(s.state["gpu"]["devices"], ["0000:00:02.1"])
        self.assertEqual(s.state["gpu"]["watch"], ["0000:00:02.0", "0000:00:02.1"])
        self.assertEqual(defined[0][0], "define")

    def test_fault_blocks_the_device(self):
        from unittest import mock
        from winmode import system
        s, logs = self.svc({"gpu": {"route": "slice", "devices": ["0000:00:02.1"], "watch": ["0000:00:02.0", "0000:00:02.1"],
                                    "parent": "0000:00:02.0", "watched_to": 1}})

        class Ran:
            stdout = Faults.LOG
        with mock.patch.object(system.virsh, "state", lambda d: "running"),                 mock.patch.object(system.subprocess, "run", lambda *a, **k: Ran()),                 mock.patch.object(system.gpu, "adapters", lambda: XPS):
            system.Service.watch_graphics(s)
        self.assertIn("8086:9a49", s.state["gpu_blocked"])
        self.assertTrue(s.state["restart_pending"])

    def test_no_save_to_disk_while_holding_a_device(self):
        from types import SimpleNamespace
        from unittest import mock
        from winmode import system
        s = SimpleNamespace(state={"gpu": {"devices": ["0000:00:02.1"]}}, domain="w", old_share=False)
        s.gpu_held = lambda: system.Service.gpu_held(s)
        with mock.patch.object(system.virsh, "state", lambda d: "paused"):
            self.assertFalse(system.Service.save_ok(s))
            s.state["gpu"]["devices"] = []
            self.assertTrue(system.Service.save_ok(s))


if __name__ == "__main__":
    unittest.main()
