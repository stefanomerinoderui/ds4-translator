# Graph Report - ds4-translator  (2026-12-01)

## Corpus Check
- 187 files · ~194,784 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 51 file(s) not represented in the graph (top: .qml 16, (none) 13, .in 5)
- WARNING: 51 of 243 files seen (21%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3255 nodes · 6170 edges · 234 communities (149 shown, 85 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 705 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `df00ab8d`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Result
- Qt UI model (DS4 settings)
- CircularityTest
- Translation unit tests
- TEST
- e2e-latency.py
- ds4t-gadget.c
- TEST_F
- dualshock4_input_report_common
- Executor
- intercept.c
- Hardware verify.sh
- DaemonController (UI)
- ds4-ctl CLI
- kernel.yml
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
- close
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
- test_pairing.cpp
- DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)
- helpers.py
- with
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
- time
- Hide methods (legacy/unbind/unlink)
- hid-bpf-transport.cpp
- TimingStats
- scenario.py
- steps
- IncludeTest
- compatibility
- TEST
- OutputState
- How DS4-Translator Works
- Controls
- technical-details.md
- ds4t_info
- ds4t_virtual
- functionfs_handle_aio
- Bluetooth HID authorization prompt screenshot
- FakePad
- ds4t-chardev.c
- ds4t_input
- CablePairTest
- static_checks.sh
- string
- ds4t-driver.c
- bisect-capabilities.sh
- Source
- ds4-ctl-completion.bash
- security
- ds4t-translate.c
- CalibrationController
- simulate_arch_release.sh
- virtual-check.c
- pad-client.c
- rebind-unbound-controllers.sh
- bt-disconnect.sh
- build.sh
- InputMonitor::disconnectStream
- Graphify usage rules
- ControllerType
- TEST
- StickCircularity
- sign
- broker.py
- SyntheticState
- Technical Details, Backends & Development
- test-xbox.sh
- fake-pad.c
- StickCoverage
- test-hotswap.sh
- cli.py
- stdint
- ds4t-control.c
- Installing ds4-translator from the dnf repository
- fuzz_kernel_translate.cpp
- lib.sh
- ds4t-vcore.h
- test_ipc_transport.cpp
- main
- test-binder.sh
- test-gadget.sh
- test-virtual.sh
- install-test
- hid-ds4-translator (kernel module)
- rules
- functionfs_init
- TEST
- test_driver_transport.cpp
- integration
- analyze.sh
- run-vm.sh
- test-faults.sh
- kernel-vm
- Dynamic workflows with `run_workflow`
- test_functionfs_aio.cpp
- PhysicalFeatureIo
- BackendType
- interrupt_transfer
- vector
- TEST
- HideMethod
- pairing.cpp
- calibrationcontroller.cpp
- BackendType
- Action
- libusb_device
- TrayIcon::summary
- ds4-translator README
- jobs
- dualshock4_touch_point
- fs-util.cpp
- udev-spoof.c
- DaemonController::DaemonController
- proof_merge_output_spec.c
- run.sh
- ipc-client.h
- with
- plan
- env
- TEST
- functionfs_close
- check-config.sh
- performance
- cbmc.h
- unit
- site
- steps
- TEST
- Installing ds4-translator from the apt repository
- package-install-test.sh
- ButtonMap
- rpm
- debian/make-repo.sh
- rpm/make-repo.sh
- readme-links.lua
- render-readme.sh
- import-signing-key.sh
- install-bpftool.sh

## God Nodes (most connected - your core abstractions)
1. `InputMonitor` - 109 edges
2. `TEST()` - 90 edges
3. `main()` - 79 edges
4. `DaemonController` - 75 edges
5. `CalibrationController` - 67 edges
6. `TEST()` - 66 edges
7. `close()` - 49 edges
8. `AppController` - 45 edges
9. `ioctl()` - 43 edges
10. `TransportState` - 34 edges

## Surprising Connections (you probably didn't know these)
- `Architecture & Protocol Internals` --references--> `emit_neutral_report()`  [INFERRED]
  docs/technical-details.md → src/main.cpp
- `Bounded Proofs (CBMC)` --references--> `ds4t_crc32()`  [INFERRED]
  docs/technical-details.md → kernel/ds4t-translate.c
- `Reading earlier conversation steps` --references--> `Step`  [INFERRED]
  skills/system/run-workflow/SKILL.md → tools/hwtest/hwtest/scenario.py
- `TEST()` --calls--> `dpad_name()`  [INFERRED]
  tests/unit/test_ipc_protocol.cpp → src/ipc-client.cpp
- `LLVMFuzzerTestOneInput()` --calls--> `parse_hid_id()`  [INFERRED]
  tests/fuzz/fuzz_parsers.cpp → src/hid-unbind-detect.cpp

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Arch package release and signing pipeline** — packaging_arch_readme_pacman_repository, packaging_arch_readme_arch_repo_ci, packaging_arch_readme_signing, packaging_arch_index_pacman_repo_page [EXTRACTED 1.00]
- **Mechanisms for hiding the Bluetooth physical pad** — docs_how_it_works_hide_methods, docs_how_it_works_hid_generic_swap, docs_how_it_works_mac_squat, docs_how_it_works_unlink_nodes [EXTRACTED 1.00]

## Communities (234 total, 85 thin omitted)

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
Cohesion: 0.05
Nodes (9): as_input(), bluetooth_calibration_report(), build_gip(), build_xbox360(), fill_payload(), le16(), make_firmware_report(), neutral() (+1 more)

### Community 5 - "e2e-latency.py"
Cohesion: 0.15
Nodes (12): ds4_usb_devices(), main(), measure(), parse_in_completion(), percentile(), read_text(), report_key(), completions() (+4 more)

### Community 6 - "ds4t-gadget.c"
Cohesion: 0.10
Nodes (33): ds4t_gadget_alloc_req(), ds4t_gadget_bind(), ds4t_gadget_class(), ds4t_gadget_config_desc(), ds4t_gadget_disable(), ds4t_gadget_disconnect(), ds4t_gadget_enable(), ds4t_gadget_event() (+25 more)

### Community 7 - "TEST_F"
Cohesion: 0.12
Nodes (5): ds4_add(), TEST_F(), uevent(), UeventFeed, fds_

### Community 8 - "dualshock4_input_report_common"
Cohesion: 0.08
Nodes (26): dualshock4_input_report_common, accel, buttons, gyro, reserved2, reserved3, rx, ry (+18 more)

### Community 9 - "Executor"
Cohesion: 0.14
Nodes (9): Step, substitute(), Executor, hit(), probe(), Outcome, Runner, StepFailed (+1 more)

### Community 10 - "intercept.c"
Cohesion: 0.16
Nodes (30): on_ringbuf_report(), write_hid_ignore_special_drivers(), pump_thread_fn(), classify_path(), decode_evdev_ioctl(), decode_hidraw_ioctl(), decode_ioctl(), dev_type_str() (+22 more)

### Community 11 - "Hardware verify.sh"
Cohesion: 0.07
Nodes (31): expect(), expect_includes(), run_cases(), test_completion.sh script, check_virtual_node(), find_virtual_hidraw(), sandbox_errors(), verify.sh script (+23 more)

### Community 12 - "DaemonController (UI)"
Cohesion: 0.05
Nodes (25): DaemonController::beginInteraction(), DaemonController::endInteraction(), DaemonController, m_activeBackend, m_buildError, m_connectionType, m_ds4Backend, m_ds4Name (+17 more)

### Community 13 - "ds4-ctl CLI"
Cohesion: 0.11
Nodes (37): button_names_joined(), ButtonSpec, bit, dpad, name, calibrate_step(), calibrate_stick_center(), calibrate_triggers() (+29 more)

### Community 14 - "kernel.yml"
Cohesion: 0.10
Nodes (19): container, name, runs-on, steps, jobs, build, name, on (+11 more)

### Community 15 - "UI IPC client"
Cohesion: 0.09
Nodes (16): LLVMFuzzerTestOneInput(), IpcClient::closeConnection(), IpcClient::isBusy(), IpcClient::onReadable(), IpcClient::onTimeout(), IpcClient::startNext(), IpcClient, IpcClient::IpcClient() (+8 more)

### Community 16 - "libudev stub tests"
Cohesion: 0.09
Nodes (14): fake_parent(), is_tagged(), physical_ds4(), TEST(), udev_device, devpath, pid, uevent (+6 more)

### Community 17 - "src/main.cpp"
Cohesion: 0.11
Nodes (30): functionfs_set_calibration(), functionfs_set_ds4_firmware(), capture_physical_features_hidraw(), capture_physical_features_usb(), clear_physical_firmware(), find_physical_ds4(), hidraw_to_hid_id(), is_own_virtual_hidraw() (+22 more)

### Community 18 - "hid-bpf/hid_bpf_helpers.h"
Cohesion: 0.11
Nodes (8): extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG(), extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG()

### Community 19 - "USB HID transport (libusb)"
Cohesion: 0.08
Nodes (26): abort_transport(), feature_control_transfer(), find_transport(), on_transfer_done(), TransportState, active_transfer, bus_number, ctx (+18 more)

### Community 20 - "ds4t-vcore.c"
Cohesion: 0.12
Nodes (28): ds4t_pad_find(), ds4t_pad_get(), ds4t_pad_put(), ds4t_pad_unregister(), ds4t_remove(), ds4t_gadget_ep0_complete(), ds4t_parse_mac(), ds4t_vcore_get_feature() (+20 more)

### Community 21 - "TEST"
Cohesion: 0.12
Nodes (10): connect_socket(), errno_text(), read_available(), send_command(), set_non_blocking(), set_timeout(), trim_response(), write_all() (+2 more)

### Community 22 - "calibration.cpp"
Cohesion: 0.22
Nodes (23): build_calibration_command(), build_flash_mode_report(), build_flash_select_report(), build_reset_report(), calibration_run_step(), calibration_target_name(), CalibrationTarget, CAL_STICK_CENTER (+15 more)

### Community 23 - "BtOutputPacer"
Cohesion: 0.07
Nodes (24): apply_virtual_output(), BtOutputPacer, cond_, kMinInterval, last_write_, mutex_, pending_, pending_fd_ (+16 more)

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
Cohesion: 0.21
Nodes (16): hid_bus_scan_existing(), hid_devpath_is_own_virtual(), hid_id_env_matches_ds4(), hid_id_sysfs_matches_ds4(), hid_id_unbind(), hid_uevent_monitor_read(), hid_uevent_sender_is_kernel(), is_ds4_vid_pid_bus() (+8 more)

### Community 29 - "close"
Cohesion: 0.08
Nodes (25): bind, abi_matches(), copy_field(), driver_transport_attach(), driver_transport_available(), driver_transport_claim(), driver_transport_create_virtual(), driver_transport_destroy_virtual() (+17 more)

### Community 31 - "daemoncontroller.cpp"
Cohesion: 0.18
Nodes (9): DaemonController::identify(), DaemonController::refreshStatus(), DaemonController::resetLed(), DaemonController::backendValues(), DaemonController::hideMethodValues(), DaemonController::typeValues(), DaemonController::xboxBackendValues(), isHardwareTest() (+1 more)

### Community 32 - "steps"
Cohesion: 0.09
Nodes (22): runs-on, steps, jobs, analyze, name, on, pull_request, push (+14 more)

### Community 33 - "ds4t-translate.c"
Cohesion: 0.17
Nodes (24): ds4_feature(), ds4t_build_ds4(), ds4t_build_dualsense(), ds4t_build_feature(), ds4t_build_gip(), ds4t_build_gip_guide(), ds4t_build_xbox360(), ds4t_decode_ds4_battery() (+16 more)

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

### Community 39 - "scenario_from"
Cohesion: 0.14
Nodes (4): scenario_from(), ParsingTest, VariablesTest, count_steps()

### Community 40 - "inputmonitor.cpp"
Cohesion: 0.18
Nodes (7): InputMonitor::clearStates(), InputMonitor::dpadName(), InputMonitor::measure(), InputMonitor::note(), InputMonitor::onReadable(), InputMonitor::tryConnect(), InputMonitor::InputMonitor()

### Community 41 - "PhysicalNode"
Cohesion: 0.12
Nodes (16): device_node_sysfs_path(), discard_pending_bt_output(), get_event_nodes(), open_and_hide_physical(), PhysicalNode, fd, is_grabbed, is_unlinked (+8 more)

### Community 42 - "TrayHost"
Cohesion: 0.08
Nodes (14): TrayHost::giveUpWaiting(), TrayHost::recheck(), TrayHost::setAvailable(), TrayHost::settle(), TrayHost::start(), TrayHost::statusNotifierHostRegistered(), TrayHost, m_available (+6 more)

### Community 43 - "test_pairing.cpp"
Cohesion: 0.13
Nodes (8): CablePairTest, dir, key, pad, FakePad, accepts_set, answers, sent

### Community 45 - "DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)"
Cohesion: 0.16
Nodes (16): Controller body outline (g3285), D-pad (g3242 / clipPath3233), Face buttons cross/circle/square/triangle (g3229 group), Dot cluster glyphs (g3982, path3864 series), Inkscape 0.48.1 origin, docname 'Dualshock 4 plain Layout', Vector-path text labels (text4575, text4575-2), DualShock 4 plain layout diagram (SVG, 600x400, Inkscape), Left analog stick (g3262) (+8 more)

### Community 46 - "helpers.py"
Cohesion: 0.24
Nodes (3): CliTest, run_cli(), scenario_file()

### Community 47 - "with"
Cohesion: 0.16
Nodes (20): steps, needs, runs-on, steps, steps, deb-repo, steps, steps (+12 more)

### Community 48 - "singleinstance.cpp"
Cohesion: 0.13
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
Nodes (20): steps, steps, steps, steps, steps, steps, steps, steps (+12 more)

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
Cohesion: 0.15
Nodes (13): container, needs, runs-on, needs, runs-on, jobs, compatibility-arch, formal (+5 more)

### Community 60 - "ds4t-vhid.c"
Cohesion: 0.19
Nodes (7): ds4t_control_device(), ds4t_vhid_core(), ds4t_vhid_front_input(), ds4t_vhid_front_start(), ds4t_vhid_output_report(), ds4t_vhid_parse(), ds4t_vhid_raw_request()

### Community 61 - "libusb_stub.cpp"
Cohesion: 0.17
Nodes (22): usb_hid_transport_close(), usb_hid_transport_open(), Clock, last_feature_set(), libusb_attach_kernel_driver(), libusb_claim_interface(), libusb_close(), libusb_context (+14 more)

### Community 62 - "Security findings register"
Cohesion: 0.18
Nodes (11): ds4-ctl status diagnostics, H2 control socket access policy (SO_PEERCRED, ds4-translator group), L5 systemd service sandboxing, M3 USB watchdog use-after-free, Security findings register, ds4-ctl runtime control utility, ds4-translator daemon, Test suite (make test targets) (+3 more)

### Community 63 - "time"
Cohesion: 0.17
Nodes (12): buzz_evdev(), buzz_hidraw(), main(), read_text(), steam_pad(), sysfs_nodes(), connect(), fuzz() (+4 more)

### Community 64 - "Hide methods (legacy/unbind/unlink)"
Cohesion: 0.19
Nodes (14): hid-generic swap, Hide methods (legacy/unbind/unlink), MAC squat, Unlink of /dev nodes and reapply sweep, Alternatives to out-of-tree module, Kernel module costs and risks (DKMS, Secure Boot, GPL), hid-ds4-translator kernel module (Option A binder), Design study: ds4-translator kernel module (+6 more)

### Community 65 - "hid-bpf-transport.cpp"
Cohesion: 0.16
Nodes (16): bpf_object_path(), find_hidraw_node(), find_pinned_ringbuf(), hid_bpf_transport_close(), hid_bpf_transport_open(), log_write_error(), pump_thread_fn(), run_udev_hid_bpf() (+8 more)

### Community 66 - "TimingStats"
Cohesion: 0.20
Nodes (9): TimingStats, interval_max_us, interval_mean_us, interval_min_us, latency_max_us, latency_mean_us, reports, window_us (+1 more)

### Community 67 - "scenario.py"
Cohesion: 0.19
Nodes (14): _argv(), check_variables(), texts(), visit(), _expand_steps(), load(), _number(), _parse_guard() (+6 more)

### Community 68 - "steps"
Cohesion: 0.22
Nodes (8): description, name, runs, steps, using, name, run, shell

### Community 70 - "compatibility"
Cohesion: 0.25
Nodes (8): needs, runs-on, strategy, compatibility, compiler, os, fail-fast, matrix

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
Cohesion: 0.18
Nodes (12): Bluetooth HID session teardown (BlueZ send buffer overrun), Debugging and Interceptor Guide, libds4-intercept (LD_PRELOAD tracer), Pad character device interface, Bluetooth audio output reports, Short BT input report 0x01 fallback, Cable pairing (feature 0x13), dualshock-tools/ds4-tools (+4 more)

### Community 76 - "ds4t_info"
Cohesion: 0.08
Nodes (22): ds4t_feature, data, len, reserved, ds4t_info, abi_version, bus, hid_id (+14 more)

### Community 77 - "ds4t_virtual"
Cohesion: 0.09
Nodes (20): ds4t_virtual, fcache, fcache_work, front, gip_guide, gip_key_seq, inbuf, input_lock (+12 more)

### Community 78 - "functionfs_handle_aio"
Cohesion: 0.21
Nodes (13): flag_get(), functionfs_handle_aio(), functionfs_is_configured(), functionfs_is_open(), functionfs_send_event_packet(), functionfs_send_input_report(), in_submit_next(), note_result() (+5 more)

### Community 79 - "Bluetooth HID authorization prompt screenshot"
Cohesion: 0.50
Nodes (5): Buttons: Always accept, Accept, Deny, DS4 controller Bluetooth pairing authorization step, Human Interface Device Service (HID), Bluetooth HID authorization prompt screenshot, Wireless Controller (74:E7:D6:3A:47:E8)

### Community 80 - "FakePad"
Cohesion: 0.13
Nodes (13): FakePad, answer_mode_read, last_target, mode_was_permanent_during_store, open_device, reject_sets, result, selected_offset (+5 more)

### Community 81 - "ds4t-chardev.c"
Cohesion: 0.13
Nodes (12): ds4t_dbg_show(), ds4t_feature_request(), ds4t_get_calibration(), ds4t_ioctl(), ds4t_pad_report(), ds4t_poll(), ds4t_read(), ds4t_release() (+4 more)

### Community 82 - "ds4t_input"
Cohesion: 0.12
Nodes (16): ds4t_battery_state, DS4T_BATTERY_CHARGING, DS4T_BATTERY_DISCHARGING, DS4T_BATTERY_FULL, ds4t_input, common, num_touch, touch (+8 more)

### Community 85 - "string"
Cohesion: 0.18
Nodes (5): CalibrationStep, CAL_STEP_SAMPLE, CAL_STEP_START, CAL_STEP_STORE, ds4t_output

### Community 86 - "ds4t-driver.c"
Cohesion: 0.12
Nodes (18): ds4t_pad_alloc(), ds4t_pad_register(), ds4t_control_release(), ds4t_mac_ignored(), ds4t_attach(), ds4t_attached(), ds4t_bus_event(), ds4t_detach() (+10 more)

### Community 88 - "Source"
Cohesion: 0.50
Nodes (3): Source, Physical, Virtual

### Community 90 - "security"
Cohesion: 0.67
Nodes (3): security, needs, runs-on

### Community 91 - "ds4t-translate.c"
Cohesion: 0.16
Nodes (5): ds4t_input_guide(), bt_report(), TEST(), usb_report(), xbox_matrix_input()

### Community 92 - "CalibrationController"
Cohesion: 0.05
Nodes (22): CalibrationController, m_actions, m_coverage, m_instruction, m_ipc, m_keepRotatingHint, m_message, m_pauseTimer (+14 more)

### Community 94 - "virtual-check.c"
Cohesion: 0.16
Nodes (22): driver_transport_get_calibration(), driver_transport_get_feature(), driver_transport_set_feature(), hidraw_get_feature(), abs_value(), fill_injected(), get_fail_nth(), guide_burst() (+14 more)

### Community 95 - "pad-client.c"
Cohesion: 0.20
Nodes (14): do_calibration(), do_control(), do_feature_get(), do_feature_set(), do_hidraw_feature(), do_hold(), do_info(), do_read() (+6 more)

### Community 101 - "ControllerType"
Cohesion: 0.09
Nodes (36): backend_for_type(), create_kernel_virtual(), create_virtual_device_backend(), driver_push_ignore_mac(), emit_input_report(), ffs_target_for_type(), physical_pad_on_playstation(), read_backend_config() (+28 more)

### Community 102 - "TEST"
Cohesion: 0.16
Nodes (3): feature(), pad_output(), TEST()

### Community 103 - "StickCircularity"
Cohesion: 0.23
Nodes (8): StickCircularity, kBuckets, kMinRadius, m_max, State, circles, filled, filled_count

### Community 104 - "sign"
Cohesion: 0.13
Nodes (15): sign, on, pull_request, workflow_call, workflow_dispatch, paths, description, required (+7 more)

### Community 105 - "broker.py"
Cohesion: 0.16
Nodes (7): serve_lines(), ServeTest, BadRequest, _execute(), _send(), serve(), _validate()

### Community 106 - "SyntheticState"
Cohesion: 0.20
Nodes (11): build_synthetic_input(), emit_neutral_report(), SyntheticState, buttons, dpad, l2_analog, lx, ly (+3 more)

### Community 107 - "Technical Details, Backends & Development"
Cohesion: 0.12
Nodes (17): Architecture & Protocol Internals, Bounded Proofs (CBMC), Build Dependencies, Building, Testing & Static Analysis, Cable Pairing (`ds4-ctl pair`), Custom Controller Name Caveats (`ds4-ctl set-name`), Kernel Modules & Prerequisites, Known Issues — Technical Notes (+9 more)

### Community 108 - "test-xbox.sh"
Cohesion: 0.18
Nodes (13): cleanup_xbox(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, gip_checks(), test-xbox.sh script, start_virtual(), stop_virtual() (+5 more)

### Community 109 - "fake-pad.c"
Cohesion: 0.14
Nodes (9): answer_get_report(), crc32_seeded(), create_device(), handle_events(), main(), send_input(), sleep_ms(), uhid_write() (+1 more)

### Community 112 - "StickCoverage"
Cohesion: 0.12
Nodes (13): StickCoverage::progress(), normalise(), StickCoverage, kBuckets, kBucketsForCircle, kMinRadius, kTargetCircles, m_sticks (+5 more)

### Community 114 - "test-hotswap.sh"
Cohesion: 0.22
Nodes (12): cleanup_hotswap(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, DS4_TEST_UHID_USB_IS_PHYSICAL, pad_shows(), phys_binds(), scenario() (+4 more)

### Community 115 - "cli.py"
Cohesion: 0.14
Nodes (9): build_parser(), builtin_variables(), cmd_check(), cmd_list(), cmd_run(), load_scenario(), main(), resolve() (+1 more)

### Community 116 - "stdint"
Cohesion: 0.38
Nodes (10): find_udc(), hid_id_by_mac(), open_hidraw_by_mac(), closedir(), get_tracked_dir(), is_interesting_dir(), opendir(), readdir() (+2 more)

### Community 117 - "ds4t-control.c"
Cohesion: 0.20
Nodes (11): ds4t_debugfs_exit(), ds4t_debugfs_init(), ds4t_control_create_virtual(), ds4t_control_exit(), ds4t_control_init(), ds4t_control_inject(), ds4t_control_ioctl(), ds4t_control_link_virtual() (+3 more)

### Community 118 - "Installing ds4-translator from the dnf repository"
Cohesion: 0.14
Nodes (11): How it is built (for maintainers), One-time GitHub Pages setup, Packages and repositories, Previewing the site locally, Signing, Add the repository, How it is built (for maintainers), Install (+3 more)

### Community 119 - "fuzz_kernel_translate.cpp"
Cohesion: 0.20
Nodes (16): check(), Flags, kBluetooth, kDualSense, kNoPadCalib, kRealBattery, kSkipLed, kStampCrc (+8 more)

### Community 120 - "lib.sh"
Cohesion: 0.21
Nodes (9): bound_driver(), check(), check_no_splat(), cleanup(), hid_dev_by_mac(), nok(), ok(), lib.sh script (+1 more)

### Community 121 - "ds4t-vcore.h"
Cohesion: 0.11
Nodes (8): ds4t_fcache, count, e, ds4t_pad, ds4t_vfront_ops, owner, ds4t_virtual_type_is_gip(), ds4t_virtual_type_is_xbox()

### Community 124 - "test_ipc_transport.cpp"
Cohesion: 0.06
Nodes (24): BtSuppression, Ops, exists, usb_present, config_path(), driver_dev_dir(), driver_module_dir(), from_env() (+16 more)

### Community 125 - "main"
Cohesion: 0.15
Nodes (18): destroy_virtual_device(), drain_stale_reports(), hide_method_config_str(), hide_method_from_str(), hide_method_is_unbind_family(), HideMethod, HIDE_METHOD_DRIVER, HIDE_METHOD_LEGACY (+10 more)

### Community 126 - "test-binder.sh"
Cohesion: 0.24
Nodes (8): run-suites.sh script, wanted(), attach(), detach(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-binder.sh script

### Community 127 - "test-gadget.sh"
Cohesion: 0.35
Nodes (10): cleanup_gadget(), occupy_udc(), release_udc(), test-gadget.sh script, sony_usb_dev(), start_virtual(), stop_virtual(), usb_attr_is() (+2 more)

### Community 128 - "test-virtual.sh"
Cohesion: 0.31
Nodes (7): DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, test-virtual.sh script, start_virtual(), stop_virtual(), wait_virtual()

### Community 129 - "install-test"
Cohesion: 0.14
Nodes (14): strategy, image, kind, profiles, suite, container, needs, runs-on (+6 more)

### Community 130 - "hid-ds4-translator (kernel module)"
Cohesion: 0.29
Nodes (7): Build, hid-ds4-translator (kernel module), Install with DKMS, Lint and static analysis, Secure Boot, Test without hardware, Try it

### Community 131 - "rules"
Cohesion: 0.33
Nodes (5): rules, self-repository, superfluous-actions, disable, ignore

### Community 132 - "functionfs_init"
Cohesion: 0.14
Nodes (17): build_feature_report(), build_ffs_descriptors(), build_ffs_strings(), decode_output(), ensure_configfs_mounted(), ep0_loop(), flag_set(), functionfs_aio_fd() (+9 more)

### Community 133 - "TEST"
Cohesion: 0.12
Nodes (4): ds4_report(), ds5_report(), parse(), TEST()

### Community 134 - "test_driver_transport.cpp"
Cohesion: 0.10
Nodes (13): DriverVirtualType, Ds4, DualSense, Xbox360, XboxOne, XboxSeries, Clock, DriverTransportTest (+5 more)

### Community 135 - "integration"
Cohesion: 0.67
Nodes (3): needs, runs-on, integration

### Community 139 - "kernel-vm"
Cohesion: 0.20
Nodes (10): kernel-vm, name, runs-on, steps, timeout-minutes, name, run, uses (+2 more)

### Community 142 - "Dynamic workflows with `run_workflow`"
Cohesion: 0.20
Nodes (9): Agents that keep their context, Behavior to know, Calling tools from the script, Dynamic workflows with `run_workflow`, Example, Primitives, Reading earlier conversation steps, Script rules (+1 more)

### Community 145 - "test_functionfs_aio.cpp"
Cohesion: 0.17
Nodes (4): AppliedOutput, found, req, Packet

### Community 150 - "PhysicalFeatureIo"
Cohesion: 0.29
Nodes (7): physical_feature_path(), PhysicalFeatureIo, fd_, Path, Driver, Hidraw, UsbTransport

### Community 151 - "BackendType"
Cohesion: 0.29
Nodes (8): backend_type_config_str(), backend_type_name(), BackendType, BACKEND_FUNCTIONFS, BACKEND_KERNEL, BACKEND_KERNEL_USB, BACKEND_UHID, write_config()

### Community 153 - "interrupt_transfer"
Cohesion: 0.31
Nodes (7): cancel_active_transfer(), interrupt_transfer(), transfer_status_to_error(), libusb_alloc_transfer(), libusb_cancel_transfer(), libusb_free_transfer(), libusb_submit_transfer()

### Community 154 - "vector"
Cohesion: 0.15
Nodes (37): backend_controller_values(), backend_values(), build_calibrate(), build_led(), build_set_backend(), build_set_hide_method(), build_set_mac_squat(), build_set_name() (+29 more)

### Community 155 - "TEST"
Cohesion: 0.13
Nodes (4): axis(), circle_into(), TEST(), turn()

### Community 156 - "HideMethod"
Cohesion: 0.21
Nodes (3): RootBrokerTest, BrokerError, RootBroker

### Community 157 - "pairing.cpp"
Cohesion: 0.38
Nodes (8): bluez_ds4_device_info(), build_ds4_pairing_report(), cable_pair(), choose_adapter(), key_hex(), list_adapters(), parse_bt_mac(), upper()

### Community 158 - "calibrationcontroller.cpp"
Cohesion: 0.19
Nodes (6): CalibrationController::CalibrationController(), CalibrationController::targets(), CalibrationController::cancel(), CalibrationController::resetController(), CalibrationController::runNext(), toStringList()

### Community 159 - "BackendType"
Cohesion: 0.28
Nodes (3): ns_per_op(), report(), TEST()

### Community 160 - "Action"
Cohesion: 0.20
Nodes (10): Action, Kind, Command, Pause, Prompt, Rotate, Store, page (+2 more)

### Community 161 - "libusb_device"
Cohesion: 0.23
Nodes (11): device_still_present(), find_hid_interface(), is_own_virtual_usb_device(), libusb_device, libusb_free_config_descriptor(), libusb_free_device_list(), libusb_get_active_config_descriptor(), libusb_get_bus_number() (+3 more)

### Community 165 - "ds4-translator README"
Cohesion: 0.20
Nodes (12): pacman repository landing page, arch-repo release CI job and GitHub Pages deploy, Arch pacman repository setup, Package signing with release subkey, Backend selection (uhid vs functionfs), Known issues (Steam MAC, BT auth popup), ds4-translator README, USB priority live hot-swap (+4 more)

### Community 171 - "jobs"
Cohesion: 0.18
Nodes (10): container, runs-on, concurrency, cancel-in-progress, group, jobs, arch, name (+2 more)

### Community 178 - "dualshock4_touch_point"
Cohesion: 0.18
Nodes (9): dualshock4_touch_point, contact, x_hi, x_lo, y_hi, y_lo, dualshock4_touch_report, points (+1 more)

### Community 179 - "fs-util.cpp"
Cohesion: 0.29
Nodes (3): set_error(), write_all(), write_file_atomic()

### Community 182 - "udev-spoof.c"
Cohesion: 0.31
Nodes (7): init_functions(), is_virtual_sony_controller(), next_uevent_buffer(), udev_device_get_parent_with_subsystem_devtype(), udev_device_get_subsystem(), udev_device_get_sysattr_value(), virtual_mac_serial()

### Community 195 - "proof_merge_output_spec.c"
Cohesion: 0.70
Nodes (4): flash_differs(), led_differs(), proof_merge_output_spec(), rumble_differs()

### Community 196 - "run.sh"
Cohesion: 0.70
Nodes (4): build_goto(), directive(), run_proof(), run.sh script

### Community 199 - "ipc-client.h"
Cohesion: 0.11
Nodes (12): ReadStatus, Again, Data, Eof, Error, StatusField, key, value (+4 more)

### Community 200 - "with"
Cohesion: 0.05
Nodes (48): needs, permissions, runs-on, steps, cancel-in-progress, group, concurrency, environment (+40 more)

### Community 201 - "plan"
Cohesion: 0.22
Nodes (4): PlanTest, _Lenient, plan(), walk()

### Community 202 - "env"
Cohesion: 0.20
Nodes (10): DEB_BUILD_PROFILES, DEB_SUITE, KIND, LINK_REF, PAGES_URL, PROFILES, RELEASE, REPO_GPG_PRIVATE_KEY (+2 more)

### Community 204 - "functionfs_close"
Cohesion: 0.32
Nodes (7): functionfs_close(), init_failed(), interrupt_and_join(), release_endpoints(), sys_io_destroy(), teardown_gadget_dir(), unbind_udc()

### Community 208 - "performance"
Cohesion: 0.67
Nodes (3): performance, needs, runs-on

### Community 209 - "cbmc.h"
Cohesion: 0.13
Nodes (13): ds4t_build_pad_output(), ds4t_calibration_to_usb_layout(), ds4t_crc32(), ds4t_parse_input(), le32(), exact_buffer(), proof_build_feature_bounds(), proof_build_pad_output_bounds() (+5 more)

### Community 210 - "unit"
Cohesion: 0.67
Nodes (3): unit, needs, runs-on

### Community 219 - "site"
Cohesion: 0.29
Nodes (7): site, pages_url, description, value, needs, outputs, runs-on

### Community 221 - "steps"
Cohesion: 0.33
Nodes (6): container, env, runs-on, steps, DEBIAN_FRONTEND, deb

### Community 224 - "Installing ds4-translator from the apt repository"
Cohesion: 0.33
Nodes (6): Add the repository, How it is built (for maintainers), Install, Installing ds4-translator from the apt repository, Notes, Remove

### Community 225 - "package-install-test.sh"
Cohesion: 0.73
Nodes (5): die(), install_arch(), install_deb(), install_rpm(), package-install-test.sh script

### Community 226 - "ButtonMap"
Cohesion: 0.40
Nodes (5): ButtonMap, ds4_byte, ds4_mask, xbox_byte, xbox_mask

### Community 227 - "rpm"
Cohesion: 0.50
Nodes (4): rpm, container, runs-on, strategy

## Knowledge Gaps
- **493 isolated node(s):** `kSourceCount`, `m_accumulated`, `m_active`, `m_allSources`, `m_buffer` (+488 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1419 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **85 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `DaemonController` connect `DaemonController (UI)` to `TrayIcon::summary`, `TrayHost`, `UI IPC client`, `dualshock4_touch_point`, `AppController (UI)`, `CalibrationController`, `DaemonController::DaemonController`, `daemoncontroller.cpp`?**
  _High betweenness centrality (0.041) - this node is a cross-community bridge._
- **Are the 35 inferred relationships involving `TEST()` (e.g. with `backend_values()` and `build_calibrate()`) actually correct?**
  _`TEST()` has 35 INFERRED edges - model-reasoned connections that need verification._
- **What connects `kSourceCount`, `m_accumulated`, `m_active` to the rest of the system?**
  _493 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Result` be split into smaller, more focused modules?**
  _Cohesion score 0.10285714285714286 - nodes in this community are weakly interconnected._
- **Why does `close()` connect `close` to `functionfs_init`, `TEST_F`, `intercept.c`, `ds4-ctl CLI`, `UI IPC client`, `src/main.cpp`, `TEST`, `inputmonitor.cpp`, `PhysicalNode`, `milliseconds`, `fs-util.cpp`, `libusb_stub.cpp`, `hid-bpf-transport.cpp`, `functionfs_close`, `virtual-check.c`, `pad-client.c`, `InputMonitor::disconnectStream`, `ControllerType`, `fake-pad.c`, `test_ipc_transport.cpp`, `main`?**
  _High betweenness centrality (0.040) - this node is a cross-community bridge._
- **Are the 34 inferred relationships involving `main()` (e.g. with `ds4t_build_feature()` and `ds4t_parse_input()`) actually correct?**
  _`main()` has 34 INFERRED edges - model-reasoned connections that need verification._
- **Should `Qt UI model (DS4 settings)` be split into smaller, more focused modules?**
  _Cohesion score 0.03278688524590164 - nodes in this community are weakly interconnected._