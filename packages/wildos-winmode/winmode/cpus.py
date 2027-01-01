"""Which of the host's processors Windows runs on, and the matching shape of
its virtual PC.

Left to itself, the host scheduler moves Windows' virtual processors around
every core, and Windows, told each one is a separate core, can't tell two
halves of one hyper-threaded core apart. So:

- On Intel's hybrid processors (12th generation on) Windows gets performance
  cores only. Windows has no idea a virtual processor might land on an
  efficiency core and runs its busiest work there as happily as anywhere.
- Each pair of hyper-threads is handed over as a pair, and Windows is told
  it is a pair, so it spreads work across real cores first.
- QEMU's own threads, including the one doing disk work, stay off Windows'
  processors: on the efficiency cores where there are some, otherwise on the
  first core, which Windows is not given.

A PC with two cores or fewer keeps the old shape (every thread, no pinning):
holding one back would cost Windows half its processor.
"""

import os
import re

MAX_VCPUS = 8
SYS = "/sys/devices/system/cpu"


def _cpu_list(text):
    """A list such as 0-3,8,10-11, as sorted ints."""
    out = set()
    for part in (text or "").strip().split(","):
        if not part:
            continue
        a, _, b = part.partition("-")
        try:
            out.update(range(int(a), int(b or a) + 1))
        except ValueError:
            return []
    return sorted(out)


def _read(path):
    try:
        with open(path) as f:
            return f.read().strip()
    except OSError:
        return ""


def host_cores(root=SYS, hybrid_path="/sys/devices/cpu_core/cpus"):
    """The host's cores as lists of sibling threads, and the threads of its
    performance cores on a hybrid processor (None otherwise)."""
    online = _cpu_list(_read(os.path.join(root, "online")))
    cores, seen = [], set()
    for cpu in online:
        if cpu in seen:
            continue
        siblings = _cpu_list(_read(os.path.join(root, f"cpu{cpu}", "topology", "thread_siblings_list"))) or [cpu]
        siblings = [c for c in siblings if c in online]
        seen.update(siblings)
        cores.append(siblings)
    performance = _cpu_list(_read(hybrid_path)) if os.path.exists(hybrid_path) else []
    return cores, (set(performance) if performance else None)


def plan(cores, performance=None, limit=MAX_VCPUS):
    """{"vcpus", "threads", "pins": [host cpu per vcpu] or None,
    "housekeeping": [host cpus for QEMU's own threads] or None}."""
    total = sum(len(c) for c in cores) or os.cpu_count() or 4
    unpinned = {"vcpus": max(2, min(limit, total)), "threads": 1, "pins": None, "housekeeping": None}
    if not cores:
        return unpinned
    if performance:
        guest = [c for c in cores if set(c) <= performance]
        housekeeping = [cpu for c in cores if not set(c) <= performance for cpu in c]
        if len(guest) < 2 or not housekeeping:
            return unpinned
    else:
        if len(cores) <= 2:
            return unpinned
        guest, housekeeping = cores[1:], list(cores[0])
    threads = len(guest[0])
    if any(len(c) != threads for c in guest):
        threads = 1
        guest = [[c[0]] for c in guest]
    # The last cores: the first takes most of the host's interrupts.
    per = max(1, limit // threads)
    guest = guest[-per:]
    pins = [cpu for c in guest for cpu in c]
    if len(pins) < 2:
        return unpinned
    return {"vcpus": len(pins), "threads": threads, "pins": pins, "housekeeping": sorted(housekeeping)}


def current_plan():
    return plan(*host_cores())


def everything(limit=MAX_VCPUS):
    """For setup, which nobody is waiting on the desktop beside: every
    thread up to the limit, unpinned."""
    return plan([], limit=limit)


def safe_disk(xml, slow=False):
    """The disk as Windows uses it day to day: setup installs with this PC's
    cache taking Windows' writes, whatever it asks (fast_disk), and must
    never leave it that way.

    Straight to the disk, except on a hard disk (slow). There each of the
    small writes Windows is always making cost a movement of the disk, and
    updates kept it at 100%. This PC's memory takes them first and writes
    them together, which halved the time the disk was busy. Nothing is less
    safe: what Windows asks to be on the disk is, before it goes on."""
    cache, io = ("writeback", "threads") if slow else ("none", "native")
    return re.sub(r"(<driver\b[^>]*?)cache='(?:unsafe|none|writeback)'([^>]*?)io='(?:threads|native)'", rf"\1cache='{cache}'\2io='{io}'", xml)


def fast_disk(xml):
    """Windows Setup asks for every write to reach the disk before it goes
    on, thousands of times; letting this PC's cache take them makes the
    install much quicker. Only safe while a lost install can simply be done
    again, which is what setup does if the PC restarts meanwhile."""
    return re.sub(r"(<driver\b[^>]*?)cache='(?:none|writeback)'([^>]*?)io='(?:native|threads)'", r"\1cache='unsafe'\2io='threads'", xml, count=1)


def _ranges(cpus):
    out, start = [], None
    for i, c in enumerate(cpus):
        if start is None:
            start = c
        if i + 1 == len(cpus) or cpus[i + 1] != c + 1:
            out.append(str(start) if start == c else f"{start}-{c}")
            start = None
    return ",".join(out)


def shape_xml(xml, p):
    """The domain definition with its processor count, topology, pinning and
    disk thread set from plan p. Safe to apply again to its own output."""
    n = p["vcpus"]
    xml = re.sub(r"(<vcpu\b[^>]*>)\d+(</vcpu>)", rf"\g<1>{n}\g<2>", xml, count=1)
    threads = p["threads"]

    # libvirt adds clusters='1' when it saves the definition; kept, so a
    # definition already in shape compares equal and isn't written again.
    def topology(m):
        clusters = re.search(r"clusters='\d+'", m.group(0))
        extra = f" {clusters.group(0)}" if clusters else ""
        return f"<topology sockets='1' dies='1'{extra} cores='{n // threads}' threads='{threads}'/>"
    xml = re.sub(r"<topology\b[^>]*/>", topology, xml, count=1)
    xml = re.sub(r"\s*<cputune>.*?</cputune>", "", xml, flags=re.S)
    xml = re.sub(r"\s*<iothreads>\d+</iothreads>", "", xml)
    if p["pins"]:
        house = _ranges(p["housekeeping"])
        tune = "".join(f"\n    <vcpupin vcpu='{i}' cpuset='{cpu}'/>" for i, cpu in enumerate(p["pins"]))
        tune += f"\n    <emulatorpin cpuset='{house}'/>\n    <iothreadpin iothread='1' cpuset='{house}'/>"
        block = f"\n  <iothreads>1</iothreads>\n  <cputune>{tune}\n  </cputune>"
        xml = re.sub(r"(<vcpu\b[^>]*>\d+</vcpu>)", lambda m: m.group(1) + block, xml, count=1)
    else:
        xml = re.sub(r"(<vcpu\b[^>]*>\d+</vcpu>)", lambda m: m.group(1) + "\n  <iothreads>1</iothreads>", xml, count=1)

    # Disk work on its own thread instead of QEMU's main loop, which also
    # carries the network, the timers and every other device.
    def disk(m):
        d = re.sub(r"\s+iothread='\d+'", "", m.group(0))
        # One queue per processor Windows has.
        d = re.sub(r"queues='\d+'", f"queues='{n}'", d)
        # Where libvirt puts it, just before the queues.
        if " queues=" in d:
            return d.replace(" queues=", " iothread='1' queues=", 1)
        return re.sub(r"\s*/>$", " iothread='1'/>", d)
    xml = re.sub(r"<disk\b[^>]*device=['\"]disk['\"][^>]*>.*?<driver\b[^>]*/>", disk, xml, count=1, flags=re.S)
    return enlighten(xml)


def enlighten(xml):
    """Hyper-V switches beyond the template's: timer interrupts delivered
    straight to Windows instead of through its message page, hypercalls
    passing their arguments in registers, and the hint that lets Windows
    leave interrupt completion to the processor's own virtual APIC."""
    xml = re.sub(r"<stimer state='on'\s*/>", "<stimer state='on'>\n        <direct state='on'/>\n      </stimer>", xml)
    for name in ("xmm_input", "avic"):
        if f"<{name} " not in xml:
            xml = xml.replace("</hyperv>", f"  <{name} state='on'/>\n    </hyperv>", 1)
    return xml
