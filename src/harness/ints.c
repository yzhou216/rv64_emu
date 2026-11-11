/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdio.h>

#include "parse.h"
#include "progs.h"
#include "tests.h"

bool fib_rec_test([[maybe_unused]] int argc, char **argv,
		  struct rv_state *state)
{
	int n;

	if (!parse_int(argv[0], &n))
		return false;

	printf("C: %d\n", fib_rec_c(n));
	printf("Asm: %d\n", fib_rec_s(n));
	printf("Emu: %d\n",
	       (int)rv_emulate(state, (uint32_t *)fib_rec_s, n, 0, 0, 0));
	return true;
}

bool get_bitseq_test([[maybe_unused]] int argc, char **argv,
		     struct rv_state *state)
{
	int n, start, end;

	if (!parse_int(argv[0], &n) || !parse_int(argv[1], &start) ||
	    !parse_int(argv[2], &end))
		return false;

	/* The versions only agree on ranges within bits 0 to 31 */
	if (start < 0 || start > end || end > 31)
		return false;

	printf("C: %w32u\n", get_bitseq_c(n, start, end));
	printf("Asm: %w32u\n", get_bitseq_s(n, start, end));
	printf("Emu: %w32u\n",
	       (uint32_t)rv_emulate(state, (uint32_t *)get_bitseq_s, n,
				    start, end, 0));
	return true;
}

bool max3_test([[maybe_unused]] int argc, char **argv, struct rv_state *state)
{
	int a, b, c;

	if (!parse_int(argv[0], &a) || !parse_int(argv[1], &b) ||
	    !parse_int(argv[2], &c))
		return false;

	printf("C: %d\n", max3_c(a, b, c));
	printf("Asm: %d\n", max3_s(a, b, c));
	printf("Emu: %d\n",
	       (int)rv_emulate(state, (uint32_t *)max3_s, a, b, c, 0));
	return true;
}

bool midpoint_test([[maybe_unused]] int argc, char **argv,
		   struct rv_state *state)
{
	int start, end;

	if (!parse_int(argv[0], &start) || !parse_int(argv[1], &end))
		return false;

	printf("C: %d\n", midpoint_c(start, end));
	printf("Asm: %d\n", midpoint_s(start, end));
	printf("Emu: %d\n",
	       (int)rv_emulate(state, (uint32_t *)midpoint_s, start, end,
			       0, 0));
	return true;
}

bool quadratic_test([[maybe_unused]] int argc, char **argv,
		    struct rv_state *state)
{
	int x, a, b, c;

	if (!parse_int(argv[0], &x) || !parse_int(argv[1], &a) ||
	    !parse_int(argv[2], &b) || !parse_int(argv[3], &c))
		return false;

	printf("C: %d\n", quadratic_c(x, a, b, c));
	printf("Asm: %d\n", quadratic_s(x, a, b, c));
	printf("Emu: %d\n",
	       (int)rv_emulate(state, (uint32_t *)quadratic_s, x, a, b, c));
	return true;
}
