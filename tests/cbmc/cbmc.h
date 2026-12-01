/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Shared helpers for the CBMC proofs of kernel/ds4t-translate.c. Every
 * proof_<name>.c defines proof_<name>(), which tests/cbmc/run.sh hands to
 * CBMC as the entry point. Functions named nondet_* have no body, so CBMC
 * treats each call as returning any value of its type.
 */
#ifndef DS4T_CBMC_H
#define DS4T_CBMC_H

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "ds4t-translate.h"

/*
 * A coverage goal: run.sh's second pass checks every one is reachable. The
 * goals only exist in that pass (built with DS4T_CBMC_COVER); in the property
 * pass they compile to nothing, as CBMC 6 reports __CPROVER_cover outside
 * --cover as a call to a function with no body. The condition is not
 * evaluated there either, so it may read inputs freely.
 */
#ifdef DS4T_CBMC_COVER
#define DS4T_COVER(cond) __CPROVER_cover(cond)
#else
#define DS4T_COVER(cond) ((void)0)
#endif

size_t nondet_size_t(void);
u8 nondet_u8(void);
bool nondet_bool(void);
unsigned int nondet_uint(void);

/*
 * A heap object of exactly len bytes with unconstrained contents: any read
 * or write past its end is a failed bounds/pointer check, as it would be an
 * over-read of the report buffer in the module.
 */
static inline u8 *exact_buffer(size_t len)
{
	u8 *p = malloc(len);

	__CPROVER_assume(p != NULL);
	return p;
}

#endif /* DS4T_CBMC_H */
