// cbmc-unwind: 2
/*
 * Full functional spec of ds4t_merge_output, for every request, state, set
 * of found bits and skip flag: a field group changes, and its bit is
 * reported, exactly when the request carried it and it differs from the
 * state; a pending skip swallows exactly one LED update; nothing else moves.
 */
#include "cbmc.h"

static bool rumble_differs(const struct ds4t_output *a,
			   const struct ds4t_output *b)
{
	return a->motor_left != b->motor_left ||
	       a->motor_right != b->motor_right;
}

static bool led_differs(const struct ds4t_output *a,
			const struct ds4t_output *b)
{
	return a->red != b->red || a->green != b->green || a->blue != b->blue;
}

static bool flash_differs(const struct ds4t_output *a,
			  const struct ds4t_output *b)
{
	return a->flash_on != b->flash_on || a->flash_off != b->flash_off;
}

void proof_merge_output_spec(void)
{
	struct ds4t_output req, state, old;
	unsigned int found = nondet_uint();
	bool skip = nondet_bool();
	const bool old_skip = skip;
	unsigned int changed;
	bool want_rumble, want_led, want_flash;

	old = state;
	changed = ds4t_merge_output(found, &req, &skip, &state);

	want_rumble = (found & DS4T_OUT_RUMBLE) && rumble_differs(&req, &old);
	want_led = (found & DS4T_OUT_LED) && !old_skip && led_differs(&req, &old);
	want_flash = (found & DS4T_OUT_FLASH) && flash_differs(&req, &old);

	assert(!!(changed & DS4T_OUT_RUMBLE) == want_rumble);
	assert(!!(changed & DS4T_OUT_LED) == want_led);
	assert(!!(changed & DS4T_OUT_FLASH) == want_flash);
	assert((changed & ~(DS4T_OUT_RUMBLE | DS4T_OUT_LED | DS4T_OUT_FLASH)) == 0);

	/* Changed groups take the request; the rest keep the old state. */
	assert(!rumble_differs(&state, want_rumble ? &req : &old));
	assert(!led_differs(&state, want_led ? &req : &old));
	assert(!flash_differs(&state, want_flash ? &req : &old));

	/* The skip is spent by the first LED request, and only by it. */
	assert(skip == (old_skip && !(found & DS4T_OUT_LED)));

	__CPROVER_cover(want_rumble && want_led && want_flash);
	__CPROVER_cover(old_skip && (found & DS4T_OUT_LED) &&
			led_differs(&req, &old));
	__CPROVER_cover((found & DS4T_OUT_RUMBLE) && !want_rumble);
}
