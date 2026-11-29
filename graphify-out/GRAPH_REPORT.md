# Graph Report - ds4-translator  (2026-11-29)

## Corpus Check
- 154 files · ~170,638 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 40 file(s) not represented in the graph (top: .qml 16, (none) 8, .toml 5)
- WARNING: 40 of 199 files seen (20%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 2797 nodes · 5436 edges · 178 communities (127 shown, 51 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 630 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `d68e6f42`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Result
- Qt UI model (DS4 settings)
- CircularityTest
- Translation unit tests
- TEST
- Release workflow (CI)
- ds4t-gadget.c
- TEST_F
- translate.cpp
- Executor
- intercept.c
- Hardware verify.sh
- DaemonController (UI)
- ds4-ctl CLI
- test_pairing.cpp
- UI IPC client
- libudev stub tests
- src/main.cpp
- pairing.cpp
- USB HID transport (libusb)
- ds4t-vcore.c
- ipc-client.cpp
- calibration.cpp
- Bluetooth output pacer
- AppController (UI)
- FunctionFSDevice
- TrayIcon
- hid-unbind-detect.cpp
- TEST_F
- Console
- daemoncontroller.cpp
- steps
- main
- TEST_F
- steps
- InputState
- trayicon.cpp
- TEST_F
- scenario_from
- inputmonitor.cpp
- dualsense_input_report
- TrayHost
- unistd
- DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)
- helpers.py
- usb_hid_transport_open
- singleinstance.cpp
- appcontroller.cpp
- Button
- steps.py
- Button
- tests.yml
- with
- DualShock 4 base layout diagram (unlabelled SVG)
- TEST
- jobs
- ds4t-vhid.c
- libusb_stub.cpp
- Security findings register
- fake-pad.c
- Hide methods (legacy/unbind/unlink)
- hid-bpf-transport.cpp
- TimingStats
- functionfs-backend.c
- steps
- IncludeTest
- compatibility
- ds4-translator README
- OutputState
- How DS4-Translator Works
- test_usb_transport.cpp
- hid-ds4-translator kernel module (Option A binder)
- Unimplemented DualShock 4 features
- dualshock4_touch_point
- TEST
- Bluetooth HID authorization prompt screenshot
- TEST
- ds4t-chardev.c
- FakePad
- time
- static_checks.sh
- compatibility-arch
- ds4t-driver.c
- bisect-capabilities.sh
- Source
- ds4-ctl-completion.bash
- security
- TEST
- CalibrationController
- simulate_arch_release.sh
- virtual-check.c
- ioctl
- rebind-unbound-controllers.sh
- bt-disconnect.sh
- build.sh
- InputMonitor::disconnectStream
- Graphify usage rules
- capture_physical_features_hidraw
- closedir
- plan
- ipc-client.h
- dualshock4_input_report_bt
- dualsense_touch_point
- dualshock4_input_report_usb
- Debugging and Interceptor Guide
- kernel.yml
- StickCoverage
- test-hotswap.sh
- ds4t-control.c
- test_ipc_transport.cpp
- TEST
- lib.sh
- scenario.py
- test_kernel_translate.cpp
- string
- udev-spoof.c
- test-binder.sh
- test-gadget.sh
- test-virtual.sh
- test_udev_spoof.cpp
- hid-ds4-translator (kernel module)
- rules
- ReadStatus
- TEST
- StickCircularity
- integration
- analyze.sh
- run-vm.sh
- test-faults.sh
- broker.py
- cli.py
- steps
- interrupt_transfer
- vector
- TEST
- RootBroker
- CalibrationTarget
- calibrationcontroller.cpp
- HideMethod
- Action
- PhysicalFeatureIo
- Ds4Output
- FakePad
- calibration.h
- controller_values

## God Nodes (most connected - your core abstractions)
1. `InputMonitor` - 109 edges
2. `TEST()` - 90 edges
3. `TEST()` - 82 edges
4. `DaemonController` - 73 edges
5. `main()` - 68 edges
6. `CalibrationController` - 67 edges
7. `close()` - 47 edges
8. `AppController` - 43 edges
9. `ioctl()` - 39 edges
10. `TransportState` - 34 edges

## Surprising Connections (you probably didn't know these)
- `on_ringbuf_report()` --calls--> `write()`  [INFERRED]
  src/hid-bpf-transport.cpp → tools/ds4-intercept/intercept.c
- `LLVMFuzzerTestOneInput()` --calls--> `parse_hid_id()`  [INFERRED]
  tests/fuzz/fuzz_parsers.cpp → src/hid-unbind-detect.cpp
- `TEST()` --calls--> `dpad_name()`  [INFERRED]
  tests/unit/test_ipc_protocol.cpp → src/ipc-client.cpp
- `IncludeTest` --uses--> `ScenarioError`  [INFERRED]
  tests/hwtest/test_scenario.py → tools/hwtest/hwtest/scenario.py
- `ParsingTest` --uses--> `ScenarioError`  [INFERRED]
  tests/hwtest/test_scenario.py → tools/hwtest/hwtest/scenario.py

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Arch package release and signing pipeline** — packaging_arch_readme_pacman_repository, packaging_arch_readme_arch_repo_ci, packaging_arch_readme_signing, packaging_arch_index_pacman_repo_page [EXTRACTED 1.00]
- **Mechanisms for hiding the Bluetooth physical pad** — docs_how_it_works_hide_methods, docs_how_it_works_hid_generic_swap, docs_how_it_works_mac_squat, docs_how_it_works_unlink_nodes [EXTRACTED 1.00]

## Communities (178 total, 51 thin omitted)

### Community 0 - "Result"
Cohesion: 0.10
Nodes (11): FakeRunner, FakeUI, GuardTest, PromptTest, RepeatTest, RestoreTest, run_scenario(), RunStepTest (+3 more)

### Community 1 - "Qt UI model (DS4 settings)"
Cohesion: 0.03
Nodes (21): InputMonitor, kSourceCount, m_accumulated, m_active, m_allSources, m_buffer, m_connectionNote, m_fd (+13 more)

### Community 2 - "CircularityTest"
Cohesion: 0.10
Nodes (6): axis(), CircularityTest, m_left, m_right, QML_ELEMENT, CircularityTest::reset()

### Community 4 - "TEST"
Cohesion: 0.04
Nodes (8): bluetooth_calibration_report(), fill_payload(), fill_touch(), le16(), make_firmware_report(), neutral(), sample_output(), TEST()

### Community 5 - "Release workflow (CI)"
Cohesion: 0.05
Nodes (47): container, needs, permissions, runs-on, steps, needs, permissions, runs-on (+39 more)

### Community 6 - "ds4t-gadget.c"
Cohesion: 0.11
Nodes (27): ds4t_gadget_alloc_req(), ds4t_gadget_bind(), ds4t_gadget_class(), ds4t_gadget_config_desc(), ds4t_gadget_disable(), ds4t_gadget_disconnect(), ds4t_gadget_enable(), ds4t_gadget_exit() (+19 more)

### Community 7 - "TEST_F"
Cohesion: 0.10
Nodes (6): ds4_add(), TEST(), TEST_F(), uevent(), UeventFeed, fds_

### Community 8 - "translate.cpp"
Cohesion: 0.08
Nodes (41): ascii_field(), BatteryState, BATTERY_CHARGING, BATTERY_DISCHARGING, BATTERY_FULL, build_ds4_usb_report(), build_dualsense_report(), build_gip_input_report() (+33 more)

### Community 9 - "Executor"
Cohesion: 0.14
Nodes (9): Step, substitute(), Executor, hit(), probe(), Outcome, Runner, StepFailed (+1 more)

### Community 10 - "intercept.c"
Cohesion: 0.14
Nodes (33): bind, hid_uevent_monitor_open(), background_delayed_udevadm_trigger(), read_hid_ignore_special_drivers(), setup_ipc_socket(), write_hid_ignore_special_drivers(), classify_path(), close() (+25 more)

### Community 11 - "Hardware verify.sh"
Cohesion: 0.07
Nodes (32): expect(), expect_includes(), run_cases(), test_completion.sh script, check_virtual_node(), find_virtual_hidraw(), sandbox_errors(), verify.sh script (+24 more)

### Community 12 - "DaemonController (UI)"
Cohesion: 0.05
Nodes (24): DaemonController::beginInteraction(), DaemonController::endInteraction(), DaemonController, m_activeBackend, m_buildError, m_connectionType, m_ds4Backend, m_ds4Name (+16 more)

### Community 13 - "ds4-ctl CLI"
Cohesion: 0.11
Nodes (37): button_names_joined(), ButtonSpec, bit, dpad, name, calibrate_step(), calibrate_stick_center(), calibrate_triggers() (+29 more)

### Community 14 - "test_pairing.cpp"
Cohesion: 0.11
Nodes (8): do_hold(), read_reports(), wait_for_disconnect(), CablePairTest, dir, key, pad, TEST_F()

### Community 15 - "UI IPC client"
Cohesion: 0.09
Nodes (16): LLVMFuzzerTestOneInput(), IpcClient::closeConnection(), IpcClient::isBusy(), IpcClient::onReadable(), IpcClient::onTimeout(), IpcClient::startNext(), IpcClient, IpcClient::IpcClient() (+8 more)

### Community 16 - "libudev stub tests"
Cohesion: 0.12
Nodes (4): TEST(), udev_device_get_parent_with_subsystem_devtype(), udev_device_get_subsystem(), udev_device_get_sysattr_value()

### Community 17 - "src/main.cpp"
Cohesion: 0.07
Nodes (43): device_node_sysfs_path(), discard_pending_bt_output(), find_physical_ds4(), find_usb_ds4_hid_id(), get_event_nodes(), hidraw_to_hid_id(), is_own_virtual_hidraw(), kernel_link_virtual() (+35 more)

### Community 18 - "pairing.cpp"
Cohesion: 0.07
Nodes (17): extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG(), bluez_ds4_device_info(), build_ds4_pairing_report(), cable_pair(), choose_adapter() (+9 more)

### Community 19 - "USB HID transport (libusb)"
Cohesion: 0.08
Nodes (26): abort_transport(), feature_control_transfer(), find_transport(), on_transfer_done(), TransportState, active_transfer, bus_number, ctx (+18 more)

### Community 20 - "ds4t-vcore.c"
Cohesion: 0.11
Nodes (17): ds4t_gadget_ep0_complete(), ds4_calibration_report(), ds4t_parse_mac(), ds4t_vcore_get_feature(), ds4t_vcore_get_feature_sync(), ds4t_vcore_output(), ds4t_virt_alloc(), ds4t_virt_build_pad_output() (+9 more)

### Community 21 - "ipc-client.cpp"
Cohesion: 0.17
Nodes (26): build_led(), build_set_name(), build_set_type(), connect_socket(), decode_buttons(), dpad_name(), errno_text(), format_state_line() (+18 more)

### Community 22 - "calibration.cpp"
Cohesion: 0.27
Nodes (15): build_flash_mode_report(), build_flash_select_report(), build_reset_report(), calibration_run_step(), controller_reset(), error(), FeatureIo, parse_calibration_target() (+7 more)

### Community 23 - "Bluetooth output pacer"
Cohesion: 0.07
Nodes (24): BtOutputPacer, cond_, kMinInterval, last_write_, mutex_, pending_, pending_fd_, pending_state_ (+16 more)

### Community 24 - "AppController (UI)"
Cohesion: 0.07
Nodes (9): AppController, m_autostartEnabled, m_closeToTray, m_settingsError, m_startHidden, m_startMinimized, m_trayAvailable, m_trayEnabled (+1 more)

### Community 25 - "FunctionFSDevice"
Cohesion: 0.08
Nodes (22): FunctionFSDevice, configured, device_open, ep0_fd, ep0_thread, ep0_thread_spawned, ep_in_fd, ep_out_fd (+14 more)

### Community 27 - "TrayIcon"
Cohesion: 0.11
Nodes (12): AppController, TrayIcon::onStatusChanged(), DaemonController, TrayIcon, m_app, m_daemon, m_menu, m_summaryAction (+4 more)

### Community 28 - "hid-unbind-detect.cpp"
Cohesion: 0.36
Nodes (10): hid_bus_scan_existing(), hid_devpath_is_own_virtual(), hid_id_env_matches_ds4(), hid_id_sysfs_matches_ds4(), hid_id_unbind(), hid_uevent_monitor_read(), hid_uevent_sender_is_kernel(), is_ds4_vid_pid_bus() (+2 more)

### Community 29 - "TEST_F"
Cohesion: 0.08
Nodes (24): abi_matches(), copy_field(), driver_transport_attach(), driver_transport_available(), driver_transport_claim(), driver_transport_create_virtual(), driver_transport_detach(), driver_transport_inject() (+16 more)

### Community 31 - "daemoncontroller.cpp"
Cohesion: 0.16
Nodes (10): DaemonController::identify(), DaemonController::refreshStatus(), DaemonController::resetLed(), DaemonController::backendValues(), DaemonController::DaemonController(), DaemonController::hideMethodValues(), QStringList, DaemonController::typeValues() (+2 more)

### Community 32 - "steps"
Cohesion: 0.09
Nodes (22): runs-on, steps, jobs, analyze, name, on, pull_request, push (+14 more)

### Community 33 - "main"
Cohesion: 0.07
Nodes (47): functionfs_send_event_packet(), backend_for_type(), backend_type_config_str(), backend_type_name(), BackendType, BACKEND_FUNCTIONFS, BACKEND_KERNEL, BACKEND_KERNEL_USB (+39 more)

### Community 34 - "TEST_F"
Cohesion: 0.12
Nodes (3): usb_hid_transport_start(), TEST_F(), UsbTransportTest

### Community 35 - "steps"
Cohesion: 0.12
Nodes (22): runs-on, steps, jobs, clang-tidy, lint, python, runs-on, steps (+14 more)

### Community 36 - "InputState"
Cohesion: 0.10
Nodes (21): decode_touch_point(), InputState, accel, buttons, dpad, gyro, has_motion, has_touch (+13 more)

### Community 37 - "trayicon.cpp"
Cohesion: 0.09
Nodes (4): main(), appletIcon(), TrayIcon::buildMenu(), TrayIcon::TrayIcon()

### Community 38 - "TEST_F"
Cohesion: 0.15
Nodes (3): AtomicWrite, dir_, TEST_F()

### Community 39 - "scenario_from"
Cohesion: 0.14
Nodes (4): scenario_from(), ParsingTest, VariablesTest, count_steps()

### Community 40 - "inputmonitor.cpp"
Cohesion: 0.18
Nodes (7): InputMonitor::clearStates(), InputMonitor::dpadName(), InputMonitor::measure(), InputMonitor::note(), InputMonitor::onReadable(), InputMonitor::tryConnect(), InputMonitor::InputMonitor()

### Community 41 - "dualsense_input_report"
Cohesion: 0.11
Nodes (18): dualsense_input_report, accel, buttons, gyro, points, reserved, reserved2, reserved3 (+10 more)

### Community 42 - "TrayHost"
Cohesion: 0.09
Nodes (14): TrayHost::giveUpWaiting(), TrayHost::recheck(), TrayHost::setAvailable(), TrayHost::settle(), TrayHost::start(), TrayHost::statusNotifierHostRegistered(), TrayHost, m_available (+6 more)

### Community 43 - "unistd"
Cohesion: 0.14
Nodes (6): set_error(), write_all(), write_file_atomic(), Clock, Clock, write_output()

### Community 45 - "DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)"
Cohesion: 0.16
Nodes (16): Controller body outline (g3285), D-pad (g3242 / clipPath3233), Face buttons cross/circle/square/triangle (g3229 group), Dot cluster glyphs (g3982, path3864 series), Inkscape 0.48.1 origin, docname 'Dualshock 4 plain Layout', Vector-path text labels (text4575, text4575-2), DualShock 4 plain layout diagram (SVG, 600x400, Inkscape), Left analog stick (g3262) (+8 more)

### Community 46 - "helpers.py"
Cohesion: 0.24
Nodes (3): CliTest, run_cli(), scenario_file()

### Community 47 - "usb_hid_transport_open"
Cohesion: 0.23
Nodes (13): device_still_present(), find_hid_interface(), is_own_virtual_usb_device(), usb_hid_transport_open(), libusb_device, libusb_free_config_descriptor(), libusb_free_device_list(), libusb_get_active_config_descriptor() (+5 more)

### Community 48 - "singleinstance.cpp"
Cohesion: 0.11
Nodes (8): SingleInstance::listen(), SingleInstance::notifyRunningInstance(), SingleInstance::socketPath(), ensurePrivateDirectory(), SingleInstance, m_server, public, SingleInstance::SingleInstance()

### Community 51 - "Button"
Cohesion: 0.13
Nodes (15): Button, kBtnCircle, kBtnCross, kBtnL1, kBtnL2, kBtnL3, kBtnOptions, kBtnPs (+7 more)

### Community 52 - "steps.py"
Cohesion: 0.14
Nodes (3): StreamProcessTest, stream_process(), RoundRestart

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

### Community 58 - "TEST"
Cohesion: 0.14
Nodes (7): parse(), Parsed, bus, ok, product, vendor, TEST()

### Community 59 - "jobs"
Cohesion: 0.17
Nodes (12): jobs, performance, security-static, smoke-sanity, unit, needs, runs-on, needs (+4 more)

### Community 60 - "ds4t-vhid.c"
Cohesion: 0.15
Nodes (7): ds4t_control_device(), ds4t_vhid_core(), ds4t_vhid_front_input(), ds4t_vhid_front_start(), ds4t_vhid_output_report(), ds4t_vhid_parse(), ds4t_vhid_raw_request()

### Community 61 - "libusb_stub.cpp"
Cohesion: 0.17
Nodes (20): usb_hid_transport_close(), Clock, last_feature_set(), libusb_attach_kernel_driver(), libusb_claim_interface(), libusb_close(), libusb_context, libusb_control_transfer() (+12 more)

### Community 62 - "Security findings register"
Cohesion: 0.20
Nodes (10): H2 control socket access policy (SO_PEERCRED, ds4-translator group), L5 systemd service sandboxing, M3 USB watchdog use-after-free, Security findings register, ds4-ctl runtime control utility, ds4-translator daemon, Test suite (make test targets), ds4-translator-ui Qt target (+2 more)

### Community 63 - "fake-pad.c"
Cohesion: 0.14
Nodes (9): answer_get_report(), crc32_seeded(), create_device(), handle_events(), main(), send_input(), sleep_ms(), uhid_write() (+1 more)

### Community 64 - "Hide methods (legacy/unbind/unlink)"
Cohesion: 0.27
Nodes (10): hid-generic swap, Hide methods (legacy/unbind/unlink), MAC squat, Unlink of /dev nodes and reapply sweep, Workaround stack the module would replace, Physical controller hiding, hid-bpf-probe feasibility spike, HID-BPF hid_device_event swallow and ringbuf mirror (+2 more)

### Community 65 - "hid-bpf-transport.cpp"
Cohesion: 0.15
Nodes (17): bpf_object_path(), find_hidraw_node(), find_pinned_ringbuf(), hid_bpf_transport_close(), hid_bpf_transport_open(), log_write_error(), on_ringbuf_report(), pump_thread_fn() (+9 more)

### Community 66 - "TimingStats"
Cohesion: 0.20
Nodes (9): TimingStats, interval_max_us, interval_mean_us, interval_min_us, latency_max_us, latency_mean_us, reports, window_us (+1 more)

### Community 67 - "functionfs-backend.c"
Cohesion: 0.14
Nodes (20): build_feature_report(), build_ffs_descriptors(), build_ffs_strings(), ensure_configfs_mounted(), ep0_loop(), functionfs_close(), functionfs_init(), functionfs_send_input_report() (+12 more)

### Community 68 - "steps"
Cohesion: 0.22
Nodes (8): description, name, runs, steps, using, name, run, shell

### Community 70 - "compatibility"
Cohesion: 0.25
Nodes (8): needs, runs-on, strategy, compatibility, compiler, os, fail-fast, matrix

### Community 71 - "ds4-translator README"
Cohesion: 0.20
Nodes (12): pacman repository landing page, arch-repo release CI job and GitHub Pages deploy, Arch pacman repository setup, Package signing with release subkey, Backend selection (uhid vs functionfs), Known issues (Steam MAC, BT auth popup), ds4-translator README, USB priority live hot-swap (+4 more)

### Community 72 - "OutputState"
Cohesion: 0.25
Nodes (8): format_output_line(), OutputState, blue, green, red, rumble_left, rumble_right, parse_output()

### Community 73 - "How DS4-Translator Works"
Cohesion: 0.33
Nodes (7): FunctionFS backend, How DS4-Translator Works, Haptics rumble heuristic, Emulation type none, udev hide rules (72-ds4-translator-hide.rules), Virtual controller identity and feature reports, Light bar flash passthrough

### Community 74 - "test_usb_transport.cpp"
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

### Community 79 - "Bluetooth HID authorization prompt screenshot"
Cohesion: 0.50
Nodes (5): Buttons: Always accept, Accept, Deny, DS4 controller Bluetooth pairing authorization step, Human Interface Device Service (HID), Bluetooth HID authorization prompt screenshot, Wireless Controller (74:E7:D6:3A:47:E8)

### Community 81 - "ds4t-chardev.c"
Cohesion: 0.10
Nodes (19): ds4t_dbg_show(), ds4t_debugfs_exit(), ds4t_debugfs_init(), ds4t_feature_request(), ds4t_get_calibration(), ds4t_ioctl(), ds4t_pad_find(), ds4t_pad_get() (+11 more)

### Community 82 - "FakePad"
Cohesion: 0.13
Nodes (13): FakePad, answer_mode_read, last_target, mode_was_permanent_during_store, open_device, reject_sets, result, selected_offset (+5 more)

### Community 83 - "time"
Cohesion: 0.15
Nodes (12): buzz_evdev(), buzz_hidraw(), main(), read_text(), steam_pad(), sysfs_nodes(), connect(), fuzz() (+4 more)

### Community 85 - "compatibility-arch"
Cohesion: 0.50
Nodes (4): container, needs, runs-on, compatibility-arch

### Community 86 - "ds4t-driver.c"
Cohesion: 0.13
Nodes (16): ds4t_pad_alloc(), ds4t_pad_register(), ds4t_control_release(), ds4t_mac_ignored(), ds4t_attached(), ds4t_bus_event(), ds4t_detach(), ds4t_is_emulated() (+8 more)

### Community 88 - "Source"
Cohesion: 0.50
Nodes (3): Source, Physical, Virtual

### Community 90 - "security"
Cohesion: 0.67
Nodes (3): security, needs, runs-on

### Community 91 - "TEST"
Cohesion: 0.17
Nodes (16): ds4t_build_ds4(), ds4t_build_dualsense(), ds4t_calibration_to_usb_layout(), ds4t_crc32(), ds4t_decode_ds4_battery(), ds4t_encode_dualsense_battery(), ds4t_parse_input(), ds4t_parse_output() (+8 more)

### Community 92 - "CalibrationController"
Cohesion: 0.05
Nodes (22): CalibrationController, m_actions, m_coverage, m_instruction, m_ipc, m_keepRotatingHint, m_message, m_pauseTimer (+14 more)

### Community 94 - "virtual-check.c"
Cohesion: 0.20
Nodes (12): abs_value(), fill_injected(), get_fail_nth(), hidraw_rumble(), main(), open_event_node(), print_state(), read_features() (+4 more)

### Community 95 - "ioctl"
Cohesion: 0.22
Nodes (16): driver_transport_destroy_virtual(), driver_transport_get_feature(), driver_transport_set_feature(), hidraw_get_feature(), do_calibration(), do_control(), do_feature_get(), do_feature_set() (+8 more)

### Community 101 - "capture_physical_features_hidraw"
Cohesion: 0.24
Nodes (12): driver_transport_get_calibration(), functionfs_set_calibration(), functionfs_set_ds4_firmware(), capture_physical_features_hidraw(), capture_physical_features_usb(), clear_physical_firmware(), load_physical_calibration(), remember_physical_mac() (+4 more)

### Community 102 - "closedir"
Cohesion: 0.38
Nodes (10): find_udc(), hid_id_by_mac(), open_hidraw_by_mac(), closedir(), get_tracked_dir(), is_interesting_dir(), opendir(), readdir() (+2 more)

### Community 103 - "plan"
Cohesion: 0.22
Nodes (4): PlanTest, _Lenient, plan(), walk()

### Community 104 - "ipc-client.h"
Cohesion: 0.16
Nodes (6): StatusField, key, value, LLVMFuzzerTestOneInput(), write_hid_driver_sysfs(), write_hid_driver_sysfs_for()

### Community 105 - "dualshock4_input_report_bt"
Cohesion: 0.25
Nodes (8): dualshock4_input_report_bt, common, crc32, num_touch_reports, report_id, reserved, reserved2, touch_reports

### Community 106 - "dualsense_touch_point"
Cohesion: 0.33
Nodes (6): dualsense_touch_point, contact, x_hi, x_lo, y_hi, y_lo

### Community 107 - "dualshock4_input_report_usb"
Cohesion: 0.33
Nodes (6): dualshock4_input_report_usb, common, num_touch_reports, report_id, reserved, touch_reports

### Community 108 - "Debugging and Interceptor Guide"
Cohesion: 0.40
Nodes (5): Bluetooth HID session teardown (BlueZ send buffer overrun), Debugging and Interceptor Guide, ds4-ctl status diagnostics, libds4-intercept (LD_PRELOAD tracer), Bluetooth audio output reports

### Community 109 - "kernel.yml"
Cohesion: 0.20
Nodes (9): jobs, name, on, pull_request, push, permissions, contents, branches (+1 more)

### Community 112 - "StickCoverage"
Cohesion: 0.13
Nodes (11): StickCoverage::progress(), StickCoverage, kBuckets, kBucketsForCircle, kMinRadius, kTargetCircles, m_sticks, Stick (+3 more)

### Community 114 - "test-hotswap.sh"
Cohesion: 0.21
Nodes (11): cleanup_hotswap(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, DS4_TEST_UHID_USB_IS_PHYSICAL, phys_binds(), scenario(), test-hotswap.sh script (+3 more)

### Community 117 - "ds4t-control.c"
Cohesion: 0.11
Nodes (19): ds4t_pad_put(), ds4t_pad_unregister(), ds4t_release(), ds4t_control_create_virtual(), ds4t_control_inject(), ds4t_control_ioctl(), ds4t_control_link_virtual(), ds4t_control_set_ignore_mac() (+11 more)

### Community 118 - "test_ipc_transport.cpp"
Cohesion: 0.19
Nodes (6): FakeDaemon, dir_, handler_, listen_fd_, thread_, read_command()

### Community 119 - "TEST"
Cohesion: 0.32
Nodes (3): ns_per_op(), report(), TEST()

### Community 120 - "lib.sh"
Cohesion: 0.21
Nodes (9): bound_driver(), check(), check_no_splat(), cleanup(), hid_dev_by_mac(), nok(), ok(), lib.sh script (+1 more)

### Community 121 - "scenario.py"
Cohesion: 0.19
Nodes (14): _argv(), check_variables(), texts(), visit(), _expand_steps(), load(), _number(), _parse_guard() (+6 more)

### Community 122 - "test_kernel_translate.cpp"
Cohesion: 0.22
Nodes (9): bt_report(), daemon_parse_bt(), daemon_parse_usb(), DaemonView, common, num_touch, touch, expect_same() (+1 more)

### Community 124 - "string"
Cohesion: 0.09
Nodes (18): BtSuppression, Ops, exists, usb_present, config_path(), driver_dev_dir(), driver_module_dir(), from_env() (+10 more)

### Community 125 - "udev-spoof.c"
Cohesion: 0.31
Nodes (7): init_functions(), is_virtual_sony_controller(), next_uevent_buffer(), udev_device_get_parent_with_subsystem_devtype(), udev_device_get_subsystem(), udev_device_get_sysattr_value(), virtual_mac_serial()

### Community 126 - "test-binder.sh"
Cohesion: 0.24
Nodes (8): run-suites.sh script, wanted(), attach(), detach(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-binder.sh script

### Community 127 - "test-gadget.sh"
Cohesion: 0.35
Nodes (10): cleanup_gadget(), occupy_udc(), release_udc(), test-gadget.sh script, sony_usb_dev(), start_virtual(), stop_virtual(), usb_attr_is() (+2 more)

### Community 128 - "test-virtual.sh"
Cohesion: 0.31
Nodes (7): DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-virtual.sh script, start_virtual(), stop_virtual(), wait_virtual()

### Community 129 - "test_udev_spoof.cpp"
Cohesion: 0.22
Nodes (10): fake_parent(), is_tagged(), physical_ds4(), udev_device, devpath, pid, uevent, vid (+2 more)

### Community 130 - "hid-ds4-translator (kernel module)"
Cohesion: 0.29
Nodes (7): Build, hid-ds4-translator (kernel module), Install with DKMS, Lint and static analysis, Secure Boot, Test without hardware, Try it

### Community 131 - "rules"
Cohesion: 0.33
Nodes (5): rules, self-repository, superfluous-actions, disable, ignore

### Community 132 - "ReadStatus"
Cohesion: 0.40
Nodes (5): ReadStatus, Again, Data, Eof, Error

### Community 133 - "TEST"
Cohesion: 0.23
Nodes (4): ds4_report(), ds5_report(), parse(), TEST()

### Community 134 - "StickCircularity"
Cohesion: 0.23
Nodes (8): StickCircularity, kBuckets, kMinRadius, m_max, State, circles, filled, filled_count

### Community 135 - "integration"
Cohesion: 0.67
Nodes (3): needs, runs-on, integration

### Community 139 - "broker.py"
Cohesion: 0.16
Nodes (7): serve_lines(), ServeTest, BadRequest, _execute(), _send(), serve(), _validate()

### Community 142 - "cli.py"
Cohesion: 0.16
Nodes (9): build_parser(), builtin_variables(), cmd_check(), cmd_list(), cmd_run(), load_scenario(), main(), resolve() (+1 more)

### Community 145 - "steps"
Cohesion: 0.20
Nodes (10): container, name, runs-on, steps, build, name, run, uses (+2 more)

### Community 153 - "interrupt_transfer"
Cohesion: 0.31
Nodes (7): cancel_active_transfer(), interrupt_transfer(), transfer_status_to_error(), libusb_alloc_transfer(), libusb_cancel_transfer(), libusb_free_transfer(), libusb_submit_transfer()

### Community 154 - "vector"
Cohesion: 0.23
Nodes (13): build_calibrate(), build_set_hide_method(), build_set_mac_squat(), calibration_target_values(), check_value(), contains(), hide_method_values(), is_valid_hide_method() (+5 more)

### Community 155 - "TEST"
Cohesion: 0.13
Nodes (6): normalise(), turn_of(), axis(), circle_into(), TEST(), turn()

### Community 156 - "RootBroker"
Cohesion: 0.21
Nodes (3): RootBrokerTest, BrokerError, RootBroker

### Community 157 - "CalibrationTarget"
Cohesion: 0.36
Nodes (9): build_calibration_command(), calibration_target_name(), CalibrationTarget, CAL_STICK_CENTER, CAL_STICK_RANGE, CAL_TRIGGERS, read_status(), stick_target() (+1 more)

### Community 158 - "calibrationcontroller.cpp"
Cohesion: 0.18
Nodes (6): CalibrationController::CalibrationController(), CalibrationController::targets(), CalibrationController::cancel(), CalibrationController::resetController(), CalibrationController::runNext(), toStringList()

### Community 159 - "HideMethod"
Cohesion: 0.28
Nodes (9): hide_method_config_str(), hide_method_from_str(), hide_method_is_unbind_family(), HideMethod, HIDE_METHOD_DRIVER, HIDE_METHOD_LEGACY, HIDE_METHOD_UNBIND, HIDE_METHOD_UNLINK (+1 more)

### Community 160 - "Action"
Cohesion: 0.20
Nodes (10): Action, Kind, Command, Pause, Prompt, Rotate, Store, page (+2 more)

### Community 161 - "PhysicalFeatureIo"
Cohesion: 0.29
Nodes (7): physical_feature_path(), PhysicalFeatureIo, fd_, Path, Driver, Hidraw, UsbTransport

### Community 162 - "Ds4Output"
Cohesion: 0.25
Nodes (8): Ds4Output, b, flash_off, flash_on, g, motor_left, motor_right, r

### Community 165 - "FakePad"
Cohesion: 0.29
Nodes (4): FakePad, accepts_set, answers, sent

### Community 175 - "calibration.h"
Cohesion: 0.40
Nodes (4): CalibrationStep, CAL_STEP_SAMPLE, CAL_STEP_START, CAL_STEP_STORE

### Community 176 - "controller_values"
Cohesion: 0.40
Nodes (5): backend_values(), build_set_backend(), controller_values(), is_valid_backend(), is_valid_controller()

## Knowledge Gaps
- **456 isolated node(s):** `public`, `m_watcher`, `m_pollTimer`, `m_graceTimer`, `m_available` (+451 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1197 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **51 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `InputMonitor` connect `Qt UI model (DS4 settings)` to `TimingStats`, `InputMonitor::disconnectStream`, `InputState`, `inputmonitor.h`, `OutputState`, `inputmonitor.cpp`, `Button`, `Source`, `.selected`?**
  _High betweenness centrality (0.092) - this node is a cross-community bridge._
- **Are the 35 inferred relationships involving `TEST()` (e.g. with `backend_values()` and `build_calibrate()`) actually correct?**
  _`TEST()` has 35 INFERRED edges - model-reasoned connections that need verification._
- **What connects `public`, `m_watcher`, `m_pollTimer` to the rest of the system?**
  _456 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Result` be split into smaller, more focused modules?**
  _Cohesion score 0.10285714285714286 - nodes in this community are weakly interconnected._
- **Why does `close()` connect `intercept.c` to `hid-bpf-transport.cpp`, `main`, `functionfs-backend.c`, `InputMonitor::disconnectStream`, `TEST_F`, `inputmonitor.cpp`, `unistd`, `ds4-ctl CLI`, `UI IPC client`, `TEST`, `src/main.cpp`, `libusb_stub.cpp`, `ipc-client.cpp`, `test_ipc_transport.cpp`, `virtual-check.c`, `TEST_F`, `ioctl`, `fake-pad.c`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Are the 23 inferred relationships involving `TEST()` (e.g. with `build_ds4_output_report()` and `build_gip_input_report()`) actually correct?**
  _`TEST()` has 23 INFERRED edges - model-reasoned connections that need verification._
- **Should `Qt UI model (DS4 settings)` be split into smaller, more focused modules?**
  _Cohesion score 0.03278688524590164 - nodes in this community are weakly interconnected._