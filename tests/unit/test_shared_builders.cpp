// The feature reports and the physical pad's output report, built once in
// kernel/ds4t-translate.c for the kernel module, the uhid path and the
// FunctionFS gadget alike. Expected bytes are the ones each of those used to
// build on its own before they were merged.
#include <gtest/gtest.h>

#include <cstring>
#include <vector>

#include "ds4t-translate.h"

namespace {

const uint8_t kMac[6] = { 0x11, 0x22, 0x33, 0x44, 0x55, 0x66 };

std::vector<uint8_t> feature(bool dualsense, uint8_t rnum, const uint8_t* calib = nullptr) {
    uint8_t out[DS4T_FEATURE_MAX];
    std::memset(out, 0xEE, sizeof(out)); // the builder must clear what it does not write
    const size_t size = ds4t_build_feature(dualsense, rnum, kMac, calib, out);
    return std::vector<uint8_t>(out, out + size);
}

std::vector<uint8_t> pad_output(bool bluetooth, const ds4t_output& s) {
    uint8_t out[DS4T_PAD_OUTPUT_MAX];
    std::memset(out, 0xEE, sizeof(out));
    const size_t size = ds4t_build_pad_output(bluetooth, &s, out);
    return std::vector<uint8_t>(out, out + size);
}

} // namespace

TEST(SharedBuilders, Ds4CalibrationDefaultsOrPassesThePadsOwn) {
    const auto def = feature(false, 0x02);
    ASSERT_EQ(def.size(), 37u);
    EXPECT_EQ(def[0], 0x02);
    EXPECT_EQ(def[8], 0x04);  // gyro pitch plus, low half of 0x0400
    EXPECT_EQ(def[10], 0xfc); // gyro pitch minus

    uint8_t cal[DS4T_CALIBRATION_SIZE];
    for (size_t i = 0; i < sizeof(cal); ++i) cal[i] = uint8_t(i + 1);
    const auto own = feature(false, 0x25, cal);
    ASSERT_EQ(own.size(), 37u);
    EXPECT_EQ(own[0], 0x25);
    EXPECT_EQ(0, std::memcmp(&own[1], cal, sizeof(cal)));
}

TEST(SharedBuilders, PairingReportsCarryTheMacThenTheHost) {
    const std::vector<uint8_t> host = { 0x08, 0x25, 0x00, 0x1e, 0x00, 0xee, 0x74, 0xd0, 0xbc };
    for (const uint8_t rnum : { uint8_t(0x10), uint8_t(0x12) }) {
        const auto r = feature(false, rnum);
        ASSERT_EQ(r.size(), 16u);
        EXPECT_EQ(r[0], rnum);
        EXPECT_EQ(0, std::memcmp(&r[1], kMac, 6));
        EXPECT_EQ(std::vector<uint8_t>(r.begin() + 7, r.end()), host);
    }
    const auto ds = feature(true, 0x09);
    ASSERT_EQ(ds.size(), 20u);
    EXPECT_EQ(ds[0], 0x09);
    EXPECT_EQ(0, std::memcmp(&ds[1], kMac, 6));
    EXPECT_EQ(std::vector<uint8_t>(ds.begin() + 7, ds.begin() + 16), host);
    EXPECT_EQ(std::vector<uint8_t>(ds.begin() + 16, ds.end()), std::vector<uint8_t>(4, 0));
}

TEST(SharedBuilders, Ds4VersionReportHasNonzeroVersions) {
    const auto r = feature(false, 0xa3);
    ASSERT_EQ(r.size(), 49u);
    EXPECT_EQ(0, std::memcmp(&r[1], "Mar 25 2016", 11));
    EXPECT_EQ(0, std::memcmp(&r[17], "12:00:00", 8));
    const std::vector<uint8_t> versions = { 0x00, 0x01, 0x38, 0x54, 0x01, 0x00, 0x00, 0x00, 0x33, 0x20 };
    EXPECT_EQ(std::vector<uint8_t>(r.begin() + 33, r.begin() + 43), versions);
    EXPECT_EQ(feature(false, 0x31).size(), 49u);
}

TEST(SharedBuilders, DualSenseFixedReports) {
    const auto cal = feature(true, 0x05);
    ASSERT_EQ(cal.size(), 41u);
    EXPECT_EQ(cal[0], 0x05);
    EXPECT_EQ(cal[1], 0xff);
    EXPECT_EQ(cal[34], 0x0b);
    const auto fw = feature(true, 0x20);
    ASSERT_EQ(fw.size(), 64u);
    EXPECT_EQ(0, std::memcmp(&fw[1], "Jun 19 2023", 11));
    EXPECT_EQ(0, std::memcmp(&fw[12], "14:47:34", 8));
}

TEST(SharedBuilders, UnknownFeatureReportsAreNotBuilt) {
    EXPECT_TRUE(feature(false, 0x81).empty()); // the DS4 MAC is the pad's own
    EXPECT_TRUE(feature(false, 0x05).empty());
    EXPECT_TRUE(feature(true, 0x02).empty());
}

TEST(SharedBuilders, PadOutputUsb) {
    const auto r = pad_output(false, ds4t_output{ 0x10, 0x20, 1, 2, 3, 40, 50 });
    std::vector<uint8_t> expected(32, 0);
    expected[0] = 0x05;
    expected[1] = 0x07;
    expected[4] = 0x20; // right (weak)
    expected[5] = 0x10; // left (strong)
    expected[6] = 1;
    expected[7] = 2;
    expected[8] = 3;
    expected[9] = 40; // flash on
    expected[10] = 50; // flash off
    EXPECT_EQ(r, expected);
}

TEST(SharedBuilders, PadOutputBluetoothWithCrc) {
    const auto r = pad_output(true, ds4t_output{ 0x10, 0x20, 1, 2, 3, 40, 50 });
    std::vector<uint8_t> expected(78, 0);
    expected[0] = 0x11;
    expected[1] = 0xC0;
    expected[3] = 0x07;
    expected[6] = 0x20;
    expected[7] = 0x10;
    expected[8] = 1;
    expected[9] = 2;
    expected[10] = 3;
    expected[11] = 40;
    expected[12] = 50;
    const uint32_t crc = ds4t_crc32(0xA2, expected.data(), 74);
    for (size_t i = 0; i < 4; ++i) expected[74 + i] = uint8_t(crc >> (8 * i));
    EXPECT_EQ(r, expected);
}

TEST(SharedBuilders, PadOutputDefaultIsASteadyLight) {
    const auto r = pad_output(true, ds4t_output{});
    EXPECT_EQ(r[11], 0);
    EXPECT_EQ(r[12], 0);
}

TEST(SharedBuilders, Crc32MatchesTheBitwiseReference) {
    // The table form against the plain bitwise reflected IEEE 802.3 CRC.
    std::vector<uint8_t> data(74);
    for (size_t i = 0; i < data.size(); ++i) data[i] = uint8_t(i * 37 + 5);
    uint32_t crc = 0xFFFFFFFF;
    auto step = [&crc](uint8_t byte) {
        crc ^= byte;
        for (int bit = 0; bit < 8; ++bit) crc = (crc & 1) ? (crc >> 1) ^ 0xEDB88320u : crc >> 1;
    };
    step(0xA1);
    for (const uint8_t b : data) step(b);
    EXPECT_EQ(ds4t_crc32(0xA1, data.data(), data.size()), ~crc);
}
