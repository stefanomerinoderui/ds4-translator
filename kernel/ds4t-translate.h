/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef DS4T_TRANSLATE_H
#define DS4T_TRANSLATE_H

/*
 * Report translation for the "kernel" and "kernel-usb" emulation backends:
 * parse what a physical DualShock 4 sends, repack it as the DS4, DualSense or
 * Xbox 360 pad the virtual device presents, and read what the host sends back.
 *
 * Pure functions on byte buffers, no kernel services beyond crc32 and byte
 * order helpers, so the same file also builds in user space where the unit
 * tests compare it byte for byte with the daemon's own translation in
 * src/translate.cpp (the two must never drift apart).
 */

#ifdef __KERNEL__
#include <linux/types.h>
#else
#include "ds4t-userspace.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define DS4T_COMMON_SIZE	32	/* x..reserved3, identical on USB and BT */
#define DS4T_TOUCH_SIZE		9	/* timestamp + two 4-byte contacts */
#define DS4T_MAX_TOUCH		4

#define DS4T_USB_INPUT_ID	0x01
#define DS4T_USB_INPUT_SIZE	64
#define DS4T_BT_INPUT_ID	0x11
#define DS4T_BT_INPUT_SIZE	78

#define DS4T_VIRT_REPORT_SIZE	64	/* both virtual DS4 and DualSense */
#define DS4T_XBOX360_REPORT_SIZE 20	/* fits in DS4T_VIRT_REPORT_SIZE */
#define DS4T_GIP_ONE_REPORT_SIZE 18	/* Xbox One S input, GIP 0x20 */
#define DS4T_GIP_SERIES_REPORT_SIZE 48	/* Xbox Series X|S, room for Share */
#define DS4T_GIP_GUIDE_SIZE	6	/* GIP 0x07, the Guide button */

#define DS4T_CALIBRATION_SIZE	36	/* feature 0x02 payload, USB layout */

/* One physical input report, bus framing removed. */
struct ds4t_input {
	u8 common[DS4T_COMMON_SIZE];
	u8 num_touch;				/* clamped to DS4T_MAX_TOUCH */
	u8 touch[DS4T_MAX_TOUCH][DS4T_TOUCH_SIZE];
};

enum ds4t_battery_state {
	DS4T_BATTERY_DISCHARGING,
	DS4T_BATTERY_CHARGING,
	DS4T_BATTERY_FULL,
};

/* CRC32 as hid-playstation computes it: the seed byte, then data. */
u32 ds4t_crc32(u8 seed, const u8 *data, size_t len);

/*
 * Parses a USB (0x01, >= 64 bytes) or Bluetooth (0x11, >= 78 bytes, CRC
 * checked) input report. Returns 0, or -1 for anything else.
 */
int ds4t_parse_input(const u8 *report, size_t len, struct ds4t_input *in);

/* Virtual DualShock 4 report 0x01, 64 bytes into out. */
void ds4t_build_ds4(const struct ds4t_input *in, bool real_battery,
		    u8 out[DS4T_VIRT_REPORT_SIZE]);

/* Virtual DualSense report 0x01, 64 bytes into out. */
void ds4t_build_dualsense(const struct ds4t_input *in, u8 seq,
			  bool real_battery, u8 out[DS4T_VIRT_REPORT_SIZE]);

/*
 * Virtual Xbox 360 input report, 20 bytes into out: the wire format xpad
 * reads (xpad360_process_packet). Stick Y is up-positive, as on the pad.
 */
void ds4t_build_xbox360(const struct ds4t_input *in,
			u8 out[DS4T_XBOX360_REPORT_SIZE]);

/*
 * Virtual Xbox One S (series false, 18 bytes) or Series X|S (48 bytes) input
 * report, GIP command 0x20 with sequence number seq, as xpad reads it
 * (xpadone_process_packet). Guide is not in it: see ds4t_build_gip_guide().
 * The Series pad's Share button is the DS4 touchpad click; on the One S the
 * click is View, as Share is. Returns the size written.
 */
size_t ds4t_build_gip(const struct ds4t_input *in, bool series, u8 seq,
		      u8 out[DS4T_GIP_SERIES_REPORT_SIZE]);

/*
 * The GIP virtual-key packet (0x07) for the Guide button, sequence seq, 6
 * bytes into out. GIP sends it on its own, only when Guide changes.
 */
void ds4t_build_gip_guide(bool pressed, u8 seq, u8 out[DS4T_GIP_GUIDE_SIZE]);

/* Whether a DS4 input holds the PS button, which Xbox pads present as Guide. */
bool ds4t_input_guide(const struct ds4t_input *in);

void ds4t_decode_ds4_battery(u8 status0, int *percent,
			     enum ds4t_battery_state *state);
u8 ds4t_encode_dualsense_battery(int percent, enum ds4t_battery_state state);

/* What ds4t_parse_output() found in a report (bit mask). */
#define DS4T_OUT_RUMBLE		0x1
#define DS4T_OUT_LED		0x2
#define DS4T_OUT_FLASH		0x4	/* DualShock 4 light bar flash */

/* Rumble and light bar, as a game asks the emulated pad for them. */
struct ds4t_output {
	u8 motor_left, motor_right;
	u8 red, green, blue;
	u8 flash_on, flash_off;	/* bright/dark durations; 0/0 is steady */
};

/*
 * Reads an output report sent to the emulated pad: a DualShock 4's 0x05 (USB)
 * or 0x11 (Bluetooth layout), a DualSense's 0x02 (USB) or 0x31 (Bluetooth
 * layout). A game that does not take the pad for a USB one sends the
 * Bluetooth layout. DualSense rumble counts with either "compatible
 * vibration" flag (the second is what firmware 2.21 and later use). Fills
 * only the fields it returns a bit for; 0 for anything else.
 */
unsigned int ds4t_parse_output(bool dualsense, const u8 *data, size_t len,
			       struct ds4t_output *out);

/*
 * Folds what a parser found (DS4T_OUT_* bits, req) into state. With
 * *skip_led set the light bar in it is dropped instead, once (*skip_led is
 * cleared): hid-playstation's own player-slot colour right after probe.
 * Returns the DS4T_OUT_* bits for what actually changed in state.
 */
unsigned int ds4t_merge_output(unsigned int found,
			       const struct ds4t_output *req, bool *skip_led,
			       struct ds4t_output *state);

#define DS4T_FEATURE_MAX	64
#define DS4T_PAD_OUTPUT_MAX	78	/* the Bluetooth 0x11 one */

/*
 * A feature report the emulated pad answers itself: DS4 0x02/0x25
 * (calibration: ds4_calib, USB layout, or a neutral default when NULL),
 * 0x10/0x12 (pairing: mac_le and the host), 0x31/0xa3 (versions); DualSense
 * 0x05 (calibration), 0x20 (firmware), 0x09 (pairing). Returns the size
 * written to out, or 0 for a report it does not build.
 */
size_t ds4t_build_feature(bool dualsense, u8 reportnum, const u8 mac_le[6],
			  const u8 *ds4_calib, u8 out[DS4T_FEATURE_MAX]);

/*
 * The output report that sets a physical DualShock 4's rumble, light bar
 * and light bar flash: 0x05, 32 bytes on USB; 0x11 with its CRC, 78 bytes
 * on Bluetooth. Returns the size.
 */
size_t ds4t_build_pad_output(bool bluetooth, const struct ds4t_output *state,
			     u8 out[DS4T_PAD_OUTPUT_MAX]);

/*
 * Reads a packet xpad sends an Xbox 360 pad: rumble is 00 08 00 <strong>
 * <weak> (motor_left is the strong one, as on the DS4). The LED and init
 * packets have nothing the DS4 can show, so they return 0, as anything else.
 */
unsigned int ds4t_parse_xbox360_output(const u8 *data, size_t len,
				       struct ds4t_output *out);

/*
 * Reads a packet xpad sends a GIP pad (Xbox One S, Series X|S): rumble is 09
 * 00 <seq> 09 00 <motors> <lt> <rt> <strong> <weak> ..., magnitudes 0-127,
 * scaled to the DS4's 0-255. The init packets xpad sends on open (power,
 * LED, auth) need no answer and return 0, as anything else.
 */
unsigned int ds4t_parse_gip_output(const u8 *data, size_t len,
				   struct ds4t_output *out);

/*
 * The calibration payload (USB layout) out of a pad's feature report: 0x02,
 * 37 bytes, or 0x05, 41 bytes with a CRC. Returns 0, or -1 for a wrong ID,
 * size or CRC (out untouched).
 */
int ds4t_calibration_to_usb_layout(const u8 *report, size_t len,
				   u8 out[DS4T_CALIBRATION_SIZE]);

#ifdef __cplusplus
}
#endif

#endif /* DS4T_TRANSLATE_H */
