#!/bin/bash
# The start-up manager in the start-up files (wildos-startup).
#
# It has to run before the boot screen and before the disk is unlocked, so
# everything it needs is here: the program, its pictures and words, the
# typeface, and a note of which disks are which on this PC.

check() {
    [[ -x /usr/lib/wildos/startup-manager ]] || return 1
    # The image on a USB stick is built for every PC and starts one system.
    [[ $hostonly ]] || return 1
    return 0
}

depends() {
    echo systemd
    return 0
}

# NVIDIA's own driver (Settings > Graphics driver writes this file) gives no
# framebuffer, and an NVIDIA card's firmware can hand a wide screen a mode of
# another shape (an RTX 3090 gives a 3840x1080 screen 1024x768), so the
# manager would be drawn stretched. Its modules go in here, and the manager
# loads them only when it is about to show, then sets the screen's own mode.
nvidia_own() {
    [[ -e /etc/modprobe.d/60-wildos-nvidia.conf ]]
}

installkernel() {
    # FAT to look for other systems' boot loaders, NTFS for a Windows on a
    # PC without UEFI, and the keyboards the choice is made with.
    hostonly='' instmods vfat nls_cp437 nls_ascii nls_utf8 ntfs3 evdev hid_generic usbhid xhci_pci xhci_hcd ehci_pci
    if nvidia_own; then
        hostonly='' instmods nvidia nvidia-modeset nvidia-drm || true
    fi
}

# The GSP firmware NVIDIA's module asks for is about 100 MB for every card
# family; only this card's family is kept. Turing (device IDs below 0x2200)
# uses the tu10x files, everything newer the ga10x ones.
nvidia_firmware() {
    local mod dev family=ga10x f
    mod=$(find "$initdir/lib/modules/$kernel" "$initdir/usr/lib/modules/$kernel" \
        -name 'nvidia-drm.ko*' -print -quit 2>/dev/null)
    [[ $mod ]] || return 0
    for dev in /sys/bus/pci/devices/*; do
        [[ $(cat "$dev/vendor" 2>/dev/null) == 0x10de ]] || continue
        [[ $(cat "$dev/class" 2>/dev/null) == 0x03* ]] || continue
        (( $(cat "$dev/device") < 0x2200 )) && family=tu10x
        break
    done
    for f in $(modinfo -k "$kernel" -F firmware nvidia 2>/dev/null); do
        [[ $f == *"_$family"* ]] || continue
        for dir in /lib/firmware /usr/lib/firmware; do
            [[ -e $dir/$f ]] && inst_simple "$dir/$f" && break
        done
    done
    for f in $(find "$initdir/lib/firmware/nvidia" "$initdir/usr/lib/firmware/nvidia" \
        -name '*.bin*' ! -name "*_$family*" 2>/dev/null); do
        rm -f "$f"
    done
    echo nvidia-drm > "$initdir/etc/wildos-startup-gpu"
}

install() {
    inst_simple /usr/lib/wildos/startup-manager
    if nvidia_own; then
        inst_multiple modprobe
        nvidia_firmware
        # With the modules here, udev loaded them on every start-up, not
        # just when the manager shows. NVIDIA's driver then took the screen
        # from under the boot animation, so the disk password was asked on
        # Plymouth's plain text screen (#164). Deny-listed, udev leaves them
        # alone; the manager's own modprobe by name still loads them.
        mkdir -p "$initdir/etc/modprobe.d"
        printf '%s\n' 'blacklist nvidia' 'blacklist nvidia_modeset' 'blacklist nvidia_drm' \
            > "$initdir/etc/modprobe.d/wildos-startup-nvidia.conf"
    fi
    inst_multiple -o cryptsetup
    local f
    for f in /usr/share/wildos-startup/*.png /usr/share/wildos-startup/i18n/*.tsv \
        /usr/share/fonts/truetype/albert-sans/*.ttf; do
        [[ -e $f ]] && inst_simple "$f"
    done
    # Plymouth brings a font configuration with it; without Plymouth the
    # typeface still has to be found.
    if [[ ! -e $initdir/etc/fonts/fonts.conf ]]; then
        mkdir -p "$initdir/etc/fonts"
        printf '%s\n' '<?xml version="1.0"?>' '<fontconfig><dir>/usr/share/fonts</dir></fontconfig>' \
            > "$initdir/etc/fonts/fonts.conf"
    fi

    local boot_uuid boot_rel esp_uuid luks_uuid root_uuid root_opts lang
    boot_uuid=$(findmnt -no UUID -T /boot 2>/dev/null)
    boot_rel=$(grub-mkrelpath /boot 2>/dev/null | sed 's,/*$,,')
    esp_uuid=$(findmnt -no UUID /boot/efi 2>/dev/null)
    luks_uuid=$(awk '!/^#/ && $2 ~ /^UUID=/ {sub("UUID=", "", $2); print $2; exit}' /etc/crypttab 2>/dev/null)
    root_uuid=$(findmnt -no UUID / 2>/dev/null)
    root_opts=$(findmnt -no OPTIONS / 2>/dev/null | tr ',' '\n' | grep -m1 '^subvol=')
    lang=$(sed -n 's/^LANG=\([^.]*\).*/\1/p' /etc/default/locale 2>/dev/null | head -n 1)
    printf '%s\n' "boot_uuid=$boot_uuid" "boot_rel=$boot_rel" "esp_uuid=$esp_uuid" \
        "luks_uuid=$luks_uuid" "root_uuid=$root_uuid" "root_opts=$root_opts" "lang=$lang" \
        > "$initdir/etc/wildos-startup.conf"

    inst_simple "$moddir/wildos-startup-manager.service" \
        "$systemdsystemunitdir/wildos-startup-manager.service"
    $SYSTEMCTL -q --root "$initdir" add-wants sysinit.target wildos-startup-manager.service
}
