// cbmc-unwind: 80
// cbmc-stub: ds4t_crc32
/*
 * The same pad state framed as a USB report and as a Bluetooth report
 * parses to the same input: identical common block, the touch count clamped
 * to each transport's slots, and identical touch packets in the slots both
 * have. Generalises the KernelTranslate unit test from a few seeds to every
 * common block, touch count and touch payload.
 */
#include "cbmc.h"

#define USB_COMMON	1
#define USB_COUNT	(USB_COMMON + DS4T_COMMON_SIZE)
#define USB_TOUCH	(USB_COUNT + 1)
#define USB_SLOTS	3
#define BT_COMMON	3
#define BT_COUNT	(BT_COMMON + DS4T_COMMON_SIZE)
#define BT_TOUCH	(BT_COUNT + 1)

void proof_parse_input_usb_bt_agree(void)
{
	u8 *usb = exact_buffer(DS4T_USB_INPUT_SIZE);
	u8 *bt = exact_buffer(DS4T_BT_INPUT_SIZE);
	struct ds4t_input from_usb, from_bt;
	u8 count = nondet_u8();
	unsigned int i, slots;

	/* Same state in both framings; every other byte stays arbitrary. */
	usb[0] = DS4T_USB_INPUT_ID;
	bt[0] = DS4T_BT_INPUT_ID;
	memcpy(bt + BT_COMMON, usb + USB_COMMON, DS4T_COMMON_SIZE);
	usb[USB_COUNT] = count;
	bt[BT_COUNT] = count;
	for (i = 0; i < USB_SLOTS; i++)
		memcpy(bt + BT_TOUCH + i * DS4T_TOUCH_SIZE,
		       usb + USB_TOUCH + i * DS4T_TOUCH_SIZE, DS4T_TOUCH_SIZE);

	assert(ds4t_parse_input(usb, DS4T_USB_INPUT_SIZE, &from_usb) == 0);
	/* Only a Bluetooth report whose CRC matched is compared. */
	__CPROVER_assume(ds4t_parse_input(bt, DS4T_BT_INPUT_SIZE, &from_bt) == 0);

	assert(memcmp(from_usb.common, from_bt.common, DS4T_COMMON_SIZE) == 0);
	assert(from_usb.num_touch == (count > USB_SLOTS ? USB_SLOTS : count));
	assert(from_bt.num_touch ==
	       (count > DS4T_MAX_TOUCH ? DS4T_MAX_TOUCH : count));
	slots = from_usb.num_touch;
	for (i = 0; i < slots; i++)
		assert(memcmp(from_usb.touch[i], from_bt.touch[i],
			      DS4T_TOUCH_SIZE) == 0);

	__CPROVER_cover(count == 0);
	__CPROVER_cover(count == USB_SLOTS);
	__CPROVER_cover(count > DS4T_MAX_TOUCH);
}
