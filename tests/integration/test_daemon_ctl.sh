#!/usr/bin/env bash
# Integration test: run the real daemon unprivileged against a scratch
# directory (DS4_RUNTIME_DIR / DS4_STATE_DIR / DS4_CONFIG_PATH) with emulation
# off, and drive it with the real ds4-ctl. No controller, no root.
set -u
# shellcheck disable=SC2034 # BUILD_DIR is read by tests/lib/daemon.sh
BUILD_DIR="${1:-build}"
HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
# shellcheck source=../lib/assert.sh
. "$HERE/../lib/assert.sh"
# shellcheck source=../lib/daemon.sh
. "$HERE/../lib/daemon.sh"

guard_no_production_daemon
setup_scratch
start_daemon -t none
pass "daemon created its control socket in the scratch dir"

check "status reports emulation off" "Virtual Emulation: None" "$CTL" status
check "set-hide-method persists" "Hide method set to unlink" "$CTL" set-hide-method unlink
check "status reflects hide method" "Hide Method: unlink" "$CTL" status
if grep -q '^hide_method=unlink$' "$DS4_CONFIG_PATH"; then
    pass "config file written to override path"
else
    fail "config file written to override path"
fi

check "set-hide-method accepts driver" "Hide method set to driver" "$CTL" set-hide-method driver
check "status reflects the driver method" "Hide Method: driver" "$CTL" status
check "daemon rejects an unknown hide method" "Unknown command" raw "set-hide-method bogus"

check "set-name stores a custom name" "Test Pad" "$CTL" set-name ds4 "Test Pad"
check "status reflects the name" "DS4 Name: Test Pad" "$CTL" status
check "set-name --reset restores the default" "Sony Computer Entertainment Wireless Controller" "$CTL" set-name ds4 --reset
check "set-backend accepted" "OK" "$CTL" set-backend dualsense functionfs
check "set-backend xbox kernel-usb accepted" "OK: Xbox backend set to kernel-usb" "$CTL" set-backend xbox kernel-usb
check "status reflects the Xbox backend" "Xbox Backend: kernel-usb" "$CTL" status
check "daemon rejects an Xbox backend it cannot present" "Unknown command" raw "set-backend xbox uhid"
check "set-mac-squat accepted" "MAC squat" "$CTL" set-mac-squat on

# Daemon-side validation must hold even if a client skips its own checks.
check "daemon rejects an unknown command" "Unknown" raw "bogus-command"
check "daemon rejects an invalid type" "Unknown command" raw "set-type nope"

if daemon_alive; then pass "daemon alive after bad input"; else fail "daemon alive after bad input"; fi

# Live stream: each subscriber gets STATE/NOTE lines at the rate it asked for.
# With emulation off and no controller the daemon sends one NOTE PHYSICAL line
# per tick, which is what is counted here.
# within <description> <count> <min> <max>
within() {
    if [ "$2" -ge "$3" ] && [ "$2" -le "$4" ]; then
        pass "$1 ($2 lines)"
    else
        fail "$1 (got $2 lines, wanted $3..$4)"
    fi
}
within "live stream without a rate keeps the 30 Hz default" \
    "$(stream_lines "NOTE PHYSICAL" 2 "test all")" 45 75
within "live stream honours rate=10" \
    "$(stream_lines "NOTE PHYSICAL" 2 "test all rate=10")" 14 26
within "live stream honours rate=100" \
    "$(stream_lines "NOTE PHYSICAL" 2 "test all rate=100")" 150 250
within "live stream honours rate=250" \
    "$(stream_lines "NOTE PHYSICAL" 2 "test all rate=250")" 380 600
within "plain test takes a rate too" \
    "$(stream_lines "NOTE PHYSICAL" 2 "test rate=50")" 75 125
for bad in "test rate=0" "test all rate=251" "test rate=05" "test all rate=" "test rate=99999999999999999999"; do
    check "daemon refuses '$bad'" "Error: Invalid rate" raw "$bad"
done
check "ds4-ctl test --rate validates the rate before connecting" "Invalid rate" "$CTL" test --rate 0
check "ds4-ctl test refuses unknown arguments" "usage: ds4-ctl test" "$CTL" test --bogus
if daemon_alive; then pass "daemon alive after the live-stream checks"; else fail "daemon alive after the live-stream checks"; fi

# Garbage and oversized input must not take the daemon down.
raw "$(head -c 100000 /dev/zero | tr '\0' 'A')" >/dev/null 2>&1
raw "$(head -c 100000 /dev/urandom | base64 -w0)" >/dev/null 2>&1
if daemon_alive; then
    pass "daemon alive after oversized/garbage input"
else
    fail "daemon alive after oversized/garbage input"
fi
check "daemon still answers after garbage" "Virtual Emulation" "$CTL" status

# Clean shutdown on SIGTERM removes the socket.
kill -TERM "$DAEMON_PID"; wait "$DAEMON_PID" 2>/dev/null; DAEMON_PID=""
if [ ! -e "$SOCK" ]; then pass "socket removed on shutdown"; else fail "socket removed on shutdown"; fi

finish integration
