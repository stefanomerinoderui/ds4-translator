// cbmc-unwind: 70
// cbmc-stub: ds4t_crc32
/*
 * ds4t_parse_input never reads past len, whatever the length and contents,
 * and only accepts a report whose touch count fits the slots it has. The
 * CRC is stubbed to return any value, so both the matching and the
 * mismatching Bluetooth CRC are explored; proof_crc32 covers the CRC itself.
 *
 * The longest fixed offset read is the 78-byte Bluetooth report, so 80 bytes
 * already takes every path a longer report can take.
 */
#include "cbmc.h"

void proof_parse_input_safe(void)
{
	size_t len = nondet_size_t();
	const u8 *report;
	struct ds4t_input in, before;
	int ret;

	__CPROVER_assume(len <= 80);
	report = exact_buffer(len);
	before = in;

	ret = ds4t_parse_input(report, len, &in);
	assert(ret == 0 || ret == -1);
	if (ret == 0) {
		if (report[0] == DS4T_USB_INPUT_ID)
			assert(in.num_touch <= 3);
		else
			assert(in.num_touch <= DS4T_MAX_TOUCH);
	} else {
		/* A rejected report leaves the caller's state alone. */
		assert(memcmp(&in, &before, sizeof(in)) == 0);
	}

	__CPROVER_cover(ret == 0 && report[0] == DS4T_USB_INPUT_ID);
	__CPROVER_cover(ret == 0 && report[0] == DS4T_BT_INPUT_ID);
	__CPROVER_cover(ret == 0 && in.num_touch == DS4T_MAX_TOUCH);
	__CPROVER_cover(ret == -1);
}
