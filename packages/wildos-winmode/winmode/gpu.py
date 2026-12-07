"""Graphics for Windows: which route this PC allows, and getting the device
ready for the virtual PC.

Without a graphics device of its own, Windows draws every window in
software on the processors it shares with its apps. Two routes give it real
hardware:

- spare: a whole graphics card (or the processor's built-in graphics) that
  Wild OS isn't showing anything on, handed to Windows. The fastest, and a
  real trade: Wild OS can't use that device meanwhile, and Windows can't be
  saved to disk while it holds it. So it is only ever the person's choice.
- slice: a share of Intel's built-in graphics (SR-IOV), Wild OS keeping the
  rest. Costs Wild OS almost nothing, so Automatic turns it on wherever it
  is known to be safe: the driver Wild OS already runs (xe) can make
  slices, without switching drivers, and the chip isn't one that leaks.

Tiger Lake and its siblings leak: measured on an XPS 13 (i7-1185G7) on 5 Dec
2026, the graphics engine wrote for the slice under the main device's
identity, the IOMMU blocked it, and every block reset Wild OS's own drawing
until the desktop froze. Watch (in system.py) looks for exactly that in the
first minutes of each new route and turns it off for good on that device.
"""

import os
import re
import subprocess

PCI = "/sys/bus/pci/devices"

# Intel graphics whose slices aren't kept apart from Wild OS's own work:
# Tiger Lake, Rocket Lake and DG1.
SLICE_BLOCKED = {
    "8086:9a40", "8086:9a49", "8086:9a59", "8086:9a60", "8086:9a68", "8086:9a70", "8086:9a78",
    "8086:9ac0", "8086:9ac9", "8086:9ad9", "8086:9af8",
    "8086:4c8a", "8086:4c8b", "8086:4c8c", "8086:4c90", "8086:4c9a",
    "8086:4905", "8086:4906", "8086:4907", "8086:4908",
}
# The slice handed to Windows, of the built-in graphics at 00:02.0.
SLICES = 1
# Below this much memory, a device Windows holds locks too much of it: all
# of Windows' memory stays pinned while it has one.
SPARE_MIN_BYTES = 15 * 1024 ** 3


def _read(path):
    try:
        with open(path) as f:
            return f.read().strip()
    except OSError:
        return ""


def _link(path):
    try:
        return os.path.basename(os.readlink(path))
    except OSError:
        return ""


def iommu_on(root="/sys/kernel/iommu_groups"):
    try:
        return bool(os.listdir(root))
    except OSError:
        return False


def igfx_translated(cmdline_path="/proc/cmdline"):
    """Whether the IOMMU covers Intel's built-in graphics too: Wild OS's
    Standard mode leaves it out (intel_iommu=on,igfx_off) for speed, and
    without it the built-in graphics can't be handed over or sliced."""
    return "igfx_off" not in _read(cmdline_path)


def adapters(root=PCI):
    """Every display device: address, vendor:device, driver, whether it is
    the one the PC started on, whether a screen is connected to it, the
    other devices in its IOMMU group and how many slices it can make."""
    out = []
    try:
        names = sorted(os.listdir(root))
    except OSError:
        return out
    for addr in names:
        dev = os.path.join(root, addr)
        if not _read(os.path.join(dev, "class")).startswith("0x03"):
            continue
        if os.path.exists(os.path.join(dev, "physfn")):
            continue
        screens = False
        drm = os.path.join(dev, "drm")
        for card in (os.listdir(drm) if os.path.isdir(drm) else []):
            for conn in os.listdir(os.path.join(drm, card)):
                if conn.startswith(card + "-") and _read(os.path.join(drm, card, conn, "status")) == "connected":
                    screens = True
        try:
            members = sorted(os.listdir(os.path.join(os.path.realpath(os.path.join(dev, "iommu_group")), "devices")))
        except OSError:
            members = []
        total = _read(os.path.join(dev, "sriov_totalvfs"))
        out.append({
            "address": addr,
            "id": f"{_read(os.path.join(dev, 'vendor'))[2:]}:{_read(os.path.join(dev, 'device'))[2:]}".lower(),
            "driver": _link(os.path.join(dev, "driver")),
            "boot": _read(os.path.join(dev, "boot_vga")) == "1",
            "screens": screens,
            "group": members,
            "slices": int(total) if total.isdigit() else 0,
        })
    return out


VENDORS = {"10de": "NVIDIA", "1002": "AMD", "8086": "Intel"}
_names = {}


def name(adapter):
    """What Settings calls a graphics device: Intel's built-in graphics as
    such, a card by its model where lspci knows it ("NVIDIA GeForce RTX 2070
    SUPER" from "TU104 [GeForce RTX 2070 SUPER]"), else by its maker."""
    addr, vendor = adapter["address"], adapter["id"].split(":")[0]
    if vendor == "8086" and addr.startswith("0000:00:02."):
        return "Intel built-in graphics"
    key = (addr, adapter["id"])
    if key not in _names:
        _names[key] = _model_name(addr, vendor)
    return _names[key]


def _model_name(addr, vendor):
    model = ""
    try:
        out = subprocess.run(["lspci", "-vmm", "-s", addr], capture_output=True, text=True, timeout=5).stdout
        line = next((l for l in out.splitlines() if l.startswith("Device:")), "")
        m = re.search(r"\[([^\]]+)\]", line)
        model = m.group(1) if m else line.split(":", 1)[-1].strip()
    except (OSError, subprocess.SubprocessError):
        pass
    maker = VENDORS.get(vendor, "")
    if model:
        return model if not maker or model.lower().startswith(maker.lower()) else f"{maker} {model}"
    return f"{maker} graphics card" if maker else "Graphics card"


def _same_card(addr, other):
    """Functions of one card (00:02.0 and 00:02.1, or a card's graphics and
    its HDMI sound) share everything up to the function number."""
    return addr.rsplit(".", 1)[0] == other.rsplit(".", 1)[0]


def spare_candidates(found, memory_bytes):
    """Devices Wild OS could give away: no screen on them, not the one the
    PC started on, alone in their IOMMU group apart from their own other
    functions, with another display device left for Wild OS."""
    if len(found) < 2 or memory_bytes < SPARE_MIN_BYTES:
        return []
    return [a for a in found
            if not a["screens"] and not a["boot"] and a["group"]
            and all(_same_card(a["address"], m) for m in a["group"])]


def slice_candidate(found, blocked=()):
    for a in found:
        if (a["id"].startswith("8086:") and a["slices"] > 0 and a["driver"] == "xe"
                and a["id"] not in SLICE_BLOCKED and a["id"] not in blocked):
            return a
    return None


def choose(found, setting, memory_bytes, iommu=True, igfx=True, blocked=()):
    """What Windows gets: {"route": "spare"|"slice"|"none", "device",
    "why", "restart" (the PC must restart first), "spare": [addresses]}.
    setting is the person's: {"mode": "auto"|"off"|"spare", "device"}."""
    mode = (setting or {}).get("mode", "auto")
    spares = [a["address"] for a in spare_candidates(found, memory_bytes) if a["id"] not in blocked]
    base = {"route": "none", "device": None, "restart": False, "spare": spares}
    if mode == "off":
        return dict(base, why="turned off")
    if not iommu:
        return dict(base, why="this PC's firmware has the IOMMU switched off")
    if mode == "spare":
        want = (setting or {}).get("device")
        match = next((a for a in found if a["address"] == want), None)
        if not match or want not in spares:
            return dict(base, why="that graphics device can't be given to Windows on this PC")
        builtin = match["id"].startswith("8086:") and match["address"].startswith("0000:00:02.")
        return dict(base, route="spare", device=want, restart=builtin and not igfx,
                    why="the spare graphics device")
    cand = slice_candidate(found, blocked)
    if cand:
        return dict(base, route="slice", device=cand["address"], restart=not igfx, why="a slice of the built-in graphics")
    if any(a["id"] in SLICE_BLOCKED for a in found):
        return dict(base, why="this generation of Intel graphics can't keep a slice apart from Wild OS")
    return dict(base, why="no graphics device on this PC can be shared with Windows")


def slice_address(parent, root=PCI):
    """The first slice of a device, once made."""
    return _link(os.path.join(root, parent, "virtfn0")) or None


def make_slice(parent, root=PCI):
    """One slice of the built-in graphics, held back from Wild OS's own
    driver (which would otherwise try to run it, and fail) and given to
    vfio-pci. Returns its address."""
    dev = os.path.join(root, parent)
    if _read(os.path.join(dev, "sriov_numvfs")) in ("", "0"):
        _write(os.path.join(dev, "sriov_drivers_autoprobe"), "0")
        _write(os.path.join(dev, "sriov_numvfs"), str(SLICES))
    vf = slice_address(parent, root)
    if not vf:
        raise OSError(f"{parent} made no slice")
    bind_vfio(vf, root)
    return vf


def remove_slices(parent, root=PCI):
    dev = os.path.join(root, parent)
    if _read(os.path.join(dev, "sriov_numvfs")) not in ("", "0"):
        _write(os.path.join(dev, "sriov_numvfs"), "0")


def bind_vfio(addr, root=PCI):
    """Hands a device to vfio-pci, the driver the virtual PC uses."""
    dev = os.path.join(root, addr)
    if _link(os.path.join(dev, "driver")) == "vfio-pci":
        return
    os.system("modprobe vfio-pci >/dev/null 2>&1")
    if os.path.exists(os.path.join(dev, "driver")):
        _write(os.path.join(dev, "driver", "unbind"), addr)
    _write(os.path.join(dev, "driver_override"), "vfio-pci")
    _write(_probe(root), addr)
    if _link(os.path.join(dev, "driver")) != "vfio-pci":
        raise OSError(f"{addr} wouldn't go to vfio-pci")


def release(addr, root=PCI):
    """Gives a spare device back to Wild OS's own driver."""
    dev = os.path.join(root, addr)
    if _link(os.path.join(dev, "driver")) != "vfio-pci":
        return
    _write(os.path.join(dev, "driver", "unbind"), addr)
    _write(os.path.join(dev, "driver_override"), "\n")
    _write(_probe(root), addr)


def _probe(root):
    """/sys/bus/pci/drivers_probe, beside the devices folder."""
    return os.path.join(os.path.dirname(root.rstrip("/")), "drivers_probe")


def _write(path, value):
    with open(path, "w") as f:
        f.write(value)


def hostdev_xml(addresses):
    out = []
    for addr in addresses:
        m = re.match(r"([0-9a-f]{4}):([0-9a-f]{2}):([0-9a-f]{2})\.([0-7])$", addr)
        if not m:
            continue
        dom, bus, slot, fn = m.groups()
        out.append(f"<hostdev mode='subsystem' type='pci' managed='no'>\n"
                   f"      <source>\n        <address domain='0x{dom}' bus='0x{bus}' slot='0x{slot}' function='0x{fn}'/>\n"
                   f"      </source>\n    </hostdev>")
    return out


def with_devices(xml, addresses):
    """The definition with exactly these devices handed through, and no
    others."""
    xml = re.sub(r"\s*<hostdev mode='subsystem' type='pci'.*?</hostdev>", "", xml, flags=re.S)
    blocks = hostdev_xml(addresses)
    if blocks:
        xml = xml.replace("</devices>", "".join(f"  {b}\n  " for b in blocks) + "</devices>", 1)
    return xml


def held_devices(xml):
    """The PCI devices a definition hands to Windows."""
    out = []
    for m in re.finditer(r"<hostdev mode='subsystem' type='pci'.*?<address domain='0x([0-9a-f]+)' bus='0x([0-9a-f]+)' "
                         r"slot='0x([0-9a-f]+)' function='0x([0-7])'", xml, re.S):
        dom, bus, slot, fn = m.groups()
        out.append(f"{int(dom, 16):04x}:{int(bus, 16):02x}:{int(slot, 16):02x}.{fn}")
    return out


# What the kernel says when a device Windows holds misbehaves: a blocked
# memory write from the graphics device, an engine fault, firmware that
# can't reset an engine, or a device that has given up.
FAULTS = re.compile(r"DMAR: \[DMA (?:Read|Write)[^\]]*\] Request device \[(?P<dev>[0-9a-f:.]+)\]"
                    r"|Engine memory CAT error|GuC engine reset request failed|device wedged|GPU HANG", re.I)


def faults(kernel_log, devices):
    """The lines in a stretch of the kernel log that count against a
    graphics route: memory blocks from one of the devices involved, or the
    graphics driver's own faults."""
    hits = []
    for line in kernel_log.splitlines():
        m = FAULTS.search(line)
        if m and (not m.group("dev") or m.group("dev") in devices):
            hits.append(line.strip())
    return hits


def handed(route, found, root=PCI):
    """The devices a route hands to Windows (a spare card with its other
    functions, its HDMI sound say, or the slice), and the devices whose
    faults count against it: for a slice, the device it is cut from too,
    whose name the leaks on Tiger Lake came under."""
    if route["route"] == "spare":
        card = next(a for a in found if a["address"] == route["device"])
        devs = card["group"] or [card["address"]]
        return devs, devs
    if route["route"] == "slice":
        vf = slice_address(route["device"], root)
        return ([vf] if vf else []), [route["device"]] + ([vf] if vf else [])
    return [], []
