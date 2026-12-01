// cbmc-unwind: 2
/*
 * ds4t_parse_output never reads past len, for either pad type and any
 * report a game can write, and only reports the three known changes. The
 * longest fixed offset read is 3 + 47 (Bluetooth DualSense common block),
 * so 128 bytes already takes every path a longer report can take.
 */
#include "cbmc.h"

#define DS4_FLASH_END	10	/* flash on/off bytes end 10 bytes into the block */

void proof_parse_output_safe(void)
{
	size_t len = nondet_size_t();
	bool dualsense = nondet_bool();
	struct ds4t_output out = { 0 };
	const u8 *data;
	unsigned int found;

	__CPROVER_assume(len <= 128);
	data = exact_buffer(len);

	found = ds4t_parse_output(dualsense, data, len, &out);
	assert((found & ~(DS4T_OUT_RUMBLE | DS4T_OUT_LED | DS4T_OUT_FLASH)) == 0);
	if (dualsense)
		assert(!(found & DS4T_OUT_FLASH));
	/* The flash bytes are only taken when the report really has them. */
	if (!dualsense && (found & DS4T_OUT_FLASH))
		assert(len >= (data[0] == 0x05 ? 1u : 3u) + DS4_FLASH_END);

	__CPROVER_cover(len == 0);
	if (len == 0)
		return;
	__CPROVER_cover(!dualsense && data[0] == 0x05 && (found & DS4T_OUT_FLASH));
	__CPROVER_cover(!dualsense && data[0] == 0x11 && (found & DS4T_OUT_LED));
	__CPROVER_cover(dualsense && data[0] == 0x02 && (found & DS4T_OUT_RUMBLE));
	__CPROVER_cover(dualsense && data[0] == 0x31 && (found & DS4T_OUT_LED));
	__CPROVER_cover(found == 0);
}
