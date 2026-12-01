// cbmc-unwind: 70
/*
 * ds4t_build_feature stays inside the 64-byte output and the 6-byte MAC and
 * 36-byte calibration it is given, for every report number, both pad types
 * and with or without the pad's own calibration, and its size fits the
 * buffer.
 */
#include "cbmc.h"

void proof_build_feature_bounds(void)
{
	bool dualsense = nondet_bool();
	u8 reportnum = nondet_u8();
	const u8 *mac = exact_buffer(6);
	const u8 *calib = nondet_bool() ? exact_buffer(DS4T_CALIBRATION_SIZE)
					: NULL;
	u8 out[DS4T_FEATURE_MAX];
	size_t size;

	size = ds4t_build_feature(dualsense, reportnum, mac, calib, out);
	assert(size <= DS4T_FEATURE_MAX);
	if (size > 0 && !(dualsense && reportnum != 0x09))
		assert(out[0] == reportnum);

	__CPROVER_cover(!dualsense && reportnum == 0x02 && calib);
	__CPROVER_cover(!dualsense && reportnum == 0x02 && !calib);
	__CPROVER_cover(!dualsense && reportnum == 0xa3);
	__CPROVER_cover(dualsense && reportnum == 0x20);
	__CPROVER_cover(size == 0);
}
