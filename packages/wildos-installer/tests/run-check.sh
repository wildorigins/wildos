#!/bin/bash
# Sets up a container for check-pages.py and runs it:
#
#   run-check.sh <language or "pseudo"> <folder for screenshots>
#
# For a throwaway container only (wildos-builder with the built calamares,
# wildos-installer, wildos-live, wildos-ui, wildos-fonts and wildos-branding
# unpacked into it, plus xvfb, openbox, dbus, polkitd and Noto's fonts): it replaces
# lsblk, blockdev and os-prober so that the one disk Calamares finds is a sparse file
# with an ordinary Windows on it, and never the computer's own.
set -euo pipefail
[ -e /.dockerenv ] || { echo "run-check.sh: only inside a container" >&2; exit 1; }
here=$(cd "$(dirname "$0")" && pwd)

disk=/dev/vdz
if [ ! -e $disk ]; then
    # The container's /dev is too small a memory disk for them.
    for n in '' 1 2 3 4; do touch /var/tmp/vdz$n; ln -s /var/tmp/vdz$n $disk$n; done
    truncate -s 500G $disk
    # WILDOS_CHECK_EMPTY=1 is a PC with nothing on its disk.
    [ -n "${WILDOS_CHECK_EMPTY:-}" ] || sfdisk -q $disk <<EOF
label: gpt
size=100M, type=C12A7328-F81F-11D2-BA4B-00A0C93EC93B, name="EFI system partition"
size=16M, type=E3C9E316-0B5C-4DB8-817D-F92DF00215AE, name="Microsoft reserved partition"
size=400G, type=EBD0A0A2-B9E5-4433-87C0-68B6B72699C7, name="Basic data partition"
size=700M, type=DE94BBA4-06D1-4D40-A16A-BFD50179D6AC
EOF
    truncate -s 100M ${disk}1; mkfs.vfat ${disk}1 >/dev/null
    truncate -s 16M ${disk}2
    truncate -s 400G ${disk}3; mkntfs -q -F -f -s 512 -p 0 -H 255 -S 63 -L Windows ${disk}3 >/dev/null 2>&1
    truncate -s 700M ${disk}4; mkntfs -q -F -f -s 512 -p 0 -H 255 -S 63 ${disk}4 >/dev/null 2>&1

    mv /usr/sbin/blockdev /usr/sbin/blockdev.real
    cat > /usr/sbin/blockdev <<'EOF'
#!/bin/sh
case $1 in --getsize64) stat -Lc %s "$2" ;; --getss | --getpbsz) echo 512 ;; *) exit 0 ;; esac
EOF
    mv /usr/bin/lsblk /usr/bin/lsblk.real
    cat > /usr/bin/lsblk <<'EOF'
#!/usr/bin/python3
import json, sys
a = ' '.join(sys.argv[1:])
G = 1024 ** 3
part = lambda n, fs, size, label, kind: {"name": f"/dev/vdz{n}", "type": "part", "fstype": fs, "size": size, "rm": False,
    "ro": False, "pkname": "/dev/vdz", "partlabel": label, "label": None, "parttype": kind}
if '--json' in a:
    print(json.dumps({"blockdevices": [{"type": "disk", "name": "/dev/vdz"}]}))
elif '-J' in a:
    print(json.dumps({"blockdevices": [{"name": "/dev/vdz", "type": "disk", "fstype": None, "size": 500 * G, "rm": False,
        "ro": False, "children": [part(1, "vfat", G // 10, "EFI", "c12a7328-f81f-11d2-ba4b-00a0c93ec93b"),
                                  part(3, "ntfs", 400 * G, "Basic data partition", "ebd0a0a2-b9e5-4433-87c0-68b6b72699c7"),
                                  part(4, "ntfs", 700 * 1024 ** 2, "", "de94bba4-06d1-4d40-a16a-bfd50179d6ac")]}]}))
elif 'model' in a:
    print("Samsung SSD 990 PRO 500GB")
elif 'tran' in a:
    print("nvme")
EOF
    if [ -n "${WILDOS_CHECK_EMPTY:-}" ]; then
        sed -i 's/"children": \[part/"children": [] and [part/' /usr/bin/lsblk
        printf '#!/bin/sh\n' > /usr/bin/os-prober
    else
        printf '#!/bin/sh\necho /dev/vdz3:Windows 11:Windows:chain\n' > /usr/bin/os-prober
    fi
    chmod +x /usr/sbin/blockdev /usr/bin/lsblk /usr/bin/os-prober
fi

# Its storage check asks the computer's own hardware.
sed -i '/^ *- storage$/d; /^ *- ram$/d' /etc/calamares/modules/welcomeq.conf

mkdir -p /run/dbus /run/user/0
export XDG_RUNTIME_DIR=/run/user/0
[ -e /run/dbus/pid ] || dbus-daemon --system --fork
pgrep polkitd >/dev/null || { /usr/lib/polkit-1/polkitd --no-debug >/dev/null 2>&1 & sleep 1; }

plugins=/usr/lib/x86_64-linux-gnu/qt6/plugins/generic
# tools/check-layout.py brings the probe built already.
if [ ! -e $plugins/libwildosprobe.so ]; then
cmake -S "$here" -B /tmp/probe -DCMAKE_BUILD_TYPE=Release >/dev/null
cmake --build /tmp/probe >/tmp/probe.log 2>&1 || { cat /tmp/probe.log; exit 1; }
install -D /tmp/probe/libwildosprobe.so $plugins/libwildosprobe.so
fi

pgrep Xvfb >/dev/null || { Xvfb :7 -screen 0 ${WILDOS_CHECK_SCREEN:-1280x800}x24 >/dev/null 2>&1 & sleep 1; }
export DISPLAY=:7
# Without a window manager the installer does not get the whole screen.
pgrep openbox >/dev/null || { openbox >/dev/null 2>&1 & sleep 1; }
exec python3 "$here/check-pages.py" "$1" "$2"
