#ifndef DS4_TRANSLATE_H
#define DS4_TRANSLATE_H

// Hardware-independent core of the translator: controller types, the DS4
// common/touch layouts and the Xbox report builders (the DS4/DualSense
// formats themselves are kernel/ds4t-translate.h, shared with the module).
// Kept free of I/O (no fds, sysfs, uhid, FunctionFS state) so it can be unit
// tested without a controller; main.cpp does the plumbing around it.

#include <stddef.h>
#include <stdint.h>

#include <string>

#include "functionfs-backend.h" // FFS_PACKET_MAX
// The DS4/DualSense formats themselves, shared with the kernel module.
#include "../kernel/ds4t-translate.h"

enum ControllerType {
    TYPE_DS4,
    TYPE_DUALSENSE,
    TYPE_XBOX360,
    TYPE_XBOXONE,
    TYPE_XBOXSERIES,
    TYPE_NONE,
    TYPE_HIDDEN
};

bool controller_type_is_xbox(ControllerType type);
bool controller_type_is_gip(ControllerType type);
bool controller_type_emulates(ControllerType type);
bool controller_type_hides_physical(ControllerType type);
const char* controller_type_name(ControllerType type);
const char* controller_type_config_str(ControllerType type);
bool parse_controller_type(const std::string& val, ControllerType& out);
bool parse_emulated_type(const std::string& val, ControllerType& out);

// Structures matching hid-playstation.c layout
struct __attribute__((packed)) dualshock4_input_report_common {
    uint8_t x, y;
    uint8_t rx, ry;
    uint8_t buttons[3];
    uint8_t z, rz;
    uint16_t sensor_timestamp;
    uint8_t sensor_temperature;
    int16_t gyro[3];
    int16_t accel[3];
    uint8_t reserved2[5];
    uint8_t status[2];
    uint8_t reserved3;
};

struct __attribute__((packed)) dualshock4_touch_point {
    uint8_t contact;
    uint8_t x_lo;
    uint8_t x_hi:4, y_lo:4;
    uint8_t y_hi;
};

struct __attribute__((packed)) dualshock4_touch_report {
    uint8_t timestamp;
    struct dualshock4_touch_point points[2];
};

// These mirror the kernel's hid-playstation layouts byte for byte (and the
// shared parser's struct ds4t_input); a changed size means the struct no
// longer matches what the hardware sends.
static_assert(sizeof(dualshock4_input_report_common) == DS4T_COMMON_SIZE, "DS4 common block is 32 bytes");
static_assert(sizeof(dualshock4_touch_report) == DS4T_TOUCH_SIZE, "DS4 touch report is 9 bytes");

// The DS4/DualSense input, output, feature and calibration formats live in
// kernel/ds4t-translate.h, shared with the kernel module. These two read a
// parsed report (struct ds4t_input) as the structs above.
dualshock4_input_report_common input_common(const ds4t_input& in);

// The touch report the virtual pad shows: the newest of the batch (the older
// ones are the same fingers a few milliseconds earlier), or both points marked
// "not touching" when there is none.
dualshock4_touch_report latest_touch(const ds4t_input& in);

// The short Bluetooth input report (id 0x01, 10 bytes) a pad sends until it is
// switched to extended mode. Its sticks, buttons and triggers sit in the same
// bytes as the start of the common block; motion, touch and status stay zero,
// and there are no touch packets.
constexpr size_t BT_BASIC_REPORT_SIZE = 10;
bool parse_bt_basic_input_report(const uint8_t* data, size_t len, ds4t_input& out);

// Feature report 0xA3: build date/time, hardware and firmware versions. Same
// 49-byte layout (report ID first) over USB and Bluetooth.
constexpr uint8_t DS4_FIRMWARE_REPORT_ID = 0xA3;
constexpr size_t DS4_FIRMWARE_REPORT_SIZE = 49;
bool is_valid_ds4_firmware_report(const uint8_t* data, size_t len);

// Prints the "<build date> <build time>, hw 0xHHHH.MMMM, fw 0xHHHHHHHH.MMMM"
// summary of a valid firmware report; empty string for an invalid one.
std::string describe_ds4_firmware(const uint8_t* data, size_t len);

// Feature report 0x12 (pairing info, 16 bytes with the ID): the pad's own
// Bluetooth MAC byte-reversed in bytes 1-6, then the host identity.
constexpr uint8_t DS4_PAIRING_INFO_ID = 0x12;
constexpr size_t DS4_PAIRING_INFO_SIZE = 16;
// The MAC as "aa:bb:cc:dd:ee:ff" (lower case), or "" if the report is
// malformed or carries an all-zero MAC.
std::string ds4_pairing_info_mac(const uint8_t* data, size_t len);

// A physical pad's IMU calibration report (ds4t_calibration_to_usb_layout()
// takes either): 0x02, 37 bytes, over USB; 0x05, 41 bytes with a CRC32, over
// Bluetooth.
constexpr uint8_t DS4_IMU_CAL_USB_ID = 0x02;
constexpr uint8_t DS4_IMU_CAL_BT_ID = 0x05;
constexpr size_t DS4_IMU_CAL_USB_SIZE = 37;
constexpr size_t DS4_IMU_CAL_BT_SIZE = 41;

int16_t xbox_stick_axis(uint8_t value, bool invert);
uint8_t xbox_dpad_bits(uint8_t hat);
void put_le16(uint8_t* out, uint16_t value);

constexpr size_t XBOX360_REPORT_SIZE = 20;
constexpr size_t GIP_ONE_REPORT_SIZE = 18;
constexpr size_t GIP_SERIES_REPORT_SIZE = 48;
constexpr size_t GIP_SERIES_SHARE_OFFSET = GIP_SERIES_REPORT_SIZE - 26;

void build_xbox360_report(const dualshock4_input_report_common& common, uint8_t out[XBOX360_REPORT_SIZE]);
size_t build_gip_input_report(const dualshock4_input_report_common& common, bool series,
                              uint8_t seq, uint8_t out[FFS_PACKET_MAX]);

#endif // DS4_TRANSLATE_H
