/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdcountof.h>
#include <stdio.h>
#include <string.h>

#include "harness.h"
#include "tests.h"

/*
 * Test programs by the name that selects them on the command line, with
 * a summary of their arguments and the range of their argument count.
 * run() returns false, before it prints anything, if it rejects its
 * arguments.
 */
static const struct test {
	const char *name;
	const char *args;
	int min_args;
	int max_args;
	bool (*run)(int argc, char **argv, struct rv_state *state);
} tests[] = {
	{ "fib_rec", "<n>", 1, 1, fib_rec_test },
	{ "get_bitseq", "<n> <start> <end>", 3, 3, get_bitseq_test },
	{ "insn", "", 0, 0, insn_test },
	{ "int_to_str", "<n> [-o <base>]", 1, 3, int_to_str_test },
	{ "is_pal", "<string>", 1, 1, is_pal_test },
	{ "max3", "<a> <b> <c>", 3, 3, max3_test },
	{ "midpoint", "<start> <end>", 2, 2, midpoint_test },
	{ "quadratic", "<x> <a> <b> <c>", 4, 4, quadratic_test },
	{ "sort", "<n> ...", 0, MAX_ARRAY, sort_test },
	{ "str_to_int", "<string>", 1, 1, str_to_int_test },
	{ "to_upper", "<string>", 1, 1, to_upper_test },
};

static const struct test *find_test(const char *name)
{
	for (size_t i = 0; i < countof(tests); i++) {
		if (!strcmp(tests[i].name, name))
			return &tests[i];
	}
	return nullptr;
}

/*
 * Run the test program called name with the argc arguments in argv, and
 * return false if there is no such program or it rejects the arguments.
 */
bool run_test(const char *name, int argc, char **argv,
	      struct rv_state *state)
{
	if (const struct test *test = find_test(name);
	    test && argc >= test->min_args && argc <= test->max_args)
		return test->run(argc, argv, state);
	return false;
}

/* List the test programs and their arguments for the usage message */
void print_tests(FILE *stream)
{
	for (size_t i = 0; i < countof(tests); i++) {
		if (*tests[i].args)
			fprintf(stream, "  %-10s %s\n", tests[i].name,
				tests[i].args);
		else
			fprintf(stream, "  %s\n", tests[i].name);
	}
}
