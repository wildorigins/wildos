"""The Kraken protocol against a pretend cooler that, like the real one, sends
status reports of its own between replies and is slow to answer.

  python3 tests/kraken_test.py
"""

import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))

from wildos_cooler import kraken  # noqa: E402

kraken.HOLD_DIR = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "data")


def status_report(liquid=34.5):
    msg = [0] * 64
    msg[0], msg[1] = 0x75, 0x02
    msg[15], msg[16] = int(liquid), round(liquid * 10) % 10
    return msg


class FakeHid:
    def __init__(self, cooler):
        self.cooler = cooler

    def clear_enqueued_reports(self):
        # The real queue is emptied, but a reply still on its way survives.
        self.cooler.queue = [m for m in self.cooler.queue if m is self.cooler.late]


class FakeDev:
    """Answers each command one report late, after a status report."""

    def __init__(self):
        self.queue = []
        self.late = None
        self.device = FakeHid(self)
        self.bulk_device = self
        self.commands = []
        self.stored = False

    def _write(self, data):
        command = list(data)
        self.commands.append(command[:3])
        reply = [0] * 64
        reply[0], reply[1] = command[0] + 1, command[1]
        reply[14] = 0x01
        if command[:2] == [0x74, 0x01]:
            reply[15], reply[16] = 36, 2
            reply[17], reply[18] = 0x9A, 0x07
            reply[19] = 60
        if command[:2] == [0x36, 0x02]:
            self.stored = True
        self.queue.append(status_report())
        self.queue.append(reply)

    def _read(self):
        return self.queue.pop(0) if self.queue else status_report()

    def write(self, endpoint, data):
        self.commands.append(["bulk", len(data)])


def cooler_with(dev):
    cooler = kraken.Kraken.__new__(kraken.Kraken)
    cooler._dev = dev
    cooler.size = 4
    cooler._next_slot = 0
    cooler._ring_ready = False
    cooler._hold_ready = False
    cooler._showing_hold = False
    cooler.rotation = 0
    cooler._frame_bytes = 4 * 4 * 4
    cooler._slot_units = 1
    return cooler


class KrakenProtocol(unittest.TestCase):
    def test_readings_skip_status_reports_and_stale_replies(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        # A reply nobody read, as the old frame code left behind.
        stale = [0] * 64
        stale[0], stale[1] = 0x37, 0x02
        dev.late = stale
        dev.queue.append(stale)
        got = cooler.readings()
        self.assertEqual(got.liquid, 36.2)
        self.assertEqual(got.pump_rpm, 0x079A)
        self.assertEqual(got.pump_duty, 60)

    def test_frames_keep_readings_right(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler.start_frames = lambda: setattr(cooler, "_ring_ready", True)
        for _ in range(20):
            self.assertTrue(cooler.send_frame(bytes(64)))
            self.assertEqual(cooler.readings().liquid, 36.2)

    def test_picture_shown_only_after_it_is_stored(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler._ring_ready = True
        cooler.send_frame(bytes(64))
        stored_at = next(i for i, c in enumerate(dev.commands) if c[:2] == [0x36, 0x02])
        shown_at = next(i for i, c in enumerate(dev.commands) if c[:2] == [0x38, 0x01])
        self.assertLess(stored_at, shown_at)

    def test_liquid_screen_empties_every_slot(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler._ring_ready = True
        cooler.show_liquid()
        deleted = sorted(c[2] for c in dev.commands if c[:2] == [0x32, 0x02])
        self.assertEqual(deleted, list(range(kraken.SLOTS)))
        self.assertFalse(cooler._ring_ready)

    def test_stored_picture_survives_the_ring_being_emptied(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler._hold_ready = True
        cooler._ring_ready = True
        cooler.show_liquid()
        cooler.start_frames()
        cooler.show_hold()
        deleted = [c[2] for c in dev.commands if c[:2] == [0x32, 0x02]]
        self.assertNotIn(kraken.HOLD_SLOT, deleted)
        self.assertEqual(dev.commands[-1 - kraken.SLOTS], [0x38, 0x01, 0x04])

    def test_way_out_never_sends_a_picture(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler._dev.bulk_device = dev
        self.assertFalse(cooler.show_hold(store=False))
        self.assertFalse(any(c[0] == "bulk" for c in dev.commands))
        self.assertEqual(dev.commands[-1], [0x38, 0x01, 0x02])

    def test_stored_picture_goes_in_and_shows(self):
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler.size = 320
        cooler._slot_units = 401
        cooler._hold_gif = lambda: b"GIF89a" + bytes(1000)
        self.assertTrue(cooler.show_hold())
        self.assertTrue(dev.stored)
        self.assertEqual(dev.commands[-1], [0x38, 0x01, 0x04])
        # Never emptied while it is on the screen: off it first.
        dev.commands.clear()
        self.assertTrue(cooler.store_hold())
        switch = dev.commands.index([0x38, 0x01, 0x02])
        delete = next(i for i, c in enumerate(dev.commands) if c[:2] == [0x32, 0x02])
        self.assertLess(switch, delete)

    def test_after_a_restart_the_screen_leaves_the_slot_first(self):
        # A new service doesn't know the screen is still playing the
        # stored picture the last one left up.
        dev = FakeDev()
        cooler = cooler_with(dev)
        cooler.size = 320
        cooler._slot_units = 401
        cooler._hold_gif = lambda: b"GIF89a" + bytes(1000)
        self.assertTrue(cooler.store_hold())
        switch = dev.commands.index([0x38, 0x01, 0x02])
        delete = dev.commands.index([0x32, 0x02, kraken.HOLD_SLOT])
        self.assertLess(switch, delete)

    def test_rotated_picture_is_still_a_gif(self):
        cooler = cooler_with(FakeDev())
        cooler.size = 320
        cooler.rotation = 90
        data = cooler._hold_gif()
        self.assertTrue(data.startswith(b"GIF8"))

    def test_silent_cooler_is_an_error_not_a_hang(self):
        dev = FakeDev()
        dev._write = lambda data: None
        cooler = cooler_with(dev)
        with self.assertRaises(kraken.CoolerError):
            cooler.readings()


if __name__ == "__main__":
    unittest.main()
