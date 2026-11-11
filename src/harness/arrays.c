/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdio.h>
#include <string.h>

#include "parse.h"
#include "progs.h"
#include "tests.h"

static void print_array(const char *prefix, const int *values, int len)
{
	printf("%s", prefix);
	for (int i = 0; i < len; i++)
		printf(" %d", values[i]);
	printf("\n");
}

bool sort_test(int argc, char **argv, struct rv_state *state)
{
	int sorted[MAX_ARRAY];
	int values[MAX_ARRAY] = {};
	int len = argc;

	for (int i = 0; i < len; i++) {
		if (!parse_int(argv[i], &values[i]))
			return false;
	}

	memcpy(sorted, values, len * sizeof(*values));
	sort_c(sorted, len);
	print_array("C:", sorted, len);

	memcpy(sorted, values, len * sizeof(*values));
	sort_s(sorted, len);
	print_array("Asm:", sorted, len);

	memcpy(sorted, values, len * sizeof(*values));
	rv_emulate(state, (uint32_t *)sort_s, (uint64_t)sorted, len, 0, 0);
	print_array("Emu:", sorted, len);
	return true;
}

static void print_results(const char *prefix, const uint64_t *results, int n)
{
	printf("%s", prefix);
	for (int i = 0; i < n; i++)
		printf(" %w64x", results[i]);
	printf("\n");
}

/*
 * insn_s has no C version, so compare its native results with the
 * emulated ones only.
 */
bool insn_test([[maybe_unused]] int argc, [[maybe_unused]] char **argv,
	       struct rv_state *state)
{
	uint64_t results[64] = {};
	int n;

	n = insn_s(results);
	print_results("Asm:", results, n);

	memset(results, 0, sizeof(results));
	n = rv_emulate(state, (uint32_t *)insn_s, (uint64_t)results, 0, 0, 0);
	print_results("Emu:", results, n);
	return true;
}
