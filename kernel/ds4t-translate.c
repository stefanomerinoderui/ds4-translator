// SPDX-License-Identifier: GPL-2.0-only
/*
 * Report translation, see ds4t-translate.h. Offsets follow hid-playstation's
 * struct layouts; they are spelled out as constants rather than packed
 * structs so the file is endianness- and alignment-clean.
 */

#ifdef __KERNEL__
#include <linux/crc32.h>
#include <linux/string.h>
#else
#include <string.h>
#endif

#include "ds4t-translate.h"

/* DS4 USB input report 0x01: id, common, num_touch, 3 touch reports. */
#define USB_COMMON_OFF		1
#define USB_NUM_TOUCH_OFF	(USB_COMMON_OFF + DS4T_COMMON_SIZE)
#define USB_TOUCH_OFF		(USB_NUM_TOUCH_OFF + 1)
#define USB_MAX_TOUCH		3

/* DS4 Bluetooth input report 0x11: id, 2 reserved, common, num_touch, 4 touch. */
#define BT_COMMON_OFF		3
#define BT_NUM_TOUCH_OFF	(BT_COMMON_OFF + DS4T_COMMON_SIZE)
#define BT_TOUCH_OFF		(BT_NUM_TOUCH_OFF + 1)
#define BT_CRC_OFF		(DS4T_BT_INPUT_SIZE - 4)

/* Touch report: timestamp, then two contacts of contact/x_lo/x_hi|y_lo/y_hi. */
#define TOUCH_POINT_OFF		1
#define TOUCH_POINT_SIZE	4
#define TOUCH_NONE		0x80	/* contact byte with bit 7 set: no finger */

/* common[] fields shared by the DS4 and DualSense builders. */
#define C_X			0
#define C_Y			1
#define C_RX			2
#define C_RY			3
#define C_BUTTONS		4
#define C_Z			7
#define C_RZ			8
#define C_TIMESTAMP		9
#define C_GYRO			12
#define C_ACCEL			18
#define C_STATUS		29

/* DualSense input report 0x01 payload offsets (after the report ID). */
#define DS5_X			1
#define DS5_Z			5
#define DS5_SEQ			7
#define DS5_BUTTONS		8
#define DS5_GYRO		16
#define DS5_ACCEL		22
#define DS5_TIMESTAMP		28
#define DS5_POINTS		33
#define DS5_STATUS		53

/* Status bytes for a pad that has no hardware behind it: full, on cable. */
#define DS4_STATUS_NO_BATTERY	0x1B
#define DS5_STATUS_NO_BATTERY	0x2B

#ifndef __KERNEL__
/* Reflected IEEE 802.3 (0xEDB88320), the table crc32_le uses in the kernel. */
static const u32 crc32_table[256] = {
	0x00000000u, 0x77073096u, 0xee0e612cu, 0x990951bau,
	0x076dc419u, 0x706af48fu, 0xe963a535u, 0x9e6495a3u,
	0x0edb8832u, 0x79dcb8a4u, 0xe0d5e91eu, 0x97d2d988u,
	0x09b64c2bu, 0x7eb17cbdu, 0xe7b82d07u, 0x90bf1d91u,
	0x1db71064u, 0x6ab020f2u, 0xf3b97148u, 0x84be41deu,
	0x1adad47du, 0x6ddde4ebu, 0xf4d4b551u, 0x83d385c7u,
	0x136c9856u, 0x646ba8c0u, 0xfd62f97au, 0x8a65c9ecu,
	0x14015c4fu, 0x63066cd9u, 0xfa0f3d63u, 0x8d080df5u,
	0x3b6e20c8u, 0x4c69105eu, 0xd56041e4u, 0xa2677172u,
	0x3c03e4d1u, 0x4b04d447u, 0xd20d85fdu, 0xa50ab56bu,
	0x35b5a8fau, 0x42b2986cu, 0xdbbbc9d6u, 0xacbcf940u,
	0x32d86ce3u, 0x45df5c75u, 0xdcd60dcfu, 0xabd13d59u,
	0x26d930acu, 0x51de003au, 0xc8d75180u, 0xbfd06116u,
	0x21b4f4b5u, 0x56b3c423u, 0xcfba9599u, 0xb8bda50fu,
	0x2802b89eu, 0x5f058808u, 0xc60cd9b2u, 0xb10be924u,
	0x2f6f7c87u, 0x58684c11u, 0xc1611dabu, 0xb6662d3du,
	0x76dc4190u, 0x01db7106u, 0x98d220bcu, 0xefd5102au,
	0x71b18589u, 0x06b6b51fu, 0x9fbfe4a5u, 0xe8b8d433u,
	0x7807c9a2u, 0x0f00f934u, 0x9609a88eu, 0xe10e9818u,
	0x7f6a0dbbu, 0x086d3d2du, 0x91646c97u, 0xe6635c01u,
	0x6b6b51f4u, 0x1c6c6162u, 0x856530d8u, 0xf262004eu,
	0x6c0695edu, 0x1b01a57bu, 0x8208f4c1u, 0xf50fc457u,
	0x65b0d9c6u, 0x12b7e950u, 0x8bbeb8eau, 0xfcb9887cu,
	0x62dd1ddfu, 0x15da2d49u, 0x8cd37cf3u, 0xfbd44c65u,
	0x4db26158u, 0x3ab551ceu, 0xa3bc0074u, 0xd4bb30e2u,
	0x4adfa541u, 0x3dd895d7u, 0xa4d1c46du, 0xd3d6f4fbu,
	0x4369e96au, 0x346ed9fcu, 0xad678846u, 0xda60b8d0u,
	0x44042d73u, 0x33031de5u, 0xaa0a4c5fu, 0xdd0d7cc9u,
	0x5005713cu, 0x270241aau, 0xbe0b1010u, 0xc90c2086u,
	0x5768b525u, 0x206f85b3u, 0xb966d409u, 0xce61e49fu,
	0x5edef90eu, 0x29d9c998u, 0xb0d09822u, 0xc7d7a8b4u,
	0x59b33d17u, 0x2eb40d81u, 0xb7bd5c3bu, 0xc0ba6cadu,
	0xedb88320u, 0x9abfb3b6u, 0x03b6e20cu, 0x74b1d29au,
	0xead54739u, 0x9dd277afu, 0x04db2615u, 0x73dc1683u,
	0xe3630b12u, 0x94643b84u, 0x0d6d6a3eu, 0x7a6a5aa8u,
	0xe40ecf0bu, 0x9309ff9du, 0x0a00ae27u, 0x7d079eb1u,
	0xf00f9344u, 0x8708a3d2u, 0x1e01f268u, 0x6906c2feu,
	0xf762575du, 0x806567cbu, 0x196c3671u, 0x6e6b06e7u,
	0xfed41b76u, 0x89d32be0u, 0x10da7a5au, 0x67dd4accu,
	0xf9b9df6fu, 0x8ebeeff9u, 0x17b7be43u, 0x60b08ed5u,
	0xd6d6a3e8u, 0xa1d1937eu, 0x38d8c2c4u, 0x4fdff252u,
	0xd1bb67f1u, 0xa6bc5767u, 0x3fb506ddu, 0x48b2364bu,
	0xd80d2bdau, 0xaf0a1b4cu, 0x36034af6u, 0x41047a60u,
	0xdf60efc3u, 0xa867df55u, 0x316e8eefu, 0x4669be79u,
	0xcb61b38cu, 0xbc66831au, 0x256fd2a0u, 0x5268e236u,
	0xcc0c7795u, 0xbb0b4703u, 0x220216b9u, 0x5505262fu,
	0xc5ba3bbeu, 0xb2bd0b28u, 0x2bb45a92u, 0x5cb36a04u,
	0xc2d7ffa7u, 0xb5d0cf31u, 0x2cd99e8bu, 0x5bdeae1du,
	0x9b64c2b0u, 0xec63f226u, 0x756aa39cu, 0x026d930au,
	0x9c0906a9u, 0xeb0e363fu, 0x72076785u, 0x05005713u,
	0x95bf4a82u, 0xe2b87a14u, 0x7bb12baeu, 0x0cb61b38u,
	0x92d28e9bu, 0xe5d5be0du, 0x7cdcefb7u, 0x0bdbdf21u,
	0x86d3d2d4u, 0xf1d4e242u, 0x68ddb3f8u, 0x1fda836eu,
	0x81be16cdu, 0xf6b9265bu, 0x6fb077e1u, 0x18b74777u,
	0x88085ae6u, 0xff0f6a70u, 0x66063bcau, 0x11010b5cu,
	0x8f659effu, 0xf862ae69u, 0x616bffd3u, 0x166ccf45u,
	0xa00ae278u, 0xd70dd2eeu, 0x4e048354u, 0x3903b3c2u,
	0xa7672661u, 0xd06016f7u, 0x4969474du, 0x3e6e77dbu,
	0xaed16a4au, 0xd9d65adcu, 0x40df0b66u, 0x37d83bf0u,
	0xa9bcae53u, 0xdebb9ec5u, 0x47b2cf7fu, 0x30b5ffe9u,
	0xbdbdf21cu, 0xcabac28au, 0x53b39330u, 0x24b4a3a6u,
	0xbad03605u, 0xcdd70693u, 0x54de5729u, 0x23d967bfu,
	0xb3667a2eu, 0xc4614ab8u, 0x5d681b02u, 0x2a6f2b94u,
	0xb40bbe37u, 0xc30c8ea1u, 0x5a05df1bu, 0x2d02ef8du,
};
#endif

u32 ds4t_crc32(u8 seed, const u8 *data, size_t len)
{
#ifdef __KERNEL__
	u32 crc = crc32_le(0xFFFFFFFF, &seed, 1);

	return ~crc32_le(crc, data, len);
#else
	u32 crc = 0xFFFFFFFF;
	size_t i;

	/* The daemon checks every Bluetooth report: table driven, byte a step. */
	crc = crc32_table[(crc ^ seed) & 0xFF] ^ (crc >> 8);
	for (i = 0; i < len; i++)
		crc = crc32_table[(crc ^ data[i]) & 0xFF] ^ (crc >> 8);
	return ~crc;
#endif
}

static u32 le32(const u8 *p)
{
	return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) |
	       ((u32)p[3] << 24);
}

int ds4t_parse_input(const u8 *report, size_t len, struct ds4t_input *in)
{
	size_t common_off, touch_off;
	u8 num, max_touch;
	unsigned int i;

	if (len >= DS4T_USB_INPUT_SIZE && report[0] == DS4T_USB_INPUT_ID) {
		common_off = USB_COMMON_OFF;
		num = report[USB_NUM_TOUCH_OFF];
		touch_off = USB_TOUCH_OFF;
		max_touch = USB_MAX_TOUCH;
	} else if (len >= DS4T_BT_INPUT_SIZE &&
		   report[0] == DS4T_BT_INPUT_ID) {
		if (ds4t_crc32(0xA1, report, BT_CRC_OFF) !=
		    le32(report + BT_CRC_OFF))
			return -1;
		common_off = BT_COMMON_OFF;
		num = report[BT_NUM_TOUCH_OFF];
		touch_off = BT_TOUCH_OFF;
		max_touch = DS4T_MAX_TOUCH;
	} else {
		return -1;
	}

	memset(in, 0, sizeof(*in));
	memcpy(in->common, report + common_off, DS4T_COMMON_SIZE);
	in->num_touch = num > max_touch ? max_touch : num;
	for (i = 0; i < in->num_touch; i++)
		memcpy(in->touch[i], report + touch_off + i * DS4T_TOUCH_SIZE,
		       DS4T_TOUCH_SIZE);
	return 0;
}

/*
 * num_touch clamped to the slots ds4t_input has. ds4t_parse_input already
 * clamps it, but the builders are exported and must not index past touch[]
 * for a caller that filled the struct itself.
 */
static u8 touch_count(const struct ds4t_input *in)
{
	return in->num_touch > DS4T_MAX_TOUCH ? DS4T_MAX_TOUCH : in->num_touch;
}

void ds4t_build_ds4(const struct ds4t_input *in, bool real_battery,
		    u8 out[DS4T_VIRT_REPORT_SIZE])
{
	unsigned int i;
	u8 total = touch_count(in);
	u8 num = total > USB_MAX_TOUCH ? USB_MAX_TOUCH : total;
	/*
	 * A Bluetooth report can carry one packet more than USB has room for:
	 * keep the newest ones, as the daemon does.
	 */
	u8 first = total - num;

	memset(out, 0, DS4T_VIRT_REPORT_SIZE);
	out[0] = DS4T_USB_INPUT_ID;
	memcpy(out + USB_COMMON_OFF, in->common, DS4T_COMMON_SIZE);
	if (!real_battery) {
		out[USB_COMMON_OFF + C_STATUS] = DS4_STATUS_NO_BATTERY;
		out[USB_COMMON_OFF + C_STATUS + 1] = 0;
	}
	out[USB_NUM_TOUCH_OFF] = num;
	for (i = 0; i < num; i++)
		memcpy(out + USB_TOUCH_OFF + i * DS4T_TOUCH_SIZE, in->touch[first + i],
		       DS4T_TOUCH_SIZE);
	/* Unused slots read as "no finger", not as a touch at (0,0). */
	for (; i < USB_MAX_TOUCH; i++) {
		u8 *slot = out + USB_TOUCH_OFF + i * DS4T_TOUCH_SIZE;

		slot[TOUCH_POINT_OFF] = TOUCH_NONE;
		slot[TOUCH_POINT_OFF + TOUCH_POINT_SIZE] = TOUCH_NONE;
	}
}

void ds4t_build_dualsense(const struct ds4t_input *in, u8 seq,
			  bool real_battery, u8 out[DS4T_VIRT_REPORT_SIZE])
{
	const u8 *c = in->common;
	u8 *p = out;	/* out[0] is the report ID, fields are 1-based */
	u8 num = touch_count(in);

	memset(out, 0, DS4T_VIRT_REPORT_SIZE);
	out[0] = DS4T_USB_INPUT_ID;
	p[DS5_X + 0] = c[C_X];
	p[DS5_X + 1] = c[C_Y];
	p[DS5_X + 2] = c[C_RX];
	p[DS5_X + 3] = c[C_RY];
	p[DS5_Z + 0] = c[C_Z];
	p[DS5_Z + 1] = c[C_RZ];
	p[DS5_SEQ] = seq;
	p[DS5_BUTTONS + 0] = c[C_BUTTONS + 0];
	p[DS5_BUTTONS + 1] = c[C_BUTTONS + 1];
	p[DS5_BUTTONS + 2] = c[C_BUTTONS + 2] & 0x03;
	p[DS5_BUTTONS + 3] = 0;
	memcpy(p + DS5_GYRO, c + C_GYRO, 6);
	memcpy(p + DS5_ACCEL, c + C_ACCEL, 6);
	/* The 16-bit DS4 timestamp, widened as is (little endian). */
	p[DS5_TIMESTAMP + 0] = c[C_TIMESTAMP + 0];
	p[DS5_TIMESTAMP + 1] = c[C_TIMESTAMP + 1];

	if (num > 0) {
		/* Newest report of the batch: the older ones are the same fingers. */
		const u8 *t = in->touch[num - 1];

		memcpy(p + DS5_POINTS, t + TOUCH_POINT_OFF,
		       2 * TOUCH_POINT_SIZE);
	} else {
		p[DS5_POINTS] = TOUCH_NONE;
		p[DS5_POINTS + TOUCH_POINT_SIZE] = TOUCH_NONE;
	}

	if (real_battery) {
		enum ds4t_battery_state state;
		int percent;

		ds4t_decode_ds4_battery(c[C_STATUS], &percent, &state);
		p[DS5_STATUS] = ds4t_encode_dualsense_battery(percent, state);
	} else {
		p[DS5_STATUS] = DS5_STATUS_NO_BATTERY;
	}
}

/* Xbox 360 input report (xpad's xpad360_process_packet). */
#define X360_LEN		1	/* 0x14, the report's own length */
#define X360_BUTTONS0		2	/* d-pad, Start, Back, L3, R3 */
#define X360_BUTTONS1		3	/* LB, RB, Guide, A, B, X, Y */
#define X360_TRIGGERS		4
#define X360_STICKS		6	/* four little-endian s16 */

/*
 * An 8-bit stick axis, 128 centred, as the s16 an Xbox pad reports. The two
 * halves are unequal (128 steps below the centre, 127 above), so each is
 * scaled on its own and both full deflections reach the ends of the range:
 * 0 -> -32768, 255 -> 32767. Only the inverted full left/up overflows.
 */
static u16 xbox_stick_axis(u8 value, bool invert)
{
	int offset = (int)value - 128;
	int v = offset < 0 ? offset * 256 : offset * 32767 / 127;

	if (invert)
		v = -v;
	if (v > 32767)
		v = 32767;
	return (u16)(s16)v;
}

/* The DS4 hat (0 up, clockwise, 8+ released) as up/down/left/right bits. */
static u8 xbox_dpad_bits(u8 hat)
{
	static const u8 hat_to_dpad[8] = {
		0x01, 0x01 | 0x08, 0x08, 0x02 | 0x08,
		0x02, 0x02 | 0x04, 0x04, 0x01 | 0x04,
	};

	return hat < 8 ? hat_to_dpad[hat] : 0;
}

void ds4t_build_xbox360(const struct ds4t_input *in,
			u8 out[DS4T_XBOX360_REPORT_SIZE])
{
	const u8 *c = in->common;
	const u8 *b = c + C_BUTTONS;
	u16 axes[4];
	u8 b0, b1;
	int i;

	memset(out, 0, DS4T_XBOX360_REPORT_SIZE);
	out[X360_LEN] = DS4T_XBOX360_REPORT_SIZE;

	b0 = xbox_dpad_bits(b[0] & 0x0f);
	if (b[1] & 0x20)
		b0 |= 0x10;	/* Options: Start */
	if (b[1] & 0x10)
		b0 |= 0x20;	/* Share: Back */
	if (b[2] & 0x02)
		b0 |= 0x20;	/* touchpad click: Back */
	if (b[1] & 0x40)
		b0 |= 0x40;	/* L3 */
	if (b[1] & 0x80)
		b0 |= 0x80;	/* R3 */

	b1 = 0;
	if (b[1] & 0x01)
		b1 |= 0x01;	/* L1: LB */
	if (b[1] & 0x02)
		b1 |= 0x02;	/* R1: RB */
	if (b[2] & 0x01)
		b1 |= 0x04;	/* PS: Guide */
	if (b[0] & 0x20)
		b1 |= 0x10;	/* Cross: A */
	if (b[0] & 0x40)
		b1 |= 0x20;	/* Circle: B */
	if (b[0] & 0x10)
		b1 |= 0x40;	/* Square: X */
	if (b[0] & 0x80)
		b1 |= 0x80;	/* Triangle: Y */
	out[X360_BUTTONS0] = b0;
	out[X360_BUTTONS1] = b1;
	out[X360_TRIGGERS] = c[C_Z];
	out[X360_TRIGGERS + 1] = c[C_RZ];

	axes[0] = xbox_stick_axis(c[C_X], false);
	axes[1] = xbox_stick_axis(c[C_Y], true);
	axes[2] = xbox_stick_axis(c[C_RX], false);
	axes[3] = xbox_stick_axis(c[C_RY], true);
	for (i = 0; i < 4; i++) {
		out[X360_STICKS + i * 2] = (u8)axes[i];
		out[X360_STICKS + i * 2 + 1] = (u8)(axes[i] >> 8);
	}
}

bool ds4t_input_guide(const struct ds4t_input *in)
{
	return in->common[C_BUTTONS + 2] & 0x01;
}

/* GIP input report (xpad's xpadone_process_packet). */
#define GIP_CMD_INPUT		0x20
#define GIP_CMD_VIRTUAL_KEY	0x07
#define GIP_OPT_INTERNAL	0x20	/* no ack asked: xpad acks only 0x30 */
#define GIP_SEQ			2
#define GIP_LEN			3	/* payload length, after this header */
#define GIP_BUTTONS0		4	/* Menu, View, A, B, X, Y */
#define GIP_BUTTONS1		5	/* d-pad, LB, RB, L3, R3 */
#define GIP_TRIGGERS		6	/* two little-endian u16, 0-1023 */
#define GIP_STICKS		10	/* four little-endian s16 */
/* xpad reads the Series pad's Share at (packet length - 26). */
#define GIP_SERIES_SHARE	(DS4T_GIP_SERIES_REPORT_SIZE - 26)

static void gip_put_le16(u8 *p, u16 v)
{
	p[0] = (u8)v;
	p[1] = (u8)(v >> 8);
}

size_t ds4t_build_gip(const struct ds4t_input *in, bool series, u8 seq,
		      u8 out[DS4T_GIP_SERIES_REPORT_SIZE])
{
	const size_t size = series ? DS4T_GIP_SERIES_REPORT_SIZE :
				     DS4T_GIP_ONE_REPORT_SIZE;
	const u8 *c = in->common;
	const u8 *b = c + C_BUTTONS;
	const bool touchpad = b[2] & 0x02;
	u8 b0 = 0, b1;

	memset(out, 0, size);
	out[0] = GIP_CMD_INPUT;
	out[GIP_SEQ] = seq;
	out[GIP_LEN] = (u8)(size - 4);

	if (b[1] & 0x20)
		b0 |= 0x04;	/* Options: Menu */
	if ((b[1] & 0x10) || (touchpad && !series))
		b0 |= 0x08;	/* Share, or the One S's touchpad click: View */
	if (b[0] & 0x20)
		b0 |= 0x10;	/* Cross: A */
	if (b[0] & 0x40)
		b0 |= 0x20;	/* Circle: B */
	if (b[0] & 0x10)
		b0 |= 0x40;	/* Square: X */
	if (b[0] & 0x80)
		b0 |= 0x80;	/* Triangle: Y */

	b1 = xbox_dpad_bits(b[0] & 0x0f);
	if (b[1] & 0x01)
		b1 |= 0x10;	/* L1: LB */
	if (b[1] & 0x02)
		b1 |= 0x20;	/* R1: RB */
	if (b[1] & 0x40)
		b1 |= 0x40;	/* L3 */
	if (b[1] & 0x80)
		b1 |= 0x80;	/* R3 */
	out[GIP_BUTTONS0] = b0;
	out[GIP_BUTTONS1] = b1;

	gip_put_le16(out + GIP_TRIGGERS, (u16)(c[C_Z] * 1023 / 255));
	gip_put_le16(out + GIP_TRIGGERS + 2, (u16)(c[C_RZ] * 1023 / 255));
	gip_put_le16(out + GIP_STICKS, xbox_stick_axis(c[C_X], false));
	gip_put_le16(out + GIP_STICKS + 2, xbox_stick_axis(c[C_Y], true));
	gip_put_le16(out + GIP_STICKS + 4, xbox_stick_axis(c[C_RX], false));
	gip_put_le16(out + GIP_STICKS + 6, xbox_stick_axis(c[C_RY], true));

	if (series && touchpad)
		out[GIP_SERIES_SHARE] |= 0x01;	/* touchpad click: Share */
	return size;
}

void ds4t_build_gip_guide(bool pressed, u8 seq, u8 out[DS4T_GIP_GUIDE_SIZE])
{
	out[0] = GIP_CMD_VIRTUAL_KEY;
	out[1] = GIP_OPT_INTERNAL;
	out[2] = seq;
	out[3] = 0x02;		/* payload length */
	out[4] = pressed ? 1 : 0;
	out[5] = 0x5b;		/* the key code: Guide */
}

void ds4t_decode_ds4_battery(u8 status0, int *percent,
			     enum ds4t_battery_state *state)
{
	u8 level = status0 & 0x0F;

	if (status0 & 0x10) {
		if (level > 10) {
			*percent = 100;
			*state = DS4T_BATTERY_FULL;
		} else {
			*percent = level * 10;
			*state = DS4T_BATTERY_CHARGING;
		}
	} else {
		*percent = level > 8 ? 100 : (level + 1) * 10;
		*state = DS4T_BATTERY_DISCHARGING;
	}
	if (*percent > 100)
		*percent = 100;
}

u8 ds4t_encode_dualsense_battery(int percent, enum ds4t_battery_state state)
{
	u8 bits;
	int level;

	switch (state) {
	case DS4T_BATTERY_FULL:
		bits = 0x2;
		break;
	case DS4T_BATTERY_CHARGING:
		bits = 0x1;
		break;
	default:
		bits = 0x0;
		break;
	}
	level = (percent - 5) / 10;
	if (level < 0)
		level = 0;
	if (level > 10)
		level = 10;
	return (u8)((bits << 4) | (level & 0x0F));
}

/* Bluetooth orders the gyro plus/minus words differently from USB. */
static const u8 bt_word_for_usb_word[6] = { 0, 2, 4, 1, 3, 5 };

int ds4t_calibration_to_usb_layout(const u8 *report, size_t len,
				   u8 out[DS4T_CALIBRATION_SIZE])
{
	const size_t usb_size = 1 + DS4T_CALIBRATION_SIZE;
	const size_t bt_size = usb_size + 4;
	const size_t gyro_words = 6;	/* after the three gyro biases */
	unsigned int i;

	if (!report)
		return -1;
	if (len == usb_size && report[0] == 0x02) {
		memcpy(out, report + 1, DS4T_CALIBRATION_SIZE);
		return 0;
	}
	if (len != bt_size || report[0] != 0x05)
		return -1;
	if (ds4t_crc32(0xA3, report, len - 4) != le32(report + len - 4))
		return -1;

	memcpy(out, report + 1, DS4T_CALIBRATION_SIZE);
	for (i = 0; i < 6; i++)
		memcpy(out + gyro_words + i * 2,
		       report + 1 + gyro_words + bt_word_for_usb_word[i] * 2, 2);
	return 0;
}

/*
 * Output report layouts (hid-playstation's dualshock4_output_report_* and
 * dualsense_output_report_*): the common block starts right after the report
 * ID on USB, three bytes in on Bluetooth.
 */
#define DS4_OUT_FLAG0		0	/* bit 0 motors, bit 1 LED, bit 2 flash */
#define DS4_OUT_MOTOR_RIGHT	3
#define DS4_OUT_MOTOR_LEFT	4
#define DS4_OUT_RGB		5
#define DS4_OUT_FLASH		8	/* on, then off */
#define DS4_OUT_COMMON_SIZE	8

#define DS5_OUT_FLAG0		0	/* bit 0 vibration, bit 1 haptics select */
#define DS5_OUT_FLAG1		1	/* bit 2 light bar */
#define DS5_OUT_MOTOR_RIGHT	2
#define DS5_OUT_MOTOR_LEFT	3
#define DS5_OUT_FLAG2		38	/* bit 2 vibration, newer firmware */
#define DS5_OUT_RGB		44
#define DS5_OUT_COMMON_SIZE	47

static size_t output_common_offset(bool dualsense, u8 report_id)
{
	if (dualsense)
		return report_id == 0x02 ? 1 : report_id == 0x31 ? 3 : 0;
	return report_id == 0x05 ? 1 : report_id == 0x11 ? 3 : 0;
}

unsigned int ds4t_parse_output(bool dualsense, const u8 *data, size_t len,
			       struct ds4t_output *out)
{
	const size_t common_size = dualsense ? DS5_OUT_COMMON_SIZE
					     : DS4_OUT_COMMON_SIZE;
	unsigned int found = 0;
	size_t base;
	const u8 *c;

	if (!len)
		return 0;
	base = output_common_offset(dualsense, data[0]);
	if (!base || len < base + common_size)
		return 0;
	c = data + base;

	if (!dualsense) {
		if (c[DS4_OUT_FLAG0] & 0x01) {
			out->motor_right = c[DS4_OUT_MOTOR_RIGHT];
			out->motor_left = c[DS4_OUT_MOTOR_LEFT];
			found |= DS4T_OUT_RUMBLE;
		}
		if (c[DS4_OUT_FLAG0] & 0x02) {
			out->red = c[DS4_OUT_RGB];
			out->green = c[DS4_OUT_RGB + 1];
			out->blue = c[DS4_OUT_RGB + 2];
			found |= DS4T_OUT_LED;
		}
		if ((c[DS4_OUT_FLAG0] & 0x04) &&
		    len >= base + DS4_OUT_FLASH + 2) {
			out->flash_on = c[DS4_OUT_FLASH];
			out->flash_off = c[DS4_OUT_FLASH + 1];
			found |= DS4T_OUT_FLASH;
		}
		return found;
	}

	if ((c[DS5_OUT_FLAG0] & 0x01) || (c[DS5_OUT_FLAG2] & 0x04)) {
		out->motor_right = c[DS5_OUT_MOTOR_RIGHT];
		out->motor_left = c[DS5_OUT_MOTOR_LEFT];
		/*
		 * With haptics also selected, running both motors lets the big
		 * one drown out the light one (as the daemon's uhid path does).
		 */
		if ((c[DS5_OUT_FLAG0] & 0x02) && out->motor_right &&
		    out->motor_left)
			out->motor_left = 0;
		found |= DS4T_OUT_RUMBLE;
	}
	if (c[DS5_OUT_FLAG1] & 0x04) {
		out->red = c[DS5_OUT_RGB];
		out->green = c[DS5_OUT_RGB + 1];
		out->blue = c[DS5_OUT_RGB + 2];
		found |= DS4T_OUT_LED;
	}
	return found;
}

unsigned int ds4t_merge_output(unsigned int found,
			       const struct ds4t_output *req, bool *skip_led,
			       struct ds4t_output *state)
{
	unsigned int changed = 0;

	if ((found & DS4T_OUT_RUMBLE) &&
	    (req->motor_left != state->motor_left ||
	     req->motor_right != state->motor_right)) {
		state->motor_left = req->motor_left;
		state->motor_right = req->motor_right;
		changed |= DS4T_OUT_RUMBLE;
	}
	if (found & DS4T_OUT_LED) {
		if (*skip_led) {
			*skip_led = false;
		} else if (req->red != state->red ||
			   req->green != state->green ||
			   req->blue != state->blue) {
			state->red = req->red;
			state->green = req->green;
			state->blue = req->blue;
			changed |= DS4T_OUT_LED;
		}
	}
	if ((found & DS4T_OUT_FLASH) &&
	    (req->flash_on != state->flash_on ||
	     req->flash_off != state->flash_off)) {
		state->flash_on = req->flash_on;
		state->flash_off = req->flash_off;
		changed |= DS4T_OUT_FLASH;
	}
	return changed;
}

/* Neutral IMU calibration, for a pad that has not reported its own. */
static const u8 ds4_default_calibration[DS4T_CALIBRATION_SIZE] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x04, 0x00, 0xfc, 0x00, 0x04,
	0x00, 0xfc, 0x00, 0x04, 0x00, 0xfc,
	0x00, 0x04, 0x00, 0x04, 0x00, 0x20,
	0x00, 0xe0, 0x00, 0x20, 0x00, 0xe0,
	0x00, 0x20, 0x00, 0xe0, 0x00, 0x00,
};

/* Host Bluetooth identity that follows the MAC in the pairing reports. */
static const u8 pairing_host[9] = {
	0x08, 0x25, 0x00, 0x1e, 0x00, 0xee, 0x74, 0xd0, 0xbc
};

static const u8 dualsense_calibration[41] = {
	0x05,
	0xff, 0xfc, 0xff, 0xfe, 0xff, 0x83, 0x22, 0x78,
	0xdd, 0x92, 0x22, 0x5f, 0xdd, 0x95, 0x22, 0x6d,
	0xdd, 0x1c, 0x02, 0x1c, 0x02, 0xf2, 0x1f, 0xed,
	0xdf, 0xe3, 0x20, 0xda, 0xe0, 0xee, 0x1f, 0xdf,
	0xdf, 0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

static const u8 dualsense_firmware[64] = {
	0x20,
	0x4a, 0x75, 0x6e, 0x20, 0x31, 0x39, 0x20, 0x32, 0x30, 0x32, 0x33,
	0x31, 0x34, 0x3a, 0x34, 0x37, 0x3a, 0x33, 0x34,
	0x03, 0x00, 0x44, 0x00, 0x08, 0x02, 0x00, 0x01,
	0x36, 0x00, 0x00, 0x01, 0xc1, 0xc8, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x54, 0x01, 0x00, 0x00, 0x14, 0x00,
	0x00, 0x00, 0x0b, 0x00, 0x01, 0x00, 0x06, 0x00,
	0x00, 0x00, 0x00, 0x00,
};

static size_t ds4_feature(u8 reportnum, const u8 mac_le[6],
			  const u8 *ds4_calib, u8 *out)
{
	switch (reportnum) {
	case 0x02:
	case 0x25:
		out[0] = reportnum;
		memcpy(out + 1, ds4_calib ? ds4_calib : ds4_default_calibration,
		       DS4T_CALIBRATION_SIZE);
		return 1 + DS4T_CALIBRATION_SIZE;
	case 0x10:
	case 0x12:
		out[0] = reportnum;
		memcpy(out + 1, mac_le, 6);
		memcpy(out + 7, pairing_host, sizeof(pairing_host));
		return 16;
	case 0x31:
	case 0xa3:
		/*
		 * Build date and time, then hardware and firmware versions
		 * (hw major 0x0100, minor 0x5438; fw major 1, minor 0x2033).
		 * Some titles reject an all-zero version as not a real pad.
		 */
		out[0] = reportnum;
		memcpy(out + 1, "Mar 25 2016", 11);
		memcpy(out + 17, "12:00:00", 8);
		out[34] = 0x01;
		out[35] = 0x38;
		out[36] = 0x54;
		out[37] = 0x01;
		out[41] = 0x33;
		out[42] = 0x20;
		return 49;
	default:
		return 0;
	}
}

static size_t dualsense_feature(u8 reportnum, const u8 mac_le[6], u8 *out)
{
	switch (reportnum) {
	case 0x05:
		memcpy(out, dualsense_calibration, sizeof(dualsense_calibration));
		return sizeof(dualsense_calibration);
	case 0x20:
		memcpy(out, dualsense_firmware, sizeof(dualsense_firmware));
		return sizeof(dualsense_firmware);
	case 0x09:
		out[0] = reportnum;
		memcpy(out + 1, mac_le, 6);
		memcpy(out + 7, pairing_host, sizeof(pairing_host));
		return 20;
	default:
		return 0;
	}
}

size_t ds4t_build_feature(bool dualsense, u8 reportnum, const u8 mac_le[6],
			  const u8 *ds4_calib, u8 out[DS4T_FEATURE_MAX])
{
	memset(out, 0, DS4T_FEATURE_MAX);
	if (dualsense)
		return dualsense_feature(reportnum, mac_le, out);
	return ds4_feature(reportnum, mac_le, ds4_calib, out);
}

size_t ds4t_build_pad_output(bool bluetooth, const struct ds4t_output *state,
			     u8 out[DS4T_PAD_OUTPUT_MAX])
{
	/* Valid flags: motor | LED | LED blink; every report is the full state. */
	const u8 valid = 0x07;
	u8 *c;
	u32 crc;

	memset(out, 0, DS4T_PAD_OUTPUT_MAX);
	if (bluetooth) {
		out[0] = 0x11;
		out[1] = 0xC0;		/* hw control: HID | CRC32 */
		c = out + 3;
	} else {
		out[0] = 0x05;
		c = out + 1;
	}
	c[DS4_OUT_FLAG0] = valid;
	c[DS4_OUT_MOTOR_RIGHT] = state->motor_right;
	c[DS4_OUT_MOTOR_LEFT] = state->motor_left;
	c[DS4_OUT_RGB] = state->red;
	c[DS4_OUT_RGB + 1] = state->green;
	c[DS4_OUT_RGB + 2] = state->blue;
	c[DS4_OUT_FLASH] = state->flash_on;
	c[DS4_OUT_FLASH + 1] = state->flash_off;
	if (!bluetooth)
		return 32;

	crc = ds4t_crc32(0xA2, out, 74);
	out[74] = (u8)crc;
	out[75] = (u8)(crc >> 8);
	out[76] = (u8)(crc >> 16);
	out[77] = (u8)(crc >> 24);
	return DS4T_PAD_OUTPUT_MAX;
}

#define X360_OUT_RUMBLE_LEN	5	/* 00 08 00 <strong> <weak>, then padding */

unsigned int ds4t_parse_xbox360_output(const u8 *data, size_t len,
				       struct ds4t_output *out)
{
	if (len < X360_OUT_RUMBLE_LEN || data[0] != 0x00 || data[1] != 0x08)
		return 0;
	out->motor_left = data[3];
	out->motor_right = data[4];
	return DS4T_OUT_RUMBLE;
}

#define GIP_CMD_RUMBLE		0x09
#define GIP_OUT_RUMBLE_LEN	10
#define GIP_RUMBLE_STRONG	8
#define GIP_RUMBLE_WEAK		9

/* A GIP motor magnitude (0-127, more is clamped) as the DS4's 0-255. */
static u8 gip_motor(u8 v)
{
	return v > 127 ? 255 : (u8)(v * 2);
}

unsigned int ds4t_parse_gip_output(const u8 *data, size_t len,
				   struct ds4t_output *out)
{
	if (len < GIP_OUT_RUMBLE_LEN || data[0] != GIP_CMD_RUMBLE)
		return 0;
	out->motor_left = gip_motor(data[GIP_RUMBLE_STRONG]);
	out->motor_right = gip_motor(data[GIP_RUMBLE_WEAK]);
	return DS4T_OUT_RUMBLE;
}
