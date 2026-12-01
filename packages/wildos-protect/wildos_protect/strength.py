"""How hard this PC is to get into for someone who has it in their hands.

One rung of the ladder from the disk protection proposal, and the single
step that would raise it most. The Settings card and the last page of the
guided set-up both use this, so they never disagree.

The rungs are about the cold PC (switched off, or asleep with the key
wiped). Lockdown and "sleep turns cold" count because they decide how
often a lost PC is cold rather than warm.
"""

from __future__ import annotations

RUNGS = ["none", "weak", "fair", "strong", "very-strong"]


def settings(path: str = "/etc/wildos/protect.conf") -> dict:
    values = {"lockdown": "off", "lockdown_cold": "none", "lockdown_password": "off", "sleep_cold_minutes": "0"}
    try:
        with open(path, encoding="utf-8") as f:
            for line in f:
                key, sep, value = line.strip().partition("=")
                if sep and not key.startswith("#"):
                    values[key.strip()] = value.strip()
    except OSError:
        pass
    return values


def score(state: dict, conf: dict) -> dict:
    disk = state.get("disk", {})
    tokens = disk.get("tokens", [])
    sb = state.get("secure_boot", {}).get("enabled", False)
    tpm_pin = any(t["type"] == "systemd-tpm2" and t["pin"] for t in tokens)
    tpm_no_pin = any(t["type"] == "systemd-tpm2" and not t["pin"] for t in tokens)
    yubikey = any(t["type"] == "systemd-fido2" for t in tokens)
    lockdown = conf.get("lockdown") == "on"
    cold_sleep = conf.get("sleep_cold_minutes", "0") not in ("", "0")

    if not disk.get("encrypted"):
        rung = "none"
    elif tpm_no_pin:
        # The key is handed over to whoever presses the power button.
        rung = "weak"
    elif yubikey and sb and lockdown and cold_sleep:
        rung = "very-strong"
    elif (yubikey or tpm_pin) and sb:
        rung = "strong"
    elif sb and lockdown:
        rung = "strong"
    else:
        rung = "fair"

    return {"rung": rung, "level": RUNGS.index(rung), "of": len(RUNGS) - 1,
            "next": next_step(state, conf, tpm_pin, tpm_no_pin, yubikey, sb, lockdown, cold_sleep)}


def next_step(state, conf, tpm_pin, tpm_no_pin, yubikey, sb, lockdown, cold_sleep) -> str | None:
    """The one change that helps most from here, as a key the UI words."""
    if not state.get("disk", {}).get("encrypted"):
        return "encrypt"
    if tpm_no_pin:
        return "add-tpm-pin"
    if not lockdown:
        return "lockdown"
    if not sb and state.get("secure_boot", {}).get("uefi"):
        return "secure-boot"
    if not (yubikey or tpm_pin):
        if state.get("fido2", {}).get("devices"):
            return "yubikey"
        if state.get("tpm", {}).get("present") and sb:
            return "tpm-pin"
        return "yubikey"
    if not cold_sleep:
        return "sleep-cold"
    if not yubikey:
        return "yubikey"
    if yubikey and sum(1 for t in state["disk"]["tokens"] if t["type"] == "systemd-fido2") < 2:
        return "backup-yubikey"
    return None
