/*
 * SPDX-FileCopyrightText: 2024 Yiyu Zhou <yiyu@yiyuzhou.io>
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <stdcountof.h>
#include <stdio.h>
#include <string.h>

#include "log.h"
#include "parse.h"
#include "progs.h"
#include "tests.h"

bool int_to_str_test(int argc, char **argv, struct rv_state *state)
{
	char out[MAX_ARRAY];
	int value;
	int base = 10;

	if (!parse_int(argv[0], &value))
		return false;
	if (argc == 3 && !strcmp(argv[1], "-o")) {
		if (!parse_int(argv[2], &base))
			return false;
	} else if (argc != 1) {
		return false;
	}

	/* The programs only know the prefixes of these bases */
	switch (base) {
	case 2:
	case 10:
	case 16:
		break;
	default:
		return false;
	}

	memset(out, 0, sizeof(out));
	int_to_str_c(value, out, base);
	printf("C: %s\n", out);

	memset(out, 0, sizeof(out));
	int_to_str_s(value, out, base);
	printf("Asm: %s\n", out);

	memset(out, 0, sizeof(out));
	rv_emulate(state, (uint32_t *)int_to_str_s, value, (uint64_t)out,
		   base, 0);
	printf("Emu: %s\n", out);
	return true;
}

static const char *pal_result(bool pal)
{
	return pal ? "is a palindrome" : "is not a palindrome";
}

bool is_pal_test([[maybe_unused]] int argc, char **argv, struct rv_state *state)
{
	const char *str = argv[0];
	int end = strlen(str) - 1;

	printf("C: %s\n", pal_result(pal_rec_c(str, 0, end)));
	printf("Asm: %s\n", pal_result(pal_rec_s(str, 0, end)));
	printf("Emu: %s\n",
	       pal_result(rv_emulate(state, (uint32_t *)pal_rec_s,
				     (uint64_t)str, 0, end, 0)));
	return true;
}

bool str_to_int_test([[maybe_unused]] int argc, char **argv,
		     struct rv_state *state)
{
	static const char *const digits[] = {
		[2] = "01",
		[10] = "0123456789",
		[16] = "0123456789abcdefABCDEF",
	};
	const char *str = argv[0];
	int base = 10;

	if (!strncmp(str, "0b", 2)) {
		base = 2;
		str += 2;
	} else if (!strncmp(str, "0x", 2)) {
		base = 16;
		str += 2;
	}

	/* The versions only agree on strings of digits of the base */
	if (!*str || str[strspn(str, digits[base])])
		return false;

	printf("C: %d\n", str_to_int_c(str, base));
	printf("Asm: %d\n", str_to_int_s(str, base));
	printf("Emu: %d\n",
	       (int)rv_emulate(state, (uint32_t *)str_to_int_s, (uint64_t)str,
			       base, 0, 0));
	return true;
}

bool to_upper_test([[maybe_unused]] int argc, char **argv,
		   struct rv_state *state)
{
	char out[MAX_ARRAY];
	const char *str = argv[0];

	if (strlen(str) >= countof(out))
		fatal("to_upper takes at most %zu characters",
		      countof(out) - 1);

	/* Clear the result between runs so that a stale one cannot pass */
	memset(out, 0, sizeof(out));
	to_upper_c(str, out);
	printf("C: %s\n", out);

	memset(out, 0, sizeof(out));
	to_upper_s(str, out);
	printf("Asm: %s\n", out);

	memset(out, 0, sizeof(out));
	rv_emulate(state, (uint32_t *)to_upper_s, (uint64_t)str, (uint64_t)out,
		   0, 0);
	printf("Emu: %s\n", out);
	return true;
}
