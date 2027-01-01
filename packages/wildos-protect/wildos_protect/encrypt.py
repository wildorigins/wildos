"""Encrypts a PC that was installed without encryption, while it is in use.

Settings asks for a password and shows a recovery key. The keys go into a
header on /boot and the start-up image gets one extra step. At the next start
that step asks for the password, writes the header to the disk and opens it
(data/dracut/96wildos-encrypt); from then on everything written is encrypted.
The rest of the disk is done in the background by wildos-encrypt.service,
which carries on after every restart until it is finished. The result is the
same as an install with encryption.
"""

from __future__ import annotations

import contextlib
import json
import os
import re
import secrets
import shutil
import signal
import subprocess
import sys
import uuid

from . import check

DIR = "/boot/wildos-encrypt"
STATE = "/var/lib/wildos-protect/encrypt.json"
# Opens the disk for the background job after a restart. Only root can read
# it, and its key slot goes when the disk is done.
JOB_KEY = "/var/lib/wildos-protect/encrypt.key"
JOB_SLOT = 2
PROGRESS = "/run/wildos-encrypt/progress"
NO_HIBERNATE = "/run/systemd/sleep.conf.d/zz-wildos-encrypt.conf"
CRYPTTAB = "/etc/crypttab"
MARK = "/etc/wildos/encrypted"
HELPER = "/usr/libexec/wildos/wildos-encrypt-start"
# The header takes 16 MB, and cryptsetup needs the same again to move in.
ROOM = 64 << 20
# What /boot has to spare for the header, its copy and the start of the disk.
BOOT_ROOM = 160 << 20


class Refused(Exception):
    """Carries the reason's name, for Settings to put into words."""


def _run(cmd: list[str], secret: str | None = None) -> str:
    p = subprocess.run(cmd, input=secret, capture_output=True, text=True, timeout=1800)
    if cmd[0] == HELPER and p.stderr:
        print(p.stderr, end="", file=sys.stderr, flush=True)
    if p.returncode:
        # What the tool said goes to the journal, never what it was given.
        raise subprocess.CalledProcessError(p.returncode, cmd, stderr=p.stderr[-400:])
    return p.stdout


def state() -> dict:
    try:
        with open(STATE, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def _save(entry: dict | None):
    if entry is None:
        with contextlib.suppress(FileNotFoundError):
            os.unlink(STATE)
        return
    os.makedirs(os.path.dirname(STATE), mode=0o700, exist_ok=True)
    _write(STATE, json.dumps(entry))


def _write(path: str, text: str, mode: int = 0o600):
    fd = os.open(path + ".new", os.O_WRONLY | os.O_CREAT | os.O_TRUNC, mode)
    with os.fdopen(fd, "w", encoding="utf-8") as f:
        f.write(text)
        f.flush()
        os.fsync(f.fileno())
    os.replace(path + ".new", path)
    fd = os.open(os.path.dirname(path), os.O_RDONLY)
    os.fsync(fd)
    os.close(fd)


def disk() -> dict:
    """The partition Wild OS is on, or the reason it can't be encrypted."""
    def one(target: str, *columns: str) -> list[str]:
        code, out = check.run(["findmnt", "-n", "-r", "-o", ",".join(columns), target])
        return out.split() if code == 0 else []

    root = one("/", "SOURCE", "FSTYPE")
    boot = one("/boot", "SOURCE", "FSTYPE", "TARGET", "UUID")
    if len(root) != 2 or root[1] != "btrfs":
        raise Refused("layout")
    device = re.sub(r"\[.*\]$", "", root[0])
    if len(boot) != 4 or boot[1] != "ext4" or boot[2] != "/boot":
        raise Refused("layout")
    code, out = check.run(["lsblk", "-J", "-b", "-o", "PATH,TYPE,PARTUUID,SIZE,LOG-SEC", device])
    try:
        found = json.loads(out)["blockdevices"][0] if code == 0 else {}
    except (ValueError, KeyError, IndexError):
        found = {}
    if found.get("type") != "part" or not found.get("partuuid"):
        raise Refused("layout")
    code, out = check.run(["btrfs", "filesystem", "show", "--raw", "/"])
    if code or len(re.findall(r"^\s*devid\s", out, re.M)) != 1:
        raise Refused("several-disks")
    # The file system keeps its own id once it is inside the encryption, but
    # its device gets another name: whatever starts the PC has to go by the id.
    where = one("/", "UUID")
    try:
        with open("/boot/grub/grub.cfg", encoding="utf-8", errors="replace") as f:
            roots = set(re.findall(r"^\s*linux\s.*?\sroot=(\S+)", f.read(), re.M))
        with open("/etc/fstab", encoding="utf-8") as f:
            named = any(line.split()[0] in (device, found["path"]) for line in f if line.strip() and not line.startswith("#"))
    except OSError:
        raise Refused("layout") from None
    if not where or f"UUID={where[0]}" not in roots or any(r.startswith("/dev/") for r in roots) or named:
        raise Refused("layout")
    return {"device": device, "part": found["partuuid"], "boot": boot[3], "size": int(found["size"])}


def status(encrypted: bool) -> dict:
    """What Settings shows: whether it can be turned on, or how far it is."""
    entry = state()
    if entry:
        out = {"stage": entry["stage"]}
        if entry["stage"] == "running":
            done, total = 0, 0
            with contextlib.suppress(OSError, ValueError, KeyError):
                with open(PROGRESS, encoding="utf-8") as f:
                    last = json.loads(f.read())
                done, total = int(last["device_bytes"]), int(last["device_size"])
                out["left_seconds"] = int(last.get("eta_ms", 0)) // 1000
            out["fraction"] = round(done / total, 4) if total else entry.get("fraction", 0)
        return out
    if encrypted:
        return {"stage": "on"}
    try:
        disk()
        if shutil.disk_usage("/boot").free < BOOT_ROOM:
            raise Refused("boot-room")
        if shutil.disk_usage("/").free < 2 << 30:
            raise Refused("room")
    except Refused as e:
        return {"stage": "off", "blocked": str(e)}
    except OSError:
        return {"stage": "off", "blocked": "layout"}
    return {"stage": "off", "on_battery": check.run(["systemd-ac-power"])[0] != 0}


def prepare(password: str, recovery: str, rebuild):
    """Everything up to the restart. Nothing on the disk is encrypted yet,
    and cancel() takes it all back."""
    where = disk()
    job = secrets.token_hex(32)
    entry = {"stage": "prepared", "luks": "", **where}
    _save(entry)
    _run(["btrfs", "filesystem", "resize", f"-{ROOM}", "/"])
    os.makedirs(DIR, mode=0o700, exist_ok=True)
    _write(JOB_KEY, job)
    _run([HELPER, "format", where["device"], DIR], secret=f"{password}\n{recovery}\n{job}\n")
    header = os.path.join(DIR, "keys")
    # The slot steps.py replaces when a new recovery key is made.
    _run(["cryptsetup", "token", "import", header], secret=json.dumps({"type": "wildos-recovery", "keyslots": ["1"]}))
    for secret in (password, recovery, job):
        _run(["cryptsetup", "open", "--test-passphrase", "--key-file", "-", header], secret=secret)
    entry["luks"] = str(uuid.UUID(_run(["cryptsetup", "luksUUID", header]).strip()))
    _write(os.path.join(DIR, "disk"), f"PART={where['part']}\nBOOT={where['boot']}\nLUKS={entry['luks']}\n")
    _save(entry)
    rebuild()
    entry["ready"] = True
    _save(entry)


def cancel(rebuild):
    """Back to how it was, as long as the disk hasn't been touched."""
    if any(os.path.exists(os.path.join(DIR, n)) for n in ("header.go", "header.done")):
        raise Refused("begun")
    had = os.path.exists(os.path.join(DIR, "disk"))
    shutil.rmtree(DIR, ignore_errors=True)
    with contextlib.suppress(FileNotFoundError):
        os.unlink(JOB_KEY)
    if had:
        rebuild()
    with contextlib.suppress(subprocess.SubprocessError):
        _run(["btrfs", "filesystem", "resize", "max", "/"])
    _save(None)


def _settle(entry: dict, rebuild):
    """After the first encrypted start: from now on the PC opens its disk the
    way an encrypted install does, without the extra step."""
    name = f"luks-{entry['luks']}"
    line = f"{name} UUID={entry['luks']} none discard,no-read-workqueue,no-write-workqueue\n"
    text = ""
    with contextlib.suppress(FileNotFoundError):
        with open(CRYPTTAB, encoding="utf-8") as f:
            text = f.read()
    if name not in text:
        _write(CRYPTTAB, text + ("" if not text or text.endswith("\n") else "\n") + line, 0o644)
    os.makedirs(os.path.dirname(MARK), exist_ok=True)
    with open(MARK, "w", encoding="utf-8"):
        pass
    subprocess.run(["systemctl", "daemon-reload"], capture_output=True)
    rebuild()
    for image in sorted(os.listdir("/boot")):
        if image.startswith("initrd.img-") and name not in _run(["lsinitrd", "-f", "etc/crypttab", "/boot/" + image]):
            raise RuntimeError(f"{image} wouldn't open the disk")
    _run(["update-grub"])
    os.sync()
    # Only now: until every image opens the disk by itself, the extra step
    # and what it needs stay.
    shutil.rmtree(DIR)
    entry["stage"] = "running"
    _save(entry)


def work(rebuild, alone) -> int:
    """wildos-encrypt.service: carries on from wherever it stopped."""
    # Settings may be getting the disk ready at this very moment, right after
    # the PC came up: what looks cut short is then only unfinished.
    with alone:
        entry = state()
        if not entry:
            return 0
        if entry["stage"] == "prepared":
            if not os.path.exists(os.path.join(DIR, "header.done")):
                # Cut short while it was being prepared: as if never asked for.
                if not entry.get("ready"):
                    cancel(rebuild)
                return 0
            _settle(entry, rebuild)
    name = f"luks-{entry['luks']}"
    device = os.path.realpath(f"/dev/disk/by-partuuid/{entry['part']}")
    if _converting(device):
        stopped = False
        # The next start moves the encryption on before the saved memory is
        # back, which would then go by an old picture of the disk.
        os.makedirs(os.path.dirname(NO_HIBERNATE), exist_ok=True)
        with open(NO_HIBERNATE, "w", encoding="utf-8") as f:
            f.write("[Sleep]\nAllowHibernation=no\nAllowSuspendThenHibernate=no\nAllowHybridSleep=no\n")
        os.makedirs(os.path.dirname(PROGRESS), exist_ok=True)
        cmd = ["cryptsetup", "reencrypt", "--batch-mode", "--resume-only", "--active-name", name, "--key-file", JOB_KEY,
               # Its own slot: trying the others first takes 1 GB and can't be stopped.
               "--key-slot", str(JOB_SLOT),
               "--progress-json", "--progress-frequency", "5"]
        with subprocess.Popen(cmd, stdout=subprocess.PIPE, text=True) as p:
            # Asked to stop, cryptsetup finishes the part it is on. Killed
            # halfway, the disk needs a repair before it can go on.
            def stop(*_):
                nonlocal stopped
                stopped = True
                p.terminate()
            signal.signal(signal.SIGTERM, stop)
            for line in p.stdout:
                if line.startswith("{"):
                    with open(PROGRESS + ".new", "w", encoding="utf-8") as f:
                        f.write(line)
                    os.replace(PROGRESS + ".new", PROGRESS)
        if _converting(device):
            return 0 if stopped else p.returncode or 1
    meta = json.loads(_run(["cryptsetup", "luksDump", "--dump-json-metadata", device]))
    if str(JOB_SLOT) in meta["keyslots"]:
        _run(["cryptsetup", "luksKillSlot", "-q", device, str(JOB_SLOT)])
    with contextlib.suppress(FileNotFoundError):
        os.unlink(JOB_KEY)
    with contextlib.suppress(subprocess.SubprocessError):
        _run(["btrfs", "filesystem", "resize", "max", "/"])
    with contextlib.suppress(FileNotFoundError):
        os.unlink(NO_HIBERNATE)
    _save(None)
    return 0


def _converting(device: str) -> bool:
    meta = json.loads(_run(["cryptsetup", "luksDump", "--dump-json-metadata", device]))
    needs = meta.get("config", {}).get("requirements", {}).get("mandatory", [])
    return any(n.startswith("online-reencrypt") for n in needs)
