#!/usr/bin/python3
"""jack-awake with a made-up sound card: which sockets it listens to, and
that the chip is kept awake only while something is plugged in."""
import importlib.machinery
import importlib.util
import os
import pathlib
import tempfile
import threading
import time

root = pathlib.Path(tempfile.mkdtemp())
os.environ["WILDOS_SYS"], os.environ["WILDOS_DEV"] = str(root / "sys"), str(root / "dev")
script = str(pathlib.Path(__file__).parent.parent / "files/audio/jack-awake")
loader = importlib.machinery.SourceFileLoader("jack_awake", script)
jack = importlib.util.module_from_spec(importlib.util.spec_from_loader("jack_awake", loader))
loader.exec_module(jack)

for number, switches in ((5, "10"), (6, "4"), (7, "140")):  # microphone, headphones, HDMI
    folder = root / f"sys/class/sound/card0/input{number}"
    (folder / "capabilities").mkdir(parents=True)
    (folder / "capabilities/sw").write_text(switches + "\n")
    (folder / f"event{number}").mkdir()
controls = []
for device in ("bus/pci/drivers/sof-audio-pci-intel-tgl/0000:00:1f.3", "bus/hdaudio/devices/ehdaudio0D0", "bus/hdaudio/devices/ehdaudio0D2"):
    (root / "sys" / device / "power").mkdir(parents=True)
    controls.append(root / "sys" / device / "power/control")
    controls[-1].write_text("auto")
other = root / "sys/bus/pci/drivers/snd_hda_intel/0000:01:00.1/power"
other.mkdir(parents=True)
(other / "control").write_text("auto")

assert jack.sockets() == ["event6"], jack.sockets()
(root / "dev/input").mkdir(parents=True)
os.mkfifo(root / "dev/input/event6")
state = {"in": False}
jack.plugged = lambda fd: state["in"]
threading.Thread(target=jack.main, daemon=True).start()
writer = open(root / "dev/input/event6", "wb", buffering=0)


def expect(value):
    for _ in range(50):
        if all(c.read_text() == value for c in controls):
            break
        time.sleep(0.02)
    assert [c.read_text() for c in controls] == [value] * 3, value
    assert (other / "control").read_text() == "auto"


for plugged, value in ((True, "on"), (False, "auto"), (True, "on")):
    state["in"] = plugged
    writer.write(bytes(jack.EVENT.size))
    expect(value)
print("ok")
