# DualShock 4 to Virtual Controller Translator

Turn your physical **DualShock 4** (USB or Bluetooth) into a virtual **DualShock 4**, **DualSense**, **Xbox 360**, **Xbox One S**, or **Xbox Series X|S** controller on Linux — with automatic physical controller hiding to prevent double inputs, full rumble/lightbar/battery passthrough, stick & trigger calibration, and instant switching via a desktop app or CLI.

[Features](#features) · [Supported Modes](#supported-controller-modes) · [Installation](#installation) · [Usage](#usage) · [Known Issues](#known-issues) · [Technical Details](docs/technical-details.md)

---

## Features

- **PlayStation & Xbox Emulation**: Present your DualShock 4 as a DualShock 4, DualSense, Xbox 360, Xbox One S, or Xbox Series X|S controller — ideal for games or Wine/Proton titles that require a specific pad or native XInput.
- **No Double Inputs**: Automatically hides the physical DualShock 4 from games, Steam, and launchers while emulation is active, and restores it cleanly when disabled or stopped.
- **Rumble, Lightbar, Battery & Sensor Passthrough**: Forwards force-feedback rumble, lightbar colors and blink/flash timings, real battery/charging status, and the pad's real IMU calibration & firmware info (with smart haptic tuning when emulating a DualSense).
- **Bluetooth & USB with Seamless Hot-Swap**: Works over both USB and Bluetooth. Plugging in a USB cable while connected via Bluetooth automatically upgrades to USB (lower latency, charges the battery) without dropping the virtual controller in-game; unplugging returns seamlessly to Bluetooth.
- **5-Minute Disconnect Grace Period**: If your controller disconnects briefly (Bluetooth drop, battery swap, accidental unplug), the virtual controller stays alive for 5 minutes with inputs safely centered, then stops emulation if nothing reconnects. Reconnecting within 5 minutes reuses the exact same virtual device — preventing games from losing the controller or counting it as Player 2.
- **Stick & Trigger Calibration + Circularity Test**: Built-in guided calibration (`Calibrate` tab in the UI or `ds4-ctl calibrate`) with a live stick circularity test, temporary test-before-saving mode, and one-click controller reset.
- **USB Cable Bluetooth Pairing**: Pair a DualShock 4 to your PC's Bluetooth adapter over USB via `ds4-ctl pair` even while the daemon is hiding the physical controller from BlueZ.
- **Desktop GUI & CLI Control**: Switch controller modes, test inputs, calibrate, and customize settings on the fly without restarting the service using the Qt desktop app (`ds4-translator-ui`) or the `ds4-ctl` CLI.
- **Persistent Settings**: Your active controller mode and preferences are saved automatically across reboots and reconnects.

---

## Supported Controller Modes

Switch modes anytime from the GUI, tray icon, or `ds4-ctl set-type <mode>`:

| Mode              | Emulated Controller        | Highlights                                                    |
| :---------------- | :------------------------- | :------------------------------------------------------------ |
| `ds4` _(default)_ | Sony DualShock 4           | Full features: gyro, touchpad, lightbar, rumble, battery      |
| `dualsense`       | Sony DualSense             | Full features + DualSense haptic tuning & battery translation |
| `xbox360`         | Microsoft Xbox 360         | Native XInput compatibility via `xpad`; rumble supported      |
| `xboxone`         | Microsoft Xbox One S       | Native XInput compatibility via `xpad`; rumble supported      |
| `xboxseries`      | Microsoft Xbox Series X\|S | Touchpad click maps to **Share**; rumble supported            |
| `none`            | _(Passthrough)_            | Disables emulation and exposes your physical DS4 directly     |
| `hidden`          | _(Muted)_                  | Hides the physical DS4 without creating a virtual controller  |

> [!NOTE]
> On Xbox modes, face buttons map Cross/Circle/Square/Triangle → A/B/X/Y, Share/Options → Back/Start, and PS → Guide. Touchpad click acts as **Share** on Xbox Series X|S and **Back/View** on Xbox 360/One S. Gyro, touchpad pointer, lightbar, and battery have no Xbox equivalent over `xpad`.

---

## Installation

`ds4-translator` runs as a systemd background service and automatically loads the kernel modules it needs at startup.

### Option 1: Package Repository (Recommended)

Signed repositories, updated on every release (`x86_64`):

| Distribution                         | Setup                                                    |
| :----------------------------------- | :------------------------------------------------------- |
| Arch Linux, CachyOS, Manjaro         | [`packaging/arch/README.md`](packaging/arch/README.md)   |
| Debian 13, Ubuntu 24.04 and 26.04    | [`packaging/debian/README.md`](packaging/debian/README.md) |
| Fedora 44 and 45                     | [`packaging/rpm/README.md`](packaging/rpm/README.md)     |

Each provides three packages:

- `ds4-translator` — background daemon and `ds4-ctl` CLI
- `ds4-translator-ui` — Qt 6 settings window and system tray applet (not on Ubuntu 24.04, whose Qt is too old)
- `ds4-translator-dkms` — optional kernel module for cleaner device hiding (see [Technical Details](docs/technical-details.md#the-driver-hide-method-experimental))

Packages never enable the service themselves; after installing, run:

```bash
sudo systemctl enable --now ds4-translator.service
```

> [!NOTE]
> The pacman repository moved to `https://stefanomerinoderui.github.io/ds4-translator/pacman-repo`. If `pacman -Sy` fails for `ds4-translator.db`, update the `Server =` line as shown in [`packaging/arch/README.md`](packaging/arch/README.md#moved-repository).

The same packages can be built locally from source: `make arch-pkg`, `make deb-pkg` or `make rpm-pkg` (see each README for the build dependencies).

### Option 2: Download a Prebuilt Release (No compiler needed)

```bash
curl -sL https://api.github.com/repos/stefanomerinoderui/ds4-translator/releases/latest \
  | grep browser_download_url | cut -d '"' -f4 | xargs curl -LO
tar xzf ds4-translator-*.tar.gz
cd ds4-translator-*/
sudo make install-cli   # or `sudo make install` if Qt 6 / CMake are installed for the GUI
```

### Option 3: Build from Source

```bash
git clone https://github.com/stefanomerinoderui/ds4-translator.git
cd ds4-translator
make
sudo make install       # installs daemon, CLI, and Qt GUI (use `sudo make install-cli` for CLI only)
```

_(See [Technical Details](docs/technical-details.md#build-dependencies) for the full list of build dependencies.)_

### Grant Your User Control Access (Optional)

Read-only commands (`ds4-ctl status`, `ds4-ctl test`, live monitoring in the GUI) work for any user. To change controller settings without `sudo`, add your user to the `ds4-translator` group:

```bash
sudo usermod -aG ds4-translator "$USER"   # log out and back in to apply
```

---

## Usage

### Desktop Settings App & Tray Applet (`ds4-translator-ui`)

Launch **DS4 Translator** from your application menu (or run `ds4-translator-ui`):

- **Emulation Tab**: View connected controller status, switch virtual controller type, and change per-type names or backends.
- **Test Tab**: Inspect live buttons, sticks, touchpad, motion sensors, and input latency/report rate, or test the lightbar, rumble motors, and **Identify** blink.
- **Calibrate Tab**: Measure stick circularity error in real time and run guided wizards to calibrate stick centers, stick range, or triggers over USB (temporary until reset by default, or permanent with confirmation).
- **Settings Tab**: Enable the optional **system tray icon** to switch controller types directly from your tray, start minimized to the tray, minimize to tray on close, and auto-start in the background on login.

### Command-Line Utility (`ds4-ctl`)

#### Check Status

```bash
ds4-ctl status
```

```text
Physical Controller: /dev/hidraw1
Connection Type: Bluetooth
Virtual Emulation: DualShock 4
Active Backend: functionfs
DS4 Backend: functionfs
DualSense Backend: uhid
Device Open by Host: Yes
```

#### Switch Emulated Controller Type

```bash
ds4-ctl set-type dualsense     # Emulate a DualSense
ds4-ctl set-type xboxseries    # Emulate an Xbox Series X|S pad
ds4-ctl set-type ds4           # Back to DualShock 4
ds4-ctl set-type none          # Temporarily disable emulation (raw physical passthrough)
```

#### Live Test, Identify & LED/Rumble Check

```bash
ds4-ctl test                       # Real-time button/stick/motion monitor & rumble/LED log
ds4-ctl test --rate 120           # Same, with 120 updates per second instead of 30 (1–250)
ds4-ctl identify                   # Blink lightbar and pulse rumble to identify the held pad
ds4-ctl led 0 128 255 64 128       # Test custom RGB lightbar + left/right rumble (0–255)
ds4-ctl led --reset                # Hand lightbar and rumble back to the game
```

#### Pair Over USB Cable (`ds4-ctl pair`)

Pair a physical DualShock 4 connected via USB with your PC's Bluetooth adapter (useful because BlueZ cannot see the controller while `ds4-translator` is hiding it):

```bash
ds4-ctl pair                       # Optional: pass [adapter MAC] if you have multiple adapters
sudo systemctl restart bluetooth   # Then unplug USB and press the PS button
```

#### Calibrate Sticks & Triggers (`ds4-ctl calibrate`)

Run guided stick/trigger calibration over USB:

```bash
ds4-ctl calibrate stick-center     # Temporary until controller reset/standby
ds4-ctl calibrate stick-range      # Temporary until controller reset/standby
ds4-ctl calibrate triggers         # Temporary (triggers calibration is marked beta upstream)
ds4-ctl reset-controller           # Reboot physical USB pad (reverts unsaved temporary calibration)
```

> [!WARNING]
> Calibration writes to the controller's calibration memory and only runs over USB. Results stay temporary by default; pass `--permanent` only after testing that the result behaves well, and avoid unplugging mid-operation.

#### Custom Controller Name

Override the product name reported by the virtual DualShock 4 or DualSense (up to 63 bytes):

```bash
ds4-ctl set-name ds4 "My Custom Pad"
ds4-ctl set-name ds4 --reset       # Restore the default Sony name
```

> [!TIP]
> The USB Vendor ID remains Sony's (`054c`), and some games or `libudev`-based tools still check or display the default Sony string. See [Technical Details](docs/technical-details.md#custom-controller-name-caveats-ds4-ctl-set-name).

For advanced backend tuning (`ds4-ctl set-backend`), hide methods (`ds4-ctl set-hide-method`), or standalone virtual testing (`ds4-ctl virtual`), run `ds4-ctl help` or check [Technical Details](docs/technical-details.md).

---

## Uninstalling

To disable the service and remove installed files:

```bash
sudo make uninstall
```

On Arch Linux:

```bash
sudo pacman -Rns ds4-translator ds4-translator-ui
```

---

## Known Issues

- **"Bluetooth Authentication" popup when connecting via Bluetooth**: Only affects controllers paired over Bluetooth. Switching emulation types (`ds4-ctl set-type ...`) briefly reconnects the physical controller, which can cause BlueZ to prompt for Human Interface Device service authorization even on a trusted device.

  <img src="assets/bluetooth-hid-authorization-prompt.png" alt="Bluetooth Authentication popup requesting authorization for the Human Interface Device Service" width="420">

  Choose **Always Accept** to stop the prompt from reappearing.

- **Steam identifies the virtual controller as a separate device**: Because the virtual controller uses a placeholder MAC address, Steam may treat it as a different controller from your physical DualShock 4's saved profile until Steam is restarted or the pad is reconnected. This is cosmetic and does not affect gameplay.

- **Wine/Proton controller detection**: Default backends (`functionfs` for DualShock 4, `uhid` for DualSense) already include the fixes needed for titles like _Satisfactory_. If a game still fails to recognize your controller, see [DEBUGGING.md](DEBUGGING.md) for troubleshooting with `libds4-intercept`.

---

## Documentation & Technical Details

All architecture notes, backend internals, testing suites, and contributor workflows live in dedicated documents:

- [**Technical Details**](docs/technical-details.md) — Kernel module prerequisites, protocol & IPC architecture, `uhid` vs `functionfs` vs `kernel` backends, Xbox internals, pairing & calibration internals, test suites, static analysis, and hardware verification.
- [**How It Works**](docs/how-it-works.md) — Deep dive into hiding methods (`unbind`, `unlink`, MAC squat), udev rules, and report translation.
- [**Kernel Module (`hid-ds4-translator`)**](kernel/README.md) & [**Kernel Driver Design**](docs/kernel-driver.md) — Optional DKMS kernel module and Secure Boot signing.
- [**Debugging Guide**](DEBUGGING.md) — Inspecting logs, udev properties, and tracing games with `libds4-intercept`.
- [**Security Findings**](docs/security-findings.md) & [**Unimplemented Features**](docs/unimplemented-features.md) — Security register and DS4 protocol roadmap.
