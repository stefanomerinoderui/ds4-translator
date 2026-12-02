# Technical Details, Backends & Development

This document collects the low-level implementation details, backend internals, configuration caveats, and developer testing/linting workflows for `ds4-translator`. For user-oriented setup and usage, see the main [README](../README.md).

For deeper architectural walkthroughs, also see:

- [How It Works](how-it-works.md) — daemon architecture, hide methods (`legacy`, `unbind`, `unlink`, `driver`), MAC squat, and report translation.
- [Kernel Driver Design](kernel-driver.md) & [kernel/README.md](../kernel/README.md) — design and usage of the optional `hid-ds4-translator` / `ds4t-gadget` kernel modules.
- [Debugging Guide](../DEBUGGING.md) — service logs, udev inspection, and `libds4-intercept`.
- [Security Findings](security-findings.md) & [Unimplemented Features](unimplemented-features.md).

---

## Kernel Modules & Prerequisites

- **User-space HID (`uhid`)**: Required for `uhid`-backed virtual devices:
  ```bash
  sudo modprobe uhid
  ```
- **USB Gadget (`functionfs`)**: Needed for the `functionfs` backend (the default for DualShock 4 and for Xbox emulation). Requires `dummy_hcd`, `libcomposite`, `usb_f_fs` (where not built into the kernel), and a mounted `configfs` (`/sys/kernel/config`, mounted by default on most distributions).
- **Xbox Driver (`xpad`)**: Xbox emulation (`xbox360`, `xboxone`, `xboxseries`) requires the kernel's `xpad` module (`CONFIG_JOYSTICK_XPAD`).
- **Automatic loading**: `ds4-translator.service` automatically loads `dummy_hcd`, `libcomposite`, `usb_f_fs`, and (when installed) `hid_ds4_translator` at startup regardless of which backend ends up active.

---

## Architecture & Protocol Internals

- **Official Driver Reference**: Wire protocol mapping is based on `hid-playstation.c` from the Linux kernel and Sony HID documentation (<https://dualshock-tools.github.io/>).
- **Shared Translation Core**: `kernel/ds4t-translate.c` provides the single shared DualShock 4 / DualSense report formatting implementation used by both the daemon and the kernel module.
- **IPC & Poll Loop Architecture**: A single-threaded non-blocking poll loop manages physical input reports, virtual device events (`uhid` / `functionfs` via kernel AIO), and Unix domain socket IPC clients at `/run/ds4-translator.sock` concurrently. This keeps the daemon responsive to `ds4-ctl` and `ds4-translator-ui` commands even when no physical controller is connected.
- **Live Input Stream (`test [all] [rate=<hz>]`)**: The one IPC command whose connection stays open. The daemon adds the socket to its subscriber list and pushes `STATE` (or `NOTE`) lines, `EVENT` lines for LED/rumble changes, and a `TIMING` line once a second. `test` follows the active source only, `test all` sends both the emulated and the physical controller. `rate=<hz>` (1–250, default 30) is how many `STATE` lines per second this subscriber wants, so each client picks the data rate it can use: `ds4-ctl test` stays at 30, `ds4-ctl test --rate 250` is the fastest, and the Qt UI asks for its screen's refresh rate (and follows the window between monitors). The cadence is fixed per subscriber, not tied to new reports, and a subscriber that falls behind skips ahead instead of receiving a burst. A reader whose socket buffer is full misses that line; one that takes only part of a line is dropped. The rate is validated strictly (plain decimal digits, no sign, no leading zero): a bad value gets an `Error: Invalid rate ...` reply instead of `Unknown command`. A daemon that predates the parameter rejects it as an unknown command; the UI then retries without it and streams at that daemon's fixed ~30 Hz. Subscribers are capped at 16, and the physical controller is only read by the daemon while at least one exists (with the kernel backends).
- **Persistent Configuration**: Runtime choices (`type=`, `backend_ds4=`, `backend_dualsense=`, `name_ds4=`, `name_dualsense=`, `hide_method=`, etc.) are persisted atomically to `/etc/ds4-translator.conf` and survive restarts, reboots, and controller reconnections.
- **Grabbing & Hiding**:
  - The daemon supports multiple hide methods (`unbind` by default, `unlink`, `legacy`, and `driver`; see [how-it-works.md](how-it-works.md#2a-hide-methods-ds4-ctl-set-hide-method)).
  - At the udev/evdev/hidraw layer, hiding includes exclusive `EVIOCGRAB` on `/dev/input/event*` nodes and restricting `/dev/hidraw*` permissions (e.g., `000` while open under `legacy`, restored on exit), or unbinding/claiming the physical driver outright (`unbind` / `driver`).
- **`functionfs` Emulated Device Visibility Guard**: `72-ds4-translator-hide.rules` hides the _physical_ controller by matching its real `idVendor`/`idProduct`. Because `functionfs` deliberately uses Sony's real IDs to impersonate hardware, those stanzas include a `DEVPATH!="/devices/platform/dummy_hcd.0/*"` guard so the virtual device is not hidden alongside the physical one (real hardware never appears under `dummy_hcd.0`).
- **Battery, Motion Calibration & Firmware Passthrough**:
  - Forwards the physical controller's real charge level and cable/charging state to the virtual device, translating the status layout to DualSense's format when emulating a DualSense rather than reporting a hardcoded full charge.
  - Reads real IMU calibration (feature `0x02` over USB, `0x05` over Bluetooth converted to USB layout) and real firmware info (feature `0xA3`, also displayed by `ds4-ctl status`) on connect and serves them to games, falling back to canned payloads if a read fails.
  - Forwards lightbar flash durations (`0x05` bytes 9–10 / `0x11` bytes 11–12) from games to the physical controller.
- **Bluetooth Reports & CRC32**: Parses both extended Bluetooth input reports (`0x11`, forwarding the newest 3 of 4 touchpad packets to USB DS4) and basic short `0x01` reports (sticks, buttons, triggers) when the full-report kick fails, computing IEEE 802.3 CRC32 checksums on output reports as required by the Sony Bluetooth HID specification.
- **USB Priority & Live BT → USB Hot-Swap**: When a controller already connected over Bluetooth is plugged in via USB, the daemon switches to the USB connection (lower latency, no battery drain) without dropping the virtual device. Because the kernel's `hid-playstation` driver normally refuses to bind the USB interface while the same MAC is bound over Bluetooth, the daemon briefly unbinds/rebinds as needed to let USB take over; unplugging the USB cable automatically falls back to Bluetooth. The controller's MAC is also learned over USB via feature `0x12` (in addition to Bluetooth `HID_UNIQ`) for `unlink`'s MAC squat.
- **Disconnect Grace Period (`PHYSICAL_DISCONNECT_GRACE`)**: When the physical controller disconnects (Bluetooth drop, brief unplug, etc.), the daemon tears down the physical connection, emits a neutral/centered input report (`emit_neutral_report()`) so no buttons or axes stay stuck held, and keeps the virtual device and its last LED/rumble state alive for 300 seconds (5 minutes). Reconnecting within that window reuses the existing virtual device in place (preventing games/Wine from dropping the pad or assigning a new player slot); once the 5-minute window expires with no reconnect, the virtual device is destroyed.

---

## USB Cable Pairing & Calibration Internals

### Cable Pairing (`ds4-ctl pair`)

Under the `unbind` and `unlink` hide methods, BlueZ's `sixaxis` plugin never sees the physical controller's `hidraw` node and therefore cannot cable-pair it automatically. `src/pairing.cpp` performs the same pairing directly from the daemon (USB only):

1. Reads the pad's Bluetooth MAC via feature report `0x12`.
2. Generates a 16-byte link key, writes the host adapter MAC and link key to the pad via feature report `0x13`, and writes `/var/lib/bluetooth/<adapter>/<pad MAC>/info`.
3. Refuses to overwrite an existing BlueZ entry (remove with `bluetoothctl remove` first) and cleans up the BlueZ file if the USB write fails.
4. Intentionally omits `Services=` from the generated `info` file so `bluetoothd` performs SDP discovery properly instead of failing with `Could not parse HID SDP record`. Because `bluetoothd` reads `/var/lib/bluetooth` at startup, `sudo systemctl restart bluetooth` is required afterwards.

### Stick & Trigger Calibration (`ds4-ctl calibrate`, `ds4-ctl reset-controller`)

`src/calibration.cpp` drives the DualShock 4's vendor feature reports (`0x90`–`0x92` and flash-mirror reports `0x08`, `0x11`, `0xA0`) over USB only (refused over Bluetooth):

- **Flash-mirror safety**: Every calibration run first forces and verifies temporary flash-mirror mode (`0xA0`), so results are discarded on controller reset (`ds4-ctl reset-controller`, report `0xA0 = 04 01 00`) or standby. Only `--permanent` (or the explicit permanent-store confirmation in the UI wizard) switches to permanent mode for the final store step.
- **Targets**: `stick-center`, `stick-range`, and `triggers` (upstream `ds4-tools` marks `triggers` as beta and it is not gated by `0x91`/`0x92` checks).
- **UI Wizard & Circularity Test**: The Qt `Calibrate` tab mirrors this workflow and measures stick edge coverage (`src/stick-coverage.cpp`, `ui/src/circularitytest.cpp`), unlocking the `stick-range` store step after 4 full rotations of both sticks (or 15 seconds).

---

## Virtual Controller Backends (`ds4-ctl set-backend`)

By default, `/dev/uhid` injects a virtual HID device directly into the kernel's HID subsystem without a real USB enumeration handshake. `functionfs` instead creates a genuinely enumerated USB device via `dummy_hcd` (submitting IN/OUT packets with kernel AIO directly on the main loop), which fixes DS4 detection in Wine/Proton titles (such as _Satisfactory_) that ignore `uhid`-emulated DualShock 4 controllers. DualSense emulation has not shown this detection issue on either backend.

DS4, DualSense and the Xbox types each maintain an independent backend setting, defaulting to what is confirmed to work best for each:

```bash
ds4-ctl set-backend ds4 functionfs        # default for ds4
ds4-ctl set-backend ds4 uhid              # not recommended -- known DS4 detection issue in some titles
ds4-ctl set-backend dualsense uhid        # default for dualsense
ds4-ctl set-backend dualsense functionfs  # also works, just not the default
ds4-ctl set-backend ds4 kernel            # kernel module translates (needs set-hide-method driver); like uhid, not detected by some Wine/Proton games as a DS4 -- use functionfs or kernel-usb for those
ds4-ctl set-backend ds4 kernel-usb        # the same, as a USB gadget on dummy_hcd: a real USB pad to games, as with functionfs, with translation in the kernel
ds4-ctl set-backend xbox kernel-usb       # the Xbox pads translated by the kernel module (needs set-hide-method driver); functionfs is the xbox default
```

Changing a backend takes effect immediately if that controller type is currently active (recreating the virtual device); otherwise it is persisted to `/etc/ds4-translator.conf` for the next time `ds4-ctl set-type <type>` selects it.

`functionfs` is verified end-to-end: the kernel's `hid-playstation` driver binds to it, creates `hidraw`, `input`, Motion Sensors, and Touchpad nodes, and Wine/Proton titles that fail to detect a `uhid` DS4 pick it up correctly.

---

## Xbox Emulation Internals

`xbox360`, `xboxone`, and `xboxseries` present vendor-class USB devices bound by the kernel's `xpad` driver (`CONFIG_JOYSTICK_XPAD`) for games that only speak XInput:

| Type         | Emulated Device             | USB VID:PID | Touchpad Click Mapping |
| ------------ | --------------------------- | ----------- | ---------------------- |
| `xbox360`    | Wired Xbox 360 Controller   | `045e:028e` | Back / View            |
| `xboxone`    | Xbox One S Controller       | `045e:02ea` | Back / View            |
| `xboxseries` | Xbox Series X\|S Controller | `045e:0b12` | Share                  |

- **Backend**: Vendor-class USB devices only exist as USB gadgets: on the `functionfs` backend (the default) or on `kernel-usb` (`ds4-ctl set-backend xbox kernel-usb`; needs the kernel module and the `driver` hide method). There is no `uhid` fallback, and `set-name` does not apply to Xbox types. See [Xbox pads in the kernel](kernel-driver.md#xbox-pads-in-the-kernel).
- **Button Mapping**: Cross/Circle/Square/Triangle → A/B/X/Y, Share/Options → Back/Start, PS → Guide.
- **Capabilities**: Gyro, touchpad pointer, lightbar, and battery have no Xbox equivalent on `xpad`; rumble is passed through.

---

## Custom Controller Name Caveats (`ds4-ctl set-name`)

Overriding the product name (`max 63 bytes`, no newlines) persists to `/etc/ds4-translator.conf` as `name_ds4=` / `name_dualsense=` and recreates the virtual device immediately if that type is currently active (causing a brief input interruption).

Two caveats apply:

1. **Vendor ID stays Sony's**: Some games and drivers cross-check the product name against the Sony vendor ID (`054c`), so a custom name may fail or trigger compatibility heuristics in those titles.
2. **Sysfs / `libudev` attributes**: Applications that read the device name from `libudev` sysfs attributes rather than from the HID/evdev device descriptor itself will still see the default Sony string.

---

## The `driver` Hide Method (Experimental Kernel Module)

By default, the daemon takes the physical controller away from `hid-playstation` after it binds (see [how-it-works.md](how-it-works.md)). The optional `hid-ds4-translator` kernel module ([kernel/README.md](../kernel/README.md), design in [docs/kernel-driver.md](kernel-driver.md)) claims the physical pad before any other driver does, so no `hidraw`, `input`, `battery`, or `LED` device is ever created for it, and the daemon reads it through a private character device node. It also forwards feature reports and the physical pad's real IMU calibration to the emulated DualShock 4.

```bash
sudo pacman -S ds4-translator-dkms linux-headers    # Arch: builds the module with DKMS
sudo apt install ds4-translator-dkms                # Debian/Ubuntu (pulls in the kernel headers)
sudo dnf install ds4-translator-dkms                # Fedora (pulls in kernel-devel)
sudo systemctl restart ds4-translator.service       # loads it
ds4-ctl set-hide-method driver
```

It is opt-in and falls back to `unbind` whenever the module is not loaded. While the daemon runs, the module holds the pad; when the daemon stops or crashes, the pad returns to `hid-playstation`. On Secure Boot systems, the module must be signed — see [kernel/README.md#secure-boot](../kernel/README.md#secure-boot).

---

## Known Issues — Technical Notes

- **Steam controller identity mismatch**: Observed on both `uhid` and `functionfs` virtual devices. Steam identifies controllers via a MAC/pairing-info HID feature report read directly from the device (not from udev properties). Because the virtual device reports a fixed placeholder MAC rather than the physical controller's real MAC, Steam treats it as a separate device from the physical controller's saved profile until Steam is restarted or the physical pad is reconnected. Relaying the real MAC through was attempted twice and broke DS4 detection outright (see git history), so this is not pursued further; it is purely cosmetic.
- **Wine/Proton DS4 detection (`uhid` vs `functionfs`)**: Some titles (confirmed: _Satisfactory_) never detect a DS4 emulated via `/dev/uhid`, regardless of configuration or physical-passthrough mode, likely because `uhid` provides no USB enumeration handshake or USB `bcdDevice`. Previously this was worked around by emulating a DualSense (`ds4-ctl set-type dualsense`). Using `functionfs` (`ds4-ctl set-backend ds4 functionfs`, now the default for `ds4`) fixes detection end-to-end.

---

## Building, Testing & Static Analysis

### Build Dependencies

Building from source requires `libusb-1.0`, `libbpf`, `bpftool`, `clang`, `pkg-config`, and standard C/C++ multilib toolchains (for the 32-bit `libudev-sony-spoof32.so` shim). Building the Qt GUI (`make ui`) additionally requires `cmake` and Qt 6 (`qt6-base`, `qt6-declarative`, `qt6-svg`). Use `make install-cli` instead of `make install` on headless systems without Qt 6. The exact package names per distribution are in the packaging recipes: `packaging/arch/PKGBUILD.in`, `packaging/debian/control` and `packaging/rpm/ds4-translator.spec.in` (see [packaging/README.md](../packaging/README.md)).

### Compiler Cache (ccache)

`ccache` is optional. When it is on `PATH`, `make` puts it in front of every single-file compile (the daemon, `ds4-ctl` and their objects) and passes it to CMake as the UI's compiler launcher. A fresh `build/` then reuses earlier compiles instead of starting over: after `make clean`, after `make debug` (which cleans first), and in a new worktree or clone. `make CCACHE=` builds without it. Link steps and the test binaries, which each compile all of their sources in one command, always run in full.

The version string lives in a generated `build/ds4-version.h` rather than a `-D` flag on every object, so a new commit only rebuilds `main.o` and `ctl.o` and every other compile stays a cache hit. Release builds in different worktrees or clones already share cache entries. Debug builds (`-g`) embed the absolute build directory, so for them set `base_dir` to a directory above all of the checkouts (for example `ccache --set-config base_dir=$HOME/Projects`). CI caches the same compiles between runs with `hendrikmuhs/ccache-action`.

### Running the Test Suites

Tests require no root privileges and no physical controller. They use GoogleTest (`libgtest-dev` on Debian/Ubuntu, `gtest` on Arch) plus the regular build dependencies:

```bash
make test                  # unit + component + smoke + completion + integration + security-static + hwtest
make test-unit             # protocol, translation, shared builders, calibration, pairing, coverage, parsers, exhaustive sweeps (tests/unit)
make test-component        # IPC, driver, FunctionFS AIO, udev-spoof, USB transport against stubs (tests/component)
make test-smoke            # built binaries start and reject bad input (tests/smoke)
make test-completion       # bash/fish/zsh tab-completion of ds4-ctl (tests/completion)
make test-integration      # real daemon + ds4-ctl on a scratch dir (tests/integration)
make test-sanitize         # unit + USB transport suites under ASan + UBSan
make test-perf             # per-report hot-path time budgets (tests/perf)
tests/perf/usbmon-latency.py CAPTURE --phys B:D --virt B:D   # delay and jitter of the emulated pad, from a usbmon capture
make test-fuzz             # libFuzzer over text parsers, uevent reader and kernel report translation, needs clang (FUZZ_SECONDS=30)
make test-tsan             # unit + transport suites under ThreadSanitizer
make test-cbmc             # CBMC bounded proofs of kernel/ds4t-translate.c, needs cbmc (CBMC_PROOFS='crc32 ...')
make test-security-static  # hardening flags, systemd unit, udev rules, workflows, shellcheck
make test-hwtest           # hardware-test runner's own tests (Python, tools/hwtest)
make test-unit GTEST_FILTER='*Golden*'   # narrow to matching tests
```

The `Exhaustive*` suites ([`tests/unit/test_translate_exhaustive.cpp`](../tests/unit/test_translate_exhaustive.cpp)) and the `Every*` stick-coverage tests check every possible input of the small translation helpers: all stick and hat values, all 2^24 DS4 button combinations for the Xbox 360 and GIP reports, every battery status byte and every integer stick position. Expectations come from mapping tables written from the wire formats, not from the code under test. Under ASan/TSan the button sweeps cover the 18 meaningful bits in full and the six frame-counter bits through four patterns, to keep those runs short.

`DS4_RUNTIME_DIR`, `DS4_STATE_DIR`, and `DS4_CONFIG_PATH` (see [`src/paths.h`](../src/paths.h)) relocate the daemon's socket, state, and config, allowing integration tests to run alongside a production daemon. The daemon refuses to start while a production daemon is active unless `DS4_TEST_FORCE=1` is set. Every PR and push to main runs CI through [`.github/workflows/tests.yml`](../.github/workflows/tests.yml) (and debug-kernel VM suites run on demand and for releases that changed what they test via [`.github/workflows/kernel-vm.yml`](../.github/workflows/kernel-vm.yml)). A release tag runs the suites again only when they have not already passed on the tagged commit (the VM suites: only when something they exercise changed since the last release); [`tools/ci/release-gate.sh`](../tools/ci/release-gate.sh) decides. Bug fixes should add a test in the `Regression` suite.

### Bounded Proofs (CBMC)

[`tests/cbmc`](../tests/cbmc) holds [CBMC](https://www.cprover.org/cbmc/) proofs of [`kernel/ds4t-translate.c`](../kernel/ds4t-translate.c), the report translation the kernel module runs on bytes from USB, Bluetooth and uhid. Unlike a test or the fuzzer, each proof covers every input up to its stated bounds:

| Proof | Property |
|---|---|
| `crc32` | Reads exactly `len` bytes, for every length up to 78 |
| `parse_input_safe` | No read past `len` (up to 80, above every offset read); touch count fits its slots; a rejected report leaves the output untouched |
| `parse_input_usb_bt_agree` | The same state framed as USB and as Bluetooth parses to the same input |
| `build_virtual_reports` | DS4 and DualSense builders stay in bounds for every input, any touch count included |
| `parse_output_safe` | No read past `len` (up to 128), both pad types; flash bytes only taken when present |
| `merge_output_spec` | Full functional spec of the output merge, including the one-shot LED skip |
| `calibration_layout` | No read past `len`; accepted reports end up in the USB layout, Bluetooth gyro words reordered |
| `build_feature_bounds` | Every report number, both pad types, with or without the pad's calibration: in bounds, size fits |
| `build_pad_output_bounds` | In bounds on both transports, right size, ID and valid flags |

[`tests/cbmc/run.sh`](../tests/cbmc/run.sh) runs each proof twice: once for the properties (bounds, pointer, signed-overflow, shift and division checks plus the proof's asserts, with unwinding assertions so the loop bound is known to be enough), and once to check that every `DS4T_COVER()` goal (a `__CPROVER_cover()` built only for that pass) is reachable, so a proof cannot pass because its assumptions excluded the cases it is meant to check. Where a proof stubs `ds4t_crc32` (`// cbmc-stub:`), the CRC may return any value, so both a matching and a mismatching Bluetooth CRC are explored; `crc32` proves the CRC itself.

To add a proof, create `tests/cbmc/proof_<name>.c` defining `proof_<name>()`, with a `// cbmc-unwind: N` line and any `// cbmc-stub: function` lines. `make test-cbmc` picks it up. The proofs run in CI (the `formal` job, CBMC from Ubuntu's apt) and pass on CBMC 5.11, 5.95 and 6.6.

### Static Analysis and Warnings

Warnings are treated as errors throughout the build and CI:

```bash
make lint                  # all static checks (all, debug, tidy, kernel-lint)
make all debug             # -Wall -Wextra -Werror plus -Wconversion, -Wsign-conversion, -Wmissing-declarations, etc. (see Makefile)
make tidy                  # clang-tidy over src/, any finding fails (.clang-tidy)
make kernel-lint           # kernel module: W=1 -Werror, checkpatch --strict, sparse, Clang analyzer on Clang kernels
make test-security-static  # also runs actionlint, zizmor, and shellcheck at every severity
```

- [`.github/zizmor.yml`](../.github/zizmor.yml) documents the two zizmor rules disabled and why.
- [`.clang-tidy`](../.clang-tidy) is tuned for the CI version of `clang-tidy`, with notes for checks disabled on newer versions (23.x).

### Testing on Real Hardware

Behavior that an unprivileged runner cannot cover (live systemd/udev sandboxing, access control, real USB/Bluetooth transports, rumble) is verified with guided scenarios in [`tools/hwtest/README.md`](../tools/hwtest/README.md). After installing a build:

- `tools/hwtest/run run reload` — reloads systemd/udev, restarts the service, and runs `tests/hardware/verify.sh`.
- `usb-replug` and `bluetooth-cycle` — interactive scenarios prompting when to plug, unplug, or power-cycle the controller.
- **End-to-end USB latency**: `ds4-ctl test` shows the daemon's own translation delay, which stops once the report is handed to the kernel. For the delay a game actually sees — from the physical pad's USB report to the emulated pad's — run `sudo tests/hardware/e2e-latency.py` (after `sudo modprobe usbmon`) with the pad on USB and a `functionfs` or `kernel-usb` backend; it reads `usbmon` kernel timestamps so daemon versions can be compared fairly.

Root steps go through polkit with a single prompt.
