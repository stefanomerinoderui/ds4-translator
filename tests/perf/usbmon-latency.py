#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
"""Delay and jitter between the physical pad and the emulated one, from usbmon.

Capture both USB buses at once (usbmon bus 0), with the physical pad plugged
in by cable and the emulated pad on dummy_hcd, then point this at the capture:

    usbmon-latency.py capture.txt --phys 3:005 --virt 7:002

--phys and --virt are BUS:DEVICE as lsusb prints them. Every interrupt IN
transfer that completes with data counts as one report. One clock stamps both
buses, so for each emulated report, the time since the latest physical report
is the delay the daemon or module added; its spread is the jitter a game
sees. The emulated pad's report interval is printed too.
"""

import argparse
import statistics
import sys

# usbmon's text timestamps are microseconds modulo 4096 s.
WRAP_US = 4096 * 1_000_000


def parse_device(text):
    bus, dev = text.split(":")
    return int(bus), int(dev)


def completions(path, wanted):
    """Yields (device, timestamp_us) for each interrupt IN completion with data."""
    offset, last = 0, None
    with open(path, encoding="ascii", errors="replace") as capture:
        for line in capture:
            fields = line.split()
            if len(fields) < 6 or fields[2] != "C" or not fields[3].startswith("Ii:"):
                continue
            _, bus, dev, _ = fields[3].split(":")
            device = (int(bus), int(dev))
            if (
                device not in wanted
                or not fields[4].startswith("0")
                or fields[5] == "0"
            ):
                continue
            stamp = int(fields[1])
            if last is not None and stamp + offset < last - WRAP_US // 2:
                offset += WRAP_US
            last = stamp + offset
            yield device, last


def percentile(values, fraction):
    ordered = sorted(values)
    return ordered[min(len(ordered) - 1, int(fraction * len(ordered)))]


def summary(name, values):
    if not values:
        return f"{name}: no samples"
    return (
        f"{name}: n={len(values)} mean={statistics.fmean(values):.0f} "
        f"stdev={statistics.pstdev(values):.0f} p50={percentile(values, 0.5)} "
        f"p99={percentile(values, 0.99)} max={max(values)} (us)"
    )


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("capture", help="text from /sys/kernel/debug/usb/usbmon/0u")
    parser.add_argument(
        "--phys", type=parse_device, required=True, help="physical pad, BUS:DEVICE"
    )
    parser.add_argument(
        "--virt", type=parse_device, required=True, help="emulated pad, BUS:DEVICE"
    )
    args = parser.parse_args()

    last_phys = last_virt = None
    delays, intervals, phys_intervals = [], [], []
    for device, stamp in completions(args.capture, {args.phys, args.virt}):
        if device == args.phys:
            if last_phys is not None:
                phys_intervals.append(stamp - last_phys)
            last_phys = stamp
            continue
        if last_virt is not None:
            intervals.append(stamp - last_virt)
        last_virt = stamp
        if last_phys is not None:
            delays.append(stamp - last_phys)

    if not delays:
        sys.exit("no emulated report followed a physical one: check --phys and --virt")
    print(summary("physical interval", phys_intervals))
    print(summary("emulated interval", intervals))
    print(summary("delay physical to emulated", delays))


if __name__ == "__main__":
    main()
