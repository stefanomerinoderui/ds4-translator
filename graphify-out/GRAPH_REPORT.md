# Graph Report - ds4-translator  (2026-11-30)

## Corpus Check
- 158 files · ~171,730 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 40 file(s) not represented in the graph (top: .qml 16, (none) 8, .toml 5)

## Summary
- 2857 nodes · 5538 edges · 207 communities (135 shown, 72 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 646 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `7ea237b5`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Result
- Qt UI model (DS4 settings)
- BackendType
- Translation unit tests
- TEST
- deploy-arch-repo
- time
- TEST_F
- src/main.cpp
- Executor
- intercept.c
- Hardware verify.sh
- DaemonController (UI)
- ds4-ctl CLI
- TEST_F
- UI IPC client
- libudev stub tests
- src/main.cpp
- pairing.cpp
- USB HID transport (libusb)
- cli.py
- ipc-client.cpp
- TEST
- hid-bpf-transport.cpp
- AppController (UI)
- FunctionFSDevice
- TrayIcon
- TEST
- scenario.py
- Console
- daemoncontroller.cpp
- steps
- ControllerType
- TEST_F
- steps
- InputState
- TEST_F
- libusb_stub.cpp
- inputmonitor.cpp
- BackendType
- gtest
- test_pairing.cpp
- DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)
- gtest
- usb_hid_transport_open
- appcontroller.cpp
- unistd
- PhysicalNode
- Button
- kernel-vm.yml
- Button
- tests.yml
- with
- DualShock 4 base layout diagram (unlabelled SVG)
- steps.py
- scenario_from
- jobs
- dualshock4_touch_report
- unistd
- Security findings register
- fake-pad.c
- Hide methods (legacy/unbind/unlink)
- inputmonitor.h
- TimingStats
- SingleInstance
- steps
- IncludeTest
- compatibility
- ds4-translator README
- u32
- How DS4-Translator Works
- ds4t-vhid.c
- hid-ds4-translator kernel module (Option A binder)
- Unimplemented DualShock 4 features
- dualshock4_touch_point
- kernel.yml
- Bluetooth HID authorization prompt screenshot
- rules
- ds4t-chardev.c
- emit_input_report
- test_usb_transport.cpp
- static_checks.sh
- compatibility-arch
- dualshock4_touch_point
- bisect-capabilities.sh
- Source
- ds4-ctl-completion.bash
- security
- ds4t-translate.c
- test-hotswap.sh
- simulate_arch_release.sh
- functionfs-backend.c
- test-binder.sh
- rebind-unbound-controllers.sh
- bt-disconnect.sh
- build.sh
- InputMonitor::disconnectStream
- Graphify usage rules
- open_and_hide_physical_unbind
- TEST
- interrupt_transfer
- ipc-client.h
- pairing.cpp
- virtual-check.c
- TEST
- analyze.sh
- initializer_list
- test-gadget.sh
- TEST
- ds4t-translate.h
- closedir
- QObject
- QString
- string
- atomic
- libusb_transfer
- ipc-client.h
- TEST
- test-binder.sh
- close
- test-virtual.sh
- lib.sh
- main
- rules
- ControllerType
- udev-spoof.c
- paths.h
- Controls
- DriverTransportTest
- translate.h
- broker.py
- test-faults.sh
- u8
- BatteryAndCrcMatchDaemon
- vector
- BuildMatchesDaemonForBothTargets
- u8
- CalibrationLayoutMatchesDaemon
- ds4t_input
- TEST
- ParseMatchesDaemonOnUsbAndBluetooth
- pthread_t
- functionfs_handle_in_completion
- jobs
- TEST
- test_driver_transport.cpp
- steps
- flag_get
- HideMethod
- with
- close
- build-and-release
- TEST
- release.yml
- ds4t_battery_state
- check-config.sh

## God Nodes (most connected - your core abstractions)
1. `InputMonitor` - 109 edges
2. `TEST()` - 90 edges
3. `main()` - 78 edges
4. `DaemonController` - 73 edges
5. `TEST()` - 71 edges
6. `CalibrationController` - 67 edges
7. `close()` - 48 edges
8. `AppController` - 45 edges
9. `ioctl()` - 42 edges
10. `TransportState` - 34 edges

## Surprising Connections (you probably didn't know these)
- `LLVMFuzzerTestOneInput()` --calls--> `parse_hid_id()`  [INFERRED]
  tests/fuzz/fuzz_parsers.cpp → src/hid-unbind-detect.cpp
- `TEST()` --calls--> `dpad_name()`  [INFERRED]
  tests/unit/test_ipc_protocol.cpp → src/ipc-client.cpp
- `on_ringbuf_report()` --calls--> `write()`  [INFERRED]
  src/hid-bpf-transport.cpp → tools/ds4-intercept/intercept.c
- `IncludeTest` --uses--> `ScenarioError`  [INFERRED]
  tests/hwtest/test_scenario.py → tools/hwtest/hwtest/scenario.py
- `ParsingTest` --uses--> `ScenarioError`  [INFERRED]
  tests/hwtest/test_scenario.py → tools/hwtest/hwtest/scenario.py

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Arch package release and signing pipeline** — packaging_arch_readme_pacman_repository, packaging_arch_readme_arch_repo_ci, packaging_arch_readme_signing, packaging_arch_index_pacman_repo_page [EXTRACTED 1.00]
- **Mechanisms for hiding the Bluetooth physical pad** — docs_how_it_works_hide_methods, docs_how_it_works_hid_generic_swap, docs_how_it_works_mac_squat, docs_how_it_works_unlink_nodes [EXTRACTED 1.00]

## Communities (207 total, 72 thin omitted)

### Community 0 - "Result"
Cohesion: 0.10
Nodes (11): FakeRunner, FakeUI, GuardTest, PromptTest, RepeatTest, RestoreTest, run_scenario(), RunStepTest (+3 more)

### Community 1 - "Qt UI model (DS4 settings)"
Cohesion: 0.03
Nodes (21): InputMonitor, kSourceCount, m_accumulated, m_active, m_allSources, m_buffer, m_connectionNote, m_fd (+13 more)

### Community 2 - "BackendType"
Cohesion: 0.08
Nodes (14): StickCircularity, kBuckets, kMinRadius, m_max, State, circles, filled, filled_count (+6 more)

### Community 4 - "TEST"
Cohesion: 0.04
Nodes (6): bluetooth_calibration_report(), fill_payload(), le16(), make_firmware_report(), neutral(), TEST()

### Community 5 - "deploy-arch-repo"
Cohesion: 0.17
Nodes (12): cancel-in-progress, group, concurrency, environment, needs, permissions, runs-on, name (+4 more)

### Community 6 - "time"
Cohesion: 0.11
Nodes (27): ds4t_gadget_alloc_req(), ds4t_gadget_bind(), ds4t_gadget_class(), ds4t_gadget_config_desc(), ds4t_gadget_disable(), ds4t_gadget_disconnect(), ds4t_gadget_enable(), ds4t_gadget_exit() (+19 more)

### Community 7 - "TEST_F"
Cohesion: 0.11
Nodes (5): ds4_add(), TEST_F(), uevent(), UeventFeed, fds_

### Community 8 - "src/main.cpp"
Cohesion: 0.13
Nodes (15): dualshock4_input_report_common, accel, buttons, gyro, reserved2, reserved3, rx, ry (+7 more)

### Community 9 - "Executor"
Cohesion: 0.14
Nodes (9): Step, substitute(), Executor, hit(), probe(), Outcome, Runner, StepFailed (+1 more)

### Community 10 - "intercept.c"
Cohesion: 0.18
Nodes (28): pump_thread_fn(), classify_path(), decode_evdev_ioctl(), decode_hidraw_ioctl(), decode_ioctl(), dev_type_str(), dup(), dup2() (+20 more)

### Community 11 - "Hardware verify.sh"
Cohesion: 0.07
Nodes (32): expect(), expect_includes(), run_cases(), test_completion.sh script, check_virtual_node(), find_virtual_hidraw(), sandbox_errors(), verify.sh script (+24 more)

### Community 12 - "DaemonController (UI)"
Cohesion: 0.05
Nodes (24): DaemonController::beginInteraction(), DaemonController::endInteraction(), DaemonController, m_activeBackend, m_buildError, m_connectionType, m_ds4Backend, m_ds4Name (+16 more)

### Community 13 - "ds4-ctl CLI"
Cohesion: 0.11
Nodes (37): button_names_joined(), ButtonSpec, bit, dpad, name, calibrate_step(), calibrate_stick_center(), calibrate_triggers() (+29 more)

### Community 15 - "UI IPC client"
Cohesion: 0.09
Nodes (16): LLVMFuzzerTestOneInput(), IpcClient::closeConnection(), IpcClient::isBusy(), IpcClient::onReadable(), IpcClient::onTimeout(), IpcClient::startNext(), IpcClient, IpcClient::IpcClient() (+8 more)

### Community 16 - "libudev stub tests"
Cohesion: 0.09
Nodes (14): fake_parent(), is_tagged(), physical_ds4(), TEST(), udev_device, devpath, pid, uevent (+6 more)

### Community 17 - "src/main.cpp"
Cohesion: 0.08
Nodes (47): apply_virtual_output(), create_kernel_virtual(), create_virtual_device(), create_virtual_device_backend(), destroy_virtual_device(), device_node_sysfs_path(), drain_stale_reports(), driver_push_ignore_mac() (+39 more)

### Community 18 - "pairing.cpp"
Cohesion: 0.11
Nodes (8): extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG(), extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG()

### Community 19 - "USB HID transport (libusb)"
Cohesion: 0.08
Nodes (27): driver_transport_set_feature(), abort_transport(), feature_control_transfer(), find_transport(), on_transfer_done(), TransportState, active_transfer, bus_number (+19 more)

### Community 20 - "cli.py"
Cohesion: 0.11
Nodes (32): ds4t_pad_find(), ds4t_pad_get(), ds4t_pad_put(), ds4t_pad_unregister(), ds4t_release(), ds4t_remove(), ds4t_gadget_ep0_complete(), ds4t_parse_mac() (+24 more)

### Community 21 - "ipc-client.cpp"
Cohesion: 0.17
Nodes (26): build_led(), build_set_hide_method(), build_set_name(), connect_socket(), decode_buttons(), dpad_name(), errno_text(), format_state_line() (+18 more)

### Community 22 - "TEST"
Cohesion: 0.06
Nodes (41): build_calibration_command(), build_flash_mode_report(), build_flash_select_report(), build_reset_report(), calibration_run_step(), calibration_target_name(), CalibrationStep, CAL_STEP_SAMPLE (+33 more)

### Community 23 - "hid-bpf-transport.cpp"
Cohesion: 0.09
Nodes (18): BtOutputPacer, cond_, kMinInterval, last_write_, mutex_, pending_, pending_fd_, pending_state_ (+10 more)

### Community 24 - "AppController (UI)"
Cohesion: 0.07
Nodes (9): AppController, m_autostartEnabled, m_closeToTray, m_settingsError, m_startHidden, m_startMinimized, m_trayAvailable, m_trayEnabled (+1 more)

### Community 25 - "FunctionFSDevice"
Cohesion: 0.08
Nodes (24): FunctionFSDevice, configured, device_open, ep0_fd, ep0_thread, ep0_thread_spawned, ep_in_fd, ep_out_fd (+16 more)

### Community 27 - "TrayIcon"
Cohesion: 0.07
Nodes (15): AppController, appletIcon(), TrayIcon::buildMenu(), TrayIcon::onStatusChanged(), DaemonController, TrayIcon, m_app, m_daemon (+7 more)

### Community 28 - "TEST"
Cohesion: 0.36
Nodes (10): hid_bus_scan_existing(), hid_devpath_is_own_virtual(), hid_id_env_matches_ds4(), hid_id_sysfs_matches_ds4(), hid_id_unbind(), hid_uevent_monitor_read(), hid_uevent_sender_is_kernel(), is_ds4_vid_pid_bus() (+2 more)

### Community 29 - "scenario.py"
Cohesion: 0.08
Nodes (20): abi_matches(), copy_field(), driver_transport_attach(), driver_transport_available(), driver_transport_claim(), driver_transport_create_virtual(), driver_transport_destroy_virtual(), driver_transport_inject() (+12 more)

### Community 31 - "daemoncontroller.cpp"
Cohesion: 0.16
Nodes (10): DaemonController::identify(), DaemonController::refreshStatus(), DaemonController::resetLed(), DaemonController::backendValues(), DaemonController::DaemonController(), DaemonController::hideMethodValues(), QStringList, DaemonController::typeValues() (+2 more)

### Community 32 - "steps"
Cohesion: 0.09
Nodes (22): runs-on, steps, jobs, analyze, name, on, pull_request, push (+14 more)

### Community 33 - "ControllerType"
Cohesion: 0.15
Nodes (23): read_config(), read_name_config(), store_physical_firmware(), ascii_field(), controller_type_config_str(), controller_type_emulates(), controller_type_hides_physical(), controller_type_is_xbox() (+15 more)

### Community 34 - "TEST_F"
Cohesion: 0.12
Nodes (3): usb_hid_transport_start(), TEST_F(), UsbTransportTest

### Community 35 - "steps"
Cohesion: 0.12
Nodes (22): runs-on, steps, jobs, clang-tidy, lint, python, runs-on, steps (+14 more)

### Community 36 - "InputState"
Cohesion: 0.10
Nodes (20): decode_touch_point(), InputState, accel, buttons, dpad, gyro, has_motion, has_touch (+12 more)

### Community 38 - "TEST_F"
Cohesion: 0.15
Nodes (3): AtomicWrite, dir_, TEST_F()

### Community 39 - "libusb_stub.cpp"
Cohesion: 0.14
Nodes (4): scenario_from(), ParsingTest, VariablesTest, count_steps()

### Community 40 - "inputmonitor.cpp"
Cohesion: 0.18
Nodes (7): InputMonitor::clearStates(), InputMonitor::dpadName(), InputMonitor::measure(), InputMonitor::note(), InputMonitor::onReadable(), InputMonitor::tryConnect(), InputMonitor::InputMonitor()

### Community 41 - "BackendType"
Cohesion: 0.22
Nodes (10): backend_for_type(), backend_type_config_str(), backend_type_name(), BackendType, BACKEND_FUNCTIONFS, BACKEND_KERNEL, BACKEND_KERNEL_USB, BACKEND_UHID (+2 more)

### Community 42 - "gtest"
Cohesion: 0.08
Nodes (14): TrayHost::giveUpWaiting(), TrayHost::recheck(), TrayHost::setAvailable(), TrayHost::settle(), TrayHost::start(), TrayHost::statusNotifierHostRegistered(), TrayHost, m_available (+6 more)

### Community 43 - "test_pairing.cpp"
Cohesion: 0.14
Nodes (8): CablePairTest, dir, key, pad, FakePad, accepts_set, answers, sent

### Community 45 - "DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)"
Cohesion: 0.16
Nodes (16): Controller body outline (g3285), D-pad (g3242 / clipPath3233), Face buttons cross/circle/square/triangle (g3229 group), Dot cluster glyphs (g3982, path3864 series), Inkscape 0.48.1 origin, docname 'Dualshock 4 plain Layout', Vector-path text labels (text4575, text4575-2), DualShock 4 plain layout diagram (SVG, 600x400, Inkscape), Left analog stick (g3262) (+8 more)

### Community 46 - "gtest"
Cohesion: 0.21
Nodes (3): CliTest, run_cli(), scenario_file()

### Community 47 - "usb_hid_transport_open"
Cohesion: 0.24
Nodes (14): device_still_present(), find_hid_interface(), is_own_virtual_usb_device(), usb_hid_transport_open(), libusb_device, libusb_free_config_descriptor(), libusb_free_device_list(), libusb_get_active_config_descriptor() (+6 more)

### Community 48 - "appcontroller.cpp"
Cohesion: 0.12
Nodes (8): SingleInstance::listen(), SingleInstance::notifyRunningInstance(), SingleInstance::socketPath(), ensurePrivateDirectory(), SingleInstance, m_server, public, SingleInstance::SingleInstance()

### Community 49 - "unistd"
Cohesion: 0.11
Nodes (7): functionfs_send_event_packet(), functionfs_send_input_report(), FunctionFsInTest, dev_, pipe_, Packet, TEST_F()

### Community 50 - "PhysicalNode"
Cohesion: 0.17
Nodes (4): AppController::AppController(), AppController::autostartEntryExists(), AppController::autostartFilePath(), main()

### Community 51 - "Button"
Cohesion: 0.13
Nodes (15): Button, kBtnCircle, kBtnCross, kBtnL1, kBtnL2, kBtnL3, kBtnOptions, kBtnPs (+7 more)

### Community 52 - "kernel-vm.yml"
Cohesion: 0.10
Nodes (20): env, KERNEL_SHA256, KERNEL_VERSION, jobs, kernel-vm, name, runs-on, steps (+12 more)

### Community 53 - "Button"
Cohesion: 0.13
Nodes (15): Button, Circle, Cross, L1, L2, L3, Options, Ps (+7 more)

### Community 54 - "tests.yml"
Cohesion: 0.15
Nodes (12): concurrency, cancel-in-progress, group, name, on, pull_request, push, workflow_call (+4 more)

### Community 55 - "with"
Cohesion: 0.24
Nodes (19): steps, steps, steps, steps, steps, steps, steps, continue-on-error (+11 more)

### Community 56 - "DualShock 4 base layout diagram (unlabelled SVG)"
Cohesion: 0.17
Nodes (12): Shoulder bumpers L1/R1, DualShock 4 controller, DualShock 4 base layout diagram (unlabelled SVG), D-pad, Face buttons (cross, circle, square, triangle), Light bar, PS button, Share and Options buttons (+4 more)

### Community 57 - "steps.py"
Cohesion: 0.11
Nodes (9): buzz_evdev(), buzz_hidraw(), main(), read_text(), steam_pad(), sysfs_nodes(), StreamProcessTest, stream_process() (+1 more)

### Community 58 - "scenario_from"
Cohesion: 0.14
Nodes (7): parse(), Parsed, bus, ok, product, vendor, TEST()

### Community 59 - "jobs"
Cohesion: 0.17
Nodes (12): jobs, performance, security-static, smoke-sanity, unit, needs, runs-on, needs (+4 more)

### Community 60 - "dualshock4_touch_report"
Cohesion: 0.19
Nodes (7): ds4t_control_device(), ds4t_vhid_core(), ds4t_vhid_front_input(), ds4t_vhid_front_start(), ds4t_vhid_output_report(), ds4t_vhid_parse(), ds4t_vhid_raw_request()

### Community 61 - "unistd"
Cohesion: 0.17
Nodes (19): usb_hid_transport_close(), Clock, last_feature_set(), libusb_attach_kernel_driver(), libusb_claim_interface(), libusb_close(), libusb_context, libusb_control_transfer() (+11 more)

### Community 62 - "Security findings register"
Cohesion: 0.20
Nodes (10): H2 control socket access policy (SO_PEERCRED, ds4-translator group), L5 systemd service sandboxing, M3 USB watchdog use-after-free, Security findings register, ds4-ctl runtime control utility, ds4-translator daemon, Test suite (make test targets), ds4-translator-ui Qt target (+2 more)

### Community 63 - "fake-pad.c"
Cohesion: 0.14
Nodes (9): answer_get_report(), crc32_seeded(), create_device(), handle_events(), main(), send_input(), sleep_ms(), uhid_write() (+1 more)

### Community 64 - "Hide methods (legacy/unbind/unlink)"
Cohesion: 0.27
Nodes (10): hid-generic swap, Hide methods (legacy/unbind/unlink), MAC squat, Unlink of /dev nodes and reapply sweep, Workaround stack the module would replace, Physical controller hiding, hid-bpf-probe feasibility spike, HID-BPF hid_device_event swallow and ringbuf mirror (+2 more)

### Community 65 - "inputmonitor.h"
Cohesion: 0.15
Nodes (17): bpf_object_path(), find_hidraw_node(), find_pinned_ringbuf(), hid_bpf_transport_close(), hid_bpf_transport_open(), log_write_error(), on_ringbuf_report(), pump_thread_fn() (+9 more)

### Community 66 - "TimingStats"
Cohesion: 0.20
Nodes (9): TimingStats, interval_max_us, interval_mean_us, interval_min_us, latency_max_us, latency_mean_us, reports, window_us (+1 more)

### Community 67 - "SingleInstance"
Cohesion: 0.14
Nodes (17): build_ffs_strings(), ensure_configfs_mounted(), ep0_loop(), flag_set(), functionfs_close(), functionfs_in_fd(), functionfs_init(), functionfs_set_calibration() (+9 more)

### Community 68 - "steps"
Cohesion: 0.22
Nodes (8): description, name, runs, steps, using, name, run, shell

### Community 70 - "compatibility"
Cohesion: 0.25
Nodes (8): needs, runs-on, strategy, compatibility, compiler, os, fail-fast, matrix

### Community 71 - "ds4-translator README"
Cohesion: 0.20
Nodes (12): pacman repository landing page, arch-repo release CI job and GitHub Pages deploy, Arch pacman repository setup, Package signing with release subkey, Backend selection (uhid vs functionfs), Known issues (Steam MAC, BT auth popup), ds4-translator README, USB priority live hot-swap (+4 more)

### Community 72 - "u32"
Cohesion: 0.25
Nodes (8): format_output_line(), OutputState, blue, green, red, rumble_left, rumble_right, parse_output()

### Community 73 - "How DS4-Translator Works"
Cohesion: 0.33
Nodes (7): FunctionFS backend, How DS4-Translator Works, Haptics rumble heuristic, Emulation type none, udev hide rules (72-ds4-translator-hide.rules), Virtual controller identity and feature reports, Light bar flash passthrough

### Community 74 - "ds4t-vhid.c"
Cohesion: 0.33
Nodes (5): Controls, feed, gone, reclaimed, wedge

### Community 75 - "hid-ds4-translator kernel module (Option A binder)"
Cohesion: 0.29
Nodes (6): Alternatives to out-of-tree module, Pad character device interface, Kernel module costs and risks (DKMS, Secure Boot, GPL), hid-ds4-translator kernel module (Option A binder), Design study: ds4-translator kernel module, IMU calibration passthrough

### Community 76 - "Unimplemented DualShock 4 features"
Cohesion: 0.40
Nodes (6): Short BT input report 0x01 fallback, Cable pairing (feature 0x13), dualshock-tools/ds4-tools, PS4 Developer wiki DS4-BT, Stick and trigger calibration (ds4-tools), Unimplemented DualShock 4 features

### Community 77 - "dualshock4_touch_point"
Cohesion: 0.33
Nodes (6): dualshock4_touch_point, contact, x_hi, x_lo, y_hi, y_lo

### Community 78 - "kernel.yml"
Cohesion: 0.10
Nodes (19): container, name, runs-on, steps, jobs, build, name, on (+11 more)

### Community 79 - "Bluetooth HID authorization prompt screenshot"
Cohesion: 0.50
Nodes (5): Buttons: Always accept, Accept, Deny, DS4 controller Bluetooth pairing authorization step, Human Interface Device Service (HID), Bluetooth HID authorization prompt screenshot, Wireless Controller (74:E7:D6:3A:47:E8)

### Community 81 - "ds4t-chardev.c"
Cohesion: 0.13
Nodes (11): ds4t_dbg_show(), ds4t_feature_request(), ds4t_get_calibration(), ds4t_ioctl(), ds4t_pad_report(), ds4t_poll(), ds4t_read(), ds4t_ring_at() (+3 more)

### Community 82 - "emit_input_report"
Cohesion: 0.15
Nodes (15): ds4t_input, common, num_touch, touch, emit_input_report(), send_gip_guide_event(), build_gip_input_report(), build_xbox360_report() (+7 more)

### Community 83 - "test_usb_transport.cpp"
Cohesion: 0.22
Nodes (7): Clock, connect(), fuzz(), idle(), raw(), reset(), subscribe()

### Community 85 - "compatibility-arch"
Cohesion: 0.50
Nodes (4): container, needs, runs-on, compatibility-arch

### Community 86 - "dualshock4_touch_point"
Cohesion: 0.13
Nodes (17): ds4t_pad_alloc(), ds4t_pad_register(), ds4t_control_release(), ds4t_mac_ignored(), ds4t_attach(), ds4t_attached(), ds4t_bus_event(), ds4t_detach() (+9 more)

### Community 88 - "Source"
Cohesion: 0.50
Nodes (3): Source, Physical, Virtual

### Community 90 - "security"
Cohesion: 0.67
Nodes (3): security, needs, runs-on

### Community 91 - "ds4t-translate.c"
Cohesion: 0.27
Nodes (14): ds4_feature(), ds4t_build_ds4(), ds4t_build_dualsense(), ds4t_build_feature(), ds4t_build_pad_output(), ds4t_calibration_to_usb_layout(), ds4t_crc32(), ds4t_decode_ds4_battery() (+6 more)

### Community 92 - "test-hotswap.sh"
Cohesion: 0.05
Nodes (22): CalibrationController, m_actions, m_coverage, m_instruction, m_ipc, m_keepRotatingHint, m_message, m_pauseTimer (+14 more)

### Community 94 - "functionfs-backend.c"
Cohesion: 0.21
Nodes (17): driver_transport_get_calibration(), abs_value(), fill_injected(), get_fail_nth(), hidraw_rumble(), main(), open_event_node(), print_state() (+9 more)

### Community 95 - "test-binder.sh"
Cohesion: 0.24
Nodes (12): do_calibration(), do_control(), do_feature_get(), do_feature_set(), do_hidraw_feature(), do_hold(), do_info(), do_read() (+4 more)

### Community 101 - "open_and_hide_physical_unbind"
Cohesion: 0.11
Nodes (25): functionfs_set_ds4_firmware(), capture_physical_features_hidraw(), capture_physical_features_usb(), clear_physical_firmware(), discard_pending_bt_output(), get_event_nodes(), hidraw_get_feature(), kernel_link_virtual() (+17 more)

### Community 102 - "TEST"
Cohesion: 0.16
Nodes (3): feature(), pad_output(), TEST()

### Community 103 - "interrupt_transfer"
Cohesion: 0.22
Nodes (4): PlanTest, _Lenient, plan(), walk()

### Community 104 - "ipc-client.h"
Cohesion: 0.14
Nodes (7): StatusField, key, value, LLVMFuzzerTestOneInput(), write_hid_driver_sysfs(), write_hid_driver_sysfs_for(), sample_state()

### Community 105 - "pairing.cpp"
Cohesion: 0.38
Nodes (8): bluez_ds4_device_info(), build_ds4_pairing_report(), cable_pair(), choose_adapter(), key_hex(), list_adapters(), parse_bt_mac(), upper()

### Community 106 - "virtual-check.c"
Cohesion: 0.20
Nodes (11): build_synthetic_input(), emit_neutral_report(), SyntheticState, buttons, dpad, l2_analog, lx, ly (+3 more)

### Community 107 - "TEST"
Cohesion: 0.23
Nodes (3): bt_report(), TEST(), usb_report()

### Community 108 - "analyze.sh"
Cohesion: 0.40
Nodes (5): Bluetooth HID session teardown (BlueZ send buffer overrun), Debugging and Interceptor Guide, ds4-ctl status diagnostics, libds4-intercept (LD_PRELOAD tracer), Bluetooth audio output reports

### Community 109 - "initializer_list"
Cohesion: 0.51
Nodes (8): config_path(), driver_dev_dir(), driver_module_dir(), from_env(), none_sentinel_path(), runtime_dir(), socket_path(), state_dir()

### Community 112 - "test-gadget.sh"
Cohesion: 0.15
Nodes (11): StickCoverage::progress(), StickCoverage, kBuckets, kBucketsForCircle, kMinRadius, kTargetCircles, m_sticks, Stick (+3 more)

### Community 114 - "TEST"
Cohesion: 0.21
Nodes (11): cleanup_hotswap(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, DS4_TEST_UHID_USB_IS_PHYSICAL, phys_binds(), scenario(), test-hotswap.sh script (+3 more)

### Community 115 - "ds4t-translate.h"
Cohesion: 0.25
Nodes (8): ds4t_output, blue, flash_off, flash_on, green, motor_left, motor_right, red

### Community 116 - "closedir"
Cohesion: 0.38
Nodes (10): find_udc(), hid_id_by_mac(), open_hidraw_by_mac(), closedir(), get_tracked_dir(), is_interesting_dir(), opendir(), readdir() (+2 more)

### Community 117 - "QObject"
Cohesion: 0.22
Nodes (11): ds4t_debugfs_exit(), ds4t_debugfs_init(), ds4t_control_create_virtual(), ds4t_control_exit(), ds4t_control_init(), ds4t_control_inject(), ds4t_control_ioctl(), ds4t_control_link_virtual() (+3 more)

### Community 118 - "QString"
Cohesion: 0.19
Nodes (6): FakeDaemon, dir_, handler_, listen_fd_, thread_, read_command()

### Community 119 - "string"
Cohesion: 0.20
Nodes (4): ds4t_output, dualshock4_touch_report, points, timestamp

### Community 120 - "atomic"
Cohesion: 0.21
Nodes (9): bound_driver(), check(), check_no_splat(), cleanup(), hid_dev_by_mac(), nok(), ok(), lib.sh script (+1 more)

### Community 121 - "libusb_transfer"
Cohesion: 0.19
Nodes (13): _argv(), check_variables(), texts(), visit(), _expand_steps(), load(), _number(), _parse_guard() (+5 more)

### Community 124 - "ipc-client.h"
Cohesion: 0.24
Nodes (4): BtSuppression, Ops, exists, usb_present

### Community 125 - "TEST"
Cohesion: 0.31
Nodes (7): init_functions(), is_virtual_sony_controller(), next_uevent_buffer(), udev_device_get_parent_with_subsystem_devtype(), udev_device_get_subsystem(), udev_device_get_sysattr_value(), virtual_mac_serial()

### Community 126 - "test-binder.sh"
Cohesion: 0.24
Nodes (8): run-suites.sh script, wanted(), attach(), detach(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-binder.sh script

### Community 127 - "close"
Cohesion: 0.35
Nodes (10): cleanup_gadget(), occupy_udc(), release_udc(), test-gadget.sh script, sony_usb_dev(), start_virtual(), stop_virtual(), usb_attr_is() (+2 more)

### Community 128 - "test-virtual.sh"
Cohesion: 0.31
Nodes (7): DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-virtual.sh script, start_virtual(), stop_virtual(), wait_virtual()

### Community 129 - "lib.sh"
Cohesion: 0.25
Nodes (5): FakeBus, bind_attempts, bt_bound, bt_exists, usb

### Community 130 - "main"
Cohesion: 0.29
Nodes (7): Build, hid-ds4-translator (kernel module), Install with DKMS, Lint and static analysis, Secure Boot, Test without hardware, Try it

### Community 131 - "rules"
Cohesion: 0.33
Nodes (5): rules, self-repository, superfluous-actions, disable, ignore

### Community 132 - "ControllerType"
Cohesion: 0.40
Nodes (5): ReadStatus, Again, Data, Eof, Error

### Community 133 - "udev-spoof.c"
Cohesion: 0.12
Nodes (5): ds4t_merge_output(), ds4_report(), ds5_report(), parse(), TEST()

### Community 135 - "paths.h"
Cohesion: 0.67
Nodes (3): needs, runs-on, integration

### Community 139 - "broker.py"
Cohesion: 0.17
Nodes (7): serve_lines(), ServeTest, BadRequest, _execute(), _send(), serve(), _validate()

### Community 142 - "test-faults.sh"
Cohesion: 0.13
Nodes (10): build_parser(), builtin_variables(), cmd_check(), cmd_list(), cmd_run(), load_scenario(), main(), resolve() (+2 more)

### Community 145 - "u8"
Cohesion: 0.29
Nodes (4): DriverTransportTest, dev_dir_, module_dir_, root_

### Community 153 - "BatteryAndCrcMatchDaemon"
Cohesion: 0.31
Nodes (7): cancel_active_transfer(), interrupt_transfer(), transfer_status_to_error(), libusb_alloc_transfer(), libusb_cancel_transfer(), libusb_free_transfer(), libusb_submit_transfer()

### Community 154 - "vector"
Cohesion: 0.18
Nodes (18): backend_values(), build_calibrate(), build_set_backend(), build_set_mac_squat(), build_set_type(), calibration_target_values(), check_value(), contains() (+10 more)

### Community 155 - "BuildMatchesDaemonForBothTargets"
Cohesion: 0.12
Nodes (6): normalise(), turn_of(), axis(), circle_into(), TEST(), turn()

### Community 156 - "u8"
Cohesion: 0.21
Nodes (3): RootBrokerTest, BrokerError, RootBroker

### Community 158 - "ds4t_input"
Cohesion: 0.18
Nodes (6): CalibrationController::CalibrationController(), CalibrationController::targets(), CalibrationController::cancel(), CalibrationController::resetController(), CalibrationController::runNext(), toStringList()

### Community 159 - "TEST"
Cohesion: 0.28
Nodes (3): ns_per_op(), report(), TEST()

### Community 160 - "ParseMatchesDaemonOnUsbAndBluetooth"
Cohesion: 0.20
Nodes (10): Action, Kind, Command, Pause, Prompt, Rotate, Store, page (+2 more)

### Community 161 - "pthread_t"
Cohesion: 0.22
Nodes (8): driver_transport_get_feature(), physical_feature_path(), PhysicalFeatureIo, fd_, Path, Driver, Hidraw, UsbTransport

### Community 162 - "functionfs_handle_in_completion"
Cohesion: 0.38
Nodes (6): functionfs_handle_in_completion(), in_submit_next(), note_in_result(), sys_io_getevents(), sys_io_setup(), sys_io_submit()

### Community 165 - "jobs"
Cohesion: 0.22
Nodes (9): container, needs, runs-on, jobs, arch-repo, kernel-vm, tests, uses (+1 more)

### Community 178 - "test_driver_transport.cpp"
Cohesion: 0.20
Nodes (4): set_error(), write_all(), write_file_atomic(), Clock

### Community 179 - "steps"
Cohesion: 0.31
Nodes (9): steps, steps, steps, ARCH_GPG_PRIVATE_KEY, env, id, name, run (+1 more)

### Community 198 - "flag_get"
Cohesion: 0.25
Nodes (9): build_feature_report(), build_ffs_descriptors(), flag_get(), functionfs_is_configured(), functionfs_is_open(), handle_setup(), is_gip_target(), is_vendor_target() (+1 more)

### Community 199 - "HideMethod"
Cohesion: 0.28
Nodes (9): hide_method_config_str(), hide_method_from_str(), hide_method_is_unbind_family(), HideMethod, HIDE_METHOD_DRIVER, HIDE_METHOD_LEGACY, HIDE_METHOD_UNBIND, HIDE_METHOD_UNLINK (+1 more)

### Community 200 - "with"
Cohesion: 0.25
Nodes (8): with, fetch-depth, files, generate_release_notes, if-no-files-found, name, path, persist-credentials

### Community 201 - "close"
Cohesion: 0.29
Nodes (8): bind, driver_transport_detach(), hid_uevent_monitor_open(), background_delayed_udevadm_trigger(), read_hid_ignore_special_drivers(), setup_ipc_socket(), write_hid_ignore_special_drivers(), close()

### Community 202 - "build-and-release"
Cohesion: 0.29
Nodes (7): permissions, needs, permissions, runs-on, build-and-release, permissions, contents

### Community 204 - "release.yml"
Cohesion: 0.40
Nodes (4): name, on, push, tags

### Community 205 - "ds4t_battery_state"
Cohesion: 0.50
Nodes (4): ds4t_battery_state, DS4T_BATTERY_CHARGING, DS4T_BATTERY_DISCHARGING, DS4T_BATTERY_FULL

## Knowledge Gaps
- **426 isolated node(s):** `kSourceCount`, `m_accumulated`, `m_active`, `m_allSources`, `m_buffer` (+421 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1220 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **72 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `InputMonitor` connect `Qt UI model (DS4 settings)` to `TimingStats`, `InputMonitor::disconnectStream`, `InputState`, `inputmonitor.h`, `u32`, `inputmonitor.cpp`, `Button`, `Source`, `.selected`?**
  _High betweenness centrality (0.054) - this node is a cross-community bridge._
- **Are the 35 inferred relationships involving `TEST()` (e.g. with `backend_values()` and `build_calibrate()`) actually correct?**
  _`TEST()` has 35 INFERRED edges - model-reasoned connections that need verification._
- **What connects `kSourceCount`, `m_accumulated`, `m_active` to the rest of the system?**
  _426 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Result` be split into smaller, more focused modules?**
  _Cohesion score 0.10285714285714286 - nodes in this community are weakly interconnected._
- **Why does `close()` connect `close` to `TEST_F`, `intercept.c`, `ds4-ctl CLI`, `UI IPC client`, `src/main.cpp`, `ipc-client.cpp`, `scenario.py`, `inputmonitor.cpp`, `unistd`, `test_driver_transport.cpp`, `unistd`, `fake-pad.c`, `inputmonitor.h`, `SingleInstance`, `rules`, `functionfs-backend.c`, `test-binder.sh`, `InputMonitor::disconnectStream`, `open_and_hide_physical_unbind`, `QString`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Are the 33 inferred relationships involving `main()` (e.g. with `ds4t_build_feature()` and `ds4t_parse_input()`) actually correct?**
  _`main()` has 33 INFERRED edges - model-reasoned connections that need verification._
- **Should `Qt UI model (DS4 settings)` be split into smaller, more focused modules?**
  _Cohesion score 0.03278688524590164 - nodes in this community are weakly interconnected._