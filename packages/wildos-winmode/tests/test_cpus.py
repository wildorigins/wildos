import os
import re
import sys
import tempfile
import unittest

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))

from winmode import cpus

TEMPLATE = os.path.join(os.path.dirname(__file__), "..", "data", "templates", "domain.xml.in")


def smt(cores, threads=2):
    """Linux numbering: core i's threads are i, i + cores, ..."""
    return [[c + t * cores for t in range(threads)] for c in range(cores)]


class Plan(unittest.TestCase):
    def test_four_core_laptop_keeps_the_first_core(self):
        p = cpus.plan(smt(4))
        self.assertEqual(p["vcpus"], 6)
        self.assertEqual(p["threads"], 2)
        self.assertEqual(p["pins"], [1, 5, 2, 6, 3, 7])
        self.assertEqual(p["housekeeping"], [0, 4])

    def test_hybrid_gets_performance_cores_only(self):
        # i9-12900K: eight performance cores with two threads (0-15), eight
        # efficiency cores with one (16-23).
        cores = [[2 * i, 2 * i + 1] for i in range(8)] + [[16 + i] for i in range(8)]
        p = cpus.plan(cores, performance=set(range(16)))
        self.assertEqual(p["vcpus"], 8)
        self.assertEqual(p["threads"], 2)
        self.assertTrue(set(p["pins"]) <= set(range(16)))
        self.assertEqual(p["housekeeping"], list(range(16, 24)))

    def test_two_cores_stay_unpinned(self):
        p = cpus.plan(smt(2))
        self.assertEqual((p["vcpus"], p["pins"]), (4, None))

    def test_big_host_is_capped(self):
        p = cpus.plan(smt(16))
        self.assertEqual(p["vcpus"], 8)
        self.assertNotIn(0, p["pins"])

    def test_no_hyperthreading(self):
        p = cpus.plan([[i] for i in range(6)])
        self.assertEqual((p["vcpus"], p["threads"], p["housekeeping"]), (5, 1, [0]))

    def test_reads_sysfs(self):
        with tempfile.TemporaryDirectory() as d:
            with open(os.path.join(d, "online"), "w") as f:
                f.write("0-7\n")
            for c in range(8):
                os.makedirs(os.path.join(d, f"cpu{c}", "topology"))
                with open(os.path.join(d, f"cpu{c}", "topology", "thread_siblings_list"), "w") as f:
                    f.write(f"{c % 4},{c % 4 + 4}\n")
            cores, perf = cpus.host_cores(d, os.path.join(d, "missing"))
        self.assertEqual(cores, smt(4))
        self.assertIsNone(perf)


class Shape(unittest.TestCase):
    def setUp(self):
        with open(TEMPLATE, encoding="utf-8") as f:
            self.xml = f.read().replace("@CPUS@", "8")

    def test_pinned_shape(self):
        out = cpus.shape_xml(self.xml, cpus.plan(smt(4)))
        self.assertIn("<vcpu placement='static'>6</vcpu>", out)
        self.assertIn("cores='3' threads='2'", out)
        self.assertEqual(len(re.findall(r"<vcpupin ", out)), 6)
        self.assertIn("<emulatorpin cpuset='0,4'/>", out)
        self.assertIn("discard='unmap' iothread='1' queues='6'", out)
        self.assertEqual(out.count("iothread='1'"), 2)
        self.assertIn("queues='6'", out)

    def test_idempotent_and_reversible(self):
        once = cpus.shape_xml(self.xml, cpus.plan(smt(4)))
        self.assertEqual(cpus.shape_xml(once, cpus.plan(smt(4))), once)
        flat = cpus.shape_xml(once, cpus.plan(smt(2)))
        self.assertNotIn("<cputune>", flat)
        self.assertIn("<iothreads>1</iothreads>", flat)
        self.assertEqual(flat.count("<iothreads>"), 1)

    def test_enlightenments_added_once(self):
        once = cpus.shape_xml(self.xml, cpus.plan(smt(4)))
        self.assertIn("<direct state='on'/>", once)
        self.assertEqual(once.count("<xmm_input state='on'/>"), 1)
        self.assertEqual(once.count("<avic state='on'/>"), 1)
        self.assertEqual(cpus.shape_xml(once, cpus.plan(smt(4))), once)

    def test_libvirt_clusters_kept(self):
        saved = cpus.shape_xml(self.xml, cpus.plan(smt(4))).replace("dies='1' cores=", "dies='1' clusters='1' cores=")
        self.assertEqual(cpus.shape_xml(saved, cpus.plan(smt(4))), saved)

    def test_fast_disk_round_trip(self):
        fast = cpus.fast_disk(self.xml)
        self.assertIn("cache='unsafe' io='threads'", fast)
        self.assertNotIn("cache='none'", fast)
        self.assertEqual(cpus.safe_disk(fast), self.xml)
        self.assertEqual(cpus.safe_disk(self.xml), self.xml)

    def test_a_hard_disk_gets_its_writes_through_memory(self):
        slow = cpus.safe_disk(self.xml, slow=True)
        self.assertIn("cache='writeback' io='threads'", slow)
        self.assertEqual(cpus.safe_disk(slow, slow=True), slow)
        # Moved to a solid state disk, and back after a setup's fast writes.
        self.assertEqual(cpus.safe_disk(slow), self.xml)
        self.assertEqual(cpus.safe_disk(cpus.fast_disk(slow), slow=True), slow)
        self.assertIn("cache='unsafe'", cpus.fast_disk(slow))

    def test_setup_gets_every_thread(self):
        p = cpus.everything()
        self.assertIsNone(p["pins"])
        self.assertGreaterEqual(p["vcpus"], 2)

    def test_cdroms_untouched(self):
        out = cpus.shape_xml(self.xml, cpus.plan(smt(4)))
        self.assertEqual(out.count("<driver name='qemu' type='raw'/>"), 3)


class Packaging(unittest.TestCase):
    def test_every_module_is_installed(self):
        # The install list names modules one by one; a new one left off it
        # stopped the service from starting at all.
        root = os.path.join(os.path.dirname(__file__), "..")
        listed = set()
        for name in ("wildos-winmode.install", "wildos-run.install"):
            with open(os.path.join(root, "debian", name), encoding="utf-8") as f:
                listed |= {line.split()[0] for line in f if line.strip()}
        modules = {f"winmode/{n}" for n in os.listdir(os.path.join(root, "winmode")) if n.endswith(".py")}
        self.assertEqual(sorted(modules - listed), [])


if __name__ == "__main__":
    unittest.main()
