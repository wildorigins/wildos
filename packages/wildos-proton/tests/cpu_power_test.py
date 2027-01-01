#!/usr/bin/env python3
# The processor power service: whole watts once a second, to everyone who is
# connected, and gone when nobody is.
import importlib.machinery
import importlib.util
import os
import socket
import sys
import tempfile
import threading
import time
import unittest

HERE = os.path.dirname(os.path.abspath(__file__))
sys.dont_write_bytecode = True
loader = importlib.machinery.SourceFileLoader("cpu_power", os.path.join(HERE, "..", "data", "cpu-power"))
power = importlib.util.module_from_spec(importlib.util.spec_from_loader("cpu_power", loader))
loader.exec_module(power)


class CpuPower(unittest.TestCase):
    def setUp(self):
        self.folder = tempfile.TemporaryDirectory()
        self.addCleanup(self.folder.cleanup)
        for zone, name in (("intel-rapl:0", "package-0"), ("intel-rapl:0:0", "core"), ("intel-rapl:1", "package-1")):
            os.makedirs(os.path.join(self.folder.name, zone))
            self.put(zone, "name", name + "\n")
            self.put(zone, "max_energy_range_uj", "999999999\n")
            self.put(zone, "energy_uj", "0\n")

    def put(self, zone, file, text):
        with open(os.path.join(self.folder.name, zone, file), "w") as f:
            f.write(text)

    def test_only_whole_processors_count(self):
        zones = power.counters(self.folder.name)
        self.assertEqual([os.path.basename(os.path.dirname(p)) for p, _ in zones], ["intel-rapl:0", "intel-rapl:1"])

    def test_watts(self):
        zones = [("a", 999), ("b", 99_999_999)]
        self.assertEqual(power.watts(zones, ([0, 0], 0.0), ([0, 65_400_000], 1.0)), 65)
        # The first one went past its end and started again.
        zones = [("a", 99_999_999)]
        self.assertEqual(power.watts(zones, ([90_000_000], 0.0), ([20_000_000], 2.0)), 15)

    def test_everyone_hears_it_and_it_goes_when_they_have(self):
        power.INTERVAL = 0.1
        self.addCleanup(setattr, power, "INTERVAL", 1.0)
        address = "\0wildos-cpu-power-test-%d" % os.getpid()
        listener = socket.socket(socket.AF_UNIX)
        listener.bind(address)
        listener.listen()
        self.addCleanup(listener.close)
        zones = power.counters(self.folder.name)
        thread = threading.Thread(target=power.serve, args=(listener, zones))
        people = []
        for _ in range(2):
            person = socket.socket(socket.AF_UNIX)
            person.connect(address)
            person.settimeout(5)
            people.append(person)
        thread.start()
        time.sleep(0.02)
        self.put("intel-rapl:0", "energy_uj", "9000000\n")
        for person in people:
            first = person.makefile("rb").readline()
            self.assertTrue(60 <= int(first) <= 100, first)
        people[0].close()
        self.assertTrue(people[1].recv(64))
        people[1].close()
        thread.join(5)
        self.assertFalse(thread.is_alive())


if __name__ == "__main__":
    unittest.main()
