// cbmc-unwind: 40
// cbmc-stub: ds4t_crc32
/*
 * ds4t_calibration_to_usb_layout never reads past len and, for an accepted
 * report, produces the USB layout: a USB report is copied as is, and a
 * Bluetooth one has its six gyro range words reordered from
 * plus/minus-interleaved to all-plus-then-all-minus, everything else in
 * place. The CRC is stubbed to any value (proof_crc32 covers it); both
 * accepted lengths are below 64.
 */
#include "cbmc.h"

#define GYRO_RANGE	6	/* offset of the six range words in the payload */
#define GYRO_RANGE_END	(GYRO_RANGE + 12)

/* Bluetooth word holding USB word i: pitch+, yaw+, roll+, pitch-, ... */
static const unsigned int bt_word[6] = { 0, 2, 4, 1, 3, 5 };

void proof_calibration_layout(void)
{
	size_t len = nondet_size_t();
	u8 out[DS4T_CALIBRATION_SIZE];
	const u8 *report;
	unsigned int i;
	int ret;

	__CPROVER_assume(len <= 64);
	report = exact_buffer(len);

	ret = ds4t_calibration_to_usb_layout(report, len, out);
	if (ret != 0) {
		__CPROVER_cover(1);
		return;
	}
	if (report[0] == 0x02) {
		assert(memcmp(out, report + 1, DS4T_CALIBRATION_SIZE) == 0);
		__CPROVER_cover(1);
		return;
	}
	assert(report[0] == 0x05);
	assert(memcmp(out, report + 1, GYRO_RANGE) == 0);
	for (i = 0; i < 6; i++)
		assert(memcmp(out + GYRO_RANGE + i * 2,
			      report + 1 + GYRO_RANGE + bt_word[i] * 2, 2) == 0);
	assert(memcmp(out + GYRO_RANGE_END, report + 1 + GYRO_RANGE_END,
		      DS4T_CALIBRATION_SIZE - GYRO_RANGE_END) == 0);
	__CPROVER_cover(1);
}
