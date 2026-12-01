// cbmc-unwind: 10
/*
 * The virtual DS4 and DualSense report builders stay inside the input and
 * the 64-byte output for every input, including a touch count beyond the
 * slots ds4t_input has (callers get it from ds4t_parse_input, which clamps,
 * but the builders do not rely on that).
 */
#include "cbmc.h"

void proof_build_virtual_reports(void)
{
	struct ds4t_input in;
	u8 out[DS4T_VIRT_REPORT_SIZE];
	bool real_battery = nondet_bool();

	ds4t_build_ds4(&in, real_battery, out);
	assert(out[0] == DS4T_USB_INPUT_ID);
	ds4t_build_dualsense(&in, nondet_u8(), real_battery, out);
	assert(out[0] == DS4T_USB_INPUT_ID);

	__CPROVER_cover(in.num_touch == 0);
	__CPROVER_cover(in.num_touch == DS4T_MAX_TOUCH);
	__CPROVER_cover(in.num_touch > DS4T_MAX_TOUCH);
	__CPROVER_cover(real_battery);
}
