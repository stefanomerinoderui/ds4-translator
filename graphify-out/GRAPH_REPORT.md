# Graph Report - ds4-translator  (2026-12-01)

## Corpus Check
- 186 files · ~193,471 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 51 file(s) not represented in the graph (top: .qml 16, (none) 13, .in 5)
- WARNING: 51 of 242 files seen (21%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3249 nodes · 6161 edges · 233 communities (146 shown, 87 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 704 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `43a97fb5`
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
- Technical Details, Backends & Development
- Executor
- intercept.c
- Hardware verify.sh
- DaemonController (UI)
- ds4-ctl CLI
- TEST
- UI IPC client
- libudev stub tests
- src/main.cpp
- hid-bpf/hid_bpf_helpers.h
- USB HID transport (libusb)
- ds4t-vcore.c
- pairing.cpp
- dualshock4_input_report_common
- BtOutputPacer
- AppController (UI)
- FunctionFSDevice
- TrayIcon
- hid-unbind-detect.cpp
- TEST_F
- Console
- daemoncontroller.cpp
- steps
- singleinstance.cpp
- TEST_F
- steps
- InputState
- ui/src/main.cpp
- TEST_F
- scenario_from
- inputmonitor.cpp
- string
- TrayHost
- unistd
- DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)
- cbmc.h
- usb_hid_transport_open
- singleinstance.cpp
- TEST_F
- appcontroller.cpp
- Button
- kernel-vm.yml
- Button
- jobs
- name
- DualShock 4 base layout diagram (unlabelled SVG)
- plan
- TEST
- steps
- ds4t-vhid.c
- libusb_stub.cpp
- Security findings register
- time
- Hide methods (legacy/unbind/unlink)
- CablePairTest
- TimingStats
- TEST
- steps
- IncludeTest
- steps
- udev-spoof.c
- OutputState
- Unimplemented DualShock 4 features
- driver-transport.cpp
- technical-details.md
- ep0_loop
- inputmonitor.h
- paths.h
- Bluetooth HID authorization prompt screenshot
- TEST
- ds4t-chardev.c
- cstdint
- ipc-client.cpp
- static_checks.sh
- FakeBus
- ds4t-driver.c
- bisect-capabilities.sh
- Source
- ds4-ctl-completion.bash
- steps
- ds4t-translate.c
- CalibrationController
- simulate_arch_release.sh
- ioctl
- pad-client.c
- rebind-unbound-controllers.sh
- bt-disconnect.sh
- build.sh
- InputMonitor::disconnectStream
- Graphify usage rules
- ControllerType
- TEST
- dualshock4_touch_point
- dualshock4_touch_report
- BtSuppression
- main
- dualshock4_input_report_common
- string
- fake-pad.c
- StickCoverage
- test-hotswap.sh
- paths.h
- closedir
- transport-check.cpp
- Installing ds4-translator from the apt repository
- on
- lib.sh
- SingleInstance
- test_ipc_transport.cpp
- HideMethod
- test-binder.sh
- test-gadget.sh
- test-virtual.sh
- steps.py
- hid-ds4-translator (kernel module)
- rules
- functionfs-backend.c
- TEST
- string
- CalibrationTarget
- analyze.sh
- run-vm.sh
- test-faults.sh
- capture_physical_features_usb
- FakeBus
- DriverTransportTest
- QObject
- QString
- interrupt_transfer
- Flags
- TEST
- RootBroker
- TEST
- calibrationcontroller.cpp
- TEST
- Action
- vector
- toStringList
- with
- proof_merge_output_spec.c
- steps
- on
- test_functionfs_aio.cpp
- pthread_t
- ipc-client.cpp
- run.sh
- ipc-client.h
- with
- plan
- build-and-release
- TEST
- How it is built (for maintainers)
- check-config.sh
- ReadStatus
- ds4t_output
- steps
- site
- steps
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
- `TEST()` --calls--> `dpad_name()`  [INFERRED]
  tests/unit/test_ipc_protocol.cpp → src/ipc-client.cpp
- `LLVMFuzzerTestOneInput()` --calls--> `parse_hid_id()`  [INFERRED]
  tests/fuzz/fuzz_parsers.cpp → src/hid-unbind-detect.cpp
- `run_virtual_ui()` --calls--> `read()`  [INFERRED]
  src/ctl.cpp → tools/ds4-intercept/intercept.c

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Arch package release and signing pipeline** — packaging_arch_readme_pacman_repository, packaging_arch_readme_arch_repo_ci, packaging_arch_readme_signing, packaging_arch_index_pacman_repo_page [EXTRACTED 1.00]
- **Mechanisms for hiding the Bluetooth physical pad** — docs_how_it_works_hide_methods, docs_how_it_works_hid_generic_swap, docs_how_it_works_mac_squat, docs_how_it_works_unlink_nodes [EXTRACTED 1.00]

## Communities (233 total, 87 thin omitted)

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

### Community 5 - "deploy-arch-repo"
Cohesion: 0.14
Nodes (12): ds4_usb_devices(), main(), measure(), parse_in_completion(), percentile(), read_text(), report_key(), completions() (+4 more)

### Community 6 - "ds4t-gadget.c"
Cohesion: 0.10
Nodes (33): ds4t_gadget_alloc_req(), ds4t_gadget_bind(), ds4t_gadget_class(), ds4t_gadget_config_desc(), ds4t_gadget_disable(), ds4t_gadget_disconnect(), ds4t_gadget_enable(), ds4t_gadget_event() (+25 more)

### Community 7 - "TEST_F"
Cohesion: 0.12
Nodes (5): ds4_add(), TEST_F(), uevent(), UeventFeed, fds_

### Community 8 - "Technical Details, Backends & Development"
Cohesion: 0.08
Nodes (26): dualshock4_input_report_common, accel, buttons, gyro, reserved2, reserved3, rx, ry (+18 more)

### Community 9 - "Executor"
Cohesion: 0.14
Nodes (9): Step, substitute(), Executor, hit(), probe(), Outcome, Runner, StepFailed (+1 more)

### Community 10 - "intercept.c"
Cohesion: 0.13
Nodes (38): bind, unbind_udc(), write_file_str(), on_ringbuf_report(), hid_uevent_monitor_open(), background_delayed_udevadm_trigger(), read_hid_ignore_special_drivers(), setup_ipc_socket() (+30 more)

### Community 11 - "Hardware verify.sh"
Cohesion: 0.07
Nodes (31): expect(), expect_includes(), run_cases(), test_completion.sh script, check_virtual_node(), find_virtual_hidraw(), sandbox_errors(), verify.sh script (+23 more)

### Community 12 - "DaemonController (UI)"
Cohesion: 0.05
Nodes (25): DaemonController::beginInteraction(), DaemonController::endInteraction(), DaemonController, m_activeBackend, m_buildError, m_connectionType, m_ds4Backend, m_ds4Name (+17 more)

### Community 13 - "ds4-ctl CLI"
Cohesion: 0.11
Nodes (37): button_names_joined(), ButtonSpec, bit, dpad, name, calibrate_step(), calibrate_stick_center(), calibrate_triggers() (+29 more)

### Community 14 - "TEST"
Cohesion: 0.10
Nodes (19): container, name, runs-on, steps, jobs, build, name, on (+11 more)

### Community 15 - "UI IPC client"
Cohesion: 0.08
Nodes (16): LLVMFuzzerTestOneInput(), IpcClient::closeConnection(), IpcClient::isBusy(), IpcClient::onReadable(), IpcClient::onTimeout(), IpcClient::startNext(), IpcClient, IpcClient::IpcClient() (+8 more)

### Community 16 - "libudev stub tests"
Cohesion: 0.09
Nodes (14): fake_parent(), is_tagged(), physical_ds4(), TEST(), udev_device, devpath, pid, uevent (+6 more)

### Community 17 - "src/main.cpp"
Cohesion: 0.08
Nodes (29): ds4t_merge_output(), apply_virtual_output(), create_virtual_device(), destroy_virtual_device(), device_node_sysfs_path(), drain_stale_reports(), driver_push_ignore_mac(), hidraw_to_hid_id() (+21 more)

### Community 18 - "hid-bpf/hid_bpf_helpers.h"
Cohesion: 0.07
Nodes (17): extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG(), bluez_ds4_device_info(), build_ds4_pairing_report(), cable_pair(), choose_adapter() (+9 more)

### Community 19 - "USB HID transport (libusb)"
Cohesion: 0.08
Nodes (26): abort_transport(), feature_control_transfer(), find_transport(), on_transfer_done(), TransportState, active_transfer, bus_number, ctx (+18 more)

### Community 20 - "ds4t-vcore.c"
Cohesion: 0.09
Nodes (37): ds4t_pad_find(), ds4t_pad_get(), ds4t_pad_put(), ds4t_pad_unregister(), ds4t_release(), ds4t_raw_event(), ds4t_remove(), ds4t_gadget_ep0_complete() (+29 more)

### Community 22 - "dualshock4_input_report_common"
Cohesion: 0.27
Nodes (15): build_flash_mode_report(), build_flash_select_report(), build_reset_report(), calibration_run_step(), controller_reset(), error(), FeatureIo, parse_calibration_target() (+7 more)

### Community 23 - "BtOutputPacer"
Cohesion: 0.08
Nodes (21): BtOutputPacer, cond_, kMinInterval, last_write_, mutex_, pending_, pending_fd_, pending_state_ (+13 more)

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

### Community 29 - "TEST_F"
Cohesion: 0.07
Nodes (25): abi_matches(), copy_field(), driver_transport_attach(), driver_transport_available(), driver_transport_claim(), driver_transport_create_virtual(), driver_transport_destroy_virtual(), driver_transport_detach() (+17 more)

### Community 31 - "daemoncontroller.cpp"
Cohesion: 0.18
Nodes (9): DaemonController::identify(), DaemonController::refreshStatus(), DaemonController::resetLed(), DaemonController::backendValues(), DaemonController::hideMethodValues(), DaemonController::typeValues(), DaemonController::xboxBackendValues(), isHardwareTest() (+1 more)

### Community 32 - "steps"
Cohesion: 0.09
Nodes (22): runs-on, steps, jobs, analyze, name, on, pull_request, push (+14 more)

### Community 33 - "singleinstance.cpp"
Cohesion: 0.19
Nodes (21): ds4_feature(), ds4t_build_ds4(), ds4t_build_dualsense(), ds4t_build_feature(), ds4t_build_gip(), ds4t_build_gip_guide(), ds4t_build_xbox360(), ds4t_decode_ds4_battery() (+13 more)

### Community 34 - "TEST_F"
Cohesion: 0.12
Nodes (3): usb_hid_transport_start(), TEST_F(), UsbTransportTest

### Community 35 - "steps"
Cohesion: 0.11
Nodes (23): runs-on, steps, jobs, clang-tidy, lint, python, runs-on, steps (+15 more)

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

### Community 41 - "string"
Cohesion: 0.11
Nodes (29): capture_physical_features_hidraw(), find_physical_ds4(), find_usb_ds4_hid_id(), get_event_nodes(), is_own_virtual_hidraw(), kick_bt_full_report_mode(), load_remembered_physical_mac(), open_and_hide_physical() (+21 more)

### Community 42 - "TrayHost"
Cohesion: 0.08
Nodes (14): TrayHost::giveUpWaiting(), TrayHost::recheck(), TrayHost::setAvailable(), TrayHost::settle(), TrayHost::start(), TrayHost::statusNotifierHostRegistered(), TrayHost, m_available (+6 more)

### Community 43 - "unistd"
Cohesion: 0.07
Nodes (12): set_error(), write_all(), write_file_atomic(), CablePairTest, dir, key, pad, FakePad (+4 more)

### Community 45 - "DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)"
Cohesion: 0.16
Nodes (16): Controller body outline (g3285), D-pad (g3242 / clipPath3233), Face buttons cross/circle/square/triangle (g3229 group), Dot cluster glyphs (g3982, path3864 series), Inkscape 0.48.1 origin, docname 'Dualshock 4 plain Layout', Vector-path text labels (text4575, text4575-2), DualShock 4 plain layout diagram (SVG, 600x400, Inkscape), Left analog stick (g3262) (+8 more)

### Community 46 - "cbmc.h"
Cohesion: 0.23
Nodes (3): CliTest, run_cli(), scenario_file()

### Community 47 - "usb_hid_transport_open"
Cohesion: 0.16
Nodes (20): steps, needs, runs-on, steps, steps, deb-repo, steps, steps (+12 more)

### Community 48 - "singleinstance.cpp"
Cohesion: 0.22
Nodes (3): SingleInstance::socketPath(), ensurePrivateDirectory(), SingleInstance::SingleInstance()

### Community 49 - "TEST_F"
Cohesion: 0.12
Nodes (6): functionfs_send_event_packet(), FunctionFsAioTest, dev_, out_pipe_, pipe_, TEST_F()

### Community 51 - "Button"
Cohesion: 0.13
Nodes (15): Button, kBtnCircle, kBtnCross, kBtnL1, kBtnL2, kBtnL3, kBtnOptions, kBtnPs (+7 more)

### Community 52 - "kernel-vm.yml"
Cohesion: 0.10
Nodes (20): env, KERNEL_SHA256, KERNEL_VERSION, jobs, kernel-vm, name, runs-on, steps (+12 more)

### Community 53 - "Button"
Cohesion: 0.13
Nodes (15): Button, Circle, Cross, L1, L2, L3, Options, Ps (+7 more)

### Community 54 - "jobs"
Cohesion: 0.18
Nodes (10): concurrency, cancel-in-progress, group, jobs, security-static, name, permissions, contents (+2 more)

### Community 55 - "name"
Cohesion: 0.17
Nodes (16): needs, runs-on, steps, integration, performance, smoke-sanity, needs, runs-on (+8 more)

### Community 56 - "DualShock 4 base layout diagram (unlabelled SVG)"
Cohesion: 0.17
Nodes (12): Shoulder bumpers L1/R1, DualShock 4 controller, DualShock 4 base layout diagram (unlabelled SVG), D-pad, Face buttons (cross, circle, square, triangle), Light bar, PS button, Share and Options buttons (+4 more)

### Community 57 - "plan"
Cohesion: 0.08
Nodes (10): serve_lines(), ServeTest, StreamProcessTest, BadRequest, _execute(), _send(), serve(), _validate() (+2 more)

### Community 58 - "TEST"
Cohesion: 0.14
Nodes (7): parse(), Parsed, bus, ok, product, vendor, TEST()

### Community 59 - "steps"
Cohesion: 0.40
Nodes (5): container, needs, runs-on, steps, compatibility-arch

### Community 60 - "ds4t-vhid.c"
Cohesion: 0.19
Nodes (7): ds4t_control_device(), ds4t_vhid_core(), ds4t_vhid_front_input(), ds4t_vhid_front_start(), ds4t_vhid_output_report(), ds4t_vhid_parse(), ds4t_vhid_raw_request()

### Community 61 - "libusb_stub.cpp"
Cohesion: 0.17
Nodes (22): usb_hid_transport_close(), usb_hid_transport_open(), Clock, last_feature_set(), libusb_attach_kernel_driver(), libusb_claim_interface(), libusb_close(), libusb_context (+14 more)

### Community 62 - "Security findings register"
Cohesion: 0.15
Nodes (16): ds4-ctl status diagnostics, H2 control socket access policy (SO_PEERCRED, ds4-translator group), L5 systemd service sandboxing, M3 USB watchdog use-after-free, Security findings register, Backend selection (uhid vs functionfs), ds4-ctl runtime control utility, ds4-translator daemon (+8 more)

### Community 63 - "time"
Cohesion: 0.17
Nodes (12): buzz_evdev(), buzz_hidraw(), main(), read_text(), steam_pad(), sysfs_nodes(), connect(), fuzz() (+4 more)

### Community 64 - "Hide methods (legacy/unbind/unlink)"
Cohesion: 0.16
Nodes (16): hid-generic swap, Hide methods (legacy/unbind/unlink), MAC squat, Unlink of /dev nodes and reapply sweep, Alternatives to out-of-tree module, Pad character device interface, Kernel module costs and risks (DKMS, Secure Boot, GPL), hid-ds4-translator kernel module (Option A binder) (+8 more)

### Community 65 - "CablePairTest"
Cohesion: 0.15
Nodes (16): bpf_object_path(), find_hidraw_node(), find_pinned_ringbuf(), hid_bpf_transport_close(), hid_bpf_transport_open(), log_write_error(), pump_thread_fn(), run_udev_hid_bpf() (+8 more)

### Community 66 - "TimingStats"
Cohesion: 0.20
Nodes (9): TimingStats, interval_max_us, interval_mean_us, interval_min_us, latency_max_us, latency_mean_us, reports, window_us (+1 more)

### Community 67 - "TEST"
Cohesion: 0.12
Nodes (22): build_parser(), builtin_variables(), cmd_check(), cmd_list(), cmd_run(), load_scenario(), main(), resolve() (+14 more)

### Community 68 - "steps"
Cohesion: 0.22
Nodes (8): description, name, runs, steps, using, name, run, shell

### Community 70 - "steps"
Cohesion: 0.22
Nodes (9): needs, runs-on, steps, strategy, compatibility, compiler, os, fail-fast (+1 more)

### Community 72 - "OutputState"
Cohesion: 0.25
Nodes (8): format_output_line(), OutputState, blue, green, red, rumble_left, rumble_right, parse_output()

### Community 73 - "Unimplemented DualShock 4 features"
Cohesion: 0.33
Nodes (7): FunctionFS backend, How DS4-Translator Works, Haptics rumble heuristic, Emulation type none, udev hide rules (72-ds4-translator-hide.rules), Virtual controller identity and feature reports, Light bar flash passthrough

### Community 74 - "driver-transport.cpp"
Cohesion: 0.33
Nodes (5): Controls, feed, gone, reclaimed, wedge

### Community 75 - "technical-details.md"
Cohesion: 0.16
Nodes (13): Bluetooth HID session teardown (BlueZ send buffer overrun), Debugging and Interceptor Guide, libds4-intercept (LD_PRELOAD tracer), Bluetooth audio output reports, Short BT input report 0x01 fallback, Cable pairing (feature 0x13), dualshock-tools/ds4-tools, PS4 Developer wiki DS4-BT (+5 more)

### Community 76 - "ep0_loop"
Cohesion: 0.10
Nodes (18): ds4t_feature, data, len, reserved, ds4t_info, abi_version, bus, hid_id (+10 more)

### Community 77 - "inputmonitor.h"
Cohesion: 0.09
Nodes (20): ds4t_virtual, fcache, fcache_work, front, gip_guide, gip_key_seq, inbuf, input_lock (+12 more)

### Community 78 - "paths.h"
Cohesion: 0.22
Nodes (12): flag_get(), functionfs_handle_aio(), functionfs_is_configured(), functionfs_is_open(), functionfs_send_input_report(), in_submit_next(), note_result(), out_completed() (+4 more)

### Community 79 - "Bluetooth HID authorization prompt screenshot"
Cohesion: 0.50
Nodes (5): Buttons: Always accept, Accept, Deny, DS4 controller Bluetooth pairing authorization step, Human Interface Device Service (HID), Bluetooth HID authorization prompt screenshot, Wireless Controller (74:E7:D6:3A:47:E8)

### Community 80 - "TEST"
Cohesion: 0.13
Nodes (13): FakePad, answer_mode_read, last_target, mode_was_permanent_during_store, open_device, reject_sets, result, selected_offset (+5 more)

### Community 81 - "ds4t-chardev.c"
Cohesion: 0.13
Nodes (11): ds4t_dbg_show(), ds4t_feature_request(), ds4t_get_calibration(), ds4t_ioctl(), ds4t_pad_report(), ds4t_poll(), ds4t_read(), ds4t_ring_at() (+3 more)

### Community 82 - "cstdint"
Cohesion: 0.15
Nodes (12): ds4t_input, common, num_touch, touch, ds4t_output, blue, flash_off, flash_on (+4 more)

### Community 83 - "ipc-client.cpp"
Cohesion: 0.18
Nodes (25): build_led(), build_set_name(), connect_socket(), controller_values(), decode_buttons(), dpad_name(), errno_text(), format_state_line() (+17 more)

### Community 85 - "FakeBus"
Cohesion: 0.29
Nodes (4): CalibrationStep, CAL_STEP_SAMPLE, CAL_STEP_START, CAL_STEP_STORE

### Community 86 - "ds4t-driver.c"
Cohesion: 0.09
Nodes (21): ds4t_pad_alloc(), ds4t_pad_register(), ds4t_control_release(), ds4t_mac_ignored(), ds4t_attached(), ds4t_bus_event(), ds4t_detach(), ds4t_is_emulated() (+13 more)

### Community 88 - "Source"
Cohesion: 0.50
Nodes (3): Source, Physical, Virtual

### Community 90 - "steps"
Cohesion: 0.22
Nodes (9): security, unit, needs, runs-on, steps, if, needs, runs-on (+1 more)

### Community 91 - "ds4t-translate.c"
Cohesion: 0.16
Nodes (5): ds4t_input_guide(), bt_report(), TEST(), usb_report(), xbox_matrix_input()

### Community 92 - "CalibrationController"
Cohesion: 0.05
Nodes (22): CalibrationController, m_actions, m_coverage, m_instruction, m_ipc, m_keepRotatingHint, m_message, m_pauseTimer (+14 more)

### Community 94 - "ioctl"
Cohesion: 0.17
Nodes (21): driver_transport_get_feature(), driver_transport_set_feature(), hidraw_get_feature(), abs_value(), fill_injected(), get_fail_nth(), guide_burst(), hidraw_rumble() (+13 more)

### Community 95 - "pad-client.c"
Cohesion: 0.17
Nodes (16): ds4t_link, hid_id, ds4t_mac, str, do_calibration(), do_control(), do_feature_get(), do_feature_set() (+8 more)

### Community 101 - "ControllerType"
Cohesion: 0.10
Nodes (33): backend_for_type(), create_kernel_virtual(), create_virtual_device_backend(), emit_input_report(), ffs_target_for_type(), read_backend_config(), read_config(), read_name_config() (+25 more)

### Community 102 - "TEST"
Cohesion: 0.16
Nodes (3): feature(), pad_output(), TEST()

### Community 103 - "dualshock4_touch_point"
Cohesion: 0.23
Nodes (8): StickCircularity, kBuckets, kMinRadius, m_max, State, circles, filled, filled_count

### Community 104 - "dualshock4_touch_report"
Cohesion: 0.13
Nodes (15): sign, on, pull_request, workflow_call, workflow_dispatch, paths, description, required (+7 more)

### Community 105 - "BtSuppression"
Cohesion: 0.26
Nodes (4): BtSuppression, Ops, exists, usb_present

### Community 106 - "main"
Cohesion: 0.20
Nodes (11): build_synthetic_input(), emit_neutral_report(), SyntheticState, buttons, dpad, l2_analog, lx, ly (+3 more)

### Community 107 - "dualshock4_input_report_common"
Cohesion: 0.11
Nodes (18): Architecture & Protocol Internals, Bounded Proofs (CBMC), Build Dependencies, Building, Testing & Static Analysis, Cable Pairing (`ds4-ctl pair`), Compiler Cache (ccache), Custom Controller Name Caveats (`ds4-ctl set-name`), Kernel Modules & Prerequisites (+10 more)

### Community 108 - "string"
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

### Community 115 - "paths.h"
Cohesion: 0.51
Nodes (8): config_path(), driver_dev_dir(), driver_module_dir(), from_env(), none_sentinel_path(), runtime_dir(), socket_path(), state_dir()

### Community 116 - "closedir"
Cohesion: 0.38
Nodes (10): find_udc(), hid_id_by_mac(), open_hidraw_by_mac(), closedir(), get_tracked_dir(), is_interesting_dir(), opendir(), readdir() (+2 more)

### Community 117 - "transport-check.cpp"
Cohesion: 0.12
Nodes (12): ds4t_debugfs_exit(), ds4t_debugfs_init(), ds4t_control_create_virtual(), ds4t_control_exit(), ds4t_control_init(), ds4t_control_inject(), ds4t_control_ioctl(), ds4t_control_link_virtual() (+4 more)

### Community 118 - "Installing ds4-translator from the apt repository"
Cohesion: 0.11
Nodes (16): pacman repository landing page, arch-repo release CI job and GitHub Pages deploy, Arch pacman repository setup, Package signing with release subkey, Add the repository, How it is built (for maintainers), Install, Installing ds4-translator from the apt repository (+8 more)

### Community 119 - "on"
Cohesion: 0.20
Nodes (16): check(), Flags, kBluetooth, kDualSense, kNoPadCalib, kRealBattery, kSkipLed, kStampCrc (+8 more)

### Community 120 - "lib.sh"
Cohesion: 0.21
Nodes (9): bound_driver(), check(), check_no_splat(), cleanup(), hid_dev_by_mac(), nok(), ok(), lib.sh script (+1 more)

### Community 121 - "SingleInstance"
Cohesion: 0.24
Nodes (5): SingleInstance::listen(), SingleInstance::notifyRunningInstance(), SingleInstance, m_server, public

### Community 124 - "test_ipc_transport.cpp"
Cohesion: 0.17
Nodes (6): FakeDaemon, dir_, handler_, listen_fd_, thread_, read_command()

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

### Community 129 - "steps.py"
Cohesion: 0.14
Nodes (14): strategy, image, kind, profiles, suite, container, needs, runs-on (+6 more)

### Community 130 - "hid-ds4-translator (kernel module)"
Cohesion: 0.29
Nodes (7): Build, hid-ds4-translator (kernel module), Install with DKMS, Lint and static analysis, Secure Boot, Test without hardware, Try it

### Community 131 - "rules"
Cohesion: 0.33
Nodes (5): rules, self-repository, superfluous-actions, disable, ignore

### Community 132 - "functionfs-backend.c"
Cohesion: 0.12
Nodes (22): build_feature_report(), build_ffs_descriptors(), build_ffs_strings(), decode_output(), ensure_configfs_mounted(), ep0_loop(), flag_set(), functionfs_aio_fd() (+14 more)

### Community 133 - "TEST"
Cohesion: 0.12
Nodes (4): ds4_report(), ds5_report(), parse(), TEST()

### Community 134 - "string"
Cohesion: 0.13
Nodes (10): Clock, DriverTransportTest, dev_dir_, module_dir_, root_, Clock, main(), read_reports() (+2 more)

### Community 135 - "CalibrationTarget"
Cohesion: 0.36
Nodes (9): build_calibration_command(), calibration_target_name(), CalibrationTarget, CAL_STICK_CENTER, CAL_STICK_RANGE, CAL_TRIGGERS, read_status(), stick_target() (+1 more)

### Community 139 - "capture_physical_features_usb"
Cohesion: 0.25
Nodes (8): driver_transport_get_calibration(), functionfs_set_calibration(), functionfs_set_ds4_firmware(), capture_physical_features_usb(), clear_physical_firmware(), load_physical_calibration(), set_physical_calibration(), store_physical_imu_cal()

### Community 142 - "FakeBus"
Cohesion: 0.25
Nodes (5): FakeBus, bind_attempts, bt_bound, bt_exists, usb

### Community 145 - "DriverTransportTest"
Cohesion: 0.14
Nodes (5): ds4t_output, AppliedOutput, found, req, Packet

### Community 150 - "QObject"
Cohesion: 0.29
Nodes (7): physical_feature_path(), PhysicalFeatureIo, fd_, Path, Driver, Hidraw, UsbTransport

### Community 151 - "QString"
Cohesion: 0.29
Nodes (8): backend_type_config_str(), backend_type_name(), BackendType, BACKEND_FUNCTIONFS, BACKEND_KERNEL, BACKEND_KERNEL_USB, BACKEND_UHID, write_config()

### Community 153 - "interrupt_transfer"
Cohesion: 0.31
Nodes (7): cancel_active_transfer(), interrupt_transfer(), transfer_status_to_error(), libusb_alloc_transfer(), libusb_cancel_transfer(), libusb_free_transfer(), libusb_submit_transfer()

### Community 154 - "Flags"
Cohesion: 0.15
Nodes (21): backend_controller_values(), backend_values(), build_calibrate(), build_set_backend(), build_set_hide_method(), build_set_mac_squat(), build_set_type(), calibration_target_values() (+13 more)

### Community 155 - "TEST"
Cohesion: 0.13
Nodes (4): axis(), circle_into(), TEST(), turn()

### Community 156 - "RootBroker"
Cohesion: 0.15
Nodes (4): RootBrokerTest, BrokerError, RootBroker, CommandRunner

### Community 158 - "calibrationcontroller.cpp"
Cohesion: 0.19
Nodes (6): CalibrationController::CalibrationController(), CalibrationController::targets(), CalibrationController::cancel(), CalibrationController::resetController(), CalibrationController::runNext(), toStringList()

### Community 159 - "TEST"
Cohesion: 0.28
Nodes (3): ns_per_op(), report(), TEST()

### Community 160 - "Action"
Cohesion: 0.20
Nodes (10): Action, Kind, Command, Pause, Prompt, Rotate, Store, page (+2 more)

### Community 161 - "vector"
Cohesion: 0.23
Nodes (11): device_still_present(), find_hid_interface(), is_own_virtual_usb_device(), libusb_device, libusb_free_config_descriptor(), libusb_free_device_list(), libusb_get_active_config_descriptor(), libusb_get_bus_number() (+3 more)

### Community 165 - "with"
Cohesion: 0.29
Nodes (7): with, fetch-depth, if-no-files-found, key, name, path, persist-credentials

### Community 171 - "proof_merge_output_spec.c"
Cohesion: 0.18
Nodes (10): container, runs-on, concurrency, cancel-in-progress, group, jobs, arch, name (+2 more)

### Community 178 - "steps"
Cohesion: 0.20
Nodes (9): dualshock4_touch_point, contact, x_hi, x_lo, y_hi, y_lo, dualshock4_touch_report, points (+1 more)

### Community 179 - "on"
Cohesion: 0.33
Nodes (6): on, pull_request, push, workflow_call, workflow_dispatch, branches

### Community 182 - "test_functionfs_aio.cpp"
Cohesion: 0.31
Nodes (7): init_functions(), is_virtual_sony_controller(), next_uevent_buffer(), udev_device_get_parent_with_subsystem_devtype(), udev_device_get_subsystem(), udev_device_get_sysattr_value(), virtual_mac_serial()

### Community 195 - "ipc-client.cpp"
Cohesion: 0.70
Nodes (4): flash_differs(), led_differs(), proof_merge_output_spec(), rumble_differs()

### Community 196 - "run.sh"
Cohesion: 0.70
Nodes (4): build_goto(), directive(), run_proof(), run.sh script

### Community 199 - "ipc-client.h"
Cohesion: 0.15
Nodes (7): StatusField, key, value, LLVMFuzzerTestOneInput(), write_hid_driver_sysfs(), write_hid_driver_sysfs_for(), sample_state()

### Community 200 - "with"
Cohesion: 0.05
Nodes (48): needs, permissions, runs-on, steps, cancel-in-progress, group, concurrency, environment (+40 more)

### Community 201 - "plan"
Cohesion: 0.22
Nodes (4): PlanTest, _Lenient, plan(), walk()

### Community 202 - "build-and-release"
Cohesion: 0.20
Nodes (10): DEB_BUILD_PROFILES, DEB_SUITE, KIND, LINK_REF, PAGES_URL, PROFILES, RELEASE, REPO_GPG_PRIVATE_KEY (+2 more)

### Community 204 - "How it is built (for maintainers)"
Cohesion: 0.40
Nodes (5): How it is built (for maintainers), One-time GitHub Pages setup, Packages and repositories, Previewing the site locally, Signing

### Community 208 - "ReadStatus"
Cohesion: 0.40
Nodes (5): ReadStatus, Again, Data, Eof, Error

### Community 209 - "ds4t_output"
Cohesion: 0.08
Nodes (16): ds4t_battery_state, DS4T_BATTERY_CHARGING, DS4T_BATTERY_DISCHARGING, DS4T_BATTERY_FULL, ds4t_build_pad_output(), ds4t_calibration_to_usb_layout(), ds4t_crc32(), le32() (+8 more)

### Community 210 - "steps"
Cohesion: 0.50
Nodes (4): needs, runs-on, steps, formal

### Community 219 - "site"
Cohesion: 0.29
Nodes (7): site, pages_url, description, value, needs, outputs, runs-on

### Community 221 - "steps"
Cohesion: 0.33
Nodes (6): container, env, runs-on, steps, DEBIAN_FRONTEND, deb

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
- **493 isolated node(s):** `name`, `bit`, `dpad`, `name`, `arg_completions` (+488 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1414 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **87 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `close()` connect `intercept.c` to `functionfs-backend.c`, `string`, `TEST_F`, `ds4-ctl CLI`, `UI IPC client`, `src/main.cpp`, `pairing.cpp`, `TEST_F`, `inputmonitor.cpp`, `string`, `unistd`, `TEST_F`, `libusb_stub.cpp`, `CablePairTest`, `ipc-client.cpp`, `ioctl`, `pad-client.c`, `InputMonitor::disconnectStream`, `ControllerType`, `fake-pad.c`, `test_ipc_transport.cpp`?**
  _High betweenness centrality (0.044) - this node is a cross-community bridge._
- **Are the 35 inferred relationships involving `TEST()` (e.g. with `backend_values()` and `build_calibrate()`) actually correct?**
  _`TEST()` has 35 INFERRED edges - model-reasoned connections that need verification._
- **What connects `name`, `bit`, `dpad` to the rest of the system?**
  _493 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Result` be split into smaller, more focused modules?**
  _Cohesion score 0.10285714285714286 - nodes in this community are weakly interconnected._
- **Why does `InputMonitor` connect `Qt UI model (DS4 settings)` to `TimingStats`, `InputMonitor::disconnectStream`, `InputState`, `OutputState`, `inputmonitor.cpp`, `Button`, `Source`, `.selected`, `inputmonitor.h`?**
  _High betweenness centrality (0.041) - this node is a cross-community bridge._
- **Are the 34 inferred relationships involving `main()` (e.g. with `ds4t_build_feature()` and `ds4t_parse_input()`) actually correct?**
  _`main()` has 34 INFERRED edges - model-reasoned connections that need verification._
- **Should `Qt UI model (DS4 settings)` be split into smaller, more focused modules?**
  _Cohesion score 0.03278688524590164 - nodes in this community are weakly interconnected._