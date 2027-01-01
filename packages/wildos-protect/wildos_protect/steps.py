"""The steps Protect this PC runs, each one check, apply and verify.

The rule every step keeps: a new way into the disk is added and proven to
open it before anything else changes, and the password key slot is never
removed. Each step writes what it is about to do to a journal first, so a
step cut short by a crash or a power cut is undone the next time this
service starts, never left half done.
"""

from __future__ import annotations

import contextlib
import ctypes
import fcntl
import glob
import grp
import hmac
import json
import os
import pwd
import re
import secrets
import subprocess
import sys
import threading

from . import check, encrypt, startup, strength

STATE_DIR = os.environ.get("STATE_DIRECTORY", "/var/lib/wildos-protect")
JOURNAL = os.path.join(STATE_DIR, "journal.json")
CONF = "/etc/wildos/protect.conf"
CRYPTTAB = "/etc/crypttab"
# Same alphabet and shape as the installer's key (wildos-installer
# plugin/installer.cpp): no I, O, 0 or 1, six groups of five, 150 bits.
ALPHABET = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"
RECOVERY_SHAPE = re.compile(r"^[A-HJ-NP-Z2-9]{5}(-?[A-HJ-NP-Z2-9]{5}){5}$")
RECOVERY_TOKEN = "wildos-recovery"
LOCKDOWN_TOKEN = "wildos-lockdown"
PASSWORD_TOKEN = "wildos-password"
# The key that seals the disk's key to the next start after an update.
RESEAL_TOKEN = "wildos-reseal"
# The start-up PIN's key while the disk opens by itself. Under this type the
# start-up doesn't ask for it, and it is there again when that is turned off.
KEPT_PIN_TOKEN = "wildos-kept-pin"
KEPT_PIN_STALE = os.path.join(STATE_DIR, "kept-pin-stale")
RESEAL_KEY = os.path.join(STATE_DIR, "reseal.cred")
OPEN_STATE = os.path.join(STATE_DIR, "tpm-open.json")
SDDM_CONF = ("/usr/lib/sddm/sddm.conf.d/*.conf", "/etc/sddm.conf.d/*.conf", "/etc/sddm.conf")
# A PIN or security key token set aside by a lockdown keeps its sealed key
# under this prefix, where the start-up's unlock doesn't look for it.
PARKED = "wildos-parked:"
SHUT_UNIT = "/usr/lib/systemd/system/wildos-protect-shut.service"
UNLOCK_TOKENS = ("systemd-tpm2", "systemd-fido2")

_lock = threading.Lock()


class StepError(Exception):
    """Something went wrong; the message is shown to the person as it is."""


def busy() -> bool:
    return _lock.locked()


def forget_fingerprint_unlocks():
    """After a lockdown no finger opens anything until a password is typed.

    fingerprint-turn (wildos-desktop) refuses a finger while the mark is
    there; fingerprint-stamp (wildos-system-dialogs) removes it when the
    password is next typed.
    """
    os.makedirs("/run/wildos", mode=0o755, exist_ok=True)
    with open("/run/wildos/lockdown", "w", encoding="ascii") as f:
        f.write("1\n")


@contextlib.contextmanager
def _alone(wait: bool):
    """One change to the disk's keys at a time. Sealing again after an update
    runs in a process of its own, where _lock doesn't reach."""
    os.makedirs(STATE_DIR, mode=0o700, exist_ok=True)
    with open(os.path.join(STATE_DIR, "lock"), "w", encoding="ascii") as f:
        try:
            fcntl.flock(f, fcntl.LOCK_EX | (0 if wait else fcntl.LOCK_NB))
        except BlockingIOError:
            raise StepError("Another step is still running.") from None
        yield


def _run(cmd: list[str], secret: str | None = None, check_ok: bool = True) -> str:
    p = subprocess.run(cmd, input=secret, capture_output=True, text=True, timeout=600)
    if check_ok and p.returncode != 0:
        # cryptsetup's own message, without anything the person typed.
        raise StepError((p.stderr or p.stdout).strip().splitlines()[-1] if (p.stderr or p.stdout).strip()
                        else f"{cmd[0]} failed")
    return p.stdout


def _journal(entry: dict | None):
    os.makedirs(STATE_DIR, mode=0o700, exist_ok=True)
    if entry is None:
        try:
            os.unlink(JOURNAL)
        except FileNotFoundError:
            pass
        return
    tmp = JOURNAL + ".new"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(entry, f)
        f.flush()
        os.fsync(f.fileno())
    os.replace(tmp, JOURNAL)


def resume_journal():
    """Undoes a step that was cut short. Called when the service starts."""
    try:
        with open(JOURNAL, encoding="utf-8") as f:
            entry = json.load(f)
    except (OSError, ValueError):
        return
    slot = entry.get("added_slot")
    device = entry.get("device")
    if slot is not None and device and not entry.get("verified"):
        # The new key slot was never proven: take it away again. The slot
        # number came from our own journal, never from a guess.
        subprocess.run(["cryptsetup", "luksKillSlot", "-q", device, str(slot)], capture_output=True)
        _drop_orphan_tokens(device)
    _journal(None)


def _drop_orphan_tokens(device: str):
    """Removes tokens whose key slot is gone.

    Removing a key slot leaves systemd's token for it behind, and
    systemd-cryptsetup then warns about it at every start.
    """
    try:
        meta = json.loads(subprocess.run(["cryptsetup", "luksDump", "--dump-json-metadata", device],
                                         capture_output=True, text=True).stdout)
    except ValueError:
        return
    slots = set(meta.get("keyslots", {}))
    for tid, tok in meta.get("tokens", {}).items():
        if not set(tok.get("keyslots", [])) & slots:
            subprocess.run(["cryptsetup", "token", "remove", "--token-id", tid, device], capture_output=True)


def _device() -> str:
    disk = check.root_luks()
    if not disk.get("encrypted"):
        raise StepError("This PC's disk isn't encrypted.")
    return disk["device"]


def _slots(device: str) -> set[int]:
    meta = json.loads(_run(["cryptsetup", "luksDump", "--dump-json-metadata", device]))
    return {int(s) for s in meta.get("keyslots", {})}


def _tokens(device: str) -> dict:
    meta = json.loads(_run(["cryptsetup", "luksDump", "--dump-json-metadata", device]))
    return meta.get("tokens", {})


def _token_slot(device: str, token_type: str) -> tuple[int | None, int | None]:
    for tid, tok in _tokens(device).items():
        if tok.get("type") == token_type and tok.get("keyslots"):
            return int(tid), int(tok["keyslots"][0])
    return None, None


def _tag_slot(device: str, token_type: str, slot: int):
    """Marks which key slot is the recovery key or the lockdown password.

    A LUKS2 token with no secret in it, only a type and a slot, so later
    steps (rotate the recovery key, resume only with the lockdown password)
    find the right slot instead of assuming slot 1.
    """
    tid, _ = _token_slot(device, token_type)
    if tid is not None:
        _run(["cryptsetup", "token", "remove", "--token-id", str(tid), device])
    token = json.dumps({"type": token_type, "keyslots": [str(slot)]})
    _run(["cryptsetup", "token", "import", device], secret=token)


def _test(device: str, secret: str, slot: int | None = None, token_type: str | None = None,
          token_id: str | None = None) -> bool:
    cmd = ["cryptsetup", "open", "--test-passphrase", device]
    if token_id is not None:
        cmd += ["--token-only", "--token-id", token_id]
    elif token_type:
        cmd += ["--token-only", "--token-type", token_type]
    else:
        cmd += ["--key-file", "-"]
    if slot is not None:
        cmd += ["--key-slot", str(slot)]
    return subprocess.run(cmd, input=secret, capture_output=True, text=True, timeout=300).returncode == 0


def _add_key(device: str, unlock: str, new: str) -> int:
    """Adds a passphrase key slot; returns its number once proven."""
    before = _slots(device)
    # Neither secret touches the disk: the existing one goes in on stdin,
    # the new one through a pipe cryptsetup opens as its "new key file".
    fd_r, fd_w = os.pipe()
    os.write(fd_w, new.encode())
    os.close(fd_w)
    try:
        p = subprocess.run(["cryptsetup", "luksAddKey", "--pbkdf", "argon2id", "--key-file", "-",
                            device, f"/proc/self/fd/{fd_r}"],
                           input=unlock, capture_output=True, text=True, timeout=600, pass_fds=(fd_r,))
    finally:
        os.close(fd_r)
    if p.returncode != 0:
        raise StepError("That password or recovery key didn't open the disk.")
    added = sorted(_slots(device) - before)
    if not added:
        raise StepError("The new key wasn't added.")
    return added[0]


def new_recovery_key() -> str:
    chars = "".join(secrets.choice(ALPHABET) for _ in range(30))
    return "-".join(chars[i:i + 5] for i in range(0, 30, 5))


# Steps


def step_check_recovery(args: dict, progress) -> dict:
    """The person types their recovery key; it must open the disk."""
    device = _device()
    key = args.get("key", "").strip().upper()
    _, slot = _token_slot(device, RECOVERY_TOKEN)
    if _test(device, key, slot):
        if slot is None:
            # First time: find which slot it opened and remember it.
            for s in sorted(_slots(device)):
                if _test(device, key, s):
                    _tag_slot(device, RECOVERY_TOKEN, s)
                    break
        return {"ok": True}
    return {"ok": False}


def _old_recovery_slots(device: str, unlock: str) -> list[int]:
    """The recovery key slots to retire.

    The tagged one when the old key was checked. Otherwise (the old key is
    lost, or was never checked) every plain passphrase slot except the one
    the person just unlocked with: TPM, YubiKey and the lockdown password
    have tokens of their own and are left alone. That is the installer's
    key on a normal PC, and nothing that still has a use.
    """
    _, tagged = _token_slot(device, RECOVERY_TOKEN)
    if tagged is not None:
        return [tagged]
    with_tokens = {int(s) for tok in _tokens(device).values() for s in tok.get("keyslots", [])}
    meta = json.loads(_run(["cryptsetup", "luksDump", "--dump-json-metadata", device]))
    plain = [int(s) for s, k in meta.get("keyslots", {}).items()
             if int(s) not in with_tokens and k.get("kdf", {}).get("type") == "argon2id"]
    own = next((s for s in plain if _test(device, unlock, s)), None)
    if own is None:
        raise StepError("That password or recovery key didn't open the disk.")
    # Unlocked with the old recovery key itself: that slot goes, and the
    # password's slot (whichever it is) is never touched.
    if RECOVERY_SHAPE.match(unlock.strip().upper()):
        return [own]
    return [s for s in plain if s != own]


def step_new_recovery(args: dict, progress) -> dict:
    """Makes a new recovery key and retires the old one."""
    device = _device()
    unlock = args.get("unlock", "")
    old_slots = _old_recovery_slots(device, unlock)
    key = new_recovery_key()
    progress("recovery", 0.2, "Adding the new key")
    _journal({"step": "new-recovery", "device": device})
    slot = _add_key(device, unlock, key)
    _journal({"step": "new-recovery", "device": device, "added_slot": slot})
    progress("recovery", 0.7, "Checking it opens the disk")
    if not _test(device, key, slot):
        raise StepError("The new key didn't open the disk, so the old one is kept.")
    _journal({"step": "new-recovery", "device": device, "added_slot": slot, "verified": True})
    _tag_slot(device, RECOVERY_TOKEN, slot)
    for old in old_slots:
        if old != slot:
            _run(["cryptsetup", "luksKillSlot", "-q", device, str(old)])
    _journal(None)
    return {"key": key}


def _crypttab_options(add: list[str]):
    """Adds unlock options to the root disk's line in /etc/crypttab."""
    with open(CRYPTTAB, encoding="utf-8") as f:
        lines = f.read().splitlines()
    out = []
    for line in lines:
        fields = line.split()
        if len(fields) >= 3 and not line.lstrip().startswith("#") and fields[0].startswith("luks-"):
            opts = fields[3].split(",") if len(fields) > 3 else []
            keep = [o for o in opts if o.split("=")[0] not in {a.split("=")[0] for a in add}]
            fields = fields[:3] + [",".join(keep + add)]
            line = " ".join(fields)
        out.append(line)
    tmp = CRYPTTAB + ".new"
    with open(tmp, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    os.replace(tmp, CRYPTTAB)


RELOCK_WARNING = os.path.join(STATE_DIR, "relock-failed")


def relock(keep_previous: bool) -> bool:
    """Notes that Secure Boot's databases changed under a TPM key.

    The TPM key is tied to Secure Boot's state (PCR 7). A dbx update from
    fwupd, or anything else that changes what Secure Boot trusts, changes
    that state from the next start, and the key can only be sealed again
    with the person's PIN. So the change leaves a warning for Settings to
    show before the restart: that start asks for the password once, and
    Settings then asks for the TPM PIN again. Setting the PIN clears it.

    keep_previous is True when the databases just changed and False at
    each start, which has nothing to do.
    """
    if not keep_previous:
        return True
    try:
        device = _device()
        has_tpm = any(t.get("type") == "systemd-tpm2" for t in _tokens(device).values())
    except StepError:
        return True
    # One that needs no PIN is sealed again by itself (reseal). A PIN kept
    # meanwhile is not, which matters once it is wanted again.
    if _open_state() and _token_slot(device, KEPT_PIN_TOKEN)[1] is not None:
        _write_private(KEPT_PIN_STALE, "secureboot\n")
    if has_tpm and not _open_state():
        os.makedirs(STATE_DIR, mode=0o700, exist_ok=True)
        with open(RELOCK_WARNING, "w", encoding="ascii") as f:
            f.write("secureboot\n")
    return not has_tpm or bool(_open_state())


def _tpm_binding() -> list[str]:
    """Secure Boot's PCR 7 itself.

    Not pcrlock, though it predicts PCR 7 exactly: on trixie's systemd 257
    a key sealed with a PIN under a pcrlock policy fails to unseal through
    cryptsetup's token plugin (TPM auth failure, seen on the test VM), and
    that plugin is how a cold sleep wakes. A change to Secure Boot's
    databases is caught by wildos-protect-relock.path instead, which
    warns before the restart.
    """
    return ["--tpm2-pcrs=7"]


def _rebuild_initramfs(progress, step):
    progress(step, 0.8, "Updating the start-up image")
    def made() -> dict[str, int]:
        return {i: os.stat(i).st_mtime_ns for i in glob.glob("/boot/initrd.img-*")}
    before = made()
    _run(["dracut", "-f", "--regenerate-all"])
    # dracut also ends well when it found no kernel to build for.
    if made() == before:
        print("dracut built no start-up image", file=sys.stderr, flush=True)
        raise StepError("The start-up image couldn't be updated.")


def step_tpm_pin(args: dict, progress) -> dict:
    """TPM plus PIN, tied to Secure Boot's state (PCR 7)."""
    state = check.check()
    if not state["secure_boot"]["enabled"]:
        raise StepError("Turn on Secure Boot first.")
    if not state["tpm"]["present"]:
        raise StepError("This PC has no TPM chip.")
    device = state["disk"]["device"]
    pin, unlock = args.get("pin", ""), args.get("unlock", "")
    if not 6 <= len(pin) <= 20:
        raise StepError("Use 6 to 20 characters.")
    old_tpm = [int(s) for tok in _tokens(device).values() if tok.get("type") in ("systemd-tpm2", KEPT_PIN_TOKEN)
               for s in tok.get("keyslots", [])]
    before = _slots(device)
    _journal({"step": "tpm-pin", "device": device})
    progress("tpm-pin", 0.2, "Sealing the key to the TPM")
    env = dict(os.environ, PASSWORD=unlock, NEWPIN=pin)
    p = subprocess.run(["systemd-cryptenroll", "--tpm2-device=auto", "--tpm2-with-pin=yes",
                        *_tpm_binding(), device], env=env, capture_output=True, text=True, timeout=300)
    if p.returncode != 0:
        raise StepError("The TPM couldn't take the key.")
    added = sorted(_slots(device) - before)
    _journal({"step": "tpm-pin", "device": device, "added_slot": added[0] if added else None})
    progress("tpm-pin", 0.5, "Checking the PIN opens the disk")
    # By its own number: with a key there that needs no PIN, cryptsetup would
    # try that one and stop.
    token = next((tid for tid, tok in _tokens(device).items() if added and str(added[0]) in tok.get("keyslots", [])), None)
    if token is None or not _test(device, pin, token_id=token):
        raise StepError("The TPM didn't open the disk with that PIN.")
    _journal({"step": "tpm-pin", "device": device, "added_slot": added[0] if added else None, "verified": True})
    # Only now that the new one is proven: a TPM key enrolled before is
    # replaced, never left beside it.
    # systemd-cryptenroll may already have replaced the old TPM key itself.
    for s in set(old_tpm) & _slots(device):
        _run(["cryptsetup", "luksKillSlot", "-q", device, str(s)])
    _drop_orphan_tokens(device)
    # Sealed again to Secure Boot as it is now: any warning about a change
    # to its databases is dealt with.
    for path in (RELOCK_WARNING, KEPT_PIN_STALE):
        with contextlib.suppress(FileNotFoundError):
            os.unlink(path)
    # tries=0: start-up keeps asking, as a Mac does, instead of giving up
    # after three wrong answers and powering off (rd.emergency=halt). Each
    # answer still costs the disk's argon2id work to check.
    _crypttab_options(["tpm2-device=auto", "token-timeout=10", "tries=0"])
    if _open_state():
        step_tpm_open_off({}, progress)
    _rebuild_initramfs(progress, "tpm-pin")
    _journal(None)
    return {"ok": True}


def _signs_in_by_itself() -> bool:
    """Whether the PC goes straight to somebody's desktop."""
    user = ""
    for pattern in SDDM_CONF:
        for path in sorted(glob.glob(pattern)):
            section = ""
            with open(path, encoding="utf-8", errors="replace") as f:
                for line in f:
                    if line.startswith("["):
                        section = line.strip()
                    elif section == "[Autologin]" and line.startswith("User="):
                        user = line[5:].strip()
    return bool(user)


def _without_password() -> bool:
    """Whether any account can be signed in to with nothing typed."""
    shells = {u.pw_name for u in pwd.getpwall() if u.pw_uid == 0 or 1000 <= u.pw_uid < 60000}
    with open("/etc/shadow", encoding="utf-8") as f:
        for line in f:
            name, secret = line.split(":")[:2]
            if name in shells and secret == "":
                return True
    try:
        return bool(set(grp.getgrnam("nopasswdlogin").gr_mem) & shells)
    except KeyError:
        return False


def sign_in() -> dict:
    """What would leave nothing to type between the power button and the
    desktop once the disk opens by itself."""
    return {"automatic": _signs_in_by_itself(), "without_password": _without_password()}


def _open_state() -> dict:
    try:
        with open(OPEN_STATE, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def _write_private(path: str, text: str):
    os.makedirs(STATE_DIR, mode=0o700, exist_ok=True)
    fd = os.open(path + ".new", os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    with os.fdopen(fd, "w", encoding="utf-8") as f:
        f.write(text)
        f.flush()
        os.fsync(f.fileno())
    os.replace(path + ".new", path)


def _seal_for_next_start(device: str, key: str, values: dict[str, str]):
    """Seals the disk's key to the start just worked out, replacing any TPM
    key there was.

    PCR 15 has to be still empty: the start-up image writes to it as soon as
    the disk is open (wildos-protect-shut.service), so nothing that runs
    later can ask the chip for the key, not even a system swapped in on the
    disk's own partition.
    """
    pcrs = "+".join(["7", *(f"{p}:sha256={v}" for p, v in sorted(values.items(), key=lambda i: int(i[0]))),
                     "15:sha256=" + "0" * 64])
    fd_r, fd_w = os.pipe()
    os.write(fd_w, key.encode())
    os.close(fd_w)
    try:
        p = subprocess.run(["systemd-cryptenroll", f"--unlock-key-file=/proc/self/fd/{fd_r}", "--tpm2-device=auto",
                            "--tpm2-with-pin=no", f"--tpm2-pcrs={pcrs}", "--wipe-slot=tpm2", device],
                           capture_output=True, text=True, timeout=300, pass_fds=(fd_r,))
    finally:
        os.close(fd_r)
    if p.returncode != 0:
        raise StepError("The TPM couldn't take the key.")
    _drop_orphan_tokens(device)


def _keep_pin(device: str):
    """Sets the start-up PIN's key aside, where sealing without a PIN
    doesn't replace it."""
    pins = [(tid, tok) for tid, tok in _tokens(device).items()
            if tok.get("type") == "systemd-tpm2" and tok.get("tpm2-pin")]
    if not pins:
        return
    _, old = _token_slot(device, KEPT_PIN_TOKEN)
    if old is not None:
        _run(["cryptsetup", "luksKillSlot", "-q", device, str(old)])
        _drop_orphan_tokens(device)
    for tid, tok in pins:
        _retype_token(device, tid, tok, KEPT_PIN_TOKEN)


def _pin_back(device: str) -> bool:
    """Start-up asks for the PIN again, if there was one."""
    back = False
    for tid, tok in _tokens(device).items():
        if tok.get("type") == KEPT_PIN_TOKEN:
            _retype_token(device, tid, tok, "systemd-tpm2")
            back = True
    # Secure Boot's databases changed in the meantime, so the chip won't
    # take the PIN until it is set again. Settings says so.
    if os.path.exists(KEPT_PIN_STALE):
        os.unlink(KEPT_PIN_STALE)
        if back:
            _write_private(RELOCK_WARNING, "secureboot\n")
    return back


def step_tpm_open(args: dict, progress) -> dict:
    """The TPM opens the disk with nothing typed. Off unless asked for."""
    state = check.check()
    if not state["secure_boot"]["enabled"]:
        raise StepError("Turn on Secure Boot first.")
    if not state["tpm"]["present"]:
        raise StepError("This PC has no TPM chip.")
    if any(t["type"] == "systemd-fido2" for t in state["disk"]["tokens"]):
        raise StepError("Your YubiKey opens this disk, so it can't be used as well.")
    if _signs_in_by_itself():
        raise StepError("Turn off automatic sign-in first, under Accounts, Sign-in options.")
    if _without_password():
        raise StepError("Give every account on this PC a password first.")
    device = state["disk"]["device"]
    unlock = args.get("unlock", "")
    try:
        recipe = startup.recipe()
    except (startup.Unknown, OSError) as e:
        # A problem report has the log, and only this tells them apart.
        print(f"start can't be checked: {e}", file=sys.stderr, flush=True)
        raise StepError("This PC's start can't be checked yet. Restart it, then try again.") from None
    if not os.path.exists(SHUT_UNIT):
        raise StepError("Something went wrong, so nothing was changed.")
    # Its own key, so the disk password is never kept. Only this PC's chip
    # and this disk together can read it back.
    key = secrets.token_hex(32)
    _journal({"step": "tpm-open", "device": device})
    progress("tpm-open", 0.2, "Sealing the key to the TPM")
    slot = _add_key(device, unlock, key)
    _journal({"step": "tpm-open", "device": device, "added_slot": slot})
    if not _test(device, key, slot):
        raise StepError("The new key didn't open the disk.")
    _, old = _token_slot(device, RESEAL_TOKEN)
    _tag_slot(device, RESEAL_TOKEN, slot)
    if old is not None:
        _run(["cryptsetup", "luksKillSlot", "-q", device, str(old)])
    sealed = _run(["systemd-creds", "encrypt", "--with-key=host+tpm2", "--tpm2-pcrs=", "--name=reseal", "-", "-"], secret=key)
    _write_private(RESEAL_KEY, sealed)
    _journal(None)
    # The start-up image only shuts the chip on a PC with this file, so it
    # comes before the image is made.
    _write_private(OPEN_STATE, json.dumps({"recipe": recipe, "sealed": {}}))
    try:
        _crypttab_options(["tpm2-device=auto", "token-timeout=10", "tries=0"])
        _rebuild_initramfs(progress, "tpm-open")
        if not _shuts_the_chip():
            raise StepError("Something went wrong, so nothing was changed.")
        values = startup.predict(recipe)
        _keep_pin(device)
        _seal_for_next_start(device, key, values)
        _write_private(OPEN_STATE, json.dumps({"recipe": recipe, "sealed": values, "secure_boot": startup.current(7)}))
    except (StepError, startup.Unknown, OSError, subprocess.SubprocessError) as e:
        print(f"the disk can't open by itself: {e!r}", file=sys.stderr, flush=True)
        step_tpm_open_off({}, progress)
        raise StepError("Something went wrong, so nothing was changed.") from None
    # Its stop, at the next shutdown, is the last look at the start-up files.
    subprocess.run(["systemctl", "start", "--no-block", "wildos-protect-started.service"], capture_output=True)
    return {"ok": True}


def _shuts_the_chip() -> bool:
    """Whether the next start's image writes to PCR 15 once the disk is
    open. Without that the key must not be sealed."""
    _, _, images = startup.next_start()
    return any("wildos-protect-shut.service" in _run(["lsinitrd", image]) for image in images)


def step_tpm_open_off(args: dict, progress) -> dict:
    """Back to typing the disk password at start-up, or the PIN if there
    was one."""
    device = _device()
    for path in (OPEN_STATE, RESEAL_KEY):
        with contextlib.suppress(FileNotFoundError):
            os.unlink(path)
    for token in _tokens(device).values():
        if token.get("type") == RESEAL_TOKEN or (token.get("type") == "systemd-tpm2" and not token.get("tpm2-pin")):
            for slot in token.get("keyslots", []):
                _run(["cryptsetup", "luksKillSlot", "-q", device, str(slot)])
    _drop_orphan_tokens(device)
    return {"ok": True, "pin": _pin_back(device)}


def reseal(started: bool = False) -> bool:
    """After a change to the start-up files, seals to what the next start
    will be. At the end of each start, also takes that start's own recipe,
    which a loader that works differently may have changed."""
    if not _open_state():
        return True
    with _alone(wait=True):
        state = _open_state()
        if not state:
            return True
        # Without a sign-in password nothing at all would stand between the
        # power button and the files, so the disk password comes back.
        if _without_password() or _signs_in_by_itself():
            step_tpm_open_off({}, lambda *a: None)
            return True
        try:
            recipe = state["recipe"]
            if started:
                try:
                    recipe = startup.recipe()
                except startup.Unknown:
                    pass
            values = startup.predict(recipe)
            device = _device()
            here = any(t.get("type") == "systemd-tpm2" and not t.get("tpm2-pin") for t in _tokens(device).values())
            if values != state.get("sealed") or not here or state.get("secure_boot") != startup.current(7):
                if not _shuts_the_chip():
                    return False
                key = _run(["systemd-creds", "decrypt", "--name=reseal", RESEAL_KEY, "-"])
                _seal_for_next_start(device, key, values)
            _write_private(OPEN_STATE, json.dumps({"recipe": recipe, "sealed": values,
                                                   "secure_boot": startup.current(7)}))
            return True
        except (StepError, startup.Unknown, OSError, ValueError, KeyError, subprocess.SubprocessError):
            # The next start asks for the password, which always works.
            return False


def _fido_has_pin(path: str) -> bool:
    p = subprocess.run(["fido2-token", "-I", path], capture_output=True, text=True, timeout=30)
    # "clientPin" is listed in the key's options as true once a PIN is set.
    return bool(re.search(r"\bclientPin\b", p.stdout)) and not re.search(r"\bnoclientPin\b", p.stdout)


def _fido_set_pin(path: str, pin: str):
    """Sets the first PIN on a new key.

    fido2-token only reads a PIN from a terminal, so it gets a private
    pseudo-terminal and the PIN is typed into that: never on a command line
    or in a file.
    """
    import pty
    import select
    child, fd = pty.fork()
    if child == 0:
        os.execvp("fido2-token", ["fido2-token", "-S", path])
    sent = 0
    out = b""
    try:
        while True:
            ready, _, _ = select.select([fd], [], [], 30)
            if not ready:
                raise StepError("The YubiKey didn't answer.")
            try:
                chunk = os.read(fd, 1024)
            except OSError:
                break
            if not chunk:
                break
            out += chunk
            # It asks for the new PIN, then for the same PIN again.
            if out.lower().count(b"pin") > sent and sent < 2:
                os.write(fd, pin.encode() + b"\n")
                sent += 1
    finally:
        _, status = os.waitpid(child, 0)
    if os.waitstatus_to_exitcode(status) != 0:
        raise StepError("The YubiKey didn't take that PIN. Use 4 to 63 characters.")


def step_yubikey(args: dict, progress) -> dict:
    """YubiKey plus PIN plus touch. The first key, or a backup one."""
    state = check.check()
    if not state["fido2"]["devices"]:
        raise StepError("Plug in your YubiKey.")
    device = state["disk"]["device"]
    pin, unlock = args.get("pin", ""), args.get("unlock", "")
    # A brand-new key has no PIN; the one chosen here becomes it.
    key_path = state["fido2"]["devices"][0]["path"]
    if not _fido_has_pin(key_path):
        progress("yubikey", 0.1, "Setting the key's PIN")
        _fido_set_pin(key_path, pin)
    before = _slots(device)
    _journal({"step": "yubikey", "device": device})
    progress("yubikey", 0.2, "Touch your YubiKey when it flashes")
    env = dict(os.environ, PASSWORD=unlock, PIN=pin)
    p = subprocess.run(["systemd-cryptenroll", "--fido2-device=auto", "--fido2-with-client-pin=yes",
                        "--fido2-with-user-presence=yes", device], env=env, capture_output=True, text=True,
                       timeout=300)
    if p.returncode != 0:
        raise StepError("The YubiKey didn't take the key. Check its PIN and try again.")
    added = sorted(_slots(device) - before)
    _journal({"step": "yubikey", "device": device, "added_slot": added[0] if added else None})
    progress("yubikey", 0.5, "Touch it once more to check")
    if not _test(device, pin, token_type="systemd-fido2"):
        raise StepError("The YubiKey didn't open the disk.")
    _journal({"step": "yubikey", "device": device, "added_slot": added[0] if added else None, "verified": True})
    _crypttab_options(["fido2-device=auto", "token-timeout=10", "tries=0"])
    _rebuild_initramfs(progress, "yubikey")
    _journal(None)
    return {"ok": True}


def _signs_in(password: str) -> bool:
    """Whether it is any account's sign-in password, checked against
    /etc/shadow with the system's own crypt (yescrypt and the rest)."""
    try:
        libcrypt = ctypes.CDLL("libcrypt.so.1")
    except OSError:
        return False
    libcrypt.crypt.restype = ctypes.c_char_p
    libcrypt.crypt.argtypes = [ctypes.c_char_p, ctypes.c_char_p]
    try:
        with open("/etc/shadow", encoding="utf-8") as f:
            hashes = [line.split(":")[1] for line in f if line.count(":") >= 2]
    except OSError:
        return False
    for h in hashes:
        if not h.startswith("$"):
            continue
        got = libcrypt.crypt(password.encode(), h.encode())
        if got and hmac.compare_digest(got, h.encode()):
            return True
    return False


def step_lockdown_password(args: dict, progress) -> dict:
    """A separate password, the only way back after a lockdown."""
    device = _device()
    password, unlock = args.get("password", ""), args.get("unlock", "")
    if len(password) < 12:
        raise StepError("Use at least 12 characters.")
    _, old = _token_slot(device, LOCKDOWN_TOKEN)
    # Lockdown is for when someone may have watched you type, or can make
    # you type, your everyday password. One that matches it guards nothing.
    if password == unlock or _signs_in(password):
        raise StepError("Use a different password from the one you sign in or start the PC with.")
    if _test(device, password) and not (old is not None and _test(device, password, old)):
        raise StepError("That password already opens the disk. Use a different one.")
    _journal({"step": "lockdown-password", "device": device})
    slot = _add_key(device, unlock, password)
    _journal({"step": "lockdown-password", "device": device, "added_slot": slot})
    if not _test(device, password, slot):
        raise StepError("The lockdown password didn't open the disk.")
    _journal({"step": "lockdown-password", "device": device, "added_slot": slot, "verified": True})
    _tag_slot(device, LOCKDOWN_TOKEN, slot)
    if old is not None and old != slot:
        _run(["cryptsetup", "luksKillSlot", "-q", device, str(old)])
    _tag_password_and_recovery(device, unlock)
    # A lockdown at start-up means a wrong guess or two before the right
    # password: start-up must keep asking rather than power off.
    if "tries=0" not in open(CRYPTTAB, encoding="utf-8").read():
        _crypttab_options(["tries=0"])
        _rebuild_initramfs(progress, "lockdown-password")
    _journal(None)
    _write_conf({"lockdown_password": "on"})
    return {"ok": True}


def _plain_slots(device: str) -> list[int]:
    """Passphrase slots with no token of their own: the disk password and
    the recovery key."""
    with_tokens = {int(k) for tok in _tokens(device).values() if tok.get("type") not in (RECOVERY_TOKEN, PASSWORD_TOKEN)
                   for k in tok.get("keyslots", [])}
    return sorted(s for s in _slots(device) if s not in with_tokens)


def _tag_password_and_recovery(device: str, unlock: str):
    """Marks which plain slot is the disk password and which the recovery
    key, from the one just typed. Lockdown needs to know: it shuts the
    password out and leaves the recovery key working."""
    plain = _plain_slots(device)
    own = next((s for s in plain if _test(device, unlock, s)), None)
    if own is None:
        return
    mine, other = (RECOVERY_TOKEN, PASSWORD_TOKEN) if RECOVERY_SHAPE.match(unlock.strip().upper()) else (PASSWORD_TOKEN, RECOVERY_TOKEN)
    _tag_slot(device, mine, own)
    rest = [s for s in plain if s != own]
    if len(rest) == 1 and _token_slot(device, other)[1] is None:
        _tag_slot(device, other, rest[0])


def lockdown_engage() -> list[int]:
    """Until the lockdown password is typed, nothing else opens the disk:
    not the PIN, a YubiKey or the disk password, at waking or at start-up.
    Their slots are set to priority "ignore", which cryptsetup and the
    start-up's unlock both pass over. The recovery key is left working, or
    a forgotten lockdown password would lose everything."""
    device = _device()
    _, lockdown = _token_slot(device, LOCKDOWN_TOKEN)
    if lockdown is None:
        return []
    _, recovery = _token_slot(device, RECOVERY_TOKEN)
    _, password = _token_slot(device, PASSWORD_TOKEN)
    with_tokens = {int(k) for tok in _tokens(device).values()
                   if tok.get("type") not in (RECOVERY_TOKEN, PASSWORD_TOKEN, LOCKDOWN_TOKEN)
                   for k in tok.get("keyslots", [])}
    shut = set(with_tokens)
    if password is not None:
        shut.add(password)
    elif recovery is not None:
        # Untagged password slot: every plain slot but the recovery key.
        shut.update(s for s in _plain_slots(device) if s != recovery)
    # Neither known: the plain slots stay, as one of them is the recovery key.
    shut -= {lockdown}
    if recovery is not None:
        shut.discard(recovery)
    # The start-up's unlock asks for the PIN, or a key's touch, whenever
    # their tokens are there, and with their slots shut it would keep
    # asking until it timed out. Set aside, start-up goes straight to the
    # password, where the lockdown password goes.
    for tid, tok in _tokens(device).items():
        if tok.get("type") in UNLOCK_TOKENS:
            _retype_token(device, tid, tok, PARKED + tok["type"])
    done = []
    for slot in sorted(shut):
        if subprocess.run(["cryptsetup", "config", device, "--key-slot", str(slot), "--priority", "ignore"],
                          capture_output=True).returncode == 0:
            done.append(slot)
    _write_conf({"lockdown_active": ",".join(map(str, done)) if done else "none"})
    return done


def _retype_token(device: str, tid: str, token: dict, new_type: str):
    """Swaps a token for the same one under another type, in its place."""
    moved = dict(token, type=new_type)
    _run(["cryptsetup", "token", "remove", "--token-id", str(tid), device])
    _run(["cryptsetup", "token", "import", "--token-id", str(tid), device], secret=json.dumps(moved))


def lockdown_release():
    """Opens the other ways again, once the disk is unlocked. Run after
    waking from a lockdown and at every start-up: being past the unlock
    means the lockdown password or the recovery key was typed."""
    conf = strength.settings(CONF)
    active = conf.get("lockdown_active", "")
    if not check.root_luks().get("encrypted"):
        # Protect this PC has more to it than the disk, so it can be set up
        # on one that isn't encrypted. There is nothing to open there.
        return
    device = _device()
    for tid, tok in _tokens(device).items():
        if tok.get("type", "").startswith(PARKED):
            _retype_token(device, tid, tok, tok["type"][len(PARKED):])
    if not active:
        return
    if active != "none":
        for slot in active.split(","):
            subprocess.run(["cryptsetup", "config", device, "--key-slot", slot, "--priority", "normal"],
                           capture_output=True)
    _write_conf({}, drop=("lockdown_active",))


def _write_conf(updates: dict, drop: tuple[str, ...] = ()):
    values = strength.settings(CONF)
    values.update({k: str(v) for k, v in updates.items()})
    for k in drop:
        values.pop(k, None)
    os.makedirs(os.path.dirname(CONF), exist_ok=True)
    tmp = CONF + ".new"
    with open(tmp, "w", encoding="utf-8") as f:
        f.write("# Written by Protect this PC (Settings > Privacy and security).\n")
        for k in sorted(values):
            f.write(f"{k}={values[k]}\n")
    os.replace(tmp, CONF)


def step_lockdown(args: dict, progress) -> dict:
    cold = args.get("cold", "keep-apps")
    if cold not in ("keep-apps", "hibernate", "none"):
        raise StepError("Unknown way to go cold.")
    if cold == "hibernate" and not check.power()["hibernate"]:
        # Secure Boot's lockdown switches hibernation off: keep the apps.
        cold = "keep-apps"
    _write_conf({"lockdown": "on", "lockdown_cold": cold,
                 "lockdown_power_button": "on" if args.get("power_button", "on") == "on" else "off"})
    # Lockdown starts from the panic key (Ctrl+Alt+End), so it has to be on.
    _run(["/usr/libexec/wildos/settings-advanced", "set", "panic_key", "on"], check_ok=False)
    return {"ok": True, "cold": cold}


UPOWER_DROPIN = "/etc/UPower/UPower.conf.d/50-wildos-protect.conf"


def step_sleep_cold(args: dict, progress) -> dict:
    minutes = int(args.get("minutes", "0"))
    if minutes not in (0, 15, 30, 60, 180):
        raise StepError("Unknown time.")
    _write_conf({"sleep_cold_minutes": minutes})
    # A battery about to run out shuts the PC down, which leaves it cold.
    # With Secure Boot on there is no hibernate to fall back on, and a
    # sleep that ran the battery flat would leave the key in memory to the
    # last moment.
    if minutes and not check.power()["hibernate"]:
        os.makedirs(os.path.dirname(UPOWER_DROPIN), exist_ok=True)
        with open(UPOWER_DROPIN, "w", encoding="ascii") as f:
            f.write("# Protect this PC: a battery about to run out shuts down.\n"
                    "[UPower]\nCriticalPowerAction=PowerOff\n")
    elif os.path.exists(UPOWER_DROPIN):
        os.unlink(UPOWER_DROPIN)
    return {"ok": True}


def step_cold_test(args: dict, progress) -> dict:
    """P12's check: goes cold once and comes back when the person has
    unlocked it on waking, as they will from now on."""
    mode = args.get("mode", "sleep")
    if mode not in ("sleep", "lockdown"):
        raise StepError("Unknown test.")
    p = subprocess.run(["systemctl", "start", f"wildos-cold@{mode}.service"], capture_output=True)
    if p.returncode != 0:
        raise StepError("The PC couldn't go cold, so nothing was changed.")
    return {"ok": True}


def step_decrypt(args: dict, progress) -> dict:
    # Decrypting the disk the PC is running from rewrites every block of
    # it. It ships once a power cut part way through has been proven safe
    # on a test PC, not before.
    raise StepError("Turning encryption off isn't available yet.")


def step_encrypt_key(args: dict, progress) -> dict:
    """The recovery key for a disk about to be encrypted, to save first."""
    return {"key": new_recovery_key()}


def step_encrypt(args: dict, progress) -> dict:
    """Gets a PC that isn't encrypted ready; the next start begins it."""
    password, recovery = args.get("password", ""), args.get("recovery", "")
    if len(password) < 8 or "\n" in password or len(password.encode()) > 512:
        raise StepError("Use at least 8 characters.")
    if not RECOVERY_SHAPE.match(recovery):
        raise StepError("The recovery key is missing.")
    if encrypt.status(check.root_luks()["encrypted"]).get("stage") != "off":
        raise StepError("The disk is encrypted already, or about to be.")
    progress("encrypt", 0.1, "Preparing the disk")
    try:
        encrypt.prepare(password, recovery, lambda: _rebuild_initramfs(progress, "encrypt"))
    except Exception:
        encrypt.cancel(lambda: _rebuild_initramfs(progress, "encrypt"))
        raise
    return {"ok": True}


def step_encrypt_cancel(args: dict, progress) -> dict:
    try:
        encrypt.cancel(lambda: _rebuild_initramfs(progress, "encrypt"))
    except encrypt.Refused:
        raise StepError("The disk is already being encrypted.") from None
    return {"ok": True}


def encrypt_work() -> int:
    """The background job, run by wildos-encrypt.service."""
    return encrypt.work(lambda: _rebuild_initramfs(lambda *a: None, "encrypt"), _alone(wait=True))


def step_header_backup(args: dict, progress) -> dict:
    """A copy of the LUKS header on a drive the person picks."""
    device = _device()
    path = args.get("path", "")
    if not path.startswith(("/media/", "/run/media/")) or "/../" in path:
        raise StepError("Choose a USB drive.")
    if os.path.exists(path):
        raise StepError("A file with that name is already there.")
    _run(["cryptsetup", "luksHeaderBackup", device, "--header-backup-file", path])
    return {"ok": True, "path": path}


def step_firmware_setup(args: dict, progress) -> dict:
    """Restarts straight into the firmware's own settings screen, where only
    the person can switch Secure Boot on. The wizard comes back after it."""
    if not os.path.isdir("/sys/firmware/efi"):
        raise StepError("This PC wasn't started in UEFI mode.")
    _run(["systemctl", "reboot", "--firmware-setup"])
    return {"ok": True}


STEPS = {
    "firmware-setup": step_firmware_setup,
    "cold-test": step_cold_test,
    "decrypt": step_decrypt,
    "check-recovery": step_check_recovery,
    "new-recovery": step_new_recovery,
    "tpm-pin": step_tpm_pin,
    "tpm-open": step_tpm_open,
    "tpm-open-off": step_tpm_open_off,
    "yubikey": step_yubikey,
    "lockdown-password": step_lockdown_password,
    "lockdown": step_lockdown,
    "sleep-cold": step_sleep_cold,
    "header-backup": step_header_backup,
    "encrypt-key": step_encrypt_key,
    "encrypt": step_encrypt,
    "encrypt-cancel": step_encrypt_cancel,
}


def apply(step: str, args: dict, progress) -> dict:
    fn = STEPS.get(step)
    if fn is None:
        raise StepError("Unknown step.")
    # Keys can't be added or taken away until every block is done.
    if encrypt.state() and step != "encrypt-cancel":
        raise StepError("The disk is still being encrypted. Try again once that has finished.")
    if not _lock.acquire(blocking=False):
        raise StepError("Another step is still running.")
    try:
        try:
            with _alone(wait=False):
                return fn(args, progress)
        except StepError:
            resume_journal()
            raise
        except (subprocess.SubprocessError, OSError, ValueError, KeyError, encrypt.Refused) as e:
            resume_journal()
            raise StepError("Something went wrong, so nothing was changed.") from e
    finally:
        _lock.release()


# What each choice on P01 includes, in the order P12 runs them.
PLANS = {
    "home": [],
    "everyday": ["recovery", "lockdown", "sleep-cold"],
    "move": ["secure-boot", "tpm-pin", "recovery", "lockdown", "sleep-cold"],
    "peak": ["secure-boot", "yubikey", "tpm-pin", "recovery", "lockdown", "sleep-cold"],
}
MINUTES = {"everyday": 180, "move": 60, "peak": 15}


def plan(choice: str, state: dict) -> dict:
    if choice not in PLANS:
        raise StepError("Unknown choice.")
    out = []
    for step in PLANS[choice]:
        done = False
        blocked = None
        tokens = state.get("disk", {}).get("tokens", [])
        if step == "secure-boot":
            done = state["secure_boot"]["enabled"]
            blocked = None if state["secure_boot"]["uefi"] else "no-uefi"
        elif step == "tpm-pin":
            done = any(t["type"] == "systemd-tpm2" and t["pin"] for t in tokens)
            blocked = None if state["tpm"]["present"] else "no-tpm"
        elif step == "yubikey":
            done = any(t["type"] == "systemd-fido2" for t in tokens)
        elif step == "recovery":
            done = any(t["type"] == RECOVERY_TOKEN for t in tokens)
        out.append({"step": step, "done": done, "blocked": blocked})
    return {"choice": choice, "steps": out, "sleep_cold_minutes": MINUTES.get(choice, 0)}
