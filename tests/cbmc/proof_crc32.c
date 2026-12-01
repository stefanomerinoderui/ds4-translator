// cbmc-unwind: 80
/*
 * ds4t_crc32 reads exactly len bytes, for every length up to the longest
 * report it is used on (the 78-byte Bluetooth input) and any contents.
 */
#include "cbmc.h"

void proof_crc32(void)
{
	size_t len = nondet_size_t();
	const u8 *data;

	__CPROVER_assume(len <= DS4T_BT_INPUT_SIZE);
	data = exact_buffer(len);
	(void)ds4t_crc32(nondet_u8(), data, len);
	__CPROVER_cover(len == 0);
	__CPROVER_cover(len == DS4T_BT_INPUT_SIZE);
}
