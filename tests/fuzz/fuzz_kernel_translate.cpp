// libFuzzer target for the kernel module's binary report translation
// (kernel/ds4t-translate.c): pad input reports, output reports from games,
// calibration feature reports, and the reports built from them. In the module
// these parse bytes from USB, Bluetooth and uhid, so an over-read there is a
// kernel oops; here ASan turns it into a crash.
//
// Input layout: byte 0 holds option flags, byte 1 is the feature report
// number and DualSense sequence number, and the rest is the report. The
// report is copied into a heap buffer of exactly its length, so reading one
// byte past it is caught.
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>

#include "ds4t-translate.h"

namespace {

enum Flags : uint8_t {
    kDualSense = 0x01,   // output parsing and feature reports as a DualSense
    kBluetooth = 0x02,   // build the pad output report for Bluetooth
    kRealBattery = 0x04, // pass the pad's battery through to virtual reports
    kStampCrc = 0x08,    // fix up the CRC so the Bluetooth paths are reached
    kNoPadCalib = 0x10,  // build feature 0x02 with the default calibration
    kSkipLed = 0x20,     // the next LED update is swallowed
};

constexpr size_t kBtCalibrationSize = 1 + DS4T_CALIBRATION_SIZE + 4;

void put_le32(uint8_t *p, uint32_t v) {
    for (int i = 0; i < 4; ++i) p[i] = static_cast<uint8_t>(v >> (8 * i));
}

// Without this the fuzzer would have to guess a CRC32 to get past the
// Bluetooth checks; the CRC itself is checked against reference vectors in
// the unit tests.
void stamp_crc(uint8_t *report, size_t len) {
    if (len >= DS4T_BT_INPUT_SIZE && report[0] == DS4T_BT_INPUT_ID) {
        put_le32(report + DS4T_BT_INPUT_SIZE - 4, ds4t_crc32(0xA1, report, DS4T_BT_INPUT_SIZE - 4));
    } else if (len == kBtCalibrationSize && report[0] == 0x05) {
        put_le32(report + len - 4, ds4t_crc32(0xA3, report, len - 4));
    }
}

void check(bool ok) {
    if (!ok) __builtin_trap();
}

void fuzz_input(const uint8_t *report, size_t len, uint8_t flags, uint8_t seq) {
    ds4t_input in;
    if (ds4t_parse_input(report, len, &in) != 0) return;
    check(in.num_touch <= DS4T_MAX_TOUCH);

    const bool real_battery = (flags & kRealBattery) != 0;
    uint8_t out[DS4T_VIRT_REPORT_SIZE];
    ds4t_build_ds4(&in, real_battery, out);
    ds4t_build_dualsense(&in, seq, real_battery, out);
}

ds4t_output fuzz_output(const uint8_t *report, size_t len, uint8_t flags) {
    constexpr unsigned kAllFound = DS4T_OUT_RUMBLE | DS4T_OUT_LED | DS4T_OUT_FLASH;
    ds4t_output req = {};
    const unsigned found = ds4t_parse_output((flags & kDualSense) != 0, report, len, &req);
    check((found & ~kAllFound) == 0);

    ds4t_output state = {};
    bool skip_led = (flags & kSkipLed) != 0;
    const unsigned changed = ds4t_merge_output(found, &req, &skip_led, &state);
    check((changed & ~found) == 0); // only what the report carried can change
    return state;
}

void fuzz_feature(const uint8_t *report, size_t len, uint8_t flags, uint8_t reportnum) {
    uint8_t calib[DS4T_CALIBRATION_SIZE];
    const bool have_calib = ds4t_calibration_to_usb_layout(report, len, calib) == 0;
    const uint8_t mac_le[6] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab};
    uint8_t feature[DS4T_FEATURE_MAX];
    const size_t size = ds4t_build_feature((flags & kDualSense) != 0, reportnum, mac_le,
                                           have_calib && !(flags & kNoPadCalib) ? calib : nullptr, feature);
    check(size <= DS4T_FEATURE_MAX);
}

void fuzz_pad_output(const ds4t_output &state, uint8_t flags) {
    uint8_t out[DS4T_PAD_OUTPUT_MAX];
    const size_t size = ds4t_build_pad_output((flags & kBluetooth) != 0, &state, out);
    check(size == 32 || size == DS4T_PAD_OUTPUT_MAX);
}

void fuzz_battery(uint8_t status) {
    int percent = 0;
    ds4t_battery_state state = DS4T_BATTERY_DISCHARGING;
    ds4t_decode_ds4_battery(status, &percent, &state);
    check(percent >= 0 && percent <= 100);
    check((ds4t_encode_dualsense_battery(percent, state) & 0x0F) <= 10);
}

} // namespace

extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    if (size < 2) return 0;
    const uint8_t flags = data[0];
    const uint8_t reportnum = data[1];
    const size_t len = size - 2;

    const std::unique_ptr<uint8_t[]> report(new uint8_t[len]);
    if (len > 0) std::memcpy(report.get(), data + 2, len);
    if (flags & kStampCrc) stamp_crc(report.get(), len);

    fuzz_input(report.get(), len, flags, reportnum);
    const ds4t_output state = fuzz_output(report.get(), len, flags);
    fuzz_feature(report.get(), len, flags, reportnum);
    fuzz_pad_output(state, flags);
    if (len > 0) fuzz_battery(report[0]);
    return 0;
}
