// The kernel backend's reading of the output reports a game sends the
// emulated pad (kernel/ds4t-translate.c: ds4t_parse_output), in the layouts
// hid-playstation, SDL and Steam produce.
#include <gtest/gtest.h>

#include <array>
#include <vector>

#include "ds4t-translate.h"

namespace {

ds4t_output parse(bool dualsense, const std::vector<uint8_t>& r, unsigned int& found) {
    ds4t_output out{1, 2, 3, 4, 5}; // untouched fields stay as they were
    found = ds4t_parse_output(dualsense, r.data(), r.size(), &out);
    return out;
}

// DualShock 4: report id, then (Bluetooth only) hw control and audio bytes,
// then flags, flags, reserved, right motor, left motor, r, g, b.
std::vector<uint8_t> ds4_report(bool bluetooth, uint8_t flags) {
    std::vector<uint8_t> r(bluetooth ? 78 : 32, 0);
    const size_t c = bluetooth ? 3 : 1;
    r[0] = bluetooth ? 0x11 : 0x05;
    r[c] = flags;
    r[c + 3] = 0xAA; // right (weak)
    r[c + 4] = 0x55; // left (strong)
    r[c + 5] = 10;
    r[c + 6] = 20;
    r[c + 7] = 30;
    return r;
}

// DualSense: report id, then (Bluetooth only) sequence tag and tag, then the
// common block: flag0, flag1, right, left, ..., flag2 at 38, r g b at 44.
std::vector<uint8_t> ds5_report(bool bluetooth, uint8_t flag0, uint8_t flag1, uint8_t flag2) {
    std::vector<uint8_t> r(bluetooth ? 78 : 48, 0);
    const size_t c = bluetooth ? 3 : 1;
    r[0] = bluetooth ? 0x31 : 0x02;
    r[c] = flag0;
    r[c + 1] = flag1;
    r[c + 2] = 0xAA;
    r[c + 3] = 0x55;
    r[c + 38] = flag2;
    r[c + 44] = 10;
    r[c + 45] = 20;
    r[c + 46] = 30;
    return r;
}

} // namespace

TEST(OutputParse, Ds4UsbAndBluetoothLayoutsGiveTheSameState) {
    for (bool bt : {false, true}) {
        unsigned int found = 0;
        const ds4t_output out = parse(false, ds4_report(bt, 0x03), found);
        EXPECT_EQ(found, unsigned(DS4T_OUT_RUMBLE | DS4T_OUT_LED)) << "bt=" << bt;
        EXPECT_EQ(out.motor_right, 0xAA);
        EXPECT_EQ(out.motor_left, 0x55);
        EXPECT_EQ(out.red, 10);
        EXPECT_EQ(out.green, 20);
        EXPECT_EQ(out.blue, 30);
    }
}

TEST(OutputParse, Ds4FlashInEitherLayout) {
    for (bool bt : {false, true}) {
        auto r = ds4_report(bt, 0x04);
        const size_t c = bt ? 3 : 1;
        r[c + 8] = 40;
        r[c + 9] = 50;
        unsigned int found = 0;
        const ds4t_output out = parse(false, r, found);
        EXPECT_EQ(found, unsigned(DS4T_OUT_FLASH)) << "bt=" << bt;
        EXPECT_EQ(out.flash_on, 40);
        EXPECT_EQ(out.flash_off, 50);
        EXPECT_EQ(out.red, 3); // LED untouched
    }
    // USB layout cut short before the flash bytes: the rest still counts.
    auto r = ds4_report(false, 0x06);
    r.resize(10);
    unsigned int found = 0;
    parse(false, r, found);
    EXPECT_EQ(found, unsigned(DS4T_OUT_LED));
}

TEST(OutputParse, Ds4FlagsSelectWhatIsRead) {
    unsigned int found = 0;
    ds4t_output out = parse(false, ds4_report(false, 0x01), found);
    EXPECT_EQ(found, unsigned(DS4T_OUT_RUMBLE));
    EXPECT_EQ(out.red, 3); // LED untouched
    out = parse(false, ds4_report(false, 0x02), found);
    EXPECT_EQ(found, unsigned(DS4T_OUT_LED));
    EXPECT_EQ(out.motor_right, 2); // motors untouched
}

// Firmware 2.21 and later: hid-playstation and SDL ask for rumble through
// flag2 bit 2 ("compatible vibration 2") and leave flag0 bit 0 clear.
TEST(OutputParse, DualSenseVibrationEitherFlagInEitherLayout) {
    for (bool bt : {false, true}) {
        for (auto flags : {std::pair<uint8_t, uint8_t>{0x01, 0x00}, {0x00, 0x04}}) {
            unsigned int found = 0;
            const ds4t_output out = parse(true, ds5_report(bt, flags.first, 0x04, flags.second), found);
            EXPECT_EQ(found, unsigned(DS4T_OUT_RUMBLE | DS4T_OUT_LED)) << "bt=" << bt;
            EXPECT_EQ(out.motor_right, 0xAA);
            EXPECT_EQ(out.motor_left, 0x55);
            EXPECT_EQ(out.blue, 30);
        }
    }
}

TEST(OutputParse, DualSenseHapticsSelectKeepsOnlyTheWeakMotor) {
    unsigned int found = 0;
    const ds4t_output out = parse(true, ds5_report(false, 0x03, 0x00, 0x00), found);
    EXPECT_EQ(out.motor_right, 0xAA);
    EXPECT_EQ(out.motor_left, 0);
}

TEST(OutputParse, OtherReportsAndShortOnesAreIgnored) {
    unsigned int found = 1;
    auto r = ds4_report(false, 0x03);
    r[0] = 0x02; // a DualSense id sent to a DS4
    parse(false, r, found);
    EXPECT_EQ(found, 0u);
    r = ds4_report(true, 0x03);
    r.resize(10); // Bluetooth layout cut short of the light bar
    parse(false, r, found);
    EXPECT_EQ(found, 0u);
    auto s = ds5_report(false, 0x01, 0x04, 0x00);
    s.resize(47);
    parse(true, s, found);
    EXPECT_EQ(found, 0u);
    parse(true, {}, found);
    EXPECT_EQ(found, 0u);
}

// ds4t_merge_output: what the kernel module, the uhid path and the FunctionFS
// gadget all do with a parsed request before it reaches the physical pad.
TEST(OutputMerge, ReportsOnlyWhatChanged) {
    ds4t_output state{ 0, 0, 0, 0, 255 };
    bool skip_led = false;
    const ds4t_output req{ 10, 20, 1, 2, 3 };
    EXPECT_EQ(ds4t_merge_output(DS4T_OUT_RUMBLE | DS4T_OUT_LED, &req, &skip_led, &state),
              unsigned(DS4T_OUT_RUMBLE | DS4T_OUT_LED));
    EXPECT_EQ(state.motor_left, 10);
    EXPECT_EQ(state.blue, 3);
    // The same request again changes nothing.
    EXPECT_EQ(ds4t_merge_output(DS4T_OUT_RUMBLE | DS4T_OUT_LED, &req, &skip_led, &state), 0u);
}

TEST(OutputMerge, FieldsNotFoundAreLeftAlone) {
    ds4t_output state{ 5, 6, 7, 8, 9 };
    bool skip_led = false;
    const ds4t_output req{ 10, 20, 1, 2, 3 };
    EXPECT_EQ(ds4t_merge_output(DS4T_OUT_RUMBLE, &req, &skip_led, &state), unsigned(DS4T_OUT_RUMBLE));
    EXPECT_EQ(state.red, 7);
    EXPECT_EQ(state.blue, 9);
}

TEST(OutputMerge, SkipsOneLightBarUpdateOnly) {
    ds4t_output state{ 0, 0, 0, 0, 255 };
    bool skip_led = true;
    const ds4t_output req{ 10, 20, 1, 2, 3 };
    // The rumble still goes through; the probe-time colour does not.
    EXPECT_EQ(ds4t_merge_output(DS4T_OUT_RUMBLE | DS4T_OUT_LED, &req, &skip_led, &state),
              unsigned(DS4T_OUT_RUMBLE));
    EXPECT_FALSE(skip_led);
    EXPECT_EQ(state.blue, 255);
    EXPECT_EQ(ds4t_merge_output(DS4T_OUT_LED, &req, &skip_led, &state), unsigned(DS4T_OUT_LED));
    EXPECT_EQ(state.blue, 3);
}

TEST(OutputMerge, FlashIsNotSkippedWithTheProbeColour) {
    ds4t_output state{};
    bool skip_led = true;
    const ds4t_output req{ 0, 0, 1, 2, 3, 40, 50 };
    EXPECT_EQ(ds4t_merge_output(DS4T_OUT_LED | DS4T_OUT_FLASH, &req, &skip_led, &state), unsigned(DS4T_OUT_FLASH));
    EXPECT_EQ(state.flash_on, 40);
    EXPECT_EQ(state.flash_off, 50);
    EXPECT_EQ(state.blue, 0);
}

TEST(OutputMerge, RumbleAloneDoesNotUseUpTheSkip) {
    ds4t_output state{};
    bool skip_led = true;
    const ds4t_output req{ 10, 20, 1, 2, 3 };
    ds4t_merge_output(DS4T_OUT_RUMBLE, &req, &skip_led, &state);
    EXPECT_TRUE(skip_led);
}

// Xbox 360: what xpad sends (xpad_play_effect, xpad_send_led_command).
TEST(OutputParse, Xbox360RumbleIsReadAndEverythingElseIgnored) {
    ds4t_output out{1, 2, 3, 4, 5};
    const std::vector<uint8_t> rumble = {0x00, 0x08, 0x00, 0xC0, 0x30, 0x00, 0x00, 0x00};
    EXPECT_EQ(ds4t_parse_xbox360_output(rumble.data(), rumble.size(), &out), unsigned(DS4T_OUT_RUMBLE));
    EXPECT_EQ(out.motor_left, 0xC0);  // strong
    EXPECT_EQ(out.motor_right, 0x30); // weak
    EXPECT_EQ(out.red, 3);            // no light bar on an Xbox pad: untouched
    EXPECT_EQ(out.blue, 5);

    out = ds4t_output{1, 2, 3, 4, 5};
    const std::vector<uint8_t> led = {0x01, 0x03, 0x02};
    EXPECT_EQ(ds4t_parse_xbox360_output(led.data(), led.size(), &out), 0u);
    const std::vector<uint8_t> shortened(rumble.begin(), rumble.begin() + 4);
    EXPECT_EQ(ds4t_parse_xbox360_output(shortened.data(), shortened.size(), &out), 0u);
    const std::vector<uint8_t> other = {0x00, 0x09, 0x00, 0xC0, 0x30};
    EXPECT_EQ(ds4t_parse_xbox360_output(other.data(), other.size(), &out), 0u);
    EXPECT_EQ(ds4t_parse_xbox360_output(nullptr, 0, &out), 0u);
    EXPECT_EQ(out.motor_left, 1);
    EXPECT_EQ(out.motor_right, 2);
}

// GIP (Xbox One S, Series X|S): what xpad sends (xpad_play_effect's GIP case,
// xpad_start_xbox_one's init packets).
TEST(OutputParse, GipRumbleIsScaledAndInitPacketsIgnored) {
    ds4t_output out{1, 2, 3, 4, 5};
    // std::array: GCC's -Wnull-dereference at -O1 (CI) flags the copy below
    // when it is a std::vector.
    const std::array<uint8_t, 13> rumble = {0x09, 0x00, 0x03, 0x09, 0x00, 0x0F, 0x00, 0x00, 0x40, 0x7F, 0xFF, 0x00, 0xEB};
    EXPECT_EQ(ds4t_parse_gip_output(rumble.data(), rumble.size(), &out), unsigned(DS4T_OUT_RUMBLE));
    EXPECT_EQ(out.motor_left, 0x80);  // strong, 0-127 doubled
    EXPECT_EQ(out.motor_right, 0xFE); // weak
    EXPECT_EQ(out.red, 3);

    std::array<uint8_t, 13> over = rumble;
    over[8] = 0x80; // out of range: clamped
    EXPECT_EQ(ds4t_parse_gip_output(over.data(), over.size(), &out), unsigned(DS4T_OUT_RUMBLE));
    EXPECT_EQ(out.motor_left, 255);

    out = ds4t_output{1, 2, 3, 4, 5};
    const std::vector<uint8_t> power_on = {0x05, 0x20, 0x00, 0x01, 0x00};
    EXPECT_EQ(ds4t_parse_gip_output(power_on.data(), power_on.size(), &out), 0u);
    const std::vector<uint8_t> shortened(rumble.begin(), rumble.begin() + 9);
    EXPECT_EQ(ds4t_parse_gip_output(shortened.data(), shortened.size(), &out), 0u);
    EXPECT_EQ(ds4t_parse_gip_output(nullptr, 0, &out), 0u);
    EXPECT_EQ(out.motor_left, 1);
    EXPECT_EQ(out.motor_right, 2);
}
