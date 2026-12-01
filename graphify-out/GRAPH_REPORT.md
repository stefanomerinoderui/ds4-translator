# Graph Report - ds4-translator  (2026-12-01)

## Corpus Check
- 163 files · ~183,640 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 42 file(s) not represented in the graph (top: .qml 16, (none) 9, .toml 5)
- WARNING: 42 of 210 files seen (20%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3040 nodes · 5830 edges · 215 communities (137 shown, 78 thin omitted)
- Extraction: 88% EXTRACTED · 12% INFERRED · 0% AMBIGUOUS · INFERRED: 672 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `5d7b5c6a`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Result
- Qt UI model (DS4 settings)
- CircularityTest
- Translation unit tests
- TEST
- deploy-arch-repo
- ds4t-gadget.c
- TEST_F
- dualshock4_input_report_common
- Executor
- intercept.c
- Hardware verify.sh
- DaemonController (UI)
- ds4-ctl CLI
- CablePairTest
- UI IPC client
- libudev stub tests
- src/main.cpp
- hid-bpf/hid_bpf_helpers.h
- USB HID transport (libusb)
- ds4t-vcore.c
- TEST
- calibration.cpp
- BtOutputPacer
- AppController (UI)
- FunctionFSDevice
- TrayIcon
- hid-unbind-detect.cpp
- driver-transport.cpp
- Console
- daemoncontroller.cpp
- steps
- ds4t-translate.c
- TEST_F
- steps
- InputState
- ui/src/main.cpp
- TEST_F
- scenario_from
- inputmonitor.cpp
- PhysicalNode
- TrayHost
- unistd
- DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)
- helpers.py
- libusb_stub.cpp
- singleinstance.cpp
- milliseconds
- appcontroller.cpp
- Button
- QString
- Button
- tests.yml
- with
- DualShock 4 base layout diagram (unlabelled SVG)
- pairing.cpp
- TEST
- jobs
- ds4t-vhid.c
- libusb_stub.cpp
- Security findings register
- unistd
- Hide methods (legacy/unbind/unlink)
- hid-bpf-transport.cpp
- TimingStats
- scenario.py
- steps
- IncludeTest
- compatibility
- technical-details.md
- OutputState
- How DS4-Translator Works
- Controls
- technical-details.md
- ds4t_info
- ds4t_virtual
- TEST
- Bluetooth HID authorization prompt screenshot
- TEST
- ds4t-chardev.c
- ds4t_input
- functionfs_handle_aio
- static_checks.sh
- compatibility-arch
- ds4t-driver.c
- bisect-capabilities.sh
- Source
- ds4-ctl-completion.bash
- security
- ds4t-translate.c
- CalibrationController
- simulate_arch_release.sh
- virtual-check.c
- ioctl
- rebind-unbound-controllers.sh
- bt-disconnect.sh
- build.sh
- InputMonitor::disconnectStream
- Graphify usage rules
- ControllerType
- TEST
- steps.py
- TEST_F
- broker.py
- SyntheticState
- Technical Details, Backends & Development
- test-xbox.sh
- UI
- StickCoverage
- test-hotswap.sh
- cli.py
- stdint
- ds4t-control.c
- translate.cpp
- ds4t-vcore.h
- lib.sh
- QStringList
- udev-spoof.c
- HideMethod
- test-binder.sh
- test-gadget.sh
- test-virtual.sh
- driver_transport_open
- hid-ds4-translator (kernel module)
- rules
- functionfs_init
- TEST
- translate.h
- integration
- analyze.sh
- run-vm.sh
- test-faults.sh
- kernel-vm
- Dynamic workflows with `run_workflow`
- test_steps.py
- PhysicalFeatureIo
- ds4t_virtual_cfg
- interrupt_transfer
- vector
- TEST
- HideMethod
- ReadStatus
- calibrationcontroller.cpp
- BackendType
- Action
- TEST
- TrayIcon::summary
- toStringList
- extract_bits
- test_functionfs_aio.cpp
- DaemonController::DaemonController
- DriverVirtualType
- ipc-client.h
- with
- paths.h
- build-and-release
- release.yml
- check-config.sh
- string

## God Nodes (most connected - your core abstractions)
1. `InputMonitor` - 109 edges
2. `TEST()` - 90 edges
3. `main()` - 79 edges
4. `DaemonController` - 75 edges
5. `CalibrationController` - 67 edges
6. `TEST()` - 66 edges
7. `close()` - 48 edges
8. `AppController` - 45 edges
9. `ioctl()` - 43 edges
10. `TransportState` - 34 edges

## Surprising Connections (you probably didn't know these)
- `Reading earlier conversation steps` --references--> `Step`  [INFERRED]
  skills/system/run-workflow/SKILL.md → tools/hwtest/hwtest/scenario.py
- `Architecture & Protocol Internals` --references--> `emit_neutral_report()`  [INFERRED]
  docs/technical-details.md → src/main.cpp
- `TEST()` --calls--> `dpad_name()`  [INFERRED]
  tests/unit/test_ipc_protocol.cpp → src/ipc-client.cpp
- `LLVMFuzzerTestOneInput()` --calls--> `parse_hid_id()`  [INFERRED]
  tests/fuzz/fuzz_parsers.cpp → src/hid-unbind-detect.cpp
- `IncludeTest` --uses--> `ScenarioError`  [INFERRED]
  tests/hwtest/test_scenario.py → tools/hwtest/hwtest/scenario.py

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Arch package release and signing pipeline** — packaging_arch_readme_pacman_repository, packaging_arch_readme_arch_repo_ci, packaging_arch_readme_signing, packaging_arch_index_pacman_repo_page [EXTRACTED 1.00]
- **Mechanisms for hiding the Bluetooth physical pad** — docs_how_it_works_hide_methods, docs_how_it_works_hid_generic_swap, docs_how_it_works_mac_squat, docs_how_it_works_unlink_nodes [EXTRACTED 1.00]

## Communities (215 total, 78 thin omitted)

### Community 0 - "Result"
Cohesion: 0.10
Nodes (11): FakeRunner, FakeUI, GuardTest, PromptTest, RepeatTest, RestoreTest, run_scenario(), RunStepTest (+3 more)

### Community 1 - "Qt UI model (DS4 settings)"
Cohesion: 0.03
Nodes (21): InputMonitor, kSourceCount, m_accumulated, m_active, m_allSources, m_buffer, m_connectionNote, m_fd (+13 more)

### Community 2 - "CircularityTest"
Cohesion: 0.08
Nodes (14): StickCircularity, kBuckets, kMinRadius, m_max, State, circles, filled, filled_count (+6 more)

### Community 4 - "TEST"
Cohesion: 0.05
Nodes (9): as_input(), bluetooth_calibration_report(), build_gip(), build_xbox360(), fill_payload(), le16(), make_firmware_report(), neutral() (+1 more)

### Community 5 - "deploy-arch-repo"
Cohesion: 0.17
Nodes (12): cancel-in-progress, group, concurrency, environment, needs, permissions, runs-on, name (+4 more)

### Community 6 - "ds4t-gadget.c"
Cohesion: 0.05
Nodes (52): container, name, runs-on, steps, jobs, build, name, on (+44 more)

### Community 7 - "TEST_F"
Cohesion: 0.12
Nodes (5): ds4_add(), TEST_F(), uevent(), UeventFeed, fds_

### Community 8 - "dualshock4_input_report_common"
Cohesion: 0.10
Nodes (18): dualshock4_input_report_common, accel, buttons, gyro, reserved2, reserved3, rx, ry (+10 more)

### Community 9 - "Executor"
Cohesion: 0.14
Nodes (9): Step, substitute(), Executor, hit(), probe(), Outcome, Runner, StepFailed (+1 more)

### Community 10 - "intercept.c"
Cohesion: 0.18
Nodes (26): classify_path(), decode_evdev_ioctl(), decode_hidraw_ioctl(), decode_ioctl(), dev_type_str(), dup(), dup2(), dup3() (+18 more)

### Community 11 - "Hardware verify.sh"
Cohesion: 0.07
Nodes (31): expect(), expect_includes(), run_cases(), test_completion.sh script, check_virtual_node(), find_virtual_hidraw(), sandbox_errors(), verify.sh script (+23 more)

### Community 12 - "DaemonController (UI)"
Cohesion: 0.05
Nodes (25): DaemonController::beginInteraction(), DaemonController::endInteraction(), DaemonController, m_activeBackend, m_buildError, m_connectionType, m_ds4Backend, m_ds4Name (+17 more)

### Community 13 - "ds4-ctl CLI"
Cohesion: 0.11
Nodes (37): button_names_joined(), ButtonSpec, bit, dpad, name, calibrate_step(), calibrate_stick_center(), calibrate_triggers() (+29 more)

### Community 14 - "CablePairTest"
Cohesion: 0.09
Nodes (9): CablePairTest, dir, key, pad, FakePad, accepts_set, answers, sent (+1 more)

### Community 15 - "UI IPC client"
Cohesion: 0.09
Nodes (15): IpcClient::closeConnection(), IpcClient::isBusy(), IpcClient::onReadable(), IpcClient::onTimeout(), IpcClient::startNext(), IpcClient, IpcClient::IpcClient(), m_buffer (+7 more)

### Community 16 - "libudev stub tests"
Cohesion: 0.09
Nodes (14): fake_parent(), is_tagged(), physical_ds4(), TEST(), udev_device, devpath, pid, uevent (+6 more)

### Community 17 - "src/main.cpp"
Cohesion: 0.07
Nodes (52): driver_transport_destroy_virtual(), functionfs_aio_fd(), apply_virtual_output(), create_virtual_device(), destroy_virtual_device(), device_node_sysfs_path(), discard_pending_bt_output(), drain_stale_reports() (+44 more)

### Community 18 - "hid-bpf/hid_bpf_helpers.h"
Cohesion: 0.07
Nodes (17): extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG(), bluez_ds4_device_info(), build_ds4_pairing_report(), cable_pair(), choose_adapter() (+9 more)

### Community 19 - "USB HID transport (libusb)"
Cohesion: 0.08
Nodes (26): abort_transport(), feature_control_transfer(), find_transport(), on_transfer_done(), TransportState, active_transfer, bus_number, ctx (+18 more)

### Community 20 - "ds4t-vcore.c"
Cohesion: 0.11
Nodes (29): ds4t_pad_find(), ds4t_pad_get(), ds4t_pad_put(), ds4t_pad_unregister(), ds4t_release(), ds4t_control_link_virtual(), ds4t_remove(), ds4t_gadget_ep0_complete() (+21 more)

### Community 21 - "TEST"
Cohesion: 0.12
Nodes (10): connect_socket(), errno_text(), read_available(), send_command(), set_non_blocking(), set_timeout(), trim_response(), write_all() (+2 more)

### Community 22 - "calibration.cpp"
Cohesion: 0.21
Nodes (24): build_calibration_command(), build_flash_mode_report(), build_flash_select_report(), build_reset_report(), calibration_run_step(), calibration_target_name(), CalibrationTarget, CAL_STICK_CENTER (+16 more)

### Community 23 - "BtOutputPacer"
Cohesion: 0.08
Nodes (20): BtOutputPacer, cond_, kMinInterval, last_write_, mutex_, pending_, pending_fd_, pending_state_ (+12 more)

### Community 24 - "AppController (UI)"
Cohesion: 0.07
Nodes (9): AppController, m_autostartEnabled, m_closeToTray, m_settingsError, m_startHidden, m_startMinimized, m_trayAvailable, m_trayEnabled (+1 more)

### Community 25 - "FunctionFSDevice"
Cohesion: 0.06
Nodes (29): FunctionFSDevice, aio_ctx, aio_eventfd, configured, device_open, enable_gen, ep0_fd, ep0_thread (+21 more)

### Community 27 - "TrayIcon"
Cohesion: 0.08
Nodes (14): AppController, appletIcon(), TrayIcon::buildMenu(), DaemonController, TrayIcon, m_app, m_daemon, m_menu (+6 more)

### Community 28 - "hid-unbind-detect.cpp"
Cohesion: 0.36
Nodes (10): hid_bus_scan_existing(), hid_devpath_is_own_virtual(), hid_id_env_matches_ds4(), hid_id_sysfs_matches_ds4(), hid_id_unbind(), hid_uevent_monitor_read(), hid_uevent_sender_is_kernel(), is_ds4_vid_pid_bus() (+2 more)

### Community 29 - "driver-transport.cpp"
Cohesion: 0.17
Nodes (13): driver_transport_attach(), driver_transport_available(), driver_transport_claim(), driver_transport_detach(), driver_transport_get_calibration(), driver_transport_inject(), driver_transport_module_instance(), driver_transport_set_ignore_mac() (+5 more)

### Community 31 - "daemoncontroller.cpp"
Cohesion: 0.26
Nodes (4): DaemonController::identify(), DaemonController::refreshStatus(), DaemonController::resetLed(), isHardwareTest()

### Community 32 - "steps"
Cohesion: 0.09
Nodes (22): runs-on, steps, jobs, analyze, name, on, pull_request, push (+14 more)

### Community 33 - "ds4t-translate.c"
Cohesion: 0.15
Nodes (31): ds4_feature(), ds4t_build_ds4(), ds4t_build_dualsense(), ds4t_build_feature(), ds4t_build_gip(), ds4t_build_gip_guide(), ds4t_build_pad_output(), ds4t_build_xbox360() (+23 more)

### Community 34 - "TEST_F"
Cohesion: 0.12
Nodes (3): usb_hid_transport_start(), TEST_F(), UsbTransportTest

### Community 35 - "steps"
Cohesion: 0.12
Nodes (22): runs-on, steps, jobs, clang-tidy, lint, python, runs-on, steps (+14 more)

### Community 36 - "InputState"
Cohesion: 0.08
Nodes (24): decode_buttons(), decode_touch_point(), format_state_line(), InputState, accel, buttons, dpad, gyro (+16 more)

### Community 38 - "TEST_F"
Cohesion: 0.15
Nodes (3): AtomicWrite, dir_, TEST_F()

### Community 39 - "scenario_from"
Cohesion: 0.12
Nodes (5): scenario_from(), ParsingTest, VariablesTest, PlanTest, count_steps()

### Community 40 - "inputmonitor.cpp"
Cohesion: 0.18
Nodes (7): InputMonitor::clearStates(), InputMonitor::dpadName(), InputMonitor::measure(), InputMonitor::note(), InputMonitor::onReadable(), InputMonitor::tryConnect(), InputMonitor::InputMonitor()

### Community 41 - "PhysicalNode"
Cohesion: 0.18
Nodes (8): PhysicalNode, fd, is_grabbed, is_unlinked, orig_gid, orig_mode, orig_uid, rdev

### Community 42 - "TrayHost"
Cohesion: 0.08
Nodes (14): TrayHost::giveUpWaiting(), TrayHost::recheck(), TrayHost::setAvailable(), TrayHost::settle(), TrayHost::start(), TrayHost::statusNotifierHostRegistered(), TrayHost, m_available (+6 more)

### Community 43 - "unistd"
Cohesion: 0.15
Nodes (5): set_error(), write_all(), write_file_atomic(), Clock, Clock

### Community 45 - "DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)"
Cohesion: 0.16
Nodes (16): Controller body outline (g3285), D-pad (g3242 / clipPath3233), Face buttons cross/circle/square/triangle (g3229 group), Dot cluster glyphs (g3982, path3864 series), Inkscape 0.48.1 origin, docname 'Dualshock 4 plain Layout', Vector-path text labels (text4575, text4575-2), DualShock 4 plain layout diagram (SVG, 600x400, Inkscape), Left analog stick (g3262) (+8 more)

### Community 46 - "helpers.py"
Cohesion: 0.23
Nodes (3): CliTest, run_cli(), scenario_file()

### Community 47 - "libusb_stub.cpp"
Cohesion: 0.23
Nodes (11): device_still_present(), find_hid_interface(), is_own_virtual_usb_device(), libusb_device, libusb_free_config_descriptor(), libusb_free_device_list(), libusb_get_active_config_descriptor(), libusb_get_bus_number() (+3 more)

### Community 48 - "singleinstance.cpp"
Cohesion: 0.12
Nodes (8): SingleInstance::listen(), SingleInstance::notifyRunningInstance(), SingleInstance::socketPath(), ensurePrivateDirectory(), SingleInstance, m_server, public, SingleInstance::SingleInstance()

### Community 49 - "milliseconds"
Cohesion: 0.13
Nodes (5): FunctionFsAioTest, dev_, out_pipe_, pipe_, TEST_F()

### Community 50 - "appcontroller.cpp"
Cohesion: 0.17
Nodes (3): AppController::AppController(), AppController::autostartEntryExists(), AppController::autostartFilePath()

### Community 51 - "Button"
Cohesion: 0.13
Nodes (15): Button, kBtnCircle, kBtnCross, kBtnL1, kBtnL2, kBtnL3, kBtnOptions, kBtnPs (+7 more)

### Community 52 - "QString"
Cohesion: 0.18
Nodes (10): env, KERNEL_SHA256, KERNEL_VERSION, jobs, name, on, workflow_call, workflow_dispatch (+2 more)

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

### Community 57 - "pairing.cpp"
Cohesion: 0.14
Nodes (3): StreamProcessTest, stream_process(), RoundRestart

### Community 58 - "TEST"
Cohesion: 0.14
Nodes (7): parse(), Parsed, bus, ok, product, vendor, TEST()

### Community 59 - "jobs"
Cohesion: 0.17
Nodes (12): jobs, performance, security-static, smoke-sanity, unit, needs, runs-on, needs (+4 more)

### Community 60 - "ds4t-vhid.c"
Cohesion: 0.19
Nodes (7): ds4t_control_device(), ds4t_vhid_core(), ds4t_vhid_front_input(), ds4t_vhid_front_start(), ds4t_vhid_output_report(), ds4t_vhid_parse(), ds4t_vhid_raw_request()

### Community 61 - "libusb_stub.cpp"
Cohesion: 0.17
Nodes (22): usb_hid_transport_close(), usb_hid_transport_open(), Clock, last_feature_set(), libusb_attach_kernel_driver(), libusb_claim_interface(), libusb_close(), libusb_context (+14 more)

### Community 62 - "Security findings register"
Cohesion: 0.12
Nodes (19): H2 control socket access policy (SO_PEERCRED, ds4-translator group), L5 systemd service sandboxing, M3 USB watchdog use-after-free, Security findings register, pacman repository landing page, arch-repo release CI job and GitHub Pages deploy, Arch pacman repository setup, Package signing with release subkey (+11 more)

### Community 63 - "unistd"
Cohesion: 0.08
Nodes (24): ds4_usb_devices(), main(), measure(), parse_in_completion(), percentile(), read_text(), report_key(), buzz_evdev() (+16 more)

### Community 64 - "Hide methods (legacy/unbind/unlink)"
Cohesion: 0.27
Nodes (10): hid-generic swap, Hide methods (legacy/unbind/unlink), MAC squat, Unlink of /dev nodes and reapply sweep, Workaround stack the module would replace, Physical controller hiding, hid-bpf-probe feasibility spike, HID-BPF hid_device_event swallow and ringbuf mirror (+2 more)

### Community 65 - "hid-bpf-transport.cpp"
Cohesion: 0.15
Nodes (16): bpf_object_path(), find_hidraw_node(), find_pinned_ringbuf(), hid_bpf_transport_close(), hid_bpf_transport_open(), log_write_error(), pump_thread_fn(), run_udev_hid_bpf() (+8 more)

### Community 66 - "TimingStats"
Cohesion: 0.20
Nodes (9): TimingStats, interval_max_us, interval_mean_us, interval_min_us, latency_max_us, latency_mean_us, reports, window_us (+1 more)

### Community 67 - "scenario.py"
Cohesion: 0.19
Nodes (13): _argv(), check_variables(), texts(), visit(), _expand_steps(), load(), _number(), _parse_guard() (+5 more)

### Community 68 - "steps"
Cohesion: 0.22
Nodes (8): description, name, runs, steps, using, name, run, shell

### Community 70 - "compatibility"
Cohesion: 0.25
Nodes (8): needs, runs-on, strategy, compatibility, compiler, os, fail-fast, matrix

### Community 71 - "technical-details.md"
Cohesion: 0.20
Nodes (9): Alternatives to out-of-tree module, Pad character device interface, Kernel module costs and risks (DKMS, Secure Boot, GPL), hid-ds4-translator kernel module (Option A binder), Design study: ds4-translator kernel module, IMU calibration passthrough, hwtest guided hardware test runner, Single pkexec root helper (+1 more)

### Community 72 - "OutputState"
Cohesion: 0.25
Nodes (8): format_output_line(), OutputState, blue, green, red, rumble_left, rumble_right, parse_output()

### Community 73 - "How DS4-Translator Works"
Cohesion: 0.33
Nodes (7): FunctionFS backend, How DS4-Translator Works, Haptics rumble heuristic, Emulation type none, udev hide rules (72-ds4-translator-hide.rules), Virtual controller identity and feature reports, Light bar flash passthrough

### Community 74 - "Controls"
Cohesion: 0.33
Nodes (5): Controls, feed, gone, reclaimed, wedge

### Community 75 - "technical-details.md"
Cohesion: 0.20
Nodes (11): Bluetooth HID session teardown (BlueZ send buffer overrun), Debugging and Interceptor Guide, ds4-ctl status diagnostics, libds4-intercept (LD_PRELOAD tracer), Bluetooth audio output reports, Short BT input report 0x01 fallback, Cable pairing (feature 0x13), dualshock-tools/ds4-tools (+3 more)

### Community 76 - "ds4t_info"
Cohesion: 0.11
Nodes (16): ds4t_feature, data, len, reserved, ds4t_info, abi_version, bus, hid_id (+8 more)

### Community 77 - "ds4t_virtual"
Cohesion: 0.10
Nodes (19): ds4t_virtual, fcache, fcache_work, front, gip_guide, gip_key_seq, inbuf, input_lock (+11 more)

### Community 79 - "Bluetooth HID authorization prompt screenshot"
Cohesion: 0.50
Nodes (5): Buttons: Always accept, Accept, Deny, DS4 controller Bluetooth pairing authorization step, Human Interface Device Service (HID), Bluetooth HID authorization prompt screenshot, Wireless Controller (74:E7:D6:3A:47:E8)

### Community 80 - "TEST"
Cohesion: 0.14
Nodes (12): bind, hid_uevent_monitor_open(), background_delayed_udevadm_trigger(), read_hid_ignore_special_drivers(), setup_ipc_socket(), FakeDaemon, dir_, handler_ (+4 more)

### Community 81 - "ds4t-chardev.c"
Cohesion: 0.14
Nodes (11): ds4t_dbg_show(), ds4t_feature_request(), ds4t_get_calibration(), ds4t_ioctl(), ds4t_pad_report(), ds4t_poll(), ds4t_read(), ds4t_ring_at() (+3 more)

### Community 82 - "ds4t_input"
Cohesion: 0.11
Nodes (15): ds4t_input, common, num_touch, touch, ds4t_output, blue, flash_off, flash_on (+7 more)

### Community 83 - "functionfs_handle_aio"
Cohesion: 0.21
Nodes (13): flag_get(), functionfs_handle_aio(), functionfs_is_configured(), functionfs_is_open(), functionfs_send_event_packet(), functionfs_send_input_report(), in_submit_next(), note_result() (+5 more)

### Community 85 - "compatibility-arch"
Cohesion: 0.50
Nodes (4): container, needs, runs-on, compatibility-arch

### Community 86 - "ds4t-driver.c"
Cohesion: 0.13
Nodes (17): ds4t_pad_alloc(), ds4t_pad_register(), ds4t_control_release(), ds4t_mac_ignored(), ds4t_attached(), ds4t_bus_event(), ds4t_detach(), ds4t_is_emulated() (+9 more)

### Community 88 - "Source"
Cohesion: 0.50
Nodes (3): Source, Physical, Virtual

### Community 90 - "security"
Cohesion: 0.67
Nodes (3): security, needs, runs-on

### Community 91 - "ds4t-translate.c"
Cohesion: 0.18
Nodes (4): bt_report(), TEST(), usb_report(), xbox_matrix_input()

### Community 92 - "CalibrationController"
Cohesion: 0.05
Nodes (22): CalibrationController, m_actions, m_coverage, m_instruction, m_ipc, m_keepRotatingHint, m_message, m_pauseTimer (+14 more)

### Community 94 - "virtual-check.c"
Cohesion: 0.21
Nodes (21): driver_transport_set_feature(), abs_value(), fill_injected(), get_fail_nth(), guide_burst(), hid_id_by_mac(), hidraw_rumble(), main() (+13 more)

### Community 95 - "ioctl"
Cohesion: 0.16
Nodes (18): on_ringbuf_report(), write_hid_ignore_special_drivers(), pump_thread_fn(), do_calibration(), do_control(), do_feature_get(), do_feature_set(), do_hidraw_feature() (+10 more)

### Community 101 - "ControllerType"
Cohesion: 0.11
Nodes (27): functionfs_set_mac(), backend_for_type(), backend_type_config_str(), backend_type_name(), BackendType, BACKEND_FUNCTIONFS, BACKEND_KERNEL, BACKEND_KERNEL_USB (+19 more)

### Community 102 - "TEST"
Cohesion: 0.16
Nodes (3): feature(), pad_output(), TEST()

### Community 103 - "steps.py"
Cohesion: 0.13
Nodes (13): FakePad, answer_mode_read, last_target, mode_was_permanent_during_store, open_device, reject_sets, result, selected_offset (+5 more)

### Community 105 - "broker.py"
Cohesion: 0.17
Nodes (7): serve_lines(), ServeTest, BadRequest, _execute(), _send(), serve(), _validate()

### Community 106 - "SyntheticState"
Cohesion: 0.18
Nodes (12): Architecture & Protocol Internals, build_synthetic_input(), emit_neutral_report(), SyntheticState, buttons, dpad, l2_analog, lx (+4 more)

### Community 107 - "Technical Details, Backends & Development"
Cohesion: 0.13
Nodes (15): Build Dependencies, Building, Testing & Static Analysis, Cable Pairing (`ds4-ctl pair`), Custom Controller Name Caveats (`ds4-ctl set-name`), Kernel Modules & Prerequisites, Known Issues — Technical Notes, Running the Test Suites, Static Analysis and Warnings (+7 more)

### Community 108 - "test-xbox.sh"
Cohesion: 0.19
Nodes (13): cleanup_xbox(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, gip_checks(), test-xbox.sh script, start_virtual(), stop_virtual() (+5 more)

### Community 109 - "UI"
Cohesion: 0.14
Nodes (9): answer_get_report(), crc32_seeded(), create_device(), handle_events(), main(), send_input(), sleep_ms(), uhid_write() (+1 more)

### Community 112 - "StickCoverage"
Cohesion: 0.14
Nodes (11): StickCoverage::progress(), StickCoverage, kBuckets, kBucketsForCircle, kMinRadius, kTargetCircles, m_sticks, Stick (+3 more)

### Community 114 - "test-hotswap.sh"
Cohesion: 0.22
Nodes (12): cleanup_hotswap(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, DS4_TEST_UHID_USB_IS_PHYSICAL, pad_shows(), phys_binds(), scenario() (+4 more)

### Community 115 - "cli.py"
Cohesion: 0.11
Nodes (13): build_parser(), builtin_variables(), cmd_check(), cmd_list(), cmd_run(), load_scenario(), main(), resolve() (+5 more)

### Community 116 - "stdint"
Cohesion: 0.39
Nodes (8): find_udc(), closedir(), get_tracked_dir(), is_interesting_dir(), opendir(), readdir(), track_dir(), untrack_dir()

### Community 117 - "ds4t-control.c"
Cohesion: 0.11
Nodes (12): ds4t_debugfs_exit(), ds4t_debugfs_init(), ds4t_control_create_virtual(), ds4t_control_exit(), ds4t_control_init(), ds4t_control_inject(), ds4t_control_ioctl(), ds4t_control_set_ignore_mac() (+4 more)

### Community 118 - "translate.cpp"
Cohesion: 0.21
Nodes (17): functionfs_set_calibration(), functionfs_set_ds4_firmware(), capture_physical_features_hidraw(), capture_physical_features_usb(), clear_physical_firmware(), remember_physical_mac(), set_physical_calibration(), store_physical_firmware() (+9 more)

### Community 119 - "ds4t-vcore.h"
Cohesion: 0.12
Nodes (12): ds4t_battery_state, DS4T_BATTERY_CHARGING, DS4T_BATTERY_DISCHARGING, DS4T_BATTERY_FULL, ds4t_fcache, count, e, ds4t_pad (+4 more)

### Community 120 - "lib.sh"
Cohesion: 0.21
Nodes (9): bound_driver(), check(), check_no_splat(), cleanup(), hid_dev_by_mac(), nok(), ok(), lib.sh script (+1 more)

### Community 121 - "QStringList"
Cohesion: 0.39
Nodes (5): DaemonController::backendValues(), DaemonController::hideMethodValues(), DaemonController::typeValues(), DaemonController::xboxBackendValues(), toStringList()

### Community 124 - "udev-spoof.c"
Cohesion: 0.07
Nodes (17): BtSuppression, Ops, exists, usb_present, init_functions(), is_virtual_sony_controller(), next_uevent_buffer(), udev_device_get_parent_with_subsystem_devtype() (+9 more)

### Community 125 - "HideMethod"
Cohesion: 0.28
Nodes (9): hide_method_config_str(), hide_method_from_str(), hide_method_is_unbind_family(), HideMethod, HIDE_METHOD_DRIVER, HIDE_METHOD_LEGACY, HIDE_METHOD_UNBIND, HIDE_METHOD_UNLINK (+1 more)

### Community 126 - "test-binder.sh"
Cohesion: 0.24
Nodes (8): run-suites.sh script, wanted(), attach(), detach(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-binder.sh script

### Community 127 - "test-gadget.sh"
Cohesion: 0.35
Nodes (10): cleanup_gadget(), occupy_udc(), release_udc(), test-gadget.sh script, sony_usb_dev(), start_virtual(), stop_virtual(), usb_attr_is() (+2 more)

### Community 128 - "test-virtual.sh"
Cohesion: 0.31
Nodes (7): DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-virtual.sh script, start_virtual(), stop_virtual(), wait_virtual()

### Community 129 - "driver_transport_open"
Cohesion: 0.39
Nodes (6): abi_matches(), copy_field(), driver_transport_link_virtual(), driver_transport_node_exists(), driver_transport_open(), hid_id_is_path_safe()

### Community 130 - "hid-ds4-translator (kernel module)"
Cohesion: 0.29
Nodes (7): Build, hid-ds4-translator (kernel module), Install with DKMS, Lint and static analysis, Secure Boot, Test without hardware, Try it

### Community 131 - "rules"
Cohesion: 0.33
Nodes (5): rules, self-repository, superfluous-actions, disable, ignore

### Community 132 - "functionfs_init"
Cohesion: 0.13
Nodes (20): build_feature_report(), build_ffs_descriptors(), build_ffs_strings(), ensure_configfs_mounted(), ep0_loop(), flag_set(), functionfs_close(), functionfs_init() (+12 more)

### Community 133 - "TEST"
Cohesion: 0.12
Nodes (4): ds4_report(), ds5_report(), parse(), TEST()

### Community 134 - "translate.h"
Cohesion: 0.33
Nodes (6): dualshock4_touch_point, contact, x_hi, x_lo, y_hi, y_lo

### Community 135 - "integration"
Cohesion: 0.67
Nodes (3): needs, runs-on, integration

### Community 139 - "kernel-vm"
Cohesion: 0.20
Nodes (10): kernel-vm, name, runs-on, steps, timeout-minutes, name, run, uses (+2 more)

### Community 142 - "Dynamic workflows with `run_workflow`"
Cohesion: 0.20
Nodes (9): Agents that keep their context, Behavior to know, Calling tools from the script, Dynamic workflows with `run_workflow`, Example, Primitives, Reading earlier conversation steps, Script rules (+1 more)

### Community 145 - "test_steps.py"
Cohesion: 0.29
Nodes (4): DriverTransportTest, dev_dir_, module_dir_, root_

### Community 150 - "PhysicalFeatureIo"
Cohesion: 0.20
Nodes (9): driver_transport_get_feature(), hidraw_get_feature(), physical_feature_path(), PhysicalFeatureIo, fd_, Path, Driver, Hidraw (+1 more)

### Community 151 - "ds4t_virtual_cfg"
Cohesion: 0.29
Nodes (6): ds4t_virtual_cfg, flags, hid_id, mac, name, type

### Community 153 - "interrupt_transfer"
Cohesion: 0.31
Nodes (7): cancel_active_transfer(), interrupt_transfer(), transfer_status_to_error(), libusb_alloc_transfer(), libusb_cancel_transfer(), libusb_free_transfer(), libusb_submit_transfer()

### Community 154 - "vector"
Cohesion: 0.16
Nodes (34): backend_controller_values(), backend_values(), build_calibrate(), build_led(), build_set_backend(), build_set_hide_method(), build_set_mac_squat(), build_set_name() (+26 more)

### Community 155 - "TEST"
Cohesion: 0.13
Nodes (6): normalise(), turn_of(), axis(), circle_into(), TEST(), turn()

### Community 156 - "HideMethod"
Cohesion: 0.21
Nodes (3): RootBrokerTest, BrokerError, RootBroker

### Community 157 - "ReadStatus"
Cohesion: 0.40
Nodes (5): ReadStatus, Again, Data, Eof, Error

### Community 158 - "calibrationcontroller.cpp"
Cohesion: 0.19
Nodes (6): CalibrationController::CalibrationController(), CalibrationController::targets(), CalibrationController::cancel(), CalibrationController::resetController(), CalibrationController::runNext(), toStringList()

### Community 159 - "BackendType"
Cohesion: 0.32
Nodes (3): ns_per_op(), report(), TEST()

### Community 160 - "Action"
Cohesion: 0.20
Nodes (10): Action, Kind, Command, Pause, Prompt, Rotate, Store, page (+2 more)

### Community 165 - "toStringList"
Cohesion: 0.22
Nodes (9): container, needs, runs-on, jobs, arch-repo, kernel-vm, tests, uses (+1 more)

### Community 179 - "extract_bits"
Cohesion: 0.31
Nodes (9): steps, steps, steps, ARCH_GPG_PRIVATE_KEY, env, id, name, run (+1 more)

### Community 182 - "test_functionfs_aio.cpp"
Cohesion: 0.18
Nodes (4): AppliedOutput, found, req, Packet

### Community 195 - "DriverVirtualType"
Cohesion: 0.25
Nodes (8): driver_transport_create_virtual(), DriverVirtualType, Ds4, DualSense, Xbox360, XboxOne, XboxSeries, virtual_type_value()

### Community 199 - "ipc-client.h"
Cohesion: 0.14
Nodes (7): StatusField, key, value, LLVMFuzzerTestOneInput(), LLVMFuzzerTestOneInput(), write_hid_driver_sysfs(), write_hid_driver_sysfs_for()

### Community 200 - "with"
Cohesion: 0.25
Nodes (8): with, fetch-depth, files, generate_release_notes, if-no-files-found, name, path, persist-credentials

### Community 201 - "paths.h"
Cohesion: 0.51
Nodes (8): config_path(), driver_dev_dir(), driver_module_dir(), from_env(), none_sentinel_path(), runtime_dir(), socket_path(), state_dir()

### Community 202 - "build-and-release"
Cohesion: 0.29
Nodes (7): permissions, needs, permissions, runs-on, build-and-release, permissions, contents

### Community 204 - "release.yml"
Cohesion: 0.40
Nodes (4): name, on, push, tags

### Community 209 - "string"
Cohesion: 0.18
Nodes (5): CalibrationStep, CAL_STEP_SAMPLE, CAL_STEP_START, CAL_STEP_STORE, ds4t_output

## Knowledge Gaps
- **482 isolated node(s):** `kSourceCount`, `m_accumulated`, `m_active`, `m_allSources`, `m_buffer` (+477 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1321 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **78 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `InputMonitor` connect `Qt UI model (DS4 settings)` to `TimingStats`, `InputMonitor::disconnectStream`, `InputState`, `inputmonitor.h`, `OutputState`, `inputmonitor.cpp`, `Button`, `Source`, `.selected`?**
  _High betweenness centrality (0.082) - this node is a cross-community bridge._
- **Are the 35 inferred relationships involving `TEST()` (e.g. with `backend_values()` and `build_calibrate()`) actually correct?**
  _`TEST()` has 35 INFERRED edges - model-reasoned connections that need verification._
- **What connects `kSourceCount`, `m_accumulated`, `m_active` to the rest of the system?**
  _482 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Result` be split into smaller, more focused modules?**
  _Cohesion score 0.10285714285714286 - nodes in this community are weakly interconnected._
- **Why does `DaemonController` connect `DaemonController (UI)` to `TrayIcon::summary`, `TrayHost`, `UI IPC client`, `AppController (UI)`, `CalibrationController`, `DaemonController::DaemonController`, `daemoncontroller.cpp`?**
  _High betweenness centrality (0.055) - this node is a cross-community bridge._
- **Are the 34 inferred relationships involving `main()` (e.g. with `ds4t_build_feature()` and `ds4t_parse_input()`) actually correct?**
  _`main()` has 34 INFERRED edges - model-reasoned connections that need verification._
- **Should `Qt UI model (DS4 settings)` be split into smaller, more focused modules?**
  _Cohesion score 0.03278688524590164 - nodes in this community are weakly interconnected._