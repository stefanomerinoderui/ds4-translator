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
