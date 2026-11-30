// The DS4/DualSense input translation (kernel/ds4t-translate.c), used by the
// kernel module and the daemon alike. The daemon used to keep its own copy;
// the golden checksums below are that copy's output over the same matrix, so
// what every backend presents stays byte for byte what it was.
#include <gtest/gtest.h>

#include <cstring>
#include <vector>

#include "ds4t-translate.h"
#include "translate.h"

namespace {

std::vector<uint8_t> usb_report(uint8_t seed, uint8_t num_touch) {
    std::vector<uint8_t> r(64, 0);
    r[0] = 0x01;
    for (size_t i = 1; i < 33; ++i) r[i] = uint8_t(seed * 7 + i * 13);
    r[1 + 4] &= 0xF0;      // keep the d-pad nibble sane; irrelevant to translation
    r[33] = num_touch;
    for (size_t i = 0; i < 27; ++i) r[34 + i] = uint8_t(seed * 3 + i * 5);
    return r;
}

std::vector<uint8_t> bt_report(const std::vector<uint8_t>& usb, uint8_t num_touch, bool good_crc) {
    std::vector<uint8_t> r(78, 0);
    r[0] = 0x11;
    std::memcpy(&r[3], &usb[1], 32);
    r[35] = num_touch;
    for (size_t i = 0; i < 36; ++i) r[36 + i] = uint8_t(i * 11 + usb[2]);
    uint32_t crc = ds4t_crc32(0xA1, r.data(), 74);
    if (!good_crc) crc ^= 1;
    for (size_t i = 0; i < 4; ++i) r[74 + i] = uint8_t(crc >> (8 * i));
    return r;
}

} // namespace

TEST(KernelTranslate, ParseStripsUsbAndBluetoothFraming) {
    for (uint8_t seed = 0; seed < 8; ++seed) {
        for (uint8_t touches : {0, 1, 2, 3, 4, 9}) {
            const auto usb = usb_report(seed, touches);
            ds4t_input k;
            ASSERT_EQ(0, ds4t_parse_input(usb.data(), usb.size(), &k));
            EXPECT_EQ(0, std::memcmp(k.common, &usb[1], DS4T_COMMON_SIZE));
            ASSERT_EQ(k.num_touch, touches > 3 ? 3 : touches); // USB has three slots
            for (int i = 0; i < k.num_touch; ++i) {
                EXPECT_EQ(0, std::memcmp(k.touch[i], &usb[size_t(34 + i * DS4T_TOUCH_SIZE)], DS4T_TOUCH_SIZE));
            }

            const auto bt = bt_report(usb, touches, true);
            ASSERT_EQ(0, ds4t_parse_input(bt.data(), bt.size(), &k));
            EXPECT_EQ(0, std::memcmp(k.common, &bt[3], DS4T_COMMON_SIZE));
            ASSERT_EQ(k.num_touch, touches > 4 ? 4 : touches); // Bluetooth has four
            for (int i = 0; i < k.num_touch; ++i) {
                EXPECT_EQ(0, std::memcmp(k.touch[i], &bt[size_t(36 + i * DS4T_TOUCH_SIZE)], DS4T_TOUCH_SIZE));
            }
        }
    }
}

TEST(KernelTranslate, RejectsBadCrcShortReportsAndUnknownIds) {
    const auto usb = usb_report(1, 1);
    ds4t_input k;
    const auto bad = bt_report(usb, 1, false);
    EXPECT_EQ(-1, ds4t_parse_input(bad.data(), bad.size(), &k));
    EXPECT_EQ(-1, ds4t_parse_input(usb.data(), 63, &k));
    auto bt = bt_report(usb, 1, true);
    EXPECT_EQ(-1, ds4t_parse_input(bt.data(), 77, &k));
    bt[0] = 0x05;
    EXPECT_EQ(-1, ds4t_parse_input(bt.data(), bt.size(), &k));
}

TEST(KernelTranslate, BuildersMatchGoldenOutput) {
    std::vector<uint8_t> ds4, dualsense;
    for (uint8_t seed = 0; seed < 8; ++seed) {
        for (uint8_t touches : {0, 1, 2, 3, 4}) {
            for (bool battery : {true, false}) {
                const auto bt = bt_report(usb_report(seed, touches), touches, true);
                ds4t_input k;
                ASSERT_EQ(0, ds4t_parse_input(bt.data(), bt.size(), &k));
                uint8_t out[DS4T_VIRT_REPORT_SIZE];
                ds4t_build_ds4(&k, battery, out);
                ds4.insert(ds4.end(), out, out + sizeof(out));
                ds4t_build_dualsense(&k, seed, battery, out);
                dualsense.insert(dualsense.end(), out, out + sizeof(out));
            }
        }
    }
    ASSERT_EQ(ds4.size(), 5120u);
    EXPECT_EQ(ds4t_crc32(0, ds4.data(), ds4.size()), 0x77ce1563u);
    EXPECT_EQ(ds4t_crc32(0, dualsense.data(), dualsense.size()), 0x697a4f67u);
}

TEST(KernelTranslate, Ds4BuildMarksEmptyTouchSlotsAndFakesBatteryWithoutOne) {
    const auto usb = usb_report(3, 1);
    ds4t_input k;
    ASSERT_EQ(0, ds4t_parse_input(usb.data(), usb.size(), &k));
    uint8_t out[DS4T_VIRT_REPORT_SIZE];
    ds4t_build_ds4(&k, false, out);
    EXPECT_EQ(out[0], 0x01);
    EXPECT_EQ(out[1 + 29], 0x1B); // status[0]: cable, full
    EXPECT_EQ(out[33], 1);
    EXPECT_EQ(out[34 + 9 + 1], 0x80); // second slot, first point: no finger
    EXPECT_EQ(out[34 + 9 + 5], 0x80);
}

// The USB report has room for three touch packets, a Bluetooth one carries up
// to four: the newest three are kept, oldest first.
TEST(KernelTranslate, Ds4BuildKeepsTheNewestThreeTouchPackets) {
    ds4t_input k{};
    for (uint8_t i = 0; i < 4; ++i) k.touch[i][0] = uint8_t(i + 1); // timestamp
    uint8_t out[DS4T_VIRT_REPORT_SIZE];
    for (const auto& c : { std::pair<uint8_t, std::vector<uint8_t>>{ 4, { 2, 3, 4 } }, { 2, { 1, 2 } }, { 0, {} } }) {
        k.num_touch = c.first;
        ds4t_build_ds4(&k, true, out);
        ASSERT_EQ(out[33], c.second.size()) << "num_touch=" << int(c.first);
        for (size_t i = 0; i < c.second.size(); ++i) EXPECT_EQ(out[34 + 9 * i], c.second[i]);
    }
}

// Found by the CBMC proof (tests/cbmc/proof_build_virtual_reports.c): a
// touch count past the four slots made both builders index past touch[].
// ds4t_parse_input clamps it, but the builders are exported, so they clamp too
// and build the same report as for four packets.
TEST(KernelTranslate, Regression_BuildersClampTheTouchCount) {
    ds4t_input k{};
    for (uint8_t i = 0; i < DS4T_MAX_TOUCH; ++i) {
        for (uint8_t j = 0; j < DS4T_TOUCH_SIZE; ++j) k.touch[i][j] = uint8_t(i * 16 + j + 1);
    }
    k.num_touch = DS4T_MAX_TOUCH;
    uint8_t ds4_ref[DS4T_VIRT_REPORT_SIZE], ds5_ref[DS4T_VIRT_REPORT_SIZE];
    ds4t_build_ds4(&k, true, ds4_ref);
    ds4t_build_dualsense(&k, 0, true, ds5_ref);

    for (uint8_t count : {uint8_t(DS4T_MAX_TOUCH + 1), uint8_t(0xFF)}) {
        k.num_touch = count;
        uint8_t out[DS4T_VIRT_REPORT_SIZE];
        ds4t_build_ds4(&k, true, out);
        EXPECT_EQ(0, std::memcmp(out, ds4_ref, sizeof(out))) << "num_touch=" << int(count);
        ds4t_build_dualsense(&k, 0, true, out);
        EXPECT_EQ(0, std::memcmp(out, ds5_ref, sizeof(out))) << "num_touch=" << int(count);
    }
}

// The Xbox 360 report is still built by the daemon for its FunctionFS gadget
// (src/translate.cpp); the kernel-usb gadget must present the same bytes.
TEST(KernelTranslate, Xbox360MatchesDaemon) {
    for (uint8_t seed = 0; seed < 32; ++seed) {
        for (uint8_t hat = 0; hat < 16; ++hat) {
            auto usb = usb_report(seed, 0);
            usb[1 + 4] = uint8_t((usb[1 + 4] & 0xF0) | hat);
            if (seed == 0) {
                // The clamps: full deflection both ways on every stick.
                usb[1] = 0;
                usb[2] = 255;
                usb[3] = 255;
                usb[4] = 0;
            }
            ds4t_input k;
            ASSERT_EQ(0, ds4t_parse_input(usb.data(), usb.size(), &k));

            uint8_t want[XBOX360_REPORT_SIZE], got[DS4T_XBOX360_REPORT_SIZE];
            static_assert(sizeof(want) == sizeof(got), "same wire format");
            build_xbox360_report(input_common(k), want);
            ds4t_build_xbox360(&k, got);
            EXPECT_EQ(0, std::memcmp(want, got, sizeof(want)))
                << "seed=" << int(seed) << " hat=" << int(hat);
        }
    }
}

// The GIP pads (Xbox One S, Series X|S): the same, for the FunctionFS
// gadget's reports.
TEST(KernelTranslate, GipMatchesDaemon) {
    for (bool series : {false, true}) {
        for (uint8_t seed = 0; seed < 32; ++seed) {
            for (uint8_t hat = 0; hat < 16; ++hat) {
                auto usb = usb_report(seed, 0);
                usb[1 + 4] = uint8_t((usb[1 + 4] & 0xF0) | hat);
                if (seed == 0) {
                    usb[1] = 0;
                    usb[2] = 255;
                    usb[3] = 255;
                    usb[4] = 0;
                    usb[1 + 7] = 255; // full triggers
                    usb[1 + 8] = 255;
                }
                ds4t_input k;
                ASSERT_EQ(0, ds4t_parse_input(usb.data(), usb.size(), &k));

                uint8_t want[FFS_PACKET_MAX], got[DS4T_GIP_SERIES_REPORT_SIZE];
                const uint8_t seq = uint8_t(seed * 16 + hat);
                const size_t want_size = build_gip_input_report(input_common(k), series, seq, want);
                ASSERT_EQ(want_size, ds4t_build_gip(&k, series, seq, got));
                EXPECT_EQ(0, std::memcmp(want, got, want_size))
                    << "series=" << series << " seed=" << int(seed) << " hat=" << int(hat);
            }
        }
    }
}

TEST(KernelTranslate, GipGuideIsTheVirtualKeyPacket) {
    uint8_t out[DS4T_GIP_GUIDE_SIZE];
    ds4t_build_gip_guide(true, 5, out);
    const uint8_t pressed[] = {0x07, 0x20, 5, 0x02, 0x01, 0x5b};
    EXPECT_EQ(0, std::memcmp(out, pressed, sizeof(pressed)));
    ds4t_build_gip_guide(false, 6, out);
    const uint8_t released[] = {0x07, 0x20, 6, 0x02, 0x00, 0x5b};
    EXPECT_EQ(0, std::memcmp(out, released, sizeof(released)));

    auto usb = usb_report(1, 0);
    usb[1 + 6] = 0x01; // PS
    ds4t_input k;
    ASSERT_EQ(0, ds4t_parse_input(usb.data(), usb.size(), &k));
    EXPECT_TRUE(ds4t_input_guide(&k));
    usb[1 + 6] = 0x02; // touchpad click only
    ASSERT_EQ(0, ds4t_parse_input(usb.data(), usb.size(), &k));
    EXPECT_FALSE(ds4t_input_guide(&k));
}

TEST(KernelTranslate, CalibrationCrcIsChecked) {
    std::vector<uint8_t> bt(41);
    bt[0] = 0x05;
    for (size_t i = 1; i < 37; ++i) bt[i] = uint8_t(i * 5 + 1);
    const uint32_t crc = ds4t_crc32(0xA3, bt.data(), 37);
    for (size_t i = 0; i < 4; ++i) bt[37 + i] = uint8_t(crc >> (8 * i));
    uint8_t out[DS4T_CALIBRATION_SIZE];
    EXPECT_EQ(0, ds4t_calibration_to_usb_layout(bt.data(), bt.size(), out));
    bt[5] ^= 1; // corrupt: CRC no longer matches
    EXPECT_EQ(-1, ds4t_calibration_to_usb_layout(bt.data(), bt.size(), out));
}
