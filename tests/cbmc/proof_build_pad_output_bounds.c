// cbmc-unwind: 80
/*
 * ds4t_build_pad_output stays inside its 78-byte output for every state on
 * both transports, returns one of the two report sizes, and always carries
 * the full state (all three valid flags) under the right report ID.
 */
#include "cbmc.h"

void proof_build_pad_output_bounds(void)
{
	struct ds4t_output state;
	bool bluetooth = nondet_bool();
	u8 out[DS4T_PAD_OUTPUT_MAX];
	size_t size;

	size = ds4t_build_pad_output(bluetooth, &state, out);
	assert(size == (bluetooth ? DS4T_PAD_OUTPUT_MAX : 32u));
	assert(out[0] == (bluetooth ? 0x11 : 0x05));
	assert(out[bluetooth ? 3 : 1] == 0x07);

	__CPROVER_cover(bluetooth);
	__CPROVER_cover(!bluetooth);
}
