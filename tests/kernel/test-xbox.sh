#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-2.0-only
#
# The Xbox pads on the "kernel-usb" backend: the module translates the
# followed pad into a wired Xbox 360 pad's reports, or an Xbox One S or Series
# X|S pad's (GIP), and presents it as a vendor-class USB gadget on dummy_hcd
# (ds4t-gadget.ko), run as root inside the VM (run-vm.sh). The real xpad
# driver binds it as it would a pad plugged in, so what xpad exposes on evdev,
# and the rumble it sends back, are the oracle. Then the ways it can go away
# while in use, and the daemon driving it.
#
#   test-xbox.sh <hid-ds4-translator.ko> <fake-pad> <virtual-check> <ds4-translator> <ds4-ctl>

set -u
KO=${1:?module path}
FAKE=${2:?fake-pad path}
VCHECK=${3:?virtual-check path}
DAEMON=${4:?ds4-translator path}
DS4CTL=${5:?ds4-ctl path}
GADGET_KO="$(dirname "$KO")/ds4t-gadget.ko"
MAC_PAD=AA:BB:CC:00:00:41
MAC_VIRT=74:e7:d6:3a:47:e8	# the daemon's default emulated MAC
XBOX_NAME="Microsoft X-Box 360 pad"	# xpad's name for 045e:028e
XBOX_TYPE=3	# DS4T_VIRTUAL_XBOX360

# shellcheck source=lib.sh
. "$(dirname "$0")/lib.sh"

# What xpad makes of fake-pad's --fixed 1 state (x 0x10, y 0x20, rx 0x30, ry
# 0x40, z 0x50, rz 0x60, d-pad right, Cross): each stick byte becomes
# (v - 128) * 257, Y negated on the wire to be up-positive and then
# bit-inverted by xpad (~), so y 0x20 is ~24672.
FIXED_STATE='x=-28672 y=-24577 rx=-20480 ry=-16385 z=80 rz=96 hat_x=1 hat_y=0 south=1'
# virtual-check --inject's report: x 0x77, y 0x88, rx 0x99, ry 0xaa, z 0xbb,
# rz 0xcc, Cross, d-pad released.
INJECTED_STATE='x=-2304 y=2063 rx=6450 ry=10835 z=187 rz=204 hat_x=0 hat_y=0 south=1'
# Centred sticks: 0 on the wire, which xpad's ~ turns into -1 on Y.
NEUTRAL_STATE='x=0 y=-1 rx=0 ry=-1 z=0 rz=0 hat_x=0 hat_y=0 south=0'
# The GIP pads' sticks are the 360's; their triggers are 0-1023 (v * 1023 / 255).
GIP_FIXED_STATE='x=-28672 y=-24577 rx=-20480 ry=-16385 z=320 rz=385 hat_x=1 hat_y=0 south=1'
GIP_INJECTED_STATE='x=-2304 y=2063 rx=6450 ry=10835 z=750 rz=818 hat_x=0 hat_y=0 south=1'

start_virtual() { # <args>
    rm -f /tmp/virtual.log
    "$VCHECK" "$@" >/tmp/virtual.log 2>&1 &
    attach_pid=$!
}

# Waits up to ~10 s for $1 to appear in the virtual-check output.
wait_virtual() {
    local _
    for _ in $(seq 100); do
        grep -q "$1" /tmp/virtual.log && return 0
        sleep 0.1
    done
    return 1
}

stop_virtual() {
    kill "$attach_pid" 2>/dev/null
    wait "$attach_pid" 2>/dev/null
    attach_pid=
}

# The host-side USB device of the gadget, or nothing.
xbox_usb_dev() {
    local d
    for d in /sys/bus/usb/devices/*; do
        [ "$(cat "$d/idVendor" 2>/dev/null)" = 045e ] && { echo "$d"; return 0; }
    done
    return 1
}

usb_attr_is() { # <attribute> <value>
    local d
    d=$(xbox_usb_dev) || return 1
    [ "$(cat "$d/$1")" = "$2" ]
}

# Whether xpad holds the gadget's only interface.
xpad_bound() {
    local d _
    for _ in $(seq 100); do
        d=$(xbox_usb_dev) &&
            [ "$(basename "$(readlink "$d/$(basename "$d"):1.0/driver" 2>/dev/null)")" = xpad ] &&
            return 0
        sleep 0.1
    done
    return 1
}

wait_usb_gone() {
    local _
    for _ in $(seq 100); do
        xbox_usb_dev >/dev/null || return 0
        sleep 0.1
    done
    return 1
}

# Waits up to ~5 s for the fake pad $1 to log a line matching $2.
wait_pad_log() { # <mac> <regex>
    local _
    for _ in $(seq 50); do
        grep -Eq "$2" "/tmp/fake-pad.$1.log" && return 0
        sleep 0.1
    done
    return 1
}

cleanup_xbox() {
    stop_virtual
    [ -n "${daemon_pid:-}" ] && kill -KILL "$daemon_pid" 2>/dev/null
    stop_pads
}
trap 'cleanup_xbox; cleanup' EXIT

dmesg_mark=$(dmesg | wc -l)
mount | grep -q configfs || mount -t configfs none /sys/kernel/config
modprobe uhid || { echo "uhid unavailable"; exit 1; }
modprobe hid_playstation || { echo "hid_playstation unavailable"; exit 1; }
if ! modprobe dummy_hcd || ! modprobe libcomposite; then
    echo "# dummy_hcd or libcomposite unavailable: Xbox checks skipped"
    exit 0
fi
if ! modprobe xpad; then
    echo "# xpad unavailable: Xbox checks skipped"
    exit 0
fi
[ -f "$GADGET_KO" ] || { echo "no $GADGET_KO (kernel without gadget support?)"; exit 1; }
unload_modules
insmod "$KO" || { echo "insmod failed"; exit 1; }
insmod "$GADGET_KO" || { echo "insmod ds4t-gadget failed"; exit 1; }

echo "# Xbox 360 gadget follows a Bluetooth pad"
start_pad bt "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
start_virtual --usb --type "$XBOX_TYPE" --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --rumble --hold 10
check "virtual controller created" wait_virtual '^created following=0005'
check "xpad's gamepad shows up on evdev" wait_virtual '^evdev found'
check "the host sees a USB device 045e:028e" usb_attr_is idProduct 028e
check "with a wired 360 pad's version" usb_attr_is bcdDevice 0114
check "vendor class at the device level" usb_attr_is bDeviceClass ff
check "Microsoft's strings" usb_attr_is manufacturer "$(printf '\xc2\xa9Microsoft Corporation')"
check "the product string of a real pad" usb_attr_is product Controller
check "and its MAC as serial" usb_attr_is serial "$MAC_VIRT"
check "xpad binds its interface" xpad_bound
check "translated input reaches the gamepad as xpad reads it" \
    wait_virtual "^state $FIXED_STATE\$"
check "rumble requested through evdev" wait_virtual '^rumble sent'
check "rumble reaches the pad as a Bluetooth report with a valid CRC" \
    wait_pad_log "$MAC_PAD" 'output rnum=11 len=78 crc=ok motor_right=0 motor_left=255'
# xpad sends its player LED packet at probe, before the rumble: had the module
# read it as a colour, the rumble report would carry it. (Earlier output lines
# are hid-playstation's own, from before the module claimed the fake pad.)
check "xpad's LED packet does not touch the pad's light bar" \
    bash -c "! grep 'motor_left=255' /tmp/fake-pad.$MAC_PAD.log | grep -vq 'rgb=0,0,255'"
stop_virtual
check "closing control unplugs the gadget" wait_usb_gone
check "and the pad goes back to the regular driver" wait_driver "$MAC_PAD" "$FALLBACK"
stop_pads

echo "# Xbox 360 gadget follows a USB pad"
start_pad usb "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
start_virtual --usb --type "$XBOX_TYPE" --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --rumble --hold 3
check "translated input reaches the gamepad" wait_virtual "^state $FIXED_STATE\$"
check "rumble reaches the pad as a USB report" wait_pad_log "$MAC_PAD" '^output rnum=05 len=32'
stop_virtual
stop_pads

echo "# Xbox 360 gadget without a pad, input injected"
start_virtual --usb --type "$XBOX_TYPE" --mac "$MAC_VIRT" --inject --hold 1
check "created without a pad" wait_virtual '^created following=-'
check "the injected DS4 report arrives as an Xbox 360 one" wait_virtual "^state $INJECTED_STATE\$"
stop_virtual
check "and is unplugged after" wait_usb_gone

echo "# Xbox 360 is refused as a bare HID device"
check "without --usb the module answers EINVAL" \
    bash -c "'$VCHECK' --type $XBOX_TYPE --mac '$MAC_VIRT' --hold 0 | grep -q '^create failed: Invalid argument'"

# One GIP pad: identity, input, Guide as packets of their own, the touchpad
# click as View or Share, rumble. xpad sends GIP rumble as magnitude / 512
# (0-127), which the module doubles: full strength arrives as 254.
gip_checks() { # <type> <label> <xpad name> <idProduct> <bcdDevice> <keys with the click>
    local type=$1 label=$2 name=$3 product=$4 bcd=$5 keys=$6
    echo "# $label gadget follows a Bluetooth pad"
    start_pad bt "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
    start_virtual --usb --type "$type" --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --rumble --hold 10
    check "$label: virtual controller created" wait_virtual '^created following=0005'
    check "$label: xpad's gamepad shows up on evdev as \"$name\"" wait_virtual '^evdev found'
    check "$label: the host sees a USB device 045e:$product" usb_attr_is idProduct "$product"
    check "$label: with the real pad's version" usb_attr_is bcdDevice "$bcd"
    check "$label: vendor class only at the interface" usb_attr_is bDeviceClass 00
    check "$label: Microsoft's strings" usb_attr_is manufacturer Microsoft
    check "$label: xpad binds its interface" xpad_bound
    check "$label: translated input reaches the gamepad as xpad reads it" \
        wait_virtual "^state $GIP_FIXED_STATE\$"
    check "$label: rumble requested through evdev" wait_virtual '^rumble sent'
    check "$label: rumble reaches the pad" \
        wait_pad_log "$MAC_PAD" 'output rnum=11 len=78 crc=ok motor_right=0 motor_left=254'
    check "$label: xpad's init and LED packets do not touch the light bar" \
        bash -c "! grep 'motor_left=254' /tmp/fake-pad.$MAC_PAD.log | grep -vq 'rgb=0,0,255'"
    stop_virtual
    check "$label: closing control unplugs the gadget" wait_usb_gone
    stop_pads

    echo "# $label gadget without a pad: injected input, Guide and the touchpad click"
    start_virtual --usb --type "$type" --mac "$MAC_VIRT" --inject --touchpad-click --guide 5 --hold 1
    check "$label: the injected DS4 report arrives as a GIP one" \
        wait_virtual "^state $GIP_INJECTED_STATE\$"
    check "$label: the touchpad click is $keys" wait_virtual "^keys $keys\$"
    check "$label: five quick PS presses arrive as five Guide presses and releases" \
        wait_virtual '^guide presses=5 releases=5$'
    grep '^guide' /tmp/virtual.log | sed "s/^/# $label: /"
    stop_virtual
    check "$label: and is unplugged after" wait_usb_gone

    check "$label: without --usb the module answers EINVAL" \
        bash -c "'$VCHECK' --type $type --mac '$MAC_VIRT' --hold 0 | grep -q '^create failed: Invalid argument'"
}

gip_checks 4 "Xbox One S" "Microsoft X-Box One S pad" 02ea 0408 'select=1 mode=0 record=0'
gip_checks 5 "Xbox Series X|S" "Microsoft Xbox Series S|X Controller" 0b12 0508 'select=0 mode=0 record=1'

echo "# the followed pad unplugged mid-stream"
start_pad bt "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
start_virtual --usb --type "$XBOX_TYPE" --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --hold 4
check "follows the pad" wait_virtual "^state $FIXED_STATE\$"
stop_pads
check "everything is released when the pad goes away" wait_virtual "^final $NEUTRAL_STATE\$"
stop_virtual
check "the gadget is unplugged after" wait_usb_gone

echo "# the owner killed while a game reads and rumbles"
start_pad bt "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
start_virtual --usb --type "$XBOX_TYPE" --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --hold 30
wait_virtual '^evdev found'
readers=()
for node in /dev/input/event*; do
    grep -q "$XBOX_NAME" "/sys/class/input/$(basename "$node")/device/name" 2>/dev/null || continue
    for _ in 1 2 3 4; do
        cat "$node" >/dev/null 2>&1 &
        readers+=($!)
    done
done
( for _ in $(seq 100); do
      "$VCHECK" --observe --name "$XBOX_NAME" --hold 0 >/dev/null 2>&1 || exit 0
  done ) &
writer=$!
sleep 1
kill -KILL "$attach_pid"
wait "$attach_pid" 2>/dev/null
attach_pid=
check "a killed owner unplugs the gadget" wait_usb_gone
kill "${readers[@]}" "$writer" 2>/dev/null
wait "${readers[@]}" "$writer" 2>/dev/null
check "and returns the pad" wait_driver "$MAC_PAD" "$FALLBACK"
stop_pads

# Every other one is killed a moment after creation, mostly while xpad is
# still probing it; the rest run until their gamepad shows up.
echo "# create and destroy, 50 times, half of them mid-enumeration"
start_pad bt "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
failed=0
for i in $(seq 50); do
    if [ $((i % 2)) = 0 ]; then
        { timeout -s KILL "0.$((RANDOM % 5 + 1))" "$VCHECK" --usb --type "$XBOX_TYPE" \
            --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --hold 0 >/dev/null 2>&1; } 2>/dev/null
        continue
    fi
    "$VCHECK" --usb --type "$XBOX_TYPE" --mac "$MAC_VIRT" --pad-mac "$MAC_PAD" --hold 0 >/tmp/loop.log 2>&1
    grep -q '^evdev found' /tmp/loop.log || failed=$((failed + 1))
done
check "every full run got its gamepad ($failed did not)" test "$failed" -eq 0
check "and none is left behind" wait_usb_gone
stop_pads

echo "# the real daemon with set-backend xbox kernel-usb"
export DS4_RUNTIME_DIR=/tmp/ds4d DS4_STATE_DIR=/tmp/ds4d/state DS4_CONFIG_PATH=/tmp/ds4d/ds4-translator.conf
mkdir -p "$DS4_RUNTIME_DIR"
printf 'hide_method=driver\nbackend_xbox=kernel-usb\n' >"$DS4_CONFIG_PATH"
# Reads the daemon's pad (by xpad's name) until it shows the pad's state, for 3 s.
daemon_pad_shows() { # <state> [xpad name]
    "$VCHECK" --observe --name "${2:-$XBOX_NAME}" --hold 3 2>&1 | grep -q "^state $1\$"
}
# Waits up to ~10 s for the daemon log to hold $2 at least $1 times.
wait_daemon_log() { # <count> <text>
    local _
    for _ in $(seq 100); do
        [ "$(grep -c "$2" /tmp/daemon.log)" -ge "$1" ] && return 0
        sleep 0.1
    done
    return 1
}
start_pad bt "$MAC_PAD" --fixed 1 --stream 1 || nok "fake pad did not become ready"
"$DAEMON" -t xbox360 >/tmp/daemon.log 2>&1 &
daemon_pid=$!
check "the daemon asked the module for the Xbox 360 pad" \
    wait_daemon_log 1 'Xbox 360 Controller created by the kernel module'
check "xpad binds the module's gadget" xpad_bound
check "the daemon's pad shows the physical pad's state" daemon_pad_shows "$FIXED_STATE"
check "the daemon did not fall back" bash -c "! grep -q 'Falling back' /tmp/daemon.log"
# A game's rumble on the daemon's pad: the module sends it to the physical pad.
rumble_mark=$(wc -l <"/tmp/fake-pad.$MAC_PAD.log")
daemon_rumble_reaches_pad() { # [xpad name] [motor_left]
    "$VCHECK" --observe --name "${1:-$XBOX_NAME}" --rumble --hold 2 >/dev/null 2>&1
    tail -n "+$((rumble_mark + 1))" "/tmp/fake-pad.$MAC_PAD.log" | grep -q "motor_left=${2:-255}"
}
check "a game's rumble on the daemon's pad reaches the physical pad" daemon_rumble_reaches_pad
check "status names the backend" bash -c "'$DS4CTL' status | grep -q '^Xbox Backend: kernel-usb'"

"$DS4CTL" set-backend xbox functionfs >/tmp/ctl.log 2>&1
check "switching to functionfs takes the kernel pad down and brings one up" \
    wait_daemon_log 1 'created via FunctionFS'
check "the functionfs pad shows the physical pad's state" daemon_pad_shows "$FIXED_STATE"
"$DS4CTL" set-backend xbox kernel-usb >/tmp/ctl.log 2>&1
check "and back to kernel-usb" wait_daemon_log 2 'Xbox 360 Controller created by the kernel module'
check "the kernel pad shows the physical pad's state again" daemon_pad_shows "$FIXED_STATE"
"$DS4CTL" set-type xboxseries >/tmp/ctl.log 2>&1
check "set-type xboxseries brings up the module's Series X|S pad" \
    wait_daemon_log 1 'Xbox Series X|S Controller created by the kernel module'
check "which shows the physical pad's state" \
    daemon_pad_shows "$GIP_FIXED_STATE" "Microsoft Xbox Series S|X Controller"
rumble_mark=$(wc -l <"/tmp/fake-pad.$MAC_PAD.log")
check "and passes a game's rumble to the physical pad" \
    daemon_rumble_reaches_pad "Microsoft Xbox Series S|X Controller" 254
check "still without a fallback" bash -c "! grep -q 'Falling back' /tmp/daemon.log"
# Taking the functionfs gadget down and setting one up again: nothing to
# report (it used to unbind a gadget FunctionFS had already unbound).
check "switching backends logs no gadget error" \
    bash -c "! grep -E 'Short write|/UDC: ' /tmp/daemon.log"

kill -KILL "$daemon_pid"
wait "$daemon_pid" 2>/dev/null
daemon_pid=
check "a killed daemon takes its gadget with it" wait_usb_gone
check "and returns the physical pad" wait_driver "$MAC_PAD" "$FALLBACK"
stop_pads
unset DS4_RUNTIME_DIR DS4_STATE_DIR DS4_CONFIG_PATH

check "rmmod of both modules works at the end" bash -c 'rmmod ds4t_gadget && rmmod hid_ds4_translator'

echo "# no kernel splats across the whole run"
check_no_splat "$dmesg_mark"

echo
echo "$pass passed, $fail failed"
[ "$fail" -eq 0 ]
