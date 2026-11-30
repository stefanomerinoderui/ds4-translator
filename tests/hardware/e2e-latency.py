#!/usr/bin/env python3
"""Measures input latency end to end: from the physical DS4's USB report
reaching the host to the emulated pad's copy of it reaching the host. Unlike
the `ds4-ctl test` "translation" figure, which stops when the daemon's write
to the emulated device returns, this includes the delivery itself (the
FunctionFS write, the gadget and dummy_hcd), so it compares backends and
daemon versions fairly. Needs no change to the daemon.

  sudo modprobe usbmon
  sudo tests/hardware/e2e-latency.py [--seconds 10]

Root is needed to read usbmon (debugfs). Run it with the translator running,
DS4 emulation on a dummy_hcd backend (functionfs or kernel-usb) and a DS4
plugged in over USB. The pad reports continuously, so it need not be touched.

Both ends are usbmon's own kernel timestamps of the interrupt IN completions,
so this script's scheduling does not enter the numbers. Each report is matched
by its counter byte and 16-bit sensor timestamp, which the translator copies
unchanged; reports it drops or merges are counted as "unmatched", not
mismeasured.
"""
import argparse
import collections
import glob
import os
import sys
import time

USBMON_ALL = "/sys/kernel/debug/usb/usbmon/0u"
SONY = "054c"
DS4_PIDS = ("05c4", "09cc")
# In a USB input report (id 0x01), byte 7 holds the counter and bytes 10..11
# the sensor timestamp.
REPORT_ID = 0x01
KEY_START, KEY_END = 7, 12
PENDING_MAX = 1024
TIMESTAMP_WRAP = 1 << 32


def read_text(path):
    with open(path) as f:
        return f.read().strip()


def ds4_usb_devices():
    """(physical, emulated) DS4s as (bus, devnum), from sysfs."""
    physical = emulated = None
    for dev in sorted(glob.glob("/sys/bus/usb/devices/*")):
        try:
            if read_text(dev + "/idVendor") != SONY or read_text(dev + "/idProduct") not in DS4_PIDS:
                continue
            addr = (int(read_text(dev + "/busnum")), int(read_text(dev + "/devnum")))
        except OSError:
            continue
        if "dummy_hcd" in os.path.realpath(dev):
            emulated = emulated or addr
        else:
            physical = physical or addr
    return physical, emulated


def parse_in_completion(line):
    """(timestamp µs, (bus, dev), data bytes) of an interrupt IN completion
    line in usbmon's text format, or None for any other line."""
    fields = line.split()
    if len(fields) < 8 or fields[2] != "C" or not fields[3].startswith("Ii:"):
        return None
    try:
        _, bus, dev, _ = fields[3].split(":")
        data = bytes.fromhex("".join(fields[fields.index("=") + 1:]))
    except ValueError:
        return None
    return int(fields[1]), (int(bus), int(dev)), data


def report_key(data):
    if len(data) < KEY_END or data[0] != REPORT_ID:
        return None
    return data[KEY_START:KEY_END]


def percentile(sorted_values, fraction):
    return sorted_values[min(len(sorted_values) - 1, int(fraction * len(sorted_values)))]


def measure(physical, emulated, seconds):
    pending = collections.OrderedDict()
    latencies_us = []
    unmatched = 0
    deadline = time.monotonic() + seconds
    with open(USBMON_ALL) as mon:
        while time.monotonic() < deadline:
            parsed = parse_in_completion(mon.readline())
            if parsed is None:
                continue
            stamp, addr, data = parsed
            key = report_key(data)
            if key is None:
                continue
            if addr == physical:
                pending[key] = stamp
                if len(pending) > PENDING_MAX:
                    pending.popitem(last=False)
            elif addr == emulated:
                if key in pending:
                    latencies_us.append((stamp - pending.pop(key)) % TIMESTAMP_WRAP)
                else:
                    unmatched += 1
    return latencies_us, unmatched


def main():
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("--seconds", type=float, default=10.0)
    args = parser.parse_args()

    if not os.path.exists(USBMON_ALL):
        sys.exit(f"{USBMON_ALL} missing: run `sudo modprobe usbmon` and run this as root")
    physical, emulated = ds4_usb_devices()
    if not physical or not emulated:
        sys.exit(f"need both pads on USB: physical={physical} emulated={emulated} "
                 "(DS4 emulation on functionfs or kernel-usb, controller plugged in)")
    print(f"physical bus {physical[0]} dev {physical[1]}, "
          f"emulated bus {emulated[0]} dev {emulated[1]}, {args.seconds:g} s")

    latencies_us, unmatched = measure(physical, emulated, args.seconds)
    if not latencies_us:
        sys.exit(f"no matched reports ({unmatched} unmatched)")
    latencies_us.sort()
    mean = sum(latencies_us) / len(latencies_us)
    print(f"samples {len(latencies_us)}, unmatched {unmatched}")
    print(f"mean {mean / 1000:.3f} ms, p50 {percentile(latencies_us, 0.5) / 1000:.3f} ms, "
          f"p99 {percentile(latencies_us, 0.99) / 1000:.3f} ms, max {latencies_us[-1] / 1000:.3f} ms")


if __name__ == "__main__":
    main()
