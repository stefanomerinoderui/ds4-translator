#include "translate.h"

#include <stdio.h>
#include <string.h>

// The Xbox types are vendor-class USB devices bound by xpad rather than HID
// devices, so they only exist as functionfs gadgets (no uhid, no custom name,
// no MAC squat).
bool controller_type_is_xbox(ControllerType type) {
    return type == TYPE_XBOX360 || type == TYPE_XBOXONE || type == TYPE_XBOXSERIES;
}

// Xbox One S / Series X|S: GIP instead of the 360's fixed packet format.
bool controller_type_is_gip(ControllerType type) {
    return type == TYPE_XBOXONE || type == TYPE_XBOXSERIES;
}

// TYPE_DS4/TYPE_DUALSENSE/the Xbox types are the only types that actually
// drive a virtual device; TYPE_NONE (fully hands-off passthrough) and TYPE_HIDDEN (physical
// hidden from other apps, but no translation) never create one.
bool controller_type_emulates(ControllerType type) {
    return type == TYPE_DS4 || type == TYPE_DUALSENSE || controller_type_is_xbox(type);
}

// Every type except TYPE_NONE hides the physical controller from other apps.
bool controller_type_hides_physical(ControllerType type) {
    return type != TYPE_NONE;
}

const char* controller_type_name(ControllerType type) {
    switch (type) {
        case TYPE_DS4: return "DualShock 4";
        case TYPE_DUALSENSE: return "DualSense";
        case TYPE_XBOX360: return "Xbox 360";
        case TYPE_XBOXONE: return "Xbox One S";
        case TYPE_XBOXSERIES: return "Xbox Series X|S";
        case TYPE_HIDDEN: return "Hidden";
        default: return "None";
    }
}

const char* controller_type_config_str(ControllerType type) {
    switch (type) {
        case TYPE_DS4: return "ds4";
        case TYPE_DUALSENSE: return "dualsense";
        case TYPE_XBOX360: return "xbox360";
        case TYPE_XBOXONE: return "xboxone";
        case TYPE_XBOXSERIES: return "xboxseries";
        case TYPE_HIDDEN: return "hidden";
        default: return "none";
    }
}

// Config / command-line spelling -> type. False (out untouched) if unknown.
bool parse_controller_type(const std::string& val, ControllerType& out) {
    static const ControllerType all[] = { TYPE_DS4, TYPE_DUALSENSE, TYPE_XBOX360,
                                         TYPE_XBOXONE, TYPE_XBOXSERIES, TYPE_NONE, TYPE_HIDDEN };
    for (ControllerType t : all) {
        if (val == controller_type_config_str(t)) {
            out = t;
            return true;
        }
    }
    return false;
}

// Like parse_controller_type(), but only the types that drive a virtual
// device -- what set-type (besides none/hidden) and create-virtual accept.
bool parse_emulated_type(const std::string& val, ControllerType& out) {
    ControllerType parsed;
    if (!parse_controller_type(val, parsed) || !controller_type_emulates(parsed)) return false;
    out = parsed;
    return true;
}

// Shared by the 360 and GIP builders below: both are fed the DS4-format
// "common" struct, so physical passthrough and the standalone synthetic input
// use the same translation. The d-pad bits (up 0x01, down 0x02, left 0x04,
// right 0x08) are identical on every Xbox wire format.
//
// DS4 sticks are 0..255 with 128 centred, so the two halves are unequal:
// 128 steps below the centre, 127 above. Each half is scaled on its own so
// both full deflections reach the ends of the int16 range (0 -> -32768,
// 255 -> 32767); a single *257 left full right/down at 32639.
int16_t xbox_stick_axis(uint8_t value, bool invert) {
    const int32_t offset = int32_t(value) - 128;
    int32_t v = offset < 0 ? offset * 256 : offset * 32767 / 127;
    if (invert) v = -v;
    if (v > 32767) v = 32767; // only inverted full left/up: -(-32768)
    return (int16_t)v;
}

uint8_t xbox_dpad_bits(uint8_t hat) {
    // Hat: 0=up, 1=up-right ... 7=up-left clockwise, 8+ = neutral.
    static const uint8_t hat_to_dpad[8] = {
        0x01, 0x01 | 0x08, 0x08, 0x02 | 0x08, 0x02, 0x02 | 0x04, 0x04, 0x01 | 0x04
    };
    return (hat < 8) ? hat_to_dpad[hat] : 0;
}

bool parse_bt_basic_input_report(const uint8_t* data, size_t len, ds4t_input& out) {
    if (len != BT_BASIC_REPORT_SIZE || data[0] != 0x01) {
        return false;
    }
    memset(&out, 0, sizeof(out));
    // x, y, rx, ry, buttons[3], z, rz: bytes 1-9, as in the common block.
    memcpy(out.common, data + 1, BT_BASIC_REPORT_SIZE - 1);
    return true;
}

std::string ds4_pairing_info_mac(const uint8_t* data, size_t len) {
    if (len != DS4_PAIRING_INFO_SIZE || data[0] != DS4_PAIRING_INFO_ID) return "";
    static const char kHex[] = "0123456789abcdef";
    bool any = false;
    std::string out;
    out.reserve(17);
    for (int i = 0; i < 6; ++i) {
        const uint8_t byte = data[6 - i]; // stored least significant byte first
        any = any || byte != 0;
        if (i > 0) out += ':';
        out += kHex[byte >> 4];
        out += kHex[byte & 0x0F];
    }
    return any ? out : "";
}

bool is_valid_ds4_firmware_report(const uint8_t* data, size_t len) {
    return len == DS4_FIRMWARE_REPORT_SIZE && data[0] == DS4_FIRMWARE_REPORT_ID;
}

namespace {
uint32_t read_le(const uint8_t* p, int bytes) {
    uint32_t v = 0;
    for (int i = bytes - 1; i >= 0; --i) v = (v << 8) | p[i];
    return v;
}

// A zero-padded ASCII field of `max` bytes, without the padding.
std::string ascii_field(const uint8_t* p, size_t max) {
    size_t n = 0;
    while (n < max && p[n] != 0) ++n;
    return std::string(reinterpret_cast<const char*>(p), n);
}
} // namespace

std::string describe_ds4_firmware(const uint8_t* data, size_t len) {
    if (!is_valid_ds4_firmware_report(data, len)) return "";
    // Offsets are +1 from the documented payload layout: byte 0 is the report ID.
    char versions[96];
    const int written = snprintf(versions, sizeof(versions), "hw 0x%04x.%04x, fw 0x%08x.%04x",
                                 read_le(data + 33, 2), read_le(data + 35, 2), read_le(data + 37, 4),
                                 read_le(data + 41, 2));
    if (written < 0) return "";
    return ascii_field(data + 1, 16) + " " + ascii_field(data + 17, 16) + ", " + versions;
}

void put_le16(uint8_t* out, uint16_t value) {
    out[0] = (uint8_t)(value & 0xFF);
    out[1] = (uint8_t)(value >> 8);
}

// Xbox 360 wire format (xpad's xpad360_process_packet): 20-byte input report,
// byte 0 = 0x00 (data), byte 1 = 0x14 (length), then two button bytes, two
// 8-bit triggers and four little-endian int16 stick axes (Y up = positive).

void build_xbox360_report(const dualshock4_input_report_common& common, uint8_t out[XBOX360_REPORT_SIZE]) {
    memset(out, 0, XBOX360_REPORT_SIZE);
    out[1] = 0x14;

    uint8_t b2 = xbox_dpad_bits(common.buttons[0] & 0x0F);
    if (common.buttons[1] & 0x20) b2 |= 0x10; // Options -> Start
    if (common.buttons[1] & 0x10) b2 |= 0x20; // Share -> Back
    if (common.buttons[2] & 0x02) b2 |= 0x20; // Touchpad click -> Back
    if (common.buttons[1] & 0x40) b2 |= 0x40; // L3
    if (common.buttons[1] & 0x80) b2 |= 0x80; // R3

    uint8_t b3 = 0;
    if (common.buttons[1] & 0x01) b3 |= 0x01; // L1 -> LB
    if (common.buttons[1] & 0x02) b3 |= 0x02; // R1 -> RB
    if (common.buttons[2] & 0x01) b3 |= 0x04; // PS -> Guide
    if (common.buttons[0] & 0x20) b3 |= 0x10; // Cross -> A
    if (common.buttons[0] & 0x40) b3 |= 0x20; // Circle -> B
    if (common.buttons[0] & 0x10) b3 |= 0x40; // Square -> X
    if (common.buttons[0] & 0x80) b3 |= 0x80; // Triangle -> Y
    out[2] = b2;
    out[3] = b3;
    out[4] = common.z;
    out[5] = common.rz;

    const int16_t axes[4] = {
        xbox_stick_axis(common.x, false), xbox_stick_axis(common.y, true),
        xbox_stick_axis(common.rx, false), xbox_stick_axis(common.ry, true)
    };
    for (int i = 0; i < 4; ++i) {
        put_le16(&out[6 + i * 2], (uint16_t)axes[i]);
    }
}

// Xbox One / Series wire format (GIP, xpad's xpadone_process_packet): a 4-byte
// header 0x20 0x00 <seq> <payload length>, then button bytes at 4 and 5,
// 16-bit triggers (0-1023) at 6-9 and four int16 sticks at 10-17. The Series
// pad's Share button is bit 0 of byte (packet length - 26), which xpad only
// reads when the packet is at least that long -- hence the larger Series
// packet. Guide is not part of this report; see send_gip_guide_event().

size_t build_gip_input_report(const dualshock4_input_report_common& common, bool series,
                              uint8_t seq, uint8_t out[FFS_PACKET_MAX]) {
    const size_t size = series ? GIP_SERIES_REPORT_SIZE : GIP_ONE_REPORT_SIZE;
    memset(out, 0, size);
    out[0] = 0x20;
    out[2] = seq;
    out[3] = (uint8_t)(size - 4);

    const bool touchpad = (common.buttons[2] & 0x02) != 0;
    uint8_t b4 = 0;
    if (common.buttons[1] & 0x20) b4 |= 0x04;                   // Options -> Menu
    if ((common.buttons[1] & 0x10) || (touchpad && !series)) b4 |= 0x08; // Share -> View
    if (common.buttons[0] & 0x20) b4 |= 0x10;                   // Cross -> A
    if (common.buttons[0] & 0x40) b4 |= 0x20;                   // Circle -> B
    if (common.buttons[0] & 0x10) b4 |= 0x40;                   // Square -> X
    if (common.buttons[0] & 0x80) b4 |= 0x80;                   // Triangle -> Y

    uint8_t b5 = xbox_dpad_bits(common.buttons[0] & 0x0F);
    if (common.buttons[1] & 0x01) b5 |= 0x10; // L1 -> LB
    if (common.buttons[1] & 0x02) b5 |= 0x20; // R1 -> RB
    if (common.buttons[1] & 0x40) b5 |= 0x40; // L3
    if (common.buttons[1] & 0x80) b5 |= 0x80; // R3
    out[4] = b4;
    out[5] = b5;

    put_le16(&out[6], (uint16_t)(common.z * 1023 / 255));
    put_le16(&out[8], (uint16_t)(common.rz * 1023 / 255));
    const int16_t axes[4] = {
        xbox_stick_axis(common.x, false), xbox_stick_axis(common.y, true),
        xbox_stick_axis(common.rx, false), xbox_stick_axis(common.ry, true)
    };
    for (int i = 0; i < 4; ++i) {
        put_le16(&out[10 + i * 2], (uint16_t)axes[i]);
    }

    if (series && touchpad) out[GIP_SERIES_SHARE_OFFSET] |= 0x01; // Touchpad click -> Share
    return size;
}

dualshock4_input_report_common input_common(const ds4t_input& in) {
    dualshock4_input_report_common common;
    memcpy(&common, in.common, sizeof(common));
    return common;
}

dualshock4_touch_report latest_touch(const ds4t_input& in) {
    dualshock4_touch_report touch;
    if (in.num_touch > 0) {
        memcpy(&touch, in.touch[in.num_touch - 1], sizeof(touch));
        return touch;
    }
    memset(&touch, 0, sizeof(touch));
    touch.points[0].contact = 0x80;
    touch.points[1].contact = 0x80;
    return touch;
}
