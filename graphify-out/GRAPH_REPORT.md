# Graph Report - ds4-translator  (2026-12-01)

## Corpus Check
- 184 files · ~184,897 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 50 file(s) not represented in the graph (top: .qml 16, (none) 13, .in 5)
- WARNING: 50 of 239 files seen (21%) have no supported extractor and are missing from this graph entirely. It may look complete while representing only part of the codebase.

## Summary
- 3110 nodes · 5936 edges · 232 communities (143 shown, 89 thin omitted)
- Extraction: 89% EXTRACTED · 11% INFERRED · 0% AMBIGUOUS · INFERRED: 682 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `37783cf9`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- Result
- Qt UI model (DS4 settings)
- CircularityTest
- Translation unit tests
- TEST
- kernel.yml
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
- hid-bpf-transport.cpp
- hid-bpf/hid_bpf_helpers.h
- USB HID transport (libusb)
- ds4t-vcore.c
- vector
- translate.cpp
- BtOutputPacer
- AppController (UI)
- FunctionFSDevice
- TrayIcon
- hid-unbind-detect.cpp
- TEST_F
- Console
- daemoncontroller.cpp
- steps
- SingleInstance
- TEST_F
- steps
- InputState
- ui/src/main.cpp
- TEST_F
- scenario_from
- inputmonitor.cpp
- src/main.cpp
- TrayHost
- with
- DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)
- cbmc.h
- RoundRestart
- TEST
- TEST_F
- appcontroller.cpp
- Button
- kernel-vm.yml
- Button
- tests.yml
- with
- DualShock 4 base layout diagram (unlabelled SVG)
- cli.py
- TEST
- jobs
- ds4t-vhid.c
- libusb_stub.cpp
- Security findings register
- time
- Hide methods (legacy/unbind/unlink)
- helpers.py
- TimingStats
- TEST
- steps
- IncludeTest
- compatibility
- functionfs-backend.h
- OutputState
- How DS4-Translator Works
- QString
- technical-details.md
- Unimplemented DualShock 4 features
- paths.h
- Bluetooth HID authorization prompt screenshot
- e2e-latency.py
- ds4t-chardev.c
- sign
- functionfs_handle_aio
- static_checks.sh
- FakeUI
- ds4t-driver.c
- bisect-capabilities.sh
- Source
- ds4-ctl-completion.bash
- security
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
- main
- fake-pad.c
- StickCoverage
- test-hotswap.sh
- pairing.cpp
- closedir
- hid-driver-sysfs.h
- ds4-translator README
- controller_values
- lib.sh
- scenario.py
- close
- test-binder.sh
- test-gadget.sh
- test-virtual.sh
- steps.py
- hid-ds4-translator (kernel module)
- rules
- functionfs-backend.c
- TEST
- string
- integration
- analyze.sh
- run-vm.sh
- test-faults.sh
- install-test
- run.sh
- test_driver_transport.cpp
- interrupt_transfer
- Flags
- TEST
- RootBroker
- Controls
- calibrationcontroller.cpp
- TEST
- Action
- toStringList
- ds4t-control.c
- ipc-client.h
- proof_merge_output_spec.c
- performance
- libusb_device
- unistd
- ipc-client.cpp
- TEST
- PhysicalFeatureIo
- unit
- with
- ReadStatus
- fuzz_kernel_translate.cpp
- jobs
- test_pairing.cpp
- check-config.sh
- ds4t-translate.h
- env
- fs-util.cpp
- test_steps.py
- site
- steps
- TEST
- Installing ds4-translator from the apt repository
- Installing ds4-translator from the dnf repository
- package-install-test.sh
- extract_bits
- TouchPoint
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
3. `main()` - 78 edges
4. `DaemonController` - 73 edges
5. `TEST()` - 72 edges
6. `CalibrationController` - 67 edges
7. `close()` - 48 edges
8. `AppController` - 45 edges
9. `ioctl()` - 42 edges
10. `TransportState` - 34 edges

## Surprising Connections (you probably didn't know these)
- `Bounded Proofs (CBMC)` --references--> `ds4t_crc32()`  [INFERRED]
  docs/technical-details.md → kernel/ds4t-translate.c
- `Architecture & Protocol Internals` --references--> `emit_neutral_report()`  [INFERRED]
  docs/technical-details.md → src/main.cpp
- `on_ringbuf_report()` --calls--> `write()`  [INFERRED]
  src/hid-bpf-transport.cpp → tools/ds4-intercept/intercept.c
- `TEST()` --calls--> `dpad_name()`  [INFERRED]
  tests/unit/test_ipc_protocol.cpp → src/ipc-client.cpp
- `proof_build_pad_output_bounds()` --calls--> `ds4t_build_pad_output()`  [INFERRED]
  tests/cbmc/proof_build_pad_output_bounds.c → kernel/ds4t-translate.c

## Import Cycles
- None detected.

## Hyperedges (group relationships)
- **Arch package release and signing pipeline** — packaging_arch_readme_pacman_repository, packaging_arch_readme_arch_repo_ci, packaging_arch_readme_signing, packaging_arch_index_pacman_repo_page [EXTRACTED 1.00]
- **Mechanisms for hiding the Bluetooth physical pad** — docs_how_it_works_hide_methods, docs_how_it_works_hid_generic_swap, docs_how_it_works_mac_squat, docs_how_it_works_unlink_nodes [EXTRACTED 1.00]

## Communities (232 total, 89 thin omitted)

### Community 0 - "Result"
Cohesion: 0.19
Nodes (7): FakeRunner, RepeatTest, RestoreTest, run_scenario(), RunStepTest, WaitForTest, Result

### Community 1 - "Qt UI model (DS4 settings)"
Cohesion: 0.03
Nodes (21): InputMonitor, kSourceCount, m_accumulated, m_active, m_allSources, m_buffer, m_connectionNote, m_fd (+13 more)

### Community 2 - "CircularityTest"
Cohesion: 0.08
Nodes (14): StickCircularity, kBuckets, kMinRadius, m_max, State, circles, filled, filled_count (+6 more)

### Community 4 - "TEST"
Cohesion: 0.04
Nodes (6): bluetooth_calibration_report(), fill_payload(), le16(), make_firmware_report(), neutral(), TEST()

### Community 5 - "kernel.yml"
Cohesion: 0.10
Nodes (19): container, name, runs-on, steps, jobs, build, name, on (+11 more)

### Community 6 - "ds4t-gadget.c"
Cohesion: 0.11
Nodes (27): ds4t_gadget_alloc_req(), ds4t_gadget_bind(), ds4t_gadget_class(), ds4t_gadget_config_desc(), ds4t_gadget_disable(), ds4t_gadget_disconnect(), ds4t_gadget_enable(), ds4t_gadget_exit() (+19 more)

### Community 7 - "TEST_F"
Cohesion: 0.12
Nodes (5): ds4_add(), TEST_F(), uevent(), UeventFeed, fds_

### Community 8 - "Technical Details, Backends & Development"
Cohesion: 0.12
Nodes (16): Bounded Proofs (CBMC), Build Dependencies, Building, Testing & Static Analysis, Cable Pairing (`ds4-ctl pair`), Custom Controller Name Caveats (`ds4-ctl set-name`), Kernel Modules & Prerequisites, Known Issues — Technical Notes, Running the Test Suites (+8 more)

### Community 9 - "Executor"
Cohesion: 0.13
Nodes (10): count_steps(), Step, substitute(), Executor, hit(), probe(), Outcome, Runner (+2 more)

### Community 10 - "intercept.c"
Cohesion: 0.18
Nodes (28): pump_thread_fn(), classify_path(), decode_evdev_ioctl(), decode_hidraw_ioctl(), decode_ioctl(), dev_type_str(), dup(), dup2() (+20 more)

### Community 11 - "Hardware verify.sh"
Cohesion: 0.07
Nodes (32): expect(), expect_includes(), run_cases(), test_completion.sh script, check_virtual_node(), find_virtual_hidraw(), sandbox_errors(), verify.sh script (+24 more)

### Community 12 - "DaemonController (UI)"
Cohesion: 0.05
Nodes (23): DaemonController::beginInteraction(), DaemonController::endInteraction(), DaemonController, m_activeBackend, m_buildError, m_connectionType, m_ds4Backend, m_ds4Name (+15 more)

### Community 13 - "ds4-ctl CLI"
Cohesion: 0.11
Nodes (37): button_names_joined(), ButtonSpec, bit, dpad, name, calibrate_step(), calibrate_stick_center(), calibrate_triggers() (+29 more)

### Community 14 - "TEST"
Cohesion: 0.06
Nodes (42): build_calibration_command(), build_flash_mode_report(), build_flash_select_report(), build_reset_report(), calibration_run_step(), calibration_target_name(), CalibrationStep, CAL_STEP_SAMPLE (+34 more)

### Community 15 - "UI IPC client"
Cohesion: 0.09
Nodes (16): LLVMFuzzerTestOneInput(), IpcClient::closeConnection(), IpcClient::isBusy(), IpcClient::onReadable(), IpcClient::onTimeout(), IpcClient::startNext(), IpcClient, IpcClient::IpcClient() (+8 more)

### Community 16 - "libudev stub tests"
Cohesion: 0.09
Nodes (14): fake_parent(), is_tagged(), physical_ds4(), TEST(), udev_device, devpath, pid, uevent (+6 more)

### Community 17 - "hid-bpf-transport.cpp"
Cohesion: 0.14
Nodes (17): bpf_object_path(), find_hidraw_node(), find_pinned_ringbuf(), hid_bpf_transport_close(), hid_bpf_transport_open(), log_write_error(), on_ringbuf_report(), pump_thread_fn() (+9 more)

### Community 18 - "hid-bpf/hid_bpf_helpers.h"
Cohesion: 0.13
Nodes (5): BPF_PROG(), extract_bits(), field_end_byte(), field_start_byte(), BPF_PROG()

### Community 19 - "USB HID transport (libusb)"
Cohesion: 0.08
Nodes (26): abort_transport(), feature_control_transfer(), find_transport(), on_transfer_done(), TransportState, active_transfer, bus_number, ctx (+18 more)

### Community 20 - "ds4t-vcore.c"
Cohesion: 0.12
Nodes (29): ds4t_pad_find(), ds4t_pad_get(), ds4t_pad_put(), ds4t_pad_unregister(), ds4t_remove(), ds4t_gadget_ep0_complete(), ds4t_merge_output(), ds4t_parse_mac() (+21 more)

### Community 21 - "vector"
Cohesion: 0.23
Nodes (13): build_calibrate(), build_set_hide_method(), build_set_mac_squat(), calibration_target_values(), check_value(), contains(), hide_method_values(), is_valid_hide_method() (+5 more)

### Community 22 - "translate.cpp"
Cohesion: 0.06
Nodes (42): ds4t_input, common, num_touch, touch, driver_transport_inject(), emit_input_report(), ascii_field(), build_gip_input_report() (+34 more)

### Community 23 - "BtOutputPacer"
Cohesion: 0.08
Nodes (22): BtOutputPacer, cond_, kMinInterval, last_write_, mutex_, pending_, pending_fd_, pending_state_ (+14 more)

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
Cohesion: 0.22
Nodes (15): hid_bus_scan_existing(), hid_devpath_is_own_virtual(), hid_id_env_matches_ds4(), hid_id_sysfs_matches_ds4(), hid_id_unbind(), hid_uevent_monitor_read(), hid_uevent_sender_is_kernel(), is_ds4_vid_pid_bus() (+7 more)

### Community 29 - "TEST_F"
Cohesion: 0.09
Nodes (19): abi_matches(), copy_field(), driver_transport_attach(), driver_transport_available(), driver_transport_claim(), driver_transport_create_virtual(), driver_transport_detach(), driver_transport_link_virtual() (+11 more)

### Community 31 - "daemoncontroller.cpp"
Cohesion: 0.22
Nodes (5): DaemonController::identify(), DaemonController::refreshStatus(), DaemonController::resetLed(), DaemonController::DaemonController(), isHardwareTest()

### Community 32 - "steps"
Cohesion: 0.09
Nodes (22): runs-on, steps, jobs, analyze, name, on, pull_request, push (+14 more)

### Community 33 - "SingleInstance"
Cohesion: 0.17
Nodes (7): SingleInstance::listen(), SingleInstance::notifyRunningInstance(), SingleInstance::socketPath(), ensurePrivateDirectory(), SingleInstance, m_server, public

### Community 34 - "TEST_F"
Cohesion: 0.12
Nodes (3): usb_hid_transport_start(), TEST_F(), UsbTransportTest

### Community 35 - "steps"
Cohesion: 0.12
Nodes (22): runs-on, steps, jobs, clang-tidy, lint, python, runs-on, steps (+14 more)

### Community 36 - "InputState"
Cohesion: 0.12
Nodes (16): InputState, accel, buttons, dpad, gyro, has_motion, has_touch, l2 (+8 more)

### Community 38 - "TEST_F"
Cohesion: 0.15
Nodes (3): AtomicWrite, dir_, TEST_F()

### Community 39 - "scenario_from"
Cohesion: 0.17
Nodes (3): scenario_from(), ParsingTest, VariablesTest

### Community 40 - "inputmonitor.cpp"
Cohesion: 0.18
Nodes (7): InputMonitor::clearStates(), InputMonitor::dpadName(), InputMonitor::measure(), InputMonitor::note(), InputMonitor::onReadable(), InputMonitor::tryConnect(), InputMonitor::InputMonitor()

### Community 41 - "src/main.cpp"
Cohesion: 0.07
Nodes (45): driver_transport_get_calibration(), functionfs_set_calibration(), functionfs_set_ds4_firmware(), capture_physical_features_hidraw(), capture_physical_features_usb(), clear_physical_firmware(), device_node_sysfs_path(), discard_pending_bt_output() (+37 more)

### Community 42 - "TrayHost"
Cohesion: 0.08
Nodes (14): TrayHost::giveUpWaiting(), TrayHost::recheck(), TrayHost::setAvailable(), TrayHost::settle(), TrayHost::start(), TrayHost::statusNotifierHostRegistered(), TrayHost, m_available (+6 more)

### Community 43 - "with"
Cohesion: 0.16
Nodes (20): steps, needs, runs-on, steps, steps, deb-repo, steps, steps (+12 more)

### Community 45 - "DualShock 4 plain layout diagram (SVG, 600x400, Inkscape)"
Cohesion: 0.16
Nodes (16): Controller body outline (g3285), D-pad (g3242 / clipPath3233), Face buttons cross/circle/square/triangle (g3229 group), Dot cluster glyphs (g3982, path3864 series), Inkscape 0.48.1 origin, docname 'Dualshock 4 plain Layout', Vector-path text labels (text4575, text4575-2), DualShock 4 plain layout diagram (SVG, 600x400, Inkscape), Left analog stick (g3262) (+8 more)

### Community 46 - "cbmc.h"
Cohesion: 0.14
Nodes (8): exact_buffer(), proof_build_feature_bounds(), proof_build_pad_output_bounds(), proof_calibration_layout(), proof_crc32(), proof_parse_input_safe(), proof_parse_input_usb_bt_agree(), proof_parse_output_safe()

### Community 48 - "TEST"
Cohesion: 0.21
Nodes (3): bt_report(), TEST(), usb_report()

### Community 49 - "TEST_F"
Cohesion: 0.11
Nodes (7): functionfs_send_event_packet(), send_gip_guide_event(), FunctionFsAioTest, dev_, out_pipe_, pipe_, TEST_F()

### Community 50 - "appcontroller.cpp"
Cohesion: 0.11
Nodes (3): AppController::AppController(), AppController::autostartFilePath(), SingleInstance::SingleInstance()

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
Nodes (20): steps, steps, steps, steps, steps, steps, steps, steps (+12 more)

### Community 56 - "DualShock 4 base layout diagram (unlabelled SVG)"
Cohesion: 0.17
Nodes (12): Shoulder bumpers L1/R1, DualShock 4 controller, DualShock 4 base layout diagram (unlabelled SVG), D-pad, Face buttons (cross, circle, square, triangle), Light bar, PS button, Share and Options buttons (+4 more)

### Community 57 - "cli.py"
Cohesion: 0.11
Nodes (13): build_parser(), builtin_variables(), cmd_check(), cmd_list(), cmd_run(), load_scenario(), main(), resolve() (+5 more)

### Community 58 - "TEST"
Cohesion: 0.13
Nodes (9): parse_hid_id(), LLVMFuzzerTestOneInput(), parse(), Parsed, bus, ok, product, vendor (+1 more)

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
Cohesion: 0.13
Nodes (15): Bluetooth HID session teardown (BlueZ send buffer overrun), Debugging and Interceptor Guide, ds4-ctl status diagnostics, libds4-intercept (LD_PRELOAD tracer), H2 control socket access policy (SO_PEERCRED, ds4-translator group), L5 systemd service sandboxing, M3 USB watchdog use-after-free, Security findings register (+7 more)

### Community 63 - "time"
Cohesion: 0.17
Nodes (12): buzz_evdev(), buzz_hidraw(), main(), read_text(), steam_pad(), sysfs_nodes(), connect(), fuzz() (+4 more)

### Community 64 - "Hide methods (legacy/unbind/unlink)"
Cohesion: 0.27
Nodes (10): hid-generic swap, Hide methods (legacy/unbind/unlink), MAC squat, Unlink of /dev nodes and reapply sweep, Workaround stack the module would replace, Physical controller hiding, hid-bpf-probe feasibility spike, HID-BPF hid_device_event swallow and ringbuf mirror (+2 more)

### Community 65 - "helpers.py"
Cohesion: 0.24
Nodes (3): CliTest, run_cli(), scenario_file()

### Community 66 - "TimingStats"
Cohesion: 0.20
Nodes (9): TimingStats, interval_max_us, interval_mean_us, interval_min_us, latency_max_us, latency_mean_us, reports, window_us (+1 more)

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

### Community 75 - "technical-details.md"
Cohesion: 0.21
Nodes (7): Alternatives to out-of-tree module, Design study: ds4-translator kernel module, How it is built (for maintainers), One-time GitHub Pages setup, Packages and repositories, Previewing the site locally, Signing

### Community 76 - "Unimplemented DualShock 4 features"
Cohesion: 0.22
Nodes (10): Pad character device interface, Kernel module costs and risks (DKMS, Secure Boot, GPL), hid-ds4-translator kernel module (Option A binder), Short BT input report 0x01 fallback, Cable pairing (feature 0x13), dualshock-tools/ds4-tools, IMU calibration passthrough, PS4 Developer wiki DS4-BT (+2 more)

### Community 78 - "paths.h"
Cohesion: 0.51
Nodes (8): config_path(), driver_dev_dir(), driver_module_dir(), from_env(), none_sentinel_path(), runtime_dir(), socket_path(), state_dir()

### Community 79 - "Bluetooth HID authorization prompt screenshot"
Cohesion: 0.50
Nodes (5): Buttons: Always accept, Accept, Deny, DS4 controller Bluetooth pairing authorization step, Human Interface Device Service (HID), Bluetooth HID authorization prompt screenshot, Wireless Controller (74:E7:D6:3A:47:E8)

### Community 80 - "e2e-latency.py"
Cohesion: 0.20
Nodes (7): ds4_usb_devices(), main(), measure(), parse_in_completion(), percentile(), read_text(), report_key()

### Community 81 - "ds4t-chardev.c"
Cohesion: 0.13
Nodes (12): ds4t_dbg_show(), ds4t_feature_request(), ds4t_get_calibration(), ds4t_ioctl(), ds4t_pad_report(), ds4t_poll(), ds4t_read(), ds4t_release() (+4 more)

### Community 82 - "sign"
Cohesion: 0.13
Nodes (15): sign, on, pull_request, workflow_call, workflow_dispatch, paths, description, required (+7 more)

### Community 83 - "functionfs_handle_aio"
Cohesion: 0.22
Nodes (12): flag_get(), functionfs_handle_aio(), functionfs_is_configured(), functionfs_is_open(), functionfs_send_input_report(), in_submit_next(), note_result(), out_completed() (+4 more)

### Community 86 - "ds4t-driver.c"
Cohesion: 0.13
Nodes (17): ds4t_pad_alloc(), ds4t_pad_register(), ds4t_control_release(), ds4t_mac_ignored(), ds4t_attach(), ds4t_attached(), ds4t_bus_event(), ds4t_detach() (+9 more)

### Community 88 - "Source"
Cohesion: 0.50
Nodes (3): Source, Physical, Virtual

### Community 90 - "security"
Cohesion: 0.67
Nodes (3): security, needs, runs-on

### Community 91 - "ds4t-translate.c"
Cohesion: 0.23
Nodes (19): ds4_feature(), ds4t_build_ds4(), ds4t_build_dualsense(), ds4t_build_feature(), ds4t_build_pad_output(), ds4t_calibration_to_usb_layout(), ds4t_crc32(), ds4t_decode_ds4_battery() (+11 more)

### Community 92 - "CalibrationController"
Cohesion: 0.05
Nodes (22): CalibrationController, m_actions, m_coverage, m_instruction, m_ipc, m_keepRotatingHint, m_message, m_pauseTimer (+14 more)

### Community 94 - "ioctl"
Cohesion: 0.19
Nodes (19): driver_transport_get_feature(), driver_transport_set_feature(), hidraw_get_feature(), abs_value(), fill_injected(), get_fail_nth(), hidraw_rumble(), main() (+11 more)

### Community 95 - "pad-client.c"
Cohesion: 0.21
Nodes (12): do_calibration(), do_control(), do_feature_get(), do_feature_set(), do_hidraw_feature(), do_hold(), do_info(), do_read() (+4 more)

### Community 101 - "ControllerType"
Cohesion: 0.09
Nodes (31): functionfs_set_mac(), backend_for_type(), backend_type_config_str(), backend_type_name(), BackendType, BACKEND_FUNCTIONFS, BACKEND_KERNEL, BACKEND_KERNEL_USB (+23 more)

### Community 102 - "TEST"
Cohesion: 0.16
Nodes (3): feature(), pad_output(), TEST()

### Community 103 - "dualshock4_touch_point"
Cohesion: 0.33
Nodes (6): dualshock4_touch_point, contact, x_hi, x_lo, y_hi, y_lo

### Community 106 - "main"
Cohesion: 0.08
Nodes (34): Architecture & Protocol Internals, driver_transport_destroy_virtual(), functionfs_aio_fd(), apply_virtual_output(), build_synthetic_input(), destroy_virtual_device(), drain_stale_reports(), emit_neutral_report() (+26 more)

### Community 109 - "fake-pad.c"
Cohesion: 0.14
Nodes (9): answer_get_report(), crc32_seeded(), create_device(), handle_events(), main(), send_input(), sleep_ms(), uhid_write() (+1 more)

### Community 112 - "StickCoverage"
Cohesion: 0.15
Nodes (11): StickCoverage::progress(), StickCoverage, kBuckets, kBucketsForCircle, kMinRadius, kTargetCircles, m_sticks, Stick (+3 more)

### Community 114 - "test-hotswap.sh"
Cohesion: 0.21
Nodes (11): cleanup_hotswap(), DS4_CONFIG_PATH, DS4_RUNTIME_DIR, DS4_STATE_DIR, DS4_TEST_UHID_USB_IS_PHYSICAL, phys_binds(), scenario(), test-hotswap.sh script (+3 more)

### Community 115 - "pairing.cpp"
Cohesion: 0.34
Nodes (9): run_pair_command(), bluez_ds4_device_info(), build_ds4_pairing_report(), cable_pair(), choose_adapter(), key_hex(), list_adapters(), parse_bt_mac() (+1 more)

### Community 116 - "closedir"
Cohesion: 0.38
Nodes (10): find_udc(), hid_id_by_mac(), open_hidraw_by_mac(), closedir(), get_tracked_dir(), is_interesting_dir(), opendir(), readdir() (+2 more)

### Community 118 - "ds4-translator README"
Cohesion: 0.20
Nodes (12): pacman repository landing page, arch-repo release CI job and GitHub Pages deploy, Arch pacman repository setup, Package signing with release subkey, Backend selection (uhid vs functionfs), Known issues (Steam MAC, BT auth popup), ds4-translator README, USB priority live hot-swap (+4 more)

### Community 119 - "controller_values"
Cohesion: 0.40
Nodes (5): backend_values(), build_set_backend(), controller_values(), is_valid_backend(), is_valid_controller()

### Community 120 - "lib.sh"
Cohesion: 0.21
Nodes (9): bound_driver(), check(), check_no_splat(), cleanup(), hid_dev_by_mac(), nok(), ok(), lib.sh script (+1 more)

### Community 121 - "scenario.py"
Cohesion: 0.19
Nodes (13): _argv(), check_variables(), texts(), visit(), _expand_steps(), load(), _number(), _parse_guard() (+5 more)

### Community 124 - "close"
Cohesion: 0.14
Nodes (13): bind, hid_uevent_monitor_open(), background_delayed_udevadm_trigger(), read_hid_ignore_special_drivers(), setup_ipc_socket(), write_hid_ignore_special_drivers(), FakeDaemon, dir_ (+5 more)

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
Cohesion: 0.10
Nodes (9): serve_lines(), ServeTest, StreamProcessTest, BadRequest, _execute(), _send(), serve(), _validate() (+1 more)

### Community 130 - "hid-ds4-translator (kernel module)"
Cohesion: 0.29
Nodes (7): Build, hid-ds4-translator (kernel module), Install with DKMS, Lint and static analysis, Secure Boot, Test without hardware, Try it

### Community 131 - "rules"
Cohesion: 0.33
Nodes (5): rules, self-repository, superfluous-actions, disable, ignore

### Community 132 - "functionfs-backend.c"
Cohesion: 0.16
Nodes (21): build_feature_report(), build_ffs_descriptors(), build_ffs_strings(), decode_output(), ensure_configfs_mounted(), ep0_loop(), flag_set(), functionfs_close() (+13 more)

### Community 133 - "TEST"
Cohesion: 0.13
Nodes (4): ds4_report(), ds5_report(), parse(), TEST()

### Community 134 - "string"
Cohesion: 0.08
Nodes (17): BtSuppression, Ops, exists, usb_present, init_functions(), is_virtual_sony_controller(), next_uevent_buffer(), udev_device_get_parent_with_subsystem_devtype() (+9 more)

### Community 135 - "integration"
Cohesion: 0.67
Nodes (3): needs, runs-on, integration

### Community 139 - "install-test"
Cohesion: 0.14
Nodes (14): strategy, image, kind, profiles, suite, container, needs, runs-on (+6 more)

### Community 142 - "run.sh"
Cohesion: 0.70
Nodes (4): build_goto(), directive(), run_proof(), run.sh script

### Community 145 - "test_driver_transport.cpp"
Cohesion: 0.12
Nodes (10): Clock, DriverTransportTest, dev_dir_, module_dir_, root_, Clock, main(), read_reports() (+2 more)

### Community 153 - "interrupt_transfer"
Cohesion: 0.31
Nodes (7): cancel_active_transfer(), interrupt_transfer(), transfer_status_to_error(), libusb_alloc_transfer(), libusb_cancel_transfer(), libusb_free_transfer(), libusb_submit_transfer()

### Community 154 - "Flags"
Cohesion: 0.29
Nodes (7): Flags, kBluetooth, kDualSense, kNoPadCalib, kRealBattery, kSkipLed, kStampCrc

### Community 155 - "TEST"
Cohesion: 0.11
Nodes (6): normalise(), turn_of(), axis(), circle_into(), TEST(), turn()

### Community 156 - "RootBroker"
Cohesion: 0.21
Nodes (3): RootBrokerTest, BrokerError, RootBroker

### Community 157 - "Controls"
Cohesion: 0.33
Nodes (5): Controls, feed, gone, reclaimed, wedge

### Community 158 - "calibrationcontroller.cpp"
Cohesion: 0.20
Nodes (6): CalibrationController::CalibrationController(), CalibrationController::targets(), CalibrationController::cancel(), CalibrationController::resetController(), CalibrationController::runNext(), toStringList()

### Community 159 - "TEST"
Cohesion: 0.28
Nodes (3): ns_per_op(), report(), TEST()

### Community 160 - "Action"
Cohesion: 0.20
Nodes (10): Action, Kind, Command, Pause, Prompt, Rotate, Store, page (+2 more)

### Community 162 - "toStringList"
Cohesion: 0.43
Nodes (5): DaemonController::backendValues(), DaemonController::hideMethodValues(), QStringList, DaemonController::typeValues(), toStringList()

### Community 165 - "ds4t-control.c"
Cohesion: 0.20
Nodes (11): ds4t_debugfs_exit(), ds4t_debugfs_init(), ds4t_control_create_virtual(), ds4t_control_exit(), ds4t_control_init(), ds4t_control_inject(), ds4t_control_ioctl(), ds4t_control_link_virtual() (+3 more)

### Community 167 - "ipc-client.h"
Cohesion: 0.19
Nodes (3): StatusField, key, value

### Community 171 - "proof_merge_output_spec.c"
Cohesion: 0.70
Nodes (4): flash_differs(), led_differs(), proof_merge_output_spec(), rumble_differs()

### Community 178 - "performance"
Cohesion: 0.67
Nodes (3): performance, needs, runs-on

### Community 179 - "libusb_device"
Cohesion: 0.23
Nodes (11): device_still_present(), find_hid_interface(), is_own_virtual_usb_device(), libusb_device, libusb_free_config_descriptor(), libusb_free_device_list(), libusb_get_active_config_descriptor(), libusb_get_bus_number() (+3 more)

### Community 182 - "unistd"
Cohesion: 0.18
Nodes (4): AppliedOutput, found, req, Packet

### Community 195 - "ipc-client.cpp"
Cohesion: 0.17
Nodes (26): build_led(), build_set_name(), build_set_type(), connect_socket(), decode_buttons(), dpad_name(), errno_text(), format_state_line() (+18 more)

### Community 198 - "PhysicalFeatureIo"
Cohesion: 0.29
Nodes (7): physical_feature_path(), PhysicalFeatureIo, fd_, Path, Driver, Hidraw, UsbTransport

### Community 199 - "unit"
Cohesion: 0.67
Nodes (3): unit, needs, runs-on

### Community 200 - "with"
Cohesion: 0.05
Nodes (48): needs, permissions, runs-on, steps, cancel-in-progress, group, concurrency, environment (+40 more)

### Community 201 - "ReadStatus"
Cohesion: 0.40
Nodes (5): ReadStatus, Again, Data, Eof, Error

### Community 202 - "fuzz_kernel_translate.cpp"
Cohesion: 0.42
Nodes (9): check(), fuzz_battery(), fuzz_feature(), fuzz_input(), fuzz_output(), fuzz_pad_output(), LLVMFuzzerTestOneInput(), put_le32() (+1 more)

### Community 204 - "jobs"
Cohesion: 0.18
Nodes (10): container, runs-on, concurrency, cancel-in-progress, group, jobs, arch, name (+2 more)

### Community 205 - "test_pairing.cpp"
Cohesion: 0.09
Nodes (9): CablePairTest, dir, key, pad, FakePad, accepts_set, answers, sent (+1 more)

### Community 209 - "ds4t-translate.h"
Cohesion: 0.14
Nodes (12): ds4t_battery_state, DS4T_BATTERY_CHARGING, DS4T_BATTERY_DISCHARGING, DS4T_BATTERY_FULL, ds4t_output, blue, flash_off, flash_on (+4 more)

### Community 213 - "env"
Cohesion: 0.20
Nodes (10): DEB_BUILD_PROFILES, DEB_SUITE, KIND, LINK_REF, PAGES_URL, PROFILES, RELEASE, REPO_GPG_PRIVATE_KEY (+2 more)

### Community 214 - "fs-util.cpp"
Cohesion: 0.33
Nodes (3): set_error(), write_all(), write_file_atomic()

### Community 215 - "test_steps.py"
Cohesion: 0.31
Nodes (3): GuardTest, PlanTest, status()

### Community 216 - "site"
Cohesion: 0.29
Nodes (7): site, pages_url, description, value, needs, outputs, runs-on

### Community 217 - "steps"
Cohesion: 0.33
Nodes (6): container, env, runs-on, steps, DEBIAN_FRONTEND, deb

### Community 219 - "Installing ds4-translator from the apt repository"
Cohesion: 0.33
Nodes (6): Add the repository, How it is built (for maintainers), Install, Installing ds4-translator from the apt repository, Notes, Remove

### Community 220 - "Installing ds4-translator from the dnf repository"
Cohesion: 0.33
Nodes (6): Add the repository, How it is built (for maintainers), Install, Installing ds4-translator from the dnf repository, Notes, Remove

### Community 221 - "package-install-test.sh"
Cohesion: 0.73
Nodes (5): die(), install_arch(), install_deb(), install_rpm(), package-install-test.sh script

### Community 222 - "extract_bits"
Cohesion: 0.60
Nodes (3): extract_bits(), field_end_byte(), field_start_byte()

### Community 223 - "TouchPoint"
Cohesion: 0.40
Nodes (5): decode_touch_point(), TouchPoint, active, x, y

### Community 224 - "ButtonMap"
Cohesion: 0.40
Nodes (5): ButtonMap, ds4_byte, ds4_mask, xbox_byte, xbox_mask

### Community 225 - "rpm"
Cohesion: 0.50
Nodes (4): rpm, container, runs-on, strategy

## Knowledge Gaps
- **444 isolated node(s):** `kSourceCount`, `m_accumulated`, `m_active`, `m_allSources`, `m_buffer` (+439 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 1345 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **89 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `InputMonitor` connect `Qt UI model (DS4 settings)` to `TimingStats`, `InputMonitor::disconnectStream`, `InputState`, `OutputState`, `inputmonitor.cpp`, `inputmonitor.h`, `Button`, `Source`, `.selected`?**
  _High betweenness centrality (0.061) - this node is a cross-community bridge._
- **Are the 35 inferred relationships involving `TEST()` (e.g. with `backend_values()` and `build_calibrate()`) actually correct?**
  _`TEST()` has 35 INFERRED edges - model-reasoned connections that need verification._
- **What connects `kSourceCount`, `m_accumulated`, `m_active` to the rest of the system?**
  _444 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Qt UI model (DS4 settings)` be split into smaller, more focused modules?**
  _Cohesion score 0.03278688524590164 - nodes in this community are weakly interconnected._
- **Why does `close()` connect `close` to `functionfs-backend.c`, `TEST_F`, `intercept.c`, `ds4-ctl CLI`, `UI IPC client`, `hid-bpf-transport.cpp`, `test_driver_transport.cpp`, `TEST_F`, `inputmonitor.cpp`, `src/main.cpp`, `TEST_F`, `libusb_stub.cpp`, `ipc-client.cpp`, `TEST`, `fs-util.cpp`, `ioctl`, `pad-client.c`, `InputMonitor::disconnectStream`, `ControllerType`, `main`, `fake-pad.c`?**
  _High betweenness centrality (0.057) - this node is a cross-community bridge._
- **Are the 33 inferred relationships involving `main()` (e.g. with `ds4t_build_feature()` and `ds4t_parse_input()`) actually correct?**
  _`main()` has 33 INFERRED edges - model-reasoned connections that need verification._
- **Should `CircularityTest` be split into smaller, more focused modules?**
  _Cohesion score 0.07681365576102418 - nodes in this community are weakly interconnected._