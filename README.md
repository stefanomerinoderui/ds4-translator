# DualShock 4 to Virtual PlayStation Controller Translator

A daemon for Linux that maps a physical DualShock 4 controller (connected via Bluetooth or USB) to a virtual DualShock 4, DualSense, Xbox 360, Xbox One S or Xbox Series X|S controller (connected via virtual USB). It automatically hides the physical controller inputs to prevent double inputs in games, while supporting full LED and rumble passthrough.

It includes an IPC runtime control program (`ds4-ctl`) that allows users to change configuration (such as the virtual controller emulation type or its reported name) at runtime without restarting the daemon.

## Features

- **Virtual Controller Emulation**: Uses `/dev/uhid` to expose a virtual USB DualShock 4 or DualSense controller to games, Steam, and Wine/Proton.
- **Persistent Configuration**: Emulation settings are saved to `/etc/ds4-translator.conf` at runtime. The setting persists across service restarts, system reboots, and controller reconnections.
- **Runtime Configuration (IPC)**:
  - Uses a Unix domain socket at `/run/ds4-translator.sock` (accessible by user-level programs) to communicate.
  - Includes a `ds4-ctl` utility to query status, set emulation types, and override the reported controller name on the fly.
- **Physical Controller Hiding**:
  - Exclusively grabs `/dev/input/event*` nodes using `EVIOCGRAB`.
  - Sets `/dev/hidraw*` permissions of the physical controller to `000` while open, restoring them on exit.
- **Xbox Emulation**: `ds4-ctl set-type xbox360` presents a wired Xbox 360 pad (`045e:028e`), `xboxone` an Xbox One S pad (`045e:02ea`) and `xboxseries` an Xbox Series X|S pad (`045e:0b12`), all bound by the kernel's `xpad` driver, for games that only speak XInput. The Series pad's Share button is driven by the DS4 touchpad click (on the other two the touchpad click acts as Back/View). These are vendor-class USB devices, so they only exist on the `functionfs` backend (no `uhid` fallback, no `set-backend`/`set-name` for them). Buttons are mapped Cross/Circle/Square/Triangle → A/B/X/Y, Share/Options → Back/Start, PS → Guide; gyro, touchpad, lightbar and battery have no equivalent, rumble is passed through. Needs the `xpad` module (`CONFIG_JOYSTICK_XPAD`) in addition to the `functionfs` modules.
- **Rumble & LED Passthrough**: Translates force-feedback rumble and lightbar colors from games back to the physical DualShock 4 controller.
- **Battery Status Passthrough**: Forwards the physical controller's real charge level and cable/charging state to the virtual device (translated to DualSense's status format when emulating one), instead of always reporting fully charged.
- **Bluetooth Support**: Parses both minimal USB and extended Bluetooth input reports from the physical DualShock 4, computing output report CRC32 checksums as required by the Sony Bluetooth HID specification.
- **USB Priority / Live Hot-Swap**: If a controller already connected over Bluetooth is then plugged in via USB, the daemon automatically switches to the USB connection (lower latency, no battery drain) without dropping the virtual device. The kernel's `hid-playstation` driver normally refuses to bind the USB side while the same controller is already bound over Bluetooth, so the daemon briefly unbinds/rebinds the driver to let USB take over. Unplugging the USB cable automatically hands the controller back to Bluetooth.
- **Systemd Integration**: Includes a systemd service file to run the translator as a root-level service.

## Prerequisites

Ensure that the User-space HID (`uhid`) kernel module is loaded:

```bash
sudo modprobe uhid
```

The default `uhid` backend needs nothing else. The `functionfs` backend
(see [Backend Selection](#backend-selection) below — it's the default for
DS4 emulation) additionally needs `dummy_hcd` and `libcomposite` plus a
mounted `configfs` (`/sys/kernel/config`, mounted by default on most
distros) — `ds4-translator.service` already loads these (plus `usb_f_fs`,
on kernels where it isn't built in) at startup regardless of which backend
ends up active.

## Installation

### Option 1: Download a release

Grabs the latest prebuilt release tarball (no compiler needed) and installs it:

```bash
curl -s https://api.github.com/repos/Billones142/ds4-translator/releases/latest \
  | grep browser_download_url | cut -d '"' -f4 | xargs curl -LO
tar xzf ds4-translator-*.tar.gz
cd ds4-translator-*/
sudo make install
```

### Option 2: Clone and build from source

```bash
git clone https://github.com/Billones142/ds4-translator.git
cd ds4-translator
make
sudo make install
```

### Option 3: Arch Linux package

Arch users can install from a pacman repository that is updated with every release, see [packaging/arch/README.md](packaging/arch/README.md). To build the packages yourself instead, this builds them from the current checkout (run as a regular user — `makepkg` refuses root; missing build dependencies are reported, not installed):

```bash
make arch-pkg
sudo pacman -U build/arch/ds4-translator-*.pkg.tar.zst
sudo systemctl enable --now ds4-translator.service
```

This produces three packages: `ds4-translator` (daemon and `ds4-ctl`), `ds4-translator-ui` (the Qt settings window) and `ds4-translator-dkms` (the optional kernel module, see [the driver hide method](#the-driver-hide-method-experimental)). Install only the first if you don't want the rest. Unlike `make install`, the package installs under `/usr` (unit, udev rule and modprobe config in `/usr/lib`) and leaves enabling the service to you.

By default, the service starts emulating a virtual **DualShock 4** controller.

## Runtime Configuration Utility (`ds4-ctl`)

The control socket is open to every user for read-only use (`ds4-ctl status`,
`ds4-ctl test`, the UI's live view). Anything that changes settings or drives
the controller needs root, or membership of the `ds4-translator` group, which
the package/`make install` creates:

```bash
sudo usermod -aG ds4-translator "$USER"   # then log out and back in
```

Users can query the status and change the emulated virtual controller type dynamically at runtime using the `ds4-ctl` tool (which does not require root privileges).

### Query Daemon Status

```bash
ds4-ctl status
```

Example Output:

```text
Physical Controller: /dev/hidraw1
Connection Type: Bluetooth
Virtual Emulation: DualShock 4
Active Backend: functionfs
DS4 Backend: functionfs
DualSense Backend: uhid
Device Open by Host: Yes
```

### Change Virtual Controller Type dynamically

- Switch to emulating a **DualSense** controller:
  ```bash
  ds4-ctl set-type dualsense
  ```
- Switch to emulating a **DualShock 4** controller:
  ```bash
  ds4-ctl set-type ds4
  ```

### Backend Selection

By default the virtual controller is created via `/dev/uhid`, which injects
directly into the kernel's HID subsystem without a real USB enumeration
handshake. `functionfs` is an alternative backend that instead creates a
genuinely enumerated USB device (via `dummy_hcd`), and is confirmed to fix
DS4 emulation not being detected at all in some Wine/Proton titles under
`uhid` — DualSense emulation never showed that issue on either backend.

DS4 and DualSense each have their own independent backend, defaulting to
what's confirmed to actually work for each:

```bash
ds4-ctl set-backend ds4 functionfs        # default for ds4
ds4-ctl set-backend ds4 uhid              # not recommended -- known DS4 detection issue in some titles
ds4-ctl set-backend dualsense uhid        # default for dualsense
ds4-ctl set-backend dualsense functionfs  # also works, just not the default
ds4-ctl set-backend ds4 kernel            # kernel module translates (needs set-hide-method driver); like uhid, not detected by some Wine/Proton games as a DS4 -- use functionfs or kernel-usb for those
ds4-ctl set-backend ds4 kernel-usb        # the same, as a USB gadget on dummy_hcd: a real USB pad to games, as with functionfs, with translation in the kernel
```

This takes effect immediately if that controller type is the one currently
active (recreating the virtual device); otherwise it's just persisted for
the next time `ds4-ctl set-type <that type>` is used. Both persist across
restarts.

`functionfs` is verified end-to-end: kernel's `hid-playstation` driver binds
to it, creates `hidraw`/input/Motion Sensors/Touchpad nodes, and Wine/Proton
titles that never detected the `uhid` DS4 pick it up correctly.

### Custom Controller Name

The product name the virtual controller reports to the OS can be overridden
per controller type (max 63 bytes, no newlines):

```bash
ds4-ctl set-name ds4 "My Custom Pad"
ds4-ctl set-name dualsense "My Custom Pad"
ds4-ctl set-name ds4 --reset            # restore the default Sony name
```

Like the backend setting, this takes effect immediately if that type is the
one currently active (recreating the virtual device, so there's a brief input
interruption), otherwise it's persisted for the next `ds4-ctl set-type <that
type>`. Stored in `/etc/ds4-translator.conf` as `name_ds4=` / `name_dualsense=`.

Two caveats:

- The vendor ID stays Sony's regardless. Some games and drivers cross-check
  the name against the vendor ID, so a custom name may raise compatibility
  suspicion in those cases.
- Apps that read the name through libudev sysfs attributes rather than from
  the device itself still see the default Sony string.

### The driver hide method (experimental)

By default the daemon takes the physical pad away from the kernel's `hid-playstation` driver after it has bound, with several workarounds (see [docs/how-it-works.md](docs/how-it-works.md)). The optional `hid-ds4-translator` kernel module ([kernel/README.md](kernel/README.md), design in [docs/kernel-driver.md](docs/kernel-driver.md)) claims the pad first instead, so no other driver ever creates a battery, LED, `hidraw` or input device for it, and the daemon reads it through a private node. It also hands the pad's real IMU calibration to the emulated DualShock 4.

```bash
sudo pacman -S ds4-translator-dkms linux-headers    # builds the module with DKMS
sudo systemctl restart ds4-translator.service       # loads it
ds4-ctl set-hide-method driver
```

It is opt-in and falls back to the `unbind` method whenever the module is not loaded. While the daemon runs, the module holds the pad; when the daemon stops or crashes, the pad goes straight back to `hid-playstation`. On Secure Boot systems the module must be signed; see [kernel/README.md](kernel/README.md#secure-boot).

## Uninstalling

To disable the service and remove all installed files:

```bash
sudo make uninstall
```

## Running the tests

Tests need no root and no controller. They use GoogleTest (`libgtest-dev` on
Debian/Ubuntu, `gtest` on Arch) plus the same build dependencies as `make`.

```bash
make test              # unit + component + smoke + integration + hwtest
make test-unit         # protocol, translation core, parsers   (tests/unit)
make test-component    # IPC transport against a fake daemon   (tests/component)
make test-smoke        # built binaries start and reject bad input (tests/smoke)
make test-completion   # bash/fish/zsh tab-completion of ds4-ctl (tests/completion)
make test-integration  # real daemon + ds4-ctl on a scratch dir (tests/integration)
make test-sanitize     # unit suite under ASan + UBSan
make test-perf         # per-report hot-path time budgets (tests/perf)
make test-fuzz         # libFuzzer over the text parsers and uevent reader, needs clang (FUZZ_SECONDS=30)
make test-tsan         # unit + transport suites under ThreadSanitizer
make test-security-static  # hardening flags, systemd unit, udev rules, workflows, shellcheck
make test-hwtest       # the hardware-test runner's own tests (Python, tools/hwtest)
make test-unit GTEST_FILTER='*Golden*'   # narrow to matching tests
```

### Static analysis and warnings

Warnings are errors throughout, in the build and in CI:

```bash
make lint              # all of the following
make all debug         # -Wall -Wextra -Werror plus -Wconversion, -Wsign-conversion, -Wmissing-declarations ... (see STRICT_WARNINGS / PRODUCT_WARNINGS in the Makefile)
make tidy              # clang-tidy over src/, any finding fails (.clang-tidy)
make kernel-lint       # kernel module: W=1 -Werror, checkpatch --strict, sparse if installed, the Clang static analyzer on a Clang-built kernel
make test-security-static  # also actionlint, zizmor and shellcheck at every severity
```

`.github/zizmor.yml` lists the two zizmor rules switched off, with the reason
for each. clang-tidy is configured for the version CI installs; a much newer
one (23.x) adds two noisy checks that `.clang-tidy` turns off, with the
reasons.

`DS4_RUNTIME_DIR`, `DS4_STATE_DIR` and `DS4_CONFIG_PATH` (see `src/paths.h`)
relocate the daemon's socket, state and config, which is how the integration
test runs a daemon next to a production one. It refuses to start while a real
daemon is running unless `DS4_TEST_FORCE=1` is set. Every PR and every release
tag runs these through `.github/workflows/tests.yml`. A bug fix should add a
test in the `Regression` suite.

### On real hardware

Things a runner cannot check (sandbox on a live system, access control, the
USB/Bluetooth transports, rumble) are covered by guided scenarios. After
installing a build, `tools/hwtest/run run reload` reloads systemd/udev,
restarts the service and runs `tests/hardware/verify.sh`; `usb-replug` and
`bluetooth-cycle` tell you when to plug, unplug or power the pad. Root steps go
through polkit with a single prompt. See [`tools/hwtest/README.md`](tools/hwtest/README.md).

`ds4-ctl test` shows the daemon's own translation delay, which stops once the
report is handed to the kernel. For the delay a game actually sees, from the
physical pad's USB report to the emulated pad's, run
`sudo tests/hardware/e2e-latency.py` (after `sudo modprobe usbmon`) with the pad
on USB and a `functionfs` or `kernel-usb` backend. It reads usbmon's kernel
timestamps, so it compares daemon versions fairly.

## Known Issues

- **Emulated DS4 not detected in some Wine/Proton games — fixed by the `functionfs` backend**: `uhid` simply doesn't work for this: some titles (confirmed: Satisfactory) never detect a DS4 emulated through it, no matter the configuration, even in physical-passthrough mode — this was previously worked around by emulating a **DualSense** instead (`ds4-ctl set-type dualsense`), which never showed the issue. `functionfs` fixes it, most likely because it's the first backend to give the game a real USB enumeration handshake to detect. `ds4-ctl set-backend ds4 functionfs` (the default) is confirmed working end-to-end, including in titles that never detected the `uhid` DS4.
- **Steam sometimes identifies the emulated controller as a different controller than the physical one**: Observed on both `uhid` and `functionfs`-emulated devices — Steam identifies a controller via a MAC/pairing-info HID feature report it reads directly from the device, not from udev properties, and the virtual device reports a fixed placeholder MAC rather than the physical controller's real one, so Steam treats it as a distinct device from the physical controller's own saved profile until Steam is restarted or the physical controller is disconnected and reconnected. Relaying the real MAC through was attempted twice and both times broke DS4 detection outright (see git history), so this is not being pursued further for now — it's cosmetic (the controller still works, just isn't recognized as "the same" one).
- **"Bluetooth Authentication" popup when connecting via Bluetooth**: Only affects controllers paired over Bluetooth (not USB). Changing the emulation type (`ds4-ctl set-type ...`) releases and re-scans the physical controller, which briefly drops and re-establishes its Bluetooth HID connection — BlueZ can prompt for service authorization on that reconnect even for an already-paired, already-trusted device.

  <img src="assets/bluetooth-hid-authorization-prompt.png" alt="Bluetooth Authentication popup requesting authorization for the Human Interface Device Service" width="420">

  If it appears, choose **Always Accept**. Accepting/rejecting doesn't affect the daemon's own translation (it's a BlueZ-level gate on the connection, unrelated to the kernel HID driver), so it's safe to dismiss either way, but accepting keeps the prompt from repeating.

## Technical Details

- **Official Driver Reference**: Wire protocol mapping is based on `hid-playstation.c` from the Linux kernel.
- **IPC Architecture**: Single-threaded non-blocking poll loop manages physical input reports, uhid events, and UDS IPC configuration clients concurrently. This keeps the daemon responsive to configuration commands even when no physical controller is connected.
- **Grabbing & Hiding**: By grabbing the event nodes and modifying the permissions of the `hidraw` node, the physical controller is completely hidden from user-space programs (preventing double inputs) while allowing the daemon (running as root) to continue reading raw inputs and writing output reports.
- **CRC32 Algorithm**: Implementation of the custom IEEE 802.3 CRC32 algorithm used to authenticate PlayStation Bluetooth output reports.
- **`functionfs`'s emulated device stays visible on purpose**: `72-ds4-translator-hide.rules` hides the _physical_ controller by matching its real idVendor/idProduct, but `functionfs`'s emulated device deliberately shares those same IDs (impersonating real hardware) and would otherwise get caught by the same rule. A `DEVPATH!="/devices/platform/dummy_hcd.0/*"` guard on those stanzas excludes it, since real hardware never appears under that path.

https://dualshock-tools.github.io/
