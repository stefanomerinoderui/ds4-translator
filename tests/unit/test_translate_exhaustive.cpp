// Exhaustive sweeps over the translation helpers whose whole input domain is
// small enough to enumerate: every stick value, every hat value, every
// combination of the 24 DS4 button bits and every battery status byte. A pass
// here is a proof over that domain, not a sample of it.
//
// The expectations come from tables written from the wire-format mapping
// (see the comments in src/translate.cpp and kernel/ds4t-translate.c), never from the code under test, so
// a slip in either one shows up as a mismatch. Each loop stops at its first
// failure and names the input that broke it.
#include <gtest/gtest.h>

#include <cstdint>
#include <cstring>

#include "translate.h"
#include "ds4t-translate.h"

namespace {

// The Xbox reports are built by the kernel module's translation
// (kernel/ds4t-translate.c), shared with the daemon; these feed it the
// DS4 "common" struct the fixtures below are written in.
ds4t_input as_input(const dualshock4_input_report_common& c) {
    ds4t_input in;
    std::memset(&in, 0, sizeof(in));
    std::memcpy(in.common, &c, sizeof(c));
    return in;
}

void build_xbox360_report(const dualshock4_input_report_common& c, uint8_t out[DS4T_XBOX360_REPORT_SIZE]) {
    const ds4t_input in = as_input(c);
    ds4t_build_xbox360(&in, out);
}

size_t build_gip_input_report(const dualshock4_input_report_common& c, bool series, uint8_t seq,
                              uint8_t out[DS4T_GIP_SERIES_REPORT_SIZE]) {
    const ds4t_input in = as_input(c);
    return ds4t_build_gip(&in, series, seq, out);
}

int16_t report_le16(const uint8_t* p) { return static_cast<int16_t>(p[0] | p[1] << 8); }

// One stick axis as the 360 report carries it: X plain, Y inverted.
int16_t xbox_stick_axis(uint8_t value, bool invert) {
    dualshock4_input_report_common c{};
    c.x = c.y = 128;
    c.rx = c.ry = 128;
    c.buttons[0] = 0x08;
    (invert ? c.y : c.x) = value;
    uint8_t out[DS4T_XBOX360_REPORT_SIZE];
    build_xbox360_report(c, out);
    return report_le16(&out[invert ? 8 : 6]);
}

// The d-pad bits the 360 report carries for one DS4 hat value.
uint8_t xbox_dpad_bits(uint8_t hat) {
    dualshock4_input_report_common c{};
    c.x = c.y = c.rx = c.ry = 128;
    c.buttons[0] = hat;
    uint8_t out[DS4T_XBOX360_REPORT_SIZE];
    build_xbox360_report(c, out);
    return out[2] & 0x0F;
}

constexpr size_t XBOX360_REPORT_SIZE = DS4T_XBOX360_REPORT_SIZE;
constexpr size_t GIP_ONE_REPORT_SIZE = DS4T_GIP_ONE_REPORT_SIZE;
constexpr size_t GIP_SERIES_REPORT_SIZE = DS4T_GIP_SERIES_REPORT_SIZE;
constexpr size_t GIP_PACKET_MAX = DS4T_GIP_SERIES_REPORT_SIZE;
// xpad reads the Series pad's Share bit at (packet length - 26).
constexpr size_t GIP_SERIES_SHARE_OFFSET = DS4T_GIP_SERIES_REPORT_SIZE - 26;

// Xbox d-pad bits, the same on the 360 and GIP wire formats.
constexpr uint8_t kUp = 0x01, kDown = 0x02, kLeft = 0x04, kRight = 0x08;

// The DS4 hat: 0 = up, then clockwise in 45-degree steps; 8 and above is
// neutral. Written as compass directions so it does not mirror the code's
// lookup table.
uint8_t expected_dpad(uint8_t hat) {
    if (hat >= 8) return 0;
    uint8_t bits = 0;
    if (hat == 7 || hat <= 1) bits |= kUp;
    if (hat >= 1 && hat <= 3) bits |= kRight;
    if (hat >= 3 && hat <= 5) bits |= kDown;
    if (hat >= 5 && hat <= 7) bits |= kLeft;
    return bits;
}

// One DS4 button bit and the Xbox report bit it sets.
struct ButtonMap {
    int ds4_byte;
    uint8_t ds4_mask;
    size_t xbox_byte;
    uint8_t xbox_mask;
};

// DS4 buttons[0]: hat (low nibble), Square 0x10, Cross 0x20, Circle 0x40,
// Triangle 0x80. buttons[1]: L1 0x01, R1 0x02, L2 0x04, R2 0x08, Share 0x10,
// Options 0x20, L3 0x40, R3 0x80. buttons[2]: PS 0x01, touchpad click 0x02,
// then a frame counter. L2/R2 are analogue triggers on Xbox, so their digital
// bits map to nothing.
constexpr ButtonMap kXbox360Map[] = {
    {1, 0x20, 2, 0x10}, // Options  -> Start
    {1, 0x10, 2, 0x20}, // Share    -> Back
    {2, 0x02, 2, 0x20}, // Touchpad -> Back
    {1, 0x40, 2, 0x40}, // L3
    {1, 0x80, 2, 0x80}, // R3
    {1, 0x01, 3, 0x01}, // L1       -> LB
    {1, 0x02, 3, 0x02}, // R1       -> RB
    {2, 0x01, 3, 0x04}, // PS       -> Guide
    {0, 0x20, 3, 0x10}, // Cross    -> A
    {0, 0x40, 3, 0x20}, // Circle   -> B
    {0, 0x10, 3, 0x40}, // Square   -> X
    {0, 0x80, 3, 0x80}, // Triangle -> Y
};

// GIP has no Guide bit in the input report (it is a separate message), and
// the touchpad is View on the One but its own Share bit on the Series.
constexpr ButtonMap kGipMap[] = {
    {1, 0x20, 4, 0x04}, // Options  -> Menu
    {1, 0x10, 4, 0x08}, // Share    -> View
    {0, 0x20, 4, 0x10}, // Cross    -> A
    {0, 0x40, 4, 0x20}, // Circle   -> B
    {0, 0x10, 4, 0x40}, // Square   -> X
    {0, 0x80, 4, 0x80}, // Triangle -> Y
    {1, 0x01, 5, 0x10}, // L1       -> LB
    {1, 0x02, 5, 0x20}, // R1       -> RB
    {1, 0x40, 5, 0x40}, // L3
    {1, 0x80, 5, 0x80}, // R3
};
constexpr uint8_t kGipView = 0x08;
constexpr uint8_t kTouchpad = 0x02; // in buttons[2]

// Off-centre sticks and part-pressed triggers, so a button that leaked into
// the analogue bytes would change them.
dualshock4_input_report_common analogue_fixture() {
    dualshock4_input_report_common c;
    std::memset(&c, 0, sizeof(c));
    c.x = 17;
    c.y = 201;
    c.rx = 250;
    c.ry = 3;
    c.z = 99;
    c.rz = 180;
    return c;
}

void set_buttons(dualshock4_input_report_common& c, uint32_t bits) {
    c.buttons[0] = static_cast<uint8_t>(bits);
    c.buttons[1] = static_cast<uint8_t>(bits >> 8);
    c.buttons[2] = static_cast<uint8_t>(bits >> 16);
}

#if defined(__SANITIZE_ADDRESS__) || defined(__SANITIZE_THREAD__)
#define DS4_SANITIZED_BUILD 1
#endif

// Calls f with button bit patterns for buttons[0..2]. The plain build walks
// all 2^24 of them. Under ASan/TSan a full walk costs ~40 s and the
// sanitizers learn nothing new after the first few iterations (the buffers
// are fixed-size), so there the 18 meaningful bits (buttons[0], buttons[1],
// PS and touchpad) are still walked in full, but the six frame-counter bits
// only through patterns that set and clear each of them.
template <typename F> void for_each_button_combo(F f) {
#ifdef DS4_SANITIZED_BUILD
    constexpr uint32_t kCounterPatterns[] = {0x00, 0xFC, 0x54, 0xA8};
    for (uint32_t counter : kCounterPatterns) {
        for (uint32_t low = 0; low < (1u << 18); ++low) {
            if (!f(low | (counter << 16))) return;
        }
    }
#else
    for (uint32_t b = 0; b < (1u << 24); ++b) {
        if (!f(b)) return;
    }
#endif
}

} // namespace

// ---------------------------------------------------------------- stick axis

TEST(ExhaustiveXboxHelpers, StickAxisEveryValue) {
    for (bool invert : {false, true}) {
        int32_t previous = 0;
        for (int v = 0; v <= 255; ++v) {
            const int32_t axis = xbox_stick_axis(static_cast<uint8_t>(v), invert);
            // Sign follows the side of the centre (inverted: the other side).
            const int side = v < 128 ? -1 : v > 128 ? 1 : 0;
            const int sign = axis < 0 ? -1 : axis > 0 ? 1 : 0;
            ASSERT_EQ(sign, invert ? -side : side) << "value " << v << " invert " << invert;
            // Strictly monotonic: every step of the DS4 stick moves the axis.
            if (v > 0) {
                if (invert) {
                    ASSERT_LT(axis, previous) << "value " << v;
                } else {
                    ASSERT_GT(axis, previous) << "value " << v;
                }
            }
            previous = axis;

            // Inverted is the negation of the plain value, clamped to int16.
            if (invert) {
                const int32_t plain = xbox_stick_axis(static_cast<uint8_t>(v), false);
                ASSERT_EQ(axis, plain == INT16_MIN ? INT16_MAX : -plain) << "value " << v;
            }
        }
    }
    EXPECT_EQ(xbox_stick_axis(0, false), INT16_MIN);
    EXPECT_EQ(xbox_stick_axis(255, false), INT16_MAX);
}

// -------------------------------------------------------------------- d-pad

// The hat is the low nibble of the DS4's first button byte: 16 values.
TEST(ExhaustiveXboxHelpers, DpadEveryHat) {
    for (int hat = 0; hat <= 15; ++hat) {
        const uint8_t bits = xbox_dpad_bits(static_cast<uint8_t>(hat));
        ASSERT_EQ(bits, expected_dpad(static_cast<uint8_t>(hat))) << "hat " << hat;
        ASSERT_EQ(bits & ~(kUp | kDown | kLeft | kRight), 0) << "hat " << hat;
        ASSERT_NE(bits & (kUp | kDown), kUp | kDown) << "hat " << hat;
        ASSERT_NE(bits & (kLeft | kRight), kLeft | kRight) << "hat " << hat;
    }
    // Each diagonal is exactly its two neighbours pressed together.
    for (uint8_t diagonal : {1, 3, 5, 7}) {
        const uint8_t before = xbox_dpad_bits(static_cast<uint8_t>(diagonal - 1));
        const uint8_t after = xbox_dpad_bits(static_cast<uint8_t>((diagonal + 1) % 8));
        EXPECT_EQ(xbox_dpad_bits(diagonal), before | after) << "hat " << int(diagonal);
    }
}

// ------------------------------------------------------------ Xbox 360 report

TEST(ExhaustiveXbox360Report, EveryButtonComboMapsBitForBit) {
    dualshock4_input_report_common c = analogue_fixture();
    uint8_t reference[XBOX360_REPORT_SIZE];
    build_xbox360_report(c, reference);

    uint8_t out[XBOX360_REPORT_SIZE];
    for_each_button_combo([&](uint32_t b) {
        set_buttons(c, b);
        build_xbox360_report(c, out);

        uint8_t want[XBOX360_REPORT_SIZE];
        std::memcpy(want, reference, sizeof(want));
        want[2] = expected_dpad(c.buttons[0] & 0x0F);
        want[3] = 0;
        for (const ButtonMap& m : kXbox360Map) {
            if (c.buttons[m.ds4_byte] & m.ds4_mask) want[m.xbox_byte] |= m.xbox_mask;
        }
        EXPECT_EQ(0, std::memcmp(out, want, sizeof(out))) << "buttons 0x" << std::hex << b;
        return !::testing::Test::HasFailure();
    });
    EXPECT_EQ(reference[0], 0x00);
    EXPECT_EQ(reference[1], 0x14);
}

// ----------------------------------------------------------------- GIP report

TEST(ExhaustiveGipReport, EveryButtonComboMapsBitForBit) {
    for (bool series : {false, true}) {
        dualshock4_input_report_common c = analogue_fixture();
        const size_t size = series ? GIP_SERIES_REPORT_SIZE : GIP_ONE_REPORT_SIZE;
        uint8_t reference[GIP_PACKET_MAX];
        ASSERT_EQ(build_gip_input_report(c, series, 0, reference), size);

        uint8_t out[GIP_PACKET_MAX];
        uint8_t want[GIP_PACKET_MAX];
        for_each_button_combo([&](uint32_t b) {
            set_buttons(c, b);
            const auto seq = static_cast<uint8_t>(b * 7);
            EXPECT_EQ(build_gip_input_report(c, series, seq, out), size);

            std::memcpy(want, reference, size);
            want[0] = 0x20;
            want[1] = 0x00;
            want[2] = seq;
            want[3] = static_cast<uint8_t>(size - 4);
            want[4] = 0;
            want[5] = expected_dpad(c.buttons[0] & 0x0F);
            for (const ButtonMap& m : kGipMap) {
                if (c.buttons[m.ds4_byte] & m.ds4_mask) want[m.xbox_byte] |= m.xbox_mask;
            }
            const bool touchpad = (c.buttons[2] & kTouchpad) != 0;
            if (touchpad && !series) want[4] |= kGipView;
            if (series) want[GIP_SERIES_SHARE_OFFSET] = touchpad ? 0x01 : 0x00;
            EXPECT_EQ(0, std::memcmp(out, want, size))
                << (series ? "Series" : "One") << " buttons 0x" << std::hex << b;
            return !::testing::Test::HasFailure();
        });
    }
}

// -------------------------------------------------------------------- battery

TEST(ExhaustiveBattery, DecodeEveryStatusByte) {
    for (int s = 0; s <= 255; ++s) {
        const auto status = static_cast<uint8_t>(s);
        int percent = -1;
        auto state = static_cast<ds4t_battery_state>(-1);
        ds4t_decode_ds4_battery(status, &percent, &state);

        ASSERT_GE(percent, 0) << "status 0x" << std::hex << s;
        ASSERT_LE(percent, 100) << "status 0x" << std::hex << s;
        ASSERT_EQ(percent % 10, 0) << "status 0x" << std::hex << s;
        const bool cable = (status & 0x10) != 0;
        ASSERT_EQ(state == DS4T_BATTERY_DISCHARGING, !cable) << "status 0x" << std::hex << s;
        if (state == DS4T_BATTERY_FULL) {
            ASSERT_EQ(percent, 100) << "status 0x" << std::hex << s;
        }

        // Only the cable bit and the level nibble mean anything.
        int masked_percent = -1;
        auto masked_state = static_cast<ds4t_battery_state>(-1);
        ds4t_decode_ds4_battery(status & 0x1F, &masked_percent, &masked_state);
        ASSERT_EQ(percent, masked_percent) << "status 0x" << std::hex << s;
        ASSERT_EQ(state, masked_state) << "status 0x" << std::hex << s;

        // A higher level never reads as less charge.
        if ((status & 0x0F) > 0) {
            int lower = -1;
            ds4t_battery_state ignored;
            ds4t_decode_ds4_battery(static_cast<uint8_t>(status - 1), &lower, &ignored);
            ASSERT_GE(percent, lower) << "status 0x" << std::hex << s;
        }
    }
}

TEST(ExhaustiveBattery, EncodeEveryPercentAndState) {
    const struct {
        ds4t_battery_state state;
        uint8_t bits;
    } kStates[] = {
        {DS4T_BATTERY_DISCHARGING, 0x0},
        {DS4T_BATTERY_CHARGING, 0x1},
        {DS4T_BATTERY_FULL, 0x2},
    };
    for (const auto& st : kStates) {
        int previous_level = 0;
        for (int percent = -10; percent <= 110; ++percent) {
            const uint8_t encoded = ds4t_encode_dualsense_battery(percent, st.state);
            const int level = encoded & 0x0F;
            ASSERT_EQ(encoded >> 4, st.bits) << "percent " << percent;
            ASSERT_LE(level, 10) << "percent " << percent;
            ASSERT_GE(level, previous_level) << "percent " << percent;
            previous_level = level;
        }
        EXPECT_EQ(ds4t_encode_dualsense_battery(0, st.state) & 0x0F, 0);
        EXPECT_EQ(ds4t_encode_dualsense_battery(110, st.state) & 0x0F, 10);
    }
}
